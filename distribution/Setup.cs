// SPDX-License-Identifier: GPL-3.0-or-later
using System;
using System.IO;
using System.Security.Cryptography;
using System.Windows.Forms;
using System.Diagnostics;
using System.Collections.Generic;

class Setup {
    static string kit=Path.Combine(AppDomain.CurrentDomain.BaseDirectory,"kit");
    const string backupName="eVRlution-backup";
    const string marker="evr-v1.txt";
    static readonly string[] targets={@"assets\vr","pkp_rt.dll","openxr_loader.dll","evr-performance.ini",
        "Play eVRlution.bat","Play-Flat.bat"};
    static void Require(bool ok,string text){if(!ok)throw new Exception(text);}
    static string Q(string s){return "\""+s+"\"";}
    static void Plain(string path){
        if(File.Exists(path)||Directory.Exists(path))
            Require((File.GetAttributes(path)&FileAttributes.ReparsePoint)==0,"Please use a regular folder without links at "+path);
    }
    static void CopyDir(string src,string dst) {
        Plain(src);
        Directory.CreateDirectory(dst);
        foreach(string f in Directory.GetFiles(src)){Plain(f);File.Copy(f,Path.Combine(dst,Path.GetFileName(f)));}
        foreach(string d in Directory.GetDirectories(src))CopyDir(d,Path.Combine(dst,Path.GetFileName(d)));
    }
    static string Rom(string root){
        string section="",path=@"game-data\655360\romfs";
        foreach(string raw in File.ReadLines(Path.Combine(root,"pkp.ini"))){
            string line=raw.Trim();
            if(line.StartsWith("["))section=line.ToLowerInvariant();
            int eq=line.IndexOf('=');
            if(section=="[fs]"&&eq>0&&line.Substring(0,eq).Trim().ToLowerInvariant()=="romfs"){
                string s=line.Substring(eq+1).Trim().Trim('"');
                if(s.Length>0)path=s;
            }
        }
        string full=Path.GetFullPath(Path.Combine(root,path)).TrimEnd('\\');
        Require(Directory.Exists(Path.Combine(full,"motor_asset_re","KIDS_PLATFORM_OUNCE")),
        "Cannot find the extracted game. Check the romfs setting in pkp.ini. Expected "+full);
        return full;
    }
    // The complete installed deck is checked before any current files are moved.
    static void VerifyArt(string root){
        var seen=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        using(var sha=SHA256.Create()){
            foreach(string line in File.ReadLines(Path.Combine(kit,"installed.sha256"))){
                Require(line.Length>66&&line.Substring(64,2)=="  ","Invalid art manifest.");
                string name=line.Substring(66);
                Require(!Path.IsPathRooted(name)&&name.IndexOf(':')<0&&!name.Contains("..")&&seen.Add(name),
                        "Invalid or duplicate manifest path.");
                string path=Path.Combine(root,name);
                Require(File.Exists(path),"Missing "+name+". Extract the whole Full ZIP.");
                using(var f=File.OpenRead(path)){
                    string digest=BitConverter.ToString(sha.ComputeHash(f)).Replace("-","");
                    Require(String.Equals(digest,line.Substring(0,64),StringComparison.OrdinalIgnoreCase),
                            "Art verification failed for "+name+". Extract a fresh Full ZIP.");
                }
            }
        }
        Require(seen.Count==6215,"Incomplete art manifest. Extract the Full ZIP again.");
        Console.WriteLine("Verified 6,215 files including the original move cards, hands and held items.");
    }
    static bool Has(string path){return File.Exists(path)||Directory.Exists(path);}
    static void Move(string a,string b){
        Directory.CreateDirectory(Path.GetDirectoryName(b));
        if(Directory.Exists(a))Directory.Move(a,b);else File.Move(a,b);
    }
    static void Swap(string root,string source,string dest,bool restoring){
        var ops=new Stack<Tuple<string,string>>();
        Directory.CreateDirectory(dest);
        try{
            File.WriteAllLines(Path.Combine(dest,marker),targets);
            foreach(string rel in targets){
                string a=Path.Combine(root,rel),b=Path.Combine(source,rel),c=Path.Combine(dest,rel);
                if(Has(a)){Move(a,c);ops.Push(Tuple.Create(c,a));}
                if(Has(b)){Move(b,a);ops.Push(Tuple.Create(a,b));}
            }
            if(restoring)Directory.Move(source,Path.Combine(dest,"used-backup"));
        }catch{
            while(ops.Count!=0){var op=ops.Pop();Move(op.Item1,op.Item2);}
            if(!restoring)Directory.Move(dest,dest+"-unused-"+Guid.NewGuid().ToString("N"));
            throw;
        }
    }
    static void Run(string root,bool restore){
        root=Path.GetFullPath(root);
        Plain(root);Plain(Path.Combine(root,"assets"));
        string backup=Path.Combine(root,backupName);
        Plain(backup);Plain(Path.Combine(backup,"assets"));
        Require(Directory.Exists(root)&&File.Exists(Path.Combine(root,"pkp.exe"))&&File.Exists(Path.Combine(root,"pkp.ini")),
            "Choose the working Recompia game folder containing pkp.exe and pkp.ini.");
        Require(Process.GetProcessesByName("pkp").Length==0,"Close the game first.");
        foreach(string rel in targets){
            string path=Path.Combine(root,rel);Plain(path);
            if(restore)Plain(Path.Combine(backup,rel));
            Require(rel==targets[0]?!File.Exists(path):!Directory.Exists(path),"Unexpected file type at "+path);
        }
        Require(File.Exists(Path.Combine(root,"pkp_rt.dll")),"The existing runtime DLL is missing.");
        if(restore){
            Require(File.Exists(Path.Combine(backup,marker))&&File.Exists(Path.Combine(backup,"pkp_rt.dll")),"No complete eVRlution backup here.");
            var lines=File.ReadAllLines(Path.Combine(backup,marker));
            Require(String.Join("|",lines)==String.Join("|",targets),"Use the setup version that made this backup.");
            string old=Path.Combine(root,"eVRlution-retired-"+Guid.NewGuid().ToString("N"));
            Swap(root,backup,old,true);
            Console.WriteLine("Restored your original files. Removed mod files kept in "+old);
            return;
        }
        Require(!Has(backup),"Already installed or a backup exists. Use Restore first. Keep that backup safe.");
        string rom=Rom(root);
        string stage=Path.Combine(root,"evr-stage-"+Guid.NewGuid().ToString("N"));
        Console.WriteLine("Preparing eVRlution Full. Copying the models and card art may take a moment.");
        Directory.CreateDirectory(stage);
        try{
            CopyDir(Path.Combine(kit,"payload"),stage);
            foreach(string rel in targets)Require(Has(Path.Combine(stage,rel)),"Missing package file "+rel+". Extract the whole ZIP.");
            string assets=Path.Combine(stage,@"assets\vr");
            var info=new ProcessStartInfo(Path.Combine(kit,"Pictures.exe"), Q(rom)+" "+Q(Path.Combine(kit,"icons.map"))+" "+Q(Path.Combine(assets,"cards")));
            info.UseShellExecute=false;
            using(Process p=Process.Start(info)){p.WaitForExit();Require(p.ExitCode==0,"Could not build cards. Install canceled.");}
            VerifyArt(assets);
            Require(Process.GetProcessesByName("pkp").Length==0&&!Has(backup),"The game started or the folder changed. Close it and try again.");
            Swap(root,stage,backup,false);
            Console.WriteLine("Ready. Open Play eVRlution.bat for VR or Play-Flat.bat for desktop play in "+root);
        }finally{
            // Remove only the unique staging folder. Never clean a game or backup folder.
            if(Directory.Exists(stage))try{Directory.Delete(stage,true);}catch(IOException){Console.WriteLine("Unused staging folder left at "+stage);}
        }
    }
    [STAThread] static int Main(string[] args){
        bool interactive=args.Length==0;
        try{
            Console.WriteLine("eVRlution 0.1.0 Full   /   Recompia 0.16.0   /   655360");
            if(interactive){
                Console.WriteLine("Close the game. Pick your working pkp.exe. Backup stays in the game folder.");
                Console.Write("I = install   R = restore   Anything else = quit   ");
                string k=Console.ReadLine();
                if(k==null)return 1;k=k.Trim().ToLowerInvariant();
                if(k!="i"&&k!="r")return 1;
                using(var dlg=new OpenFileDialog()){
                    dlg.Filter="Pokopia game (pkp.exe)|pkp.exe";dlg.Title="Choose your existing pkp.exe";
                    if(dlg.ShowDialog()!=DialogResult.OK)return 1;
                    Run(Path.GetDirectoryName(dlg.FileName),k=="r");
                }
            }else{
                Require(args.Length==2&&(args[0]=="install"||args[0]=="restore"),"Use Setup.exe install or restore followed by the game folder in quotes.");
                Run(args[1],args[0]=="restore");
            }
            return 0;
        }catch(Exception ex){Console.Error.WriteLine("Stopped. "+ex.Message);return 1;}
        finally{if(interactive){Console.Write("Press Enter to close.");Console.ReadLine();}}
    }
}
