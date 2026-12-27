#include <windows.h>
#include "decode.h"
#include "history.h"
#include <winhttp.h>
#include <shlwapi.h>
#include <gdiplus.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <nlohmann/json.hpp>
#include <thread>
using namespace std;
HWND w,h[16]; bool pinned=false; HFONT normal,bold;
COLORREF bg=RGB(249,247,255),card=RGB(255,255,255),ink=RGB(33,25,49),dim=RGB(113,105,128),mint=RGB(110,233,198);
HBRUSH brush=CreateSolidBrush(card);
const wchar_t* names[]={L"Русский",L"Английский",L"Шведский",L"Немецкий",L"Французский",L"Испанский",L"Украинский",L"Польский",L"Турецкий",L"Итальянский",L"Португальский",L"Арабский",L"Китайский",L"Японский"};
string codes[]={"ru","en","sv","de","fr","es","uk","pl","tr","it","pt","ar","zh-CN","ja"};
wstring readText(int i){wstring s(GetWindowTextLength(h[i])+1,0);s.resize(GetWindowText(h[i],s.data(),s.size()));return s;}
int langs[3]={0,14,0};
int lang(int i){return langs[i];}
void selectLang(int i,int n){langs[i]=n;SetWindowText(h[i],n==14?L"Авто  ·  RU / EN":names[n]);InvalidateRect(h[i],NULL,FALSE);}
void status(wstring s){SetWindowText(h[9],s.c_str());}
struct Handle{HINTERNET p;~Handle(){if(p)WinHttpCloseHandle(p);}};
struct Result{wstring text,msg;};
Session sessionData;
Entry current(){return {lang(1),lang(2),readText(4),readText(5)};}
void openList(bool favorite){
 auto& entries=favorite?sessionData.stars:sessionData.recent;
 HMENU menu=CreatePopupMenu();
 AppendMenu(menu,MF_DISABLED,0,favorite?L"Избранное до закрытия":L"Последние 20 переводов до закрытия");
 AppendMenu(menu,MF_SEPARATOR,0,NULL);
 int n=0;
 for(auto& e:entries){
 auto text=e.input.substr(0,42);
 if(!text.empty()&&text.back()>=0xd800&&text.back()<=0xdbff)text.pop_back();
 for(auto& c:text)if(c<32||c==38)c=' ';
 if(e.input.size()>text.size())text+=L"…";
 text+=L"  →  ";text+=names[e.to];
 AppendMenu(menu,MF_STRING,++n,text.c_str());
 }
 if(!n)AppendMenu(menu,MF_DISABLED,0,favorite?L"Нажми звезду рядом с переводом":L"Здесь появятся переводы");
 else{AppendMenu(menu,MF_SEPARATOR,0,NULL);AppendMenu(menu,MF_STRING,n+1,favorite?L"Очистить избранное":L"Очистить историю");}
 RECT r;GetWindowRect(h[favorite?11:10],&r);
 int k=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTALIGN,r.right,r.bottom,0,w,NULL);
 DestroyMenu(menu);
 if(!k)return;
 if(k==n+1){
 if(MessageBox(w,favorite?L"Очистить избранное?":L"Очистить историю? Избранное сохранится.",L"Velora",MB_YESNO|MB_DEFBUTTON2)==IDYES)entries.clear();
 }else{
 auto e=entries[k-1];selectLang(1,e.from);selectLang(2,e.to);
 SetWindowText(h[4],e.input.c_str());SetWindowText(h[5],e.output.c_str());
 status(L"Перевод восстановлен");
 }
}
bool busy=false;
void go(){
 if(busy)return;
 auto s=readText(4);int a=lang(1),b=lang(2);
 if(s.find_first_not_of(L" \r\n\t")==wstring::npos){status(L"Введи текст для перевода");return;}
 if(a==14){a=1;for(auto c:s)if(c>=0x400&&c<=0x4ff){a=0;break;}}
 if(a==b){SetWindowText(h[5],s.c_str());status(L"Языки совпадают. Выбери другой язык.");return;}
 busy=true;InvalidateRect(h[5],NULL,TRUE);for(int i:{1,2,3,4,6,7,8,10,11,12,13})EnableWindow(h[i],FALSE);
 status(L"Перевожу…");SetWindowText(h[5],L"");
 thread([s,a,b]{
 auto r=new Result;
 try{
 Handle session{WinHttpOpen(L"Velora/1.3.0",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,NULL,NULL,0)};
 WinHttpSetTimeouts(session.p,5000,5000,8000,15000);
 Handle host{WinHttpConnect(session.p,L"api.mymemory.translated.net",443,0)};
 string u(WideCharToMultiByte(CP_UTF8,0,s.data(),s.size(),NULL,0,NULL,NULL),0);
 WideCharToMultiByte(CP_UTF8,0,s.data(),s.size(),u.data(),u.size(),NULL,NULL);
 for(size_t i=0;i<u.size();){
 if(isspace((unsigned char)u[i])){r->text+=wchar_t(u[i++]);continue;}
 size_t j=min(i+490,u.size());
 if(j<u.size()){while((u[j]&192)==128)--j;auto k=u.find_last_of(" \n\t\r",j);if(k!=string::npos&&k>i+180)j=k;}
 string q="/get?langpair="+codes[a]+"%7C"+codes[b]+"&q=";
 while(i<j){unsigned char c=u[i++];q+='%';q+="0123456789ABCDEF"[c>>4];q+="0123456789ABCDEF"[c%16];}
 Handle req{WinHttpOpenRequest(host.p,L"GET",wstring(q.begin(),q.end()).c_str(),NULL,NULL,NULL,WINHTTP_FLAG_SECURE)};
 if(!WinHttpSendRequest(req.p,NULL,0,NULL,0,0,0)||!WinHttpReceiveResponse(req.p,NULL))throw 1;
 string body;char buf[8192];DWORD n;
 do{if(!WinHttpReadData(req.p,buf,sizeof buf,&n)||body.size()>2000000)throw 1;body.append(buf,n);}while(n);
 auto json=nlohmann::json::parse(body);
 if(json["responseStatus"]!=200&&json["responseStatus"]!="200")throw 1;
 string t=json.at("responseData").at("translatedText").get<string>();
 if(t.empty())throw 1;
 wstring y(t.size(),0);y.resize(MultiByteToWideChar(CP_UTF8,0,t.data(),t.size(),y.data(),y.size()));r->text+=decodeEntities(y);
 }
 r->msg=L"Готово";
 }catch(...){r->text.clear();r->msg=L"Проверь интернет или лимит MyMemory";}PostMessage(w,WM_APP,0,(LPARAM)r);
 }).detach();
}
HFONT small;
int hover=0;
COLORREF violet=RGB(97,56,188),line=RGB(54,59,84);
void box(HDC d,RECT r,COLORREF c,int radius=14,COLORREF end=0){
 using namespace Gdiplus;
 Graphics g(d);g.SetSmoothingMode(SmoothingModeAntiAlias);
 GraphicsPath path;int x=r.left,y=r.top,b=r.bottom-1,a=r.right-1,k=radius*2;
 path.AddArc(x,y,k,k,180,90);path.AddArc(a-k,y,k,k,270,90);
 path.AddArc(a-k,b-k,k,k,0,90);path.AddArc(x,b-k,k,k,90,90);path.CloseFigure();
 Color u,z;u.SetFromCOLORREF(c);z.SetFromCOLORREF(end?end:c);
 LinearGradientBrush fill(Point(x,y),Point(a,b),u,z);g.FillPath(&fill,&path);
}
void label(HDC d,RECT r,const wchar_t*t,HFONT f,COLORREF c,int align=0){
 auto old=SelectObject(d,f);SetBkMode(d,TRANSPARENT);SetTextColor(d,c);
 DrawText(d,t,-1,&r,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|align);SelectObject(d,old);}
