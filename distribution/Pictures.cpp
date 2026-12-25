// SPDX-License-Identifier: GPL-3.0-or-later
// Build local card textures from a player's already installed, extracted data.
#include "miniz.h"
#include "bc7decomp.h"
#include <array>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <cstring>
namespace fs=std::filesystem;
using Byte=unsigned char;
using Data=std::vector<Byte>;
static void require(bool ok) {
    if(!ok) throw std::runtime_error("Card artwork does not match the supported game update. Check your RomFS and update 655360.");
}
static unsigned u16(const Data& d,size_t p) {
    require(p+2<=d.size());return d[p] | (d[p+1]<<8);
}
static unsigned u32(const Data& d,size_t p) { return u16(d,p) | (u16(d,p+2)<<16); }
static Data expand(const Data& packed) {
    Data result;
    for(size_t i=0;i+10<=packed.size() && result.size()<66000;) {
        unsigned n=u16(packed,i); i+=10;
        if(!n)break;
        require(n<=packed.size()-i);
        Byte tmp[16384];mz_ulong size=sizeof tmp;
        require(mz_uncompress(tmp,&size,&packed[i],n)==MZ_OK);
        result.insert(result.end(),tmp,tmp+size);
        i+=n;
    }
    return result;
}
// One BC3 block, sixteen RGBA samples.
static void bc3(const Byte* src,Byte* out) {
    int a[8]={src[0],src[1],0,0,0,0,0,255};
    const int n=a[0]>a[1]?7:5;
    for(int j=1;j<n;++j)a[j+1]=((n-j)*a[0]+j*a[1])/n;
    uint64_t alpha=0;memcpy(&alpha,src+2,6);
    int rgb[4][3]={};
    for(int j=0;j<2;++j){
        int c=src[8+j*2]+256*src[9+j*2];
        const int r=c>>11,g=(c>>5)&63,b=c&31;
        rgb[j][0]=(r<<3)|(r>>2);rgb[j][1]=(g<<2)|(g>>4);rgb[j][2]=(b<<3)|(b>>2);
    }
    for(int j=0;j<3;++j){
        rgb[2][j]=(2*rgb[0][j]+rgb[1][j])/3;
        rgb[3][j]=(rgb[0][j]+2*rgb[1][j])/3;
    }
    for(int j=0;j<16;++j) {
        int k=(src[12+j/4]>>((j%4)*2))&3;
        for(int c=0;c<3;++c)out[4*j+c]=Byte(rgb[k][c]);
        out[4*j+3]=Byte(a[alpha&7]);alpha>>=3;
    }
}
static Data picture(const Data& d) {
    const size_t base=u32(d,12);
    const size_t pos=base+u32(d,base);
    require(pos+20+65536<=d.size() && d[pos+2]==0x88);
    const int kind=d[pos+1];
    require(kind==0x62||kind==0x66);
    Data dst(256*256*4);
    for(int y=0;y<64;++y)for(int x=0;x<64;++x){
        const size_t offset=(x/4)*4096+(y/8)*512+(x%4/2)*256+(y%8/4)*128+(x%2)*64+(y%4/2)*32+(y%2)*16;
        const auto* src=d.data()+pos+20+offset;
        Byte pix[64];
        if(kind==0x62)bc3(src,pix);
        else {
            bc7decomp::color_rgba block[16];
            static_assert(sizeof(block)==64);
            require(bc7decomp_ref::unpack_bc7(src,block));
            memcpy(pix,block,64);
        }
        for(int row=0;row<4;++row)memcpy(dst.data()+(y*4+row)*1024+x*16,pix+row*16,16);
    }
    // Keep transparent borders clean when the card is viewed at an angle.
    for(size_t p=0;p<dst.size();p+=4)
        if(!dst[p+3]) dst[p]=dst[p+1]=dst[p+2]=0;
    return dst;
}
#include "FramePortrait.h"
int wmain(int argc,wchar_t** argv) try {
    if(argc!=4)return 2;
    fs::path root=fs::path(argv[1])/L"motor_asset_re"/L"KIDS_PLATFORM_OUNCE";
    std::ifstream list{fs::path(argv[2])};
    fs::path cards=argv[3];
    fs::create_directories(cards/"items");fs::create_directories(cards/"moves");
    int item=0,move=0;
    std::string line;
    while(std::getline(list,line)){
        std::istringstream fields(line);
        std::string type,filename;
        long long pos=0;unsigned size=0,crc=0;
        require(bool(fields>>type>>filename>>pos>>size>>crc));
        require(type=="i"||type=="m");
        require(filename=="0x00011c54.fdata"||filename=="MountPoint_1\\0x00176283.fdata"||filename=="MountPoint_2\\0x0017d6e2.fdata");
        require(size && size<1024*1024 && pos>=0);
        std::ifstream input(root/filename,std::ios::binary);
        Data chunk(size);
        require(bool(input.seekg(pos).read((char*)chunk.data(),size)));
        require(mz_crc32(0,chunk.data(),size)==crc);
        Data rgba=picture(expand(chunk));
        if(type=="m")rgba=portraits::prepare(rgba);
        for(int id;fields>>id;){
            require(id>=0&&id<=8191);
            fs::path path=cards/(type=="i"?"items":"moves")/(std::to_string(id)+".rgba");
            std::ofstream file(path,std::ios::binary);
            file.write((const char*)rgba.data(),rgba.size());
            file.close();
            if(!file)throw std::runtime_error("Could not write the card art. Check disk space and folder permissions.");
            if(type=="i")++item;else ++move;
        }
    }
    require(item==2516&&move==12);
    std::cout<<"Built "<<item<<" inventory pictures and "<<move<<" local portraits from this game.\n";
    return 0;
} catch(const std::exception& e) {std::cerr<<e.what()<<"\n";return 1;}

