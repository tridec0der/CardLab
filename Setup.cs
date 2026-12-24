using System;
using System.IO;
using System.Linq;
using System.Security.Cryptography;
using System.Collections.Generic;
using System.Diagnostics;
using System.Reflection;
[assembly: AssemblyVersion("191.0.0.0")]
class Setup {
 static string Hash(string f) {
  using(var s=File.OpenRead(f))using(var h=SHA256.Create())return BitConverter.ToString(h.ComputeHash(s)).Replace("-","").ToLowerInvariant();
 }
 static void Check(bool ok,string why){if(!ok)throw new IOException(why);}
 static void Safe(string path,string root){
  for(string p=path;p!=root;p=Path.GetDirectoryName(p)){
   Check(p!=null,"Invalid path");
   if(File.Exists(p)||Directory.Exists(p))Check((File.GetAttributes(p)&FileAttributes.ReparsePoint)==0,"Linked path. Install manually: "+p);
  }
 }
 static void Run(string[] args){
  Console.WriteLine("CardLab 191.0  |  Close the game and launcher first.");
  string folder=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"VODKA");
  if(args.Length>0)folder=args[0];
  else {
   Console.WriteLine("Press Enter for "+folder+" or paste your runner folder:");
   var answer=Console.ReadLine();if(answer==null)return;
   if(answer.Trim()!="")folder=answer.Trim().Trim('"');
  }
  folder=Path.GetFullPath(Environment.ExpandEnvironmentVariables(folder)).TrimEnd('\\');
  Check(folder.Length>3&&Directory.Exists(folder),"Choose the existing folder containing vodka.exe.");
  string here=AppDomain.CurrentDomain.BaseDirectory;
  bool remove=Path.GetFileNameWithoutExtension(Assembly.GetExecutingAssembly().Location).Equals("Uninstall",StringComparison.OrdinalIgnoreCase);
  Check(!Process.GetProcessesByName("vodka").Any(),"Close the game, then retry.");
  if(!remove)foreach(string n in new[]{"vodka.exe","vise_core.dll",@"plugins\vise-luau.asi",@"plugins\vise-textures.asi"})
   Check(File.Exists(Path.Combine(folder,n)),"Missing "+n+". Check the runner location and install VISE with both plugins first.");
  Console.WriteLine((remove?"Remove matching files from ":"Install into ")+folder+"? Type Y and press Enter.");
  if(!String.Equals(Console.ReadLine(),"y",StringComparison.OrdinalIgnoreCase))return;
  var plan=new Dictionary<string,string>(StringComparer.OrdinalIgnoreCase);
  using(var s=Assembly.GetExecutingAssembly().GetManifestResourceStream("list"))
  using(var reader=new StreamReader(s)){
   string l;while((l=reader.ReadLine())!=null)plan.Add(l.Substring(66).Replace('/','\\'),l.Substring(0,64));
  }
  var pending=new List<string>();int skipped=0;
  Console.WriteLine("Checking 1,729 files...");
  foreach(var item in plan){
   string src=Path.Combine(here,"Files",item.Key),dst=Path.Combine(folder,item.Key);
   Safe(dst,folder);
   if(!remove)Check(File.Exists(src)&&Hash(src)==item.Value,"Missing or damaged file. Extract the entire ZIP again. "+item.Key);
   if(File.Exists(dst)){
    if(Hash(dst)!=item.Value){Check(remove,"Different copy found. Back it up and remove the previous version first: "+dst);skipped++;continue;}
    if(remove)pending.Add(item.Key);
   }else if(!remove){Check(!Directory.Exists(dst),"Directory conflict: "+dst);pending.Add(item.Key);}
  }
  var added=new List<string>();
  try{
   int count=0;
   foreach(string k in pending){
    string dest=Path.Combine(folder,k);
    Safe(dest,folder);
    if(remove){Check(Hash(dest)==plan[k],"File changed: "+k);File.Delete(dest);}
    else{
     Directory.CreateDirectory(Path.GetDirectoryName(dest));
     File.Copy(Path.Combine(here,"Files",k),dest,false);added.Add(dest);
     Check(Hash(dest)==plan[k],"Copy verification failed: "+k);
    }
    if(++count%200==0)Console.WriteLine(count+" / "+pending.Count);
   }
  }catch{
   foreach(var f in added)try{File.Delete(f);}catch{}
   throw;
  }
  Console.WriteLine(remove?"Removed "+pending.Count+" files. Modified files kept: "+skipped:"Installed and verified. Open Story Mode > Progress > Collections > Collectible Cards.");
 }
 static int Main(string[] args){
  int code=0;
  try{Run(args);}catch(Exception e){Console.WriteLine("Stopped. "+e.Message);code=1;}
  Console.WriteLine("Press Enter to exit.");Console.ReadLine();return code;
 }
}