HDC scene;
struct Palette {
 const wchar_t* name;
 COLORREF background,paper,text,muted,button,edge,accent,result,end,contrast;
};
const Palette palettes[]={
#include "palette.inc"
};
int themeIndex=0;
Palette colors=palettes[0];
HDC scenes[4]={};
HBRUSH statusBrush=nullptr;
const wchar_t* settingsKey=L"Software\\Velora";
void setupSurface(HWND window){
 auto module=GetModuleHandle(NULL);
 auto resource=FindResource(module,MAKEINTRESOURCE(2+themeIndex),RT_RCDATA);
 if(!resource)return;
 auto bytes=(BYTE*)LockResource(LoadResource(module,resource));
 auto stream=SHCreateMemStream(bytes,SizeofResource(module,resource));
 if(!stream)return;
 {
 Gdiplus::Bitmap art(stream);
 HBITMAP bitmap=nullptr;
 if(art.GetHBITMAP(Gdiplus::Color(255,255,255),&bitmap)==Gdiplus::Ok){
 scene=CreateCompatibleDC(NULL);
 SelectObject(scene,bitmap);
 }
 }
 stream->Release();
}
void setTheme(int next,bool save){
 if(next<0||next>=4)return;
 themeIndex=next;
 colors=palettes[next];
 bg=colors.background;card=colors.paper;ink=colors.text;dim=colors.muted;violet=colors.accent;
 if(brush)DeleteObject(brush);
 if(statusBrush)DeleteObject(statusBrush);
 brush=CreateSolidBrush(card);
 statusBrush=CreateSolidBrush(next==1?card:bg);
 BOOL dark=next!=1;
 DwmSetWindowAttribute(w,20,&dark,sizeof dark);
 DwmSetWindowAttribute(w,35,&bg,sizeof bg);
 scene=scenes[next];
 if(!scene){setupSurface(w);scenes[next]=scene;}
 if(save){
 DWORD value=next;
 auto result=RegSetKeyValueW(HKEY_CURRENT_USER,settingsKey,L"Theme",REG_DWORD,&value,sizeof value);
 status(result==ERROR_SUCCESS?wstring(L"Тема · ")+colors.name:L"Тема выбрана только до закрытия");
 RedrawWindow(w,NULL,NULL,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|RDW_UPDATENOW);
 }
}
void themeMenu(){
 HMENU menu=CreatePopupMenu();
 for(int i=0;i<4;++i)AppendMenuW(menu,MF_STRING|(i==themeIndex?MF_CHECKED:0),i+1,palettes[i].name);
 RECT r;GetWindowRect(h[15],&r);
 int choice=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_BOTTOMALIGN,r.left,r.top,0,w,NULL);
 DestroyMenu(menu);
 if(choice)setTheme(choice-1,true);
}
void backdrop(HDC d,HWND target,RECT rect){
 POINT point={0,0};
 MapWindowPoints(target,w,&point,1);
 if(scene)BitBlt(d,0,0,rect.right,rect.bottom,scene,point.x,point.y,SRCCOPY);
 else FillRect(d,&rect,brush);
}
void glyph(HDC d,int id,int x,int y,bool marked=false){
 using namespace Gdiplus;
 Graphics g(d);g.SetSmoothingMode(SmoothingModeAntiAlias);
 g.TranslateTransform(float(x),float(y));
 Color c;c.SetFromCOLORREF(id==8||(id==14&&marked)?colors.contrast:marked?RGB(223,152,31):violet);
 Pen p(c,id==8?2.0f:1.6f);
 p.SetLineJoin(LineJoinRound);p.SetLineCap(LineCapRound,LineCapRound,DashCapRound);
 auto path=[&](initializer_list<Point> pts){g.DrawLines(&p,pts.begin(),INT(pts.size()));};
 switch(id){
 case 6:path({{-5,-5},{5,5}});path({{-5,5},{5,-5}});break;
 case 7:g.DrawRectangle(&p,-7,-4,10,12);path({{-4,-7},{6,-7},{6,5}});break;
 case 8:path({{-10,0},{10,0},{3,-7}});path({{10,0},{3,7}});break;
 case 10:g.DrawArc(&p,-7,-7,15,15,166.f,318.f);path({{-8,-7},{-8,-2},{-3,-2}});path({{0,-4},{0,1},{4,3}});break;
 case 11:case 13:{
 Point points[]={{0,-9},{3,-3},{9,-2},{5,2},{6,8},{0,5},{-6,8},{-5,2},{-9,-2},{-3,-3}};
 if(marked){SolidBrush b(c);g.FillPolygon(&b,points,10);}
 g.DrawPolygon(&p,points,10);break;}
 case 12:path({{-4,-6},{-6,-6},{-6,8},{6,8},{6,-6},{4,-6}});g.DrawRectangle(&p,-3,-8,6,4);path({{-2,1},{2,1}});break;
 case 14:path({{2,-8},{8,-2},{5,-1},{1,4},{-4,-1},{1,-5},{2,-8}});path({{-2,2},{-8,8}});break;
 default:path({{-4,-2},{0,2},{4,-2}});
 }
}
void paintButton(DRAWITEMSTRUCT* a){
 int i=a->CtlID;auto d=a->hDC;RECT r=a->rcItem;
 bool active=hover==i||a->itemState&ODS_FOCUS,down=a->itemState&ODS_SELECTED;
 backdrop(d,a->hwndItem,r);
 COLORREF base=active||down?colors.edge:colors.button;
 if(i==15){
 box(d,r,base,20);wstring caption=wstring(L"Тема · ")+colors.name;
 label(d,{4,0,133,42},caption.c_str(),small,ink,DT_CENTER);glyph(d,15,138,21);return;
 }
 if(i==14){
 box(d,r,pinned?colors.end:base,19);
 glyph(d,i,21,20,pinned);return;}
 if(i>=10){
 box(d,r,base,i<=11?19:16);
 if(i==13){
 auto &stars=sessionData.stars;
 bool on=find(stars.begin(),stars.end(),current())!=stars.end();
 glyph(d,i,21,20,on);
 }else{
 glyph(d,i,20,20);
 label(d,{37,0,r.right,40},readText(i).c_str(),small,ink);}
 return;}
 if(i==8){
 box(d,r,busy?dim:active?colors.result:colors.end,26,busy||themeIndex==1?0:colors.result);
 label(d,{0,0,170,54},busy?L"Перевожу…":L"Перевести",bold,colors.contrast,DT_CENTER);
 glyph(d,i,188,27);return;}
 if(i<=2){
 if(active)box(d,r,base,16);
 label(d,{10,0,r.right-40,48},readText(i).c_str(),bold,ink);
 glyph(d,i,r.right-22,24);}
 else if(i==3){
 using namespace Gdiplus;
 Graphics g(d);g.SetSmoothingMode(SmoothingModeAntiAlias);
 Color cc;cc.SetFromCOLORREF(base);SolidBrush center(cc);
 g.FillEllipse(&center,0,0,51,51);
 cc.SetFromCOLORREF(violet);Pen arrow(cc,2.2f);
 arrow.SetLineCap(LineCapRound,LineCapRound,DashCapRound);
 arrow.SetLineJoin(LineJoinRound);
 if(down)g.TranslateTransform(0.f,1.f);
 Point right[]={{17,22},{35,22},{30,17}};
 Point left[]={{35,30},{17,30},{22,35}};
 g.DrawLines(&arrow,right,3);g.DrawLines(&arrow,left,3);
 }

 else{box(d,r,base,16);glyph(d,i,21,20);
 label(d,{38,0,144,40},readText(i).c_str(),small,ink);}
}
WNDPROC editProc;
LRESULT CALLBACK editor(HWND e,UINT m,WPARAM p,LPARAM l){
 if(m==WM_MOUSEWHEEL){SendMessage(e,EM_LINESCROLL,0,-3*GET_WHEEL_DELTA_WPARAM(p)/120);return 0;} auto result=CallWindowProc(editProc,e,m,p,l);if(m==WM_SETFOCUS||m==WM_KILLFOCUS)InvalidateRect(e,NULL,TRUE);
 if(m==WM_PAINT&&!GetWindowTextLength(e)&&GetFocus()!=e){
 auto d=GetDC(e);RECT r;GetClientRect(e,&r);r.bottom=34;
 label(d,r,e==h[4]?L"Введи или вставь текст…":busy?L"Перевожу…":L"Здесь появится перевод",normal,dim);ReleaseDC(e,d);}
 return result;
}
LRESULT CALLBACK proc(HWND v,UINT m,WPARAM p,LPARAM l){
 switch(m){
 case WM_CREATE:{
 w=v;DWORD choice=0,size=sizeof choice;
 if(RegGetValueW(HKEY_CURRENT_USER,settingsKey,L"Theme",RRF_RT_REG_DWORD,NULL,&choice,&size)!=ERROR_SUCCESS||choice>=4)choice=0;
 setTheme(choice,false);
 auto font=[](int n,int weight){return CreateFont(-n,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");};
 normal=font(23,400);bold=font(18,600);small=font(15,500);
 DwmSetWindowAttribute(v,35,&bg,sizeof bg);
 auto add=[](int i,LPCWSTR type,LPCWSTR text,int x,int y,int width,int height,DWORD style){
 h[i]=CreateWindow(type,text,WS_CHILD|WS_VISIBLE|WS_TABSTOP|style,x,y,width,height,w,(HMENU)(intptr_t)i,NULL,NULL);SendMessage(h[i],WM_SETFONT,(WPARAM)normal,1);};
 for(int i:{1,2}){
 add(i,L"BUTTON",L"",46+(i-1)*466,132,360,48,BS_OWNERDRAW);
 selectLang(i,i==1?14:0);
 add(i+3,L"EDIT",L"",56+(i-1)*456,222,392,195,ES_MULTILINE|ES_AUTOVSCROLL|ES_WANTRETURN|(i==2?ES_READONLY:0));
 }
 SendMessage(h[4],EM_SETLIMITTEXT,5000,0);
 add(3,L"BUTTON",L"Поменять языки",454,130,52,52,BS_OWNERDRAW);
 SetWindowRgn(h[3],CreateEllipticRgn(0,0,52,52),TRUE);
 add(14,L"BUTTON",L"Поверх окон (Ctrl + T)",886,47,42,40,BS_OWNERDRAW);
 add(6,L"BUTTON",L"Очистить",305,433,145,40,BS_OWNERDRAW);
 add(7,L"BUTTON",L"Копировать",761,433,145,40,BS_OWNERDRAW);
 add(8,L"BUTTON",L"Перевести",676,499,230,54,BS_OWNERDRAW);
 add(10,L"BUTTON",L"История",626,47,115,40,BS_OWNERDRAW);
 add(11,L"BUTTON",L"Избранное",749,47,129,40,BS_OWNERDRAW);
 add(12,L"BUTTON",L"Вставить",174,433,121,40,BS_OWNERDRAW);
 add(13,L"BUTTON",L"В избранное",709,433,42,40,BS_OWNERDRAW);
 add(15,L"BUTTON",L"Тема",494,505,157,42,BS_OWNERDRAW);
 add(9,L"STATIC",L"Ctrl + Enter  для перевода",56,498,425,27,SS_LEFT);
 SendMessage(h[9],WM_SETFONT,(WPARAM)bold,1);
 editProc=(WNDPROC)SetWindowLongPtr(h[4],GWLP_WNDPROC,(LONG_PTR)editor);SetWindowLongPtr(h[5],GWLP_WNDPROC,(LONG_PTR)editor);
 SetTimer(v,1,60,NULL);
 SetFocus(h[4]);return 0;}
 case WM_TIMER:{
 POINT pt;GetCursorPos(&pt);HWND hit=WindowFromPoint(pt);int next=0;
 for(int i:{1,2,3,6,7,8,10,11,12,13,14,15})if(hit==h[i])next=i;
 if(next!=hover){if(hover)InvalidateRect(h[hover],NULL,FALSE);hover=next;if(next)InvalidateRect(hit,NULL,FALSE);}return 0;}
 case WM_COMMAND:{
 int id=LOWORD(p);
 if(id==15){themeMenu();return 0;}
 if(id==14){
 if(SetWindowPos(w,pinned?HWND_NOTOPMOST:HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE)){
 pinned=!pinned;InvalidateRect(h[14],NULL,FALSE);
 status(pinned?L"Поверх всех окон  ·  Ctrl + T для отмены":L"Обычный режим окна");}
 return 0;}
 if(id==10||id==11){openList(id==11);InvalidateRect(h[13],NULL,FALSE);return 0;}
 if(id==12){SetFocus(h[4]);if(IsClipboardFormatAvailable(CF_UNICODETEXT))SendMessage(h[4],WM_PASTE,0,0);else status(L"В буфере нет текста");return 0;}
 if(id==13){
 if(readText(5).empty())status(L"Сначала переведи текст");
 else status(sessionData.toggle(current())?L"В избранном до закрытия программы":L"Удалено из избранного");
 InvalidateRect(h[13],NULL,FALSE);return 0;}
 if(id==5&&HIWORD(p)==EN_CHANGE)InvalidateRect(h[13],NULL,FALSE);
 if(id==1||id==2){
 HMENU menu=CreatePopupMenu();for(int k=0;k<(id==1?15:14);k++)
 AppendMenu(menu,MF_STRING|(k==lang(id)?MF_CHECKED:0),k+1,k==14?L"Авто (русский / английский)":names[k]);
 RECT r;GetWindowRect(h[id],&r);int n=TrackPopupMenu(menu,TPM_RETURNCMD,r.left,r.bottom+3,0,w,NULL);DestroyMenu(menu);
 if(n){selectLang(id,n-1);SetWindowText(h[5],L"");status(L"Ctrl + Enter  для перевода");}return 0;}
 if(id==3){status(L"Ctrl + Enter  для перевода");int a=lang(1),b=lang(2);if(a==14)a=b==0?1:0;
 auto t=readText(5);selectLang(1,b);selectLang(2,a);if(!t.empty())SetWindowText(h[4],t.c_str());SetWindowText(h[5],L"");}
 if(id==6){SetWindowText(h[4],L"");SetFocus(h[4]);}
 if(id==7&&readText(5).empty())status(L"Сначала переведи текст");
 if(id==7&&!readText(5).empty()){SendMessage(h[5],EM_SETSEL,0,-1);SendMessage(h[5],WM_COPY,0,0);status(L"Скопировано");}
 if(id==8)go();
 if(id==4&&HIWORD(p)==EN_CHANGE){InvalidateRect(h[4],NULL,TRUE);RECT area{56,433,288,473};InvalidateRect(v,&area,FALSE);SetWindowText(h[5],L"");status(L"Ctrl + Enter  для перевода");}
 return 0;}
 case WM_APP:{auto r=(Result*)l;busy=false;InvalidateRect(h[5],NULL,TRUE);for(int i:{1,2,3,4,6,7,8,10,11,12,13})EnableWindow(h[i],TRUE);SetWindowText(h[5],r->text.c_str());if(!r->text.empty())sessionData.remember(current());InvalidateRect(h[13],NULL,FALSE);status(r->msg);delete r;return 0;}
 case WM_CTLCOLOREDIT:case WM_CTLCOLORSTATIC:case WM_CTLCOLORLISTBOX:{
 bool info=(HWND)l==h[9];
 SetTextColor((HDC)p,(HWND)l==h[5]?colors.result:ink);
 SetBkColor((HDC)p,info&&themeIndex!=1?bg:card);return (LRESULT)(info?statusBrush:brush);}
 case WM_DRAWITEM:paintButton((DRAWITEMSTRUCT*)l);return TRUE;
 case WM_PAINT:{PAINTSTRUCT ps;auto d=BeginPaint(v,&ps);
 RECT canvas{0,0,960,620};backdrop(d,v,canvas);
 label(d,{56,433,286,473},(to_wstring(GetWindowTextLength(h[4]))+L" / 5 000").c_str(),small,dim);
 label(d,{512,433,700,473},L"Перевод",small,dim);

 EndPaint(v,&ps);return 0;}
 case WM_DESTROY:PostQuitMessage(0);return 0;
 }return DefWindowProc(v,m,p,l);}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE,PWSTR,int){
 Gdiplus::GdiplusStartupInput init;ULONG_PTR token;Gdiplus::GdiplusStartup(&token,&init,NULL);
 WNDCLASS c{};c.hIcon=LoadIcon(inst,MAKEINTRESOURCE(1));c.lpfnWndProc=proc;c.hInstance=inst;c.lpszClassName=L"Velora";c.hCursor=LoadCursor(NULL,IDC_ARROW);c.hbrBackground=CreateSolidBrush(bg);RegisterClass(&c);
 DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN;RECT r{0,0,960,620};AdjustWindowRect(&r,style,FALSE);
 if(!CreateWindow(c.lpszClassName,L"Velora 1.3.0 — Переводчик",style|WS_VISIBLE,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,NULL,NULL,inst,NULL))return 1;
 MSG msg;while(GetMessage(&msg,NULL,0,0)>0){if(msg.message==WM_KEYDOWN&&msg.wParam==VK_F6){if(!(msg.lParam&(1<<30)))setTheme((themeIndex+1)%4,true);continue;}if(msg.message==WM_KEYDOWN&&msg.wParam=='T'&&GetKeyState(VK_CONTROL)<0){if(!(msg.lParam&(1<<30)))SendMessage(w,WM_COMMAND,14,0);continue;}if(msg.message==WM_KEYDOWN&&msg.wParam==VK_RETURN&&GetKeyState(VK_CONTROL)<0){go();continue;}if(!IsDialogMessage(w,&msg)){TranslateMessage(&msg);DispatchMessage(&msg);}}return 0;}
