// SPDX-License-Identifier: GPL-3.0-or-later
// Reproduce the original deck's 224-pixel portraits from the local game.
// Only the small fallback illustrations go through this path. Face files are
// the finished print layouts and must pass through unchanged.
#pragma once
#include <algorithm>
#include <cmath>
namespace portraits {
constexpr int one=1<<22;
static double sinc(double x) {
    if (x==0.) return 1.;
    x*=3.14159265358979323846;
    return std::sin(x)/x;
}
static Data scale_axis(const Data& input,int width,int height,int dst,bool vertical) {
    const int n=vertical?height:width;
    if(n==dst)return input;
    const int lines=vertical?width:height;
    const double step=double(n)/dst,filter=std::max(1.,step);
    Data output(size_t(lines)*dst*4);
    for (int pos=0;pos<dst;++pos) {
        const double center=(pos+.5)*step;
        const int start=std::max(0,int(center-3*filter+.5)),end=std::min(n,int(center+3*filter+.5));
        std::vector<double> coeff;
        double sum=0.;
        for(int k=start;k<end;++k) {
            double t=(k+.5-center)/filter;
            const double a=std::abs(t)>=3?0:sinc(t)*sinc(t/3.);
            coeff.push_back(a);sum+=a;
        }
        std::vector<int> weights;
        for (auto c:coeff) weights.push_back(int(std::round(c*one/sum)));
        for(int row=0;row<lines;++row) {
            const int p=(vertical?pos*width+row:row*dst+pos)*4;
            for(int c=0;c<4;++c) {
                int acc=one/2;
                for(int k=start;k<end;++k)
                    acc+=weights[k-start]*input[(vertical?k*width+row:row*width+k)*4+c];
                output[p+c]=Byte(std::clamp(acc>>22,0,255));
            }
        }
    }
    return output;
}
static Data prepare(const Data& raw) {
    int l=256,r=0,t=256,b=0;
    for(int y=0;y<256;++y)for(int x=0;x<256;++x)
        if (raw[(y*256+x)*4+3]>16) {
            l=std::min(l,x);t=std::min(t,y);
            r=std::max(r,x+1);b=std::max(b,y+1);
        }
    int w=r-l,h=b-t;require(w>0&&h>0);
    int dw=int(std::nearbyint(224.*w/std::max(w,h)));
    int dh=int(std::nearbyint(224.*h/std::max(w,h)));
    require(dw>0&&dh>0);
    Data cut(w*h*4);
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        int p=4*((y+t)*256+x+l),q=4*(y*w+x);
        const int a=raw[p+3];
        cut[q+3]=Byte(a);
        for(int c=0;c<3;++c)cut[q+c]=Byte((a*raw[p+c]+127)/255);
    }
    Data cols=scale_axis(cut,w,h,dw,false);
    Data pic=scale_axis(cols,dw,h,dh,true),result(256*256*4);
    for(int y=0;y<dh;++y)for(int x=0;x<dw;++x) {
        int p=(y*dw+x)*4,q=((y+(256-dh)/2)*256+x+(256-dw)/2)*4;
        const int alpha=pic[p+3];
        if (!alpha)continue;
        result[q+3]=Byte(alpha);
        for(int c=0;c<3;++c)result[q+c]=Byte(std::min(255,255*pic[p+c]/alpha));
    }
    return result;
}
}
