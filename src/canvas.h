#include <wingdi.h>
static COLORREF color(float r,float g,float b){return RGB(int(r*255+.5f),int(g*255+.5f),int(b*255+.5f));}
struct Canvas{
 HDC dc=CreateCompatibleDC(nullptr);HBITMAP bmp=nullptr;HGDIOBJ orig=GetCurrentObject(dc,OBJ_BITMAP);
 HWND window=nullptr;int width=0,height=0,last=-1;
 ~Canvas(){if(window)DestroyWindow(window);if(bmp){SelectObject(dc,orig);DeleteObject(bmp);}DeleteDC(dc);}
 static void VISE_CALL rect(void* ptr,float x,float y,float w,float h,float r,float g,float b,float,float){
  auto dc=((Canvas*)ptr)->dc; RECT z{LONG(x),LONG(y),LONG(ceil(x+w)),LONG(ceil(y+h))};
  SetDCBrushColor(dc,color(r,g,b));FillRect(dc,&z,(HBRUSH)GetStockObject(DC_BRUSH));
 }
 static void VISE_CALL gradient(void* ptr,float x,float y,float w,float h,float r,float g,float b,float,float R,float G,float B,float,int32_t){
  for(int j=0;j<h;j++){float a=j/h;rect(ptr,x,y+j,w,1,r+(R-r)*a,g+(G-g)*a,b+(B-b)*a,1,0);}
 }
 static SIZE text(void* ptr,vise_str_view_t str,float px,int32_t bold,int x=0,int y=0,int align=-1,COLORREF col=0){
  HDC dc=((Canvas*)ptr)->dc;wchar_t buf[512];
  int n=MultiByteToWideChar(CP_UTF8,0,str.data,int(str.len),buf,512);
  auto font=CreateFontW(-max(1,int(px+.5f)),0,0,0,bold==2?700:bold?600:400,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
  auto old=SelectObject(dc,font);SIZE extent{};GetTextExtentPoint32W(dc,buf,n,&extent);
  if(align>=0){SetTextColor(dc,col);SetBkMode(dc,TRANSPARENT);TextOutW(dc,x-(align==2?extent.cx:0),y,buf,n);}
  SelectObject(dc,old);DeleteObject(font);return extent;
 }
 static void VISE_CALL measure(void* p,vise_str_view_t s,float px,int32_t weight,float* w,float* h){
  auto z=text(p,s,px,weight);*w=float(z.cx);*h=float(z.cy);
 }
 static void VISE_CALL draw(void* p,float x,float y,vise_str_view_t s,float px,int32_t weight,float r,float g,float b,float,int32_t align){
  text(p,s,px,weight,int(x),int(y),align,color(r,g,b));
 }
 bool paint(int id,int w,int h){
  if(!dc||w<1||h<1)return false;
  if(width!=w||height!=h||!bmp){
   if(bmp){SelectObject(dc,orig);DeleteObject(bmp);}
   BITMAPINFO bi{};auto& b=bi.bmiHeader;b.biSize=sizeof(b);b.biWidth=w;b.biHeight=-h;b.biPlanes=1;b.biBitCount=32;
   void* bits=nullptr;bmp=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&bits,nullptr,0);if(!bmp)return false;
   SelectObject(dc,bmp);width=w;height=h;last=-1;
  }
  if(id!=last){
   vise_draw_api_v1 api{};api.size=sizeof(api);api.ctx=this;api.draw_rect=rect;api.draw_rect_gradient=gradient;
   api.measure_text_px=measure;api.draw_text_px=draw;
   Panel{&api,0,0,w/684.f,h/996.f}.render(cards[id]);last=id;
  }
  return true;
 }
 void hide(){if(window&&IsWindowVisible(window))ShowWindow(window,SW_HIDE);}
 void show(int id,POINT origin,Box z){
  if(!window)window=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT|WS_EX_LAYERED,L"STATIC",L"",WS_POPUP,0,0,0,0,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
  if(!window||!paint(id,z.w,z.h)){hide();return;}
  POINT dst{origin.x+z.x,origin.y+z.y},src{};SIZE size{z.w,z.h};BLENDFUNCTION blend{AC_SRC_OVER,0,255,0};
  if(UpdateLayeredWindow(window,nullptr,&dst,&size,dc,&src,0,&blend,ULW_ALPHA))
   SetWindowPos(window,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_SHOWWINDOW);
  else hide();
 }
};
