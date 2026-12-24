#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include "vise.h"
#include <algorithm>
#include <cmath>
#include <atomic>
#include <cstdio>
#include <string>
#include <vector>
using namespace std;
struct Pair{const char *key,*val;};
struct Card{const char *title,*type,*hp,*desc,*rarity;int count;Pair rows[6];};
#include "cards.inc"
static const short refs[499][924]={
#include "samples.inc"
};
struct Pixel{unsigned char b,g,r,a;};
struct Box{int x,y,w,h;};
struct Frame{
 Pixel* p;int stride,w,h,ox=0,oy=0;
 Box box(double x,double y,double dx,double dy){
  return {ox+int(round(x*w/2560)),oy+int(round(y*h/1440)),int(round(dx*w/2560)),int(round(dy*h/1440))};
 }
 Box tile(int i){return box(48+297.5*(i%3),237.5+421.5*(i/3),276,400);}
 int selection(){
  int best=0,next=0,k=-1;
  for(int i=0;i<6;i++){
   auto [x,y,a,b]=tile(i);int total=0;
   for(int side=0;side<4;side++){
    int high=0;
    for(int d=1;d<=max(5,h/150);d++){
     int count=0;
     for(int j=1;j<=14;j++){
      int u=side<2?(side?x+a+d-1:x-d):x+j*a/15;
      int v=side>=2?(side==2?y-d:y+b+d-1):y+j*b/15;
      Pixel c=p[v*stride+u];
      count+=c.g>78 && abs(c.r-c.g)<27 && abs(c.g-c.b)<27;
     }
     high=max(high,count);
    }
    total+=high;
   }
   if(total>best){next=best;best=total;k=i;}else next=max(next,total);
  }
  return best>=31 && best-next>=7?k:-1;
 }
 int match(Box r){
  float a[924];int n=0;double avg=0,ss=0;
  for(int y=1;y<=22;y++)for(int x=1;x<=14;x++){
   int l=r.x+int(round(x*r.w/16.)),t=r.y+int(round(y*r.h/24.));
   int dx=r.x+int(round((x+1)*r.w/16.))-l,dy=r.y+int(round((y+1)*r.h/24.))-t;
   int rgb[3]={},ct=0;
   for(int j=0;j<dy;j+=max(1,dy/6))for(int i=0;i<dx;i+=max(1,dx/6)){
    Pixel c=p[(t+j)*stride+l+i];rgb[0]+=c.r;rgb[1]+=c.g;rgb[2]+=c.b;ct++;
   }
   for(int v:rgb){a[n]=float(v)/ct;avg+=a[n++];}
  }
  for(auto &v:a){v-=float(avg/924);ss+=v*v;}
  if(ss<92400)return -1;
  double best=0,next=0,norm=sqrt(ss)*32768;int id=-1;
  for(int i=0;i<499;i++){
   double score=0;
   for(int j=0;j<924;j++)score+=a[j]*refs[i][j];
   score/=norm;
   if(score>best){next=best;best=score;id=i;}else next=max(next,score);
  }
  return best>.76 && best-next>.00065?id:-1;
 }
 int detect(int prev=-1){
  int k=selection();if(k<0)return -1;
  int id=match(tile(k));if(id<0||id>=480)return -1;
  if(id==prev)return id;
  int face=match(box(1195,216,640,960));
  return face==id||face==480?id:-1;
 }
};
static vise_str_view_t sv(const char* s){return {s,strlen(s)};}
struct Panel{
 const vise_draw_api_v1 *d;
 float x,y,sx,sy;
 void rect(float l,float t,float w,float h,int col){
  d->draw_rect(d->ctx,x+l*sx,y+t*sy,w*sx,h*sy,((col>>16)&255)/255.f,((col>>8)&255)/255.f,(col&255)/255.f,1,0);
 }
 float width(const char *str,float size,int weight){
  float w=0,h=0;d->measure_text_px(d->ctx,sv(str),size*sy,weight,&w,&h);return w/sx;
 }
 void label(const char* str,float cy,float size,float limit,int col,bool right=false,int weight=2){
  float w=width(str,size,weight);
  if(w>limit)size*=limit/w;
  d->draw_text_px(d->ctx,x+(right?654:30)*sx,y+(cy-size/2)*sy,sv(str),size*sy,weight,
    ((col>>16)&255)/255.f,((col>>8)&255)/255.f,(col&255)/255.f,1,right?2:0);
 }
 void render(const Card& c){
  // Keep the native heading, replace the body through the bottom rule.
  if(d->size>=offsetof(vise_draw_api_v1,draw_rect_gradient)+sizeof(void*) && d->draw_rect_gradient)
   d->draw_rect_gradient(d->ctx,x,y,684*sx,996*sy,.218f,.145f,.248f,1,.314f,.178f,.31f,1,VISE_GRADIENT_VERTICAL);
  else rect(0,0,684,996,0x452B47);
  string line;float cy=46;
  for(const char *s=c.desc;*s;){
   auto end=strchr(s,' ');string word(s,end?size_t(end-s):strlen(s));
   string tmp=line.empty()?word:line+" "+word;
   if(!line.empty() && width(tmp.c_str(),31,0)>624 && cy<160){
    label(line.c_str(),cy,31,624,0xE4D5E4,false,0);line=word;cy+=41;
   }else line=tmp;
   if(!end)break;s=end+1;
  }
  label(line.c_str(),cy,31,624,0xE4D5E4,false,0);
  rect(30,226,624,3,0xF577AF);
  label(c.title,279,34,624,0xFFFFFF);
  label(c.type,334,25,392,0xFFA5CE);
  label(c.hp,332,37,210,0xFFFFFF,true);
  float step=510.f/c.count;
  for(int i=0;i<c.count;i++){
   auto [key,val]=c.rows[i];float top=380+i*step;
   rect(30,top,624,1.4f,0x805370);
   float split=clamp(width(val,30,2)+10,144.f,442.f);
   label(key,top+step/2,29,603-split,0xEADBE9,false,1);
   label(val,top+step/2,30,split,0xFFFFFF,true);
  }
  rect(30,890,624,1.4f,0x805370);
  label("RARITY",940,22,142,0xFFA5CE);
  label(c.rarity,940,26,452,0xF5E8F4,true);
 }
};
#include "canvas.h"
static atomic<ULONGLONG> lastHud{0};
static atomic<int> active{-1};
static atomic<ULONGLONG> stamp{0};
static atomic<bool> letterbox{false};
static HANDLE stopEvent,worker;
static vise_handle_t handle{};
static HWND gameWindow(){
 HWND win=GetForegroundWindow();DWORD pid=0;
 if(!win||!GetWindowThreadProcessId(win,&pid)||pid!=GetCurrentProcessId()||IsIconic(win))return nullptr;
 return win;
}
static DWORD WINAPI watch(void*){
 SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
 HDC mem=CreateCompatibleDC(nullptr);if(!mem)return 1;
 HBITMAP bmp=nullptr;HGDIOBJ orig=GetCurrentObject(mem,OBJ_BITMAP);
 Pixel* pixels=nullptr;int w=0,h=0;
 Canvas fallback;
 while(WaitForSingleObject(stopEvent,active.load()<0?240:65)==WAIT_TIMEOUT){
  MSG msg;while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
  auto win=gameWindow();RECT r{};POINT pt{};
  if(!win||!GetClientRect(win,&r)||!ClientToScreen(win,&pt)||r.right<800||r.bottom<450||
     r.right>8192||r.bottom>4320){active=-1;fallback.hide();continue;}
  if(w!=r.right||h!=r.bottom||!bmp){
   if(bmp){SelectObject(mem,orig);DeleteObject(bmp);}
   w=r.right;h=r.bottom;
   BITMAPINFO bi{};auto& b=bi.bmiHeader;b.biSize=sizeof(b);b.biWidth=w;b.biHeight=-h;b.biPlanes=1;b.biBitCount=32;
   bmp=CreateDIBSection(mem,&bi,DIB_RGB_COLORS,(void**)&pixels,nullptr,0);
   if(!bmp){active=-1;fallback.hide();continue;}
   SelectObject(mem,bmp);
  }
  HDC dc=GetDC(nullptr);if(!dc){active=-1;fallback.hide();continue;}
  Box panel{};int id=-1;bool boxed=false;
  for(int mode=0;mode<2 && id<0;mode++){
   if(mode && abs(w*9-h*16)<h/20)break;
   int a=mode?min(w,h*16/9):w,b=mode?min(h,w*9/16):h;
   if(a<800||b<450)continue;
   Frame f{pixels,w,a,b,(w-a)/2,(h-b)/2};
   auto read=[&](Box z){
    BOOL ok=BitBlt(mem,z.x,z.y,z.w,z.h,dc,pt.x+z.x,pt.y+z.y,SRCCOPY);GdiFlush();return ok;
   };
   if(!read(f.box(20,207,939,890)))continue;
   int k=f.selection();if(k<0)continue;
   int candidate=f.match(f.tile(k));if(candidate<0||candidate>=480)continue;
   if(candidate!=active.load()){
    auto face=f.box(1195,216,640,960);if(!read(face))continue;
    int large=f.match(face);if(large!=480&&large!=candidate)continue;
   }
   panel=f.box(1860,355,684,996);id=candidate;boxed=mode!=0;
  }
  ReleaseDC(nullptr,dc);
  if(win!=gameWindow())id=-1;
  letterbox=boxed;stamp=GetTickCount64();active=id;
  if(id>=0 && GetTickCount64()-lastHud.load()>400)fallback.show(id,pt,panel);
  else fallback.hide();
 }
 if(bmp){SelectObject(mem,orig);DeleteObject(bmp);}DeleteDC(mem);return 0;
}
static void VISE_CALL hud(void*,const vise_draw_api_v1* d){
 int i=active.load();
 if(i<0||i>=480||!gameWindow()||GetTickCount64()-stamp.load()>400||!d||
    d->size<offsetof(vise_draw_api_v1,measure_text_px)+sizeof(void*)||!d->draw_text_px||!d->measure_text_px||!d->draw_rect)return;
 lastHud=GetTickCount64();
 float w=d->viewport_width,h=d->viewport_height;if(w<400||h<225)return;
 float sx=w/2560,sy=h/1440;
 if(letterbox.load())sx=sy=min(sx,sy);
 Panel{d,w/2+580*sx,h/2-365*sy,sx,sy}.render(cards[i]);
}
VISE_PLUGIN_ENTRY(const vise_host_api_v1* host,vise_plugin_info_v1* info){
 if(!host||!info||host->abi_major!=1||host->abi_minor<8||host->size<offsetof(vise_host_api_v1,unregister_hud)+sizeof(void*)||!host->register_hud||!host->unregister_hud)return VISE_ERR_UNAVAILABLE;
 *info={sizeof(*info),1,8,sv("CardLab Panel"),sv("0.1.0"),sv("CardLab")};
 stopEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);if(!stopEvent)return VISE_ERR_UNAVAILABLE;
 auto result=host->register_hud(host->ctx,hud,nullptr,&handle);
 if(result!=VISE_OK)handle={};
 worker=CreateThread(nullptr,0,watch,nullptr,0,nullptr);
 if(!worker){if(vise_handle_valid(handle))host->unregister_hud(host->ctx,handle);CloseHandle(stopEvent);return VISE_ERR_UNAVAILABLE;}
 return VISE_OK;
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* host){
 SetEvent(stopEvent);WaitForSingleObject(worker,INFINITE);active=-1;
 if(vise_handle_valid(handle))host->unregister_hud(host->ctx,handle);CloseHandle(worker);CloseHandle(stopEvent);
}
