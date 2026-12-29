#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windowsx.h>
#include <math.h>
#include <stdio.h>
#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x11
#endif
enum{TEMA,AKS,UKURAN,MINUM,SHOLAT,KURSOR,DND,PRIVAT,AUTO,TIMER,TES,JAM,NS};
static int S[NS]={0,0,80,1,1,1,1,0,0,0,0,0};
static int page; static double pos,cw,ch,vw,vh,sx,sy;
static HWND isl,ctl; static wchar_t ini[MAX_PATH],dir[MAX_PATH],note[40];
static double lat=1.13,lon=104.05; static int open_,clicks,hover,blink,thirst,wd=-1,pd=-1;
static ULONGLONG tc,giggle,lastDrink,timerEnd,noteEnd;
static const COLORREF TH[12][2]={{0,0},{0x33150b,0x665e13},{0x58443a,0x6e5a50},{0x2f5035,0x4e8f6f},{0x3a1016,0x6b1e5b},{0x4f1d4a,0x2f56c2},{0x0f0505,0x8a3c0a},{0x633f8d,0x9a6ab0},{0x4a2a06,0x9c7c0f},{0x260b0d,0x8f2f4b},{0x18240c,0x456a2d},{0x21345a,0x2f86b8}};
static const wchar_t*TN[]={L"Klasik",L"Aurora",L"Kaca",L"Matcha",L"Night Tokyo",L"Senja",L"Neon",L"Sakura",L"Laut",L"Galaksi",L"Hutan",L"Retro"};
static const wchar_t*AN[]={L"Tanpa",L"Pita",L"Mahkota",L"Antena"},*PN[]={L"Subuh",L"Dzuhur",L"Ashar",L"Maghrib",L"Isya"};

static void prayer(double*t){ /* kriteria Kemenag, ihtiyat 2 menit */
 SYSTEMTIME s;GetLocalTime(&s);TIME_ZONE_INFORMATION z;DWORD r=GetTimeZoneInformation(&z);
 double tz=-(z.Bias+(r==2?z.DaylightBias:0))/60.0,R=M_PI/180;
 int a=(14-s.wMonth)/12,y=s.wYear+4800-a,m=s.wMonth+12*a-3;
 double d=s.wDay+(153*m+2)/5+365*y+y/4-y/100+y/400-32045-2451545.0;
 double g=fmod(357.529+.98560028*d,360)*R,q=fmod(280.459+.98564736*d,360);
 double L=(q+1.915*sin(g)+.02*sin(2*g))*R,e=(23.439-.00000036*d)*R;
 double ra=atan2(cos(e)*sin(L),cos(L))/R/15,dec=asin(sin(e)*sin(L));
 double eq=q/15-fmod(ra+24,24);if(eq>12)eq-=24;if(eq<-12)eq+=24;
 double noon=12+tz-lon/15-eq;
 #define HA(alt) (acos((sin((alt)*R)-sin(lat*R)*sin(dec))/(cos(lat*R)*cos(dec)))/R/15)
 double asr=atan(1/(1+tan(fabs(lat*R-dec))))/R;
 t[0]=noon-HA(-20);t[1]=noon;t[2]=noon+HA(asr);t[3]=noon+HA(-.833);t[4]=noon+HA(-18);
 for(int i=0;i<5;i++)t[i]+=2/60.0;
}
static void say(const wchar_t*m,const wchar_t*snd){
 wcscpy(note,m);noteEnd=GetTickCount64()+15000;
 wchar_t f[MAX_PATH+40],c[MAX_PATH+80];swprintf(f,MAX_PATH+40,L"%ls\\sounds\\%ls.mp3",dir,snd);
 if(GetFileAttributesW(f)!=INVALID_FILE_ATTRIBUTES){mciSendStringW(L"close s",0,0,0);swprintf(c,MAX_PATH+80,L"open \"%ls\" type mpegvideo alias s",f);mciSendStringW(c,0,0,0);mciSendStringW(L"play s",0,0,0);}
 else MessageBeep(MB_ICONASTERISK);
}
static void box(HDC d,COLORREF c,int x,int y,int w,int h,int r){
 SelectObject(d,GetStockObject(DC_BRUSH));SelectObject(d,GetStockObject(NULL_PEN));SetDCBrushColor(d,c);RoundRect(d,x,y,x+w,y+h,r,r);}
static void text(HDC d,const wchar_t*s,int x,int y,int w,int size,COLORREF c,int align){
 HFONT f=CreateFontW(-size,0,0,0,600,0,0,0,1,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI"),o=SelectObject(d,f);
 RECT r={x,y,x+w,y+size*3/2};SetTextColor(d,c);SetBkMode(d,TRANSPARENT);DrawTextW(d,s,-1,&r,align|DT_SINGLELINE);SelectObject(d,o);DeleteObject(f);}
static COLORREF mix(COLORREF a,COLORREF b,double t){return RGB(GetRValue(a)+(GetRValue(b)-GetRValue(a))*t,GetGValue(a)+(GetGValue(b)-GetGValue(a))*t,GetBValue(a)+(GetBValue(b)-GetBValue(a))*t);}
static void grad(HDC d,int w,int h){for(int x=0;x<w;x+=4){RECT r={x,0,x+4,h};SetDCBrushColor(d,mix(TH[S[TEMA]][0],TH[S[TEMA]][1],(double)x/w));FillRect(d,&r,GetStockObject(DC_BRUSH));}}

/* mata: cincin bercahaya; semua koordinat digambar 2x lalu diperkecil */
static void eyes(HDC d,int cx,int cy){
 SYSTEMTIME s;GetLocalTime(&s);SYSTEM_POWER_STATUS p;GetSystemPowerStatus(&p);ULONGLONG n=GetTickCount64();
 int bat=p.BatteryLifePercent,chg=p.ACLineStatus==1&&bat<100,mood=0; /*1 geli 2 marah 3 cas 4 haus 5 tidur 6 nguap*/
 mood=n<giggle?1:(bat<20&&!chg)?2:thirst?4:(s.wHour>=22||s.wHour<5)?5:s.wHour==21?6:chg?3:0;
 COLORREF c=mood==2?RGB(255,80,80):mood==3?RGB(100,255,150):mood==4?RGB(255,200,80):RGB(110,235,255),bg=mix(TH[S[TEMA]][0],TH[S[TEMA]][1],.5);
 int ex=0,ey=0;if(S[KURSOR]){POINT m;RECT r;GetCursorPos(&m);GetWindowRect(isl,&r);ex=(m.x-(r.left+r.right)/2)/60;ey=(m.y-r.top)/90;
  ex=ex<-8?-8:ex>8?8:ex;ey=ey<-5?-5:ey>5?5:ey;} else {int k=(n/3000)%4;ex=k==1?-7:k==3?7:0;}
 sx+=(ex-sx)*.22;sy+=(ey-sy)*.22;ex=sx;ey=sy+2.5*sin(n/600.0);
 if(mood==1)ex+=(n/80)%2?5:-5;
 double o=n%4000<220?fabs((double)(n%4000)-110)/110:1;int hh=18*o;
 for(int i=-1;i<=1;i+=2){int x=cx+i*30+ex,y=cy+ey;
  if(hh<5||mood==1||mood==5){box(d,c,x-16,y-3,32,7,7);continue;}
  for(int g=3;g>0;g--){SetDCBrushColor(d,mix(bg,c,.14*(4-g)));SelectObject(d,GetStockObject(DC_BRUSH));Ellipse(d,x-18-g*4,y-hh-g*4,x+18+g*4,y+hh+g*4);}
  SetDCBrushColor(d,c);Ellipse(d,x-18,y-hh,x+18,y+hh);SetDCBrushColor(d,bg);Ellipse(d,x-9,y-hh/2,x+9,y+hh/2);
  SetDCBrushColor(d,c);Ellipse(d,x-1,y-hh*4/9,x+7,y);
  if(mood==2){POINT q[3]={{x-22,y-24},{x+22,y-24},{x-i*22,y-4}};SetDCBrushColor(d,bg);Polygon(d,q,3);}
  if(mood==6)box(d,bg,x-24,y-24,48,24,0);
 }
 if(S[AKS]==1){POINT a[3]={{cx,cy-30},{cx-22,cy-42},{cx-22,cy-18}},b[3]={{cx,cy-30},{cx+22,cy-42},{cx+22,cy-18}};SetDCBrushColor(d,RGB(255,110,160));Polygon(d,a,3);Polygon(d,b,3);}
 if(S[AKS]==2){POINT k[7]={{cx-24,cy-24},{cx-24,cy-44},{cx-12,cy-33},{cx,cy-46},{cx+12,cy-33},{cx+24,cy-44},{cx+24,cy-24}};SetDCBrushColor(d,RGB(255,205,50));Polygon(d,k,7);}
 if(S[AKS]==3){box(d,RGB(220,225,235),cx-2,cy-40,4,22,0);box(d,c,cx-7,cy-47,14,14,14);}
}
/* cincin 24 jam: titik = waktu sholat, penunjuk = sekarang */
static void dial(HDC d,int cx,int cy){
 double t[5];prayer(t);SYSTEMTIME s;GetLocalTime(&s);double now=s.wHour+s.wMinute/60.0;
 HPEN pen=CreatePen(PS_SOLID,8,RGB(90,110,140));SelectObject(d,pen);SelectObject(d,GetStockObject(NULL_BRUSH));Ellipse(d,cx-130,cy-130,cx+130,cy+130);SelectObject(d,GetStockObject(NULL_PEN));DeleteObject(pen);
 int nx=0;while(nx<5&&t[nx]<=now)nx++;int k=nx%5,left=(int)((t[k]-now+(nx==5?24:0))*60+.5);
 wchar_t b[48];
 for(int i=0;i<=5;i++){double a=((i<5?t[i]:now)/24)*2*M_PI-M_PI/2;int r=i==5?8:i==k?15:10,x=cx+130*cos(a),y=cy+130*sin(a);
  box(d,i==5?RGB(255,255,255):i==k?RGB(255,205,90):RGB(120,200,230),x-r,y-r,2*r,2*r,2*r);}
 text(d,PN[k],cx-110,cy-70,220,36,RGB(255,205,90),DT_CENTER);
 swprintf(b,48,L"%02d.%02d",(int)t[k],(int)(fmod(t[k],1)*60));text(d,b,cx-110,cy-30,220,52,0xffffff,DT_CENTER);
 swprintf(b,48,L"%d j %d m lagi",left/60,left%60);text(d,b,cx-110,cy+45,220,26,0xddccbb,DT_CENTER);
 for(int i=0;i<5;i++){swprintf(b,48,L"%ls  %02d.%02d",PN[i],(int)t[i],(int)(fmod(t[i],1)*60));text(d,b,cx+170,cy-110+i*46,230,28,i==k?RGB(255,205,90):0xffffff,DT_LEFT);}
}
static double scale(void){return (.4+S[UKURAN]*.0075)*GetDpiForSystem()/96.0;}
static void layout(void){
 double tw=open_?430:S[JAM]==0?170:S[JAM]==1?250:310,th=open_?230:64,z=scale();
 if(!cw){cw=tw;ch=th;}
 vw=(vw+(tw-cw)*.2)*.7;vh=(vh+(th-ch)*.2)*.7;cw+=vw;ch+=vh;
 int w=cw*z,h=ch*z;static int ow,oh;if(w==ow&&h==oh)return;ow=w;oh=h;
 SetWindowPos(isl,HWND_TOPMOST,(GetSystemMetrics(SM_CXSCREEN)-w)/2,6,w,h,SWP_NOACTIVATE);
 SetWindowRgn(isl,CreateRoundRectRgn(0,0,w+1,h+1,60*z,60*z),TRUE);
}
static const int PG[3][4]={{TEMA,AKS,UKURAN,JAM},{KURSOR,DND,PRIVAT,AUTO},{MINUM,SHOLAT,TIMER,TES}};
static void paint(HWND h){
 PAINTSTRUCT ps;HDC out=BeginPaint(h,&ps);RECT r;GetClientRect(h,&r);
 int W=h==isl?r.right*2/scale():720,H=h==isl?r.bottom*2/scale():640;
 HDC d=CreateCompatibleDC(out);HBITMAP bm=CreateCompatibleBitmap(out,W,H);SelectObject(d,bm);grad(d,W,H);
 SYSTEMTIME s;GetLocalTime(&s);wchar_t b[64],j[64];
 if(h==isl){
  if(open_&&H>360){SetViewportOrgEx(d,(W-860)/2,0,0);dial(d,200,230);SetViewportOrgEx(d,0,0,0);}
  else{ULONGLONG n=GetTickCount64();*b=0;
   if(timerEnd>n){int l=(timerEnd-n)/1000;swprintf(b,64,L"%02d:%02d",l/60,l%60);}else if(n<noteEnd)wcscpy(b,note);
   else if(S[JAM]){swprintf(b,64,L"%02d.%02d",s.wHour,s.wMinute);if(S[JAM]==2){GetDateFormatEx(L"id-ID",0,&s,L"ddd d",j,64,0);wcscat(b,L"  ");wcscat(b,j);}}
   eyes(d,*b?90:W/2,70);if(*b)text(d,b,170,44,W-196,n<noteEnd?26:32,0xffffff,DT_RIGHT);}
 }else{
  const wchar_t*T[3]={L"Tampilan",L"Perilaku",L"Pengingat"};
  const wchar_t*L_[NS]={L"Gaya",L"Aksesori mata",L"Ukuran island",L"Minum tiap 20 menit",L"Pengingat sholat",L"Mata ikuti kursor",L"Jangan ganggu",L"Sembunyi dari rekaman",L"Jalan saat mulai",L"Timer (+5 menit)",L"Tes bunyi / sudah minum",L"Jam di island"};
  const wchar_t*J[]={L"Mata saja",L"Jam",L"Jam + tanggal"};
  COLORREF card=mix(TH[S[TEMA]][0],0xffffff,.11),on=RGB(110,235,255);
  for(int p=0;p<3;p++){int ox=(p-pos)*720;if(ox<=-720||ox>=720)continue;
   for(int q=0;q<4;q++){int i=PG[p][q],y=110+q*100+abs(ox)*q/24;box(d,card,ox+32,y,656,84,44);text(d,L_[i],ox+62,y+23,420,28,0xffffff,DT_LEFT);
    if(i>=MINUM&&i<=AUTO){box(d,S[i]?on:mix(card,0xffffff,.2),ox+574,y+20,84,44,44);box(d,S[i]?card:0xffffff,ox+(S[i]?618:580),y+26,32,32,32);continue;}
    *b=0;if(i==TEMA)wcscpy(b,TN[S[i]]);else if(i==AKS)wcscpy(b,AN[S[i]]);else if(i==JAM)wcscpy(b,J[S[i]]);else if(i==UKURAN)swprintf(b,64,L"−   %d%%   +",S[i]);else if(i==TIMER&&S[i])swprintf(b,64,L"%d menit",S[i]);else wcscpy(b,L"›");
    text(d,b,ox+360,y+23,296,28,on,DT_RIGHT);}}
  for(int p=0;p<3;p++){if(p==page)box(d,card,32+p*222,26,212,56,56);text(d,T[p],32+p*222,36,212,28,p==page?on:0xbbaa99,DT_CENTER);}
  box(d,card,32,520,64,64,64);text(d,L"‹",32,524,64,40,0xffffff,DT_CENTER);box(d,card,624,520,64,64,64);text(d,L"›",624,524,64,40,0xffffff,DT_CENTER);
  for(int p=0;p<3;p++){int w=p==page?40:14;box(d,p==page?on:card,312+p*30+(p>page?26:0),545,w,14,14);}
  text(d,L"Keluar dari Pulau",210,592,300,24,0x8888ff,DT_CENTER);
 }
 SetStretchBltMode(out,HALFTONE);SetBrushOrgEx(out,0,0,0);StretchBlt(out,0,0,r.right,r.bottom,d,0,0,W,H,SRCCOPY);
 DeleteDC(d);DeleteObject(bm);EndPaint(h,&ps);
}
static void apply(void){
 SetWindowDisplayAffinity(isl,S[PRIVAT]?WDA_EXCLUDEFROMCAPTURE:0);
 HKEY k;if(!RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",0,KEY_SET_VALUE,&k)){
  if(S[AUTO]){wchar_t p[MAX_PATH+2]=L"\"";GetModuleFileNameW(0,p+1,MAX_PATH);wcscat(p,L"\"");RegSetValueExW(k,L"Pulau",0,REG_SZ,(BYTE*)p,(wcslen(p)+1)*2);}else RegDeleteValueW(k,L"Pulau");RegCloseKey(k);}
 int v[NS];memcpy(v,S,sizeof S);v[TIMER]=0;WritePrivateProfileStructW(L"pulau",L"s",v,sizeof v,ini);
}
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM wp,LPARAM lp){
 ULONGLONG n=GetTickCount64();
 if(m==WM_PAINT){paint(h);return 0;} if(m==WM_ERASEBKGND)return 1;
 if(m==WM_DESTROY){if(h==isl)PostQuitMessage(0);else ctl=0;return 0;}
 if(h==isl&&m==WM_LBUTTONDOWN){if(n-tc>1500){tc=n;clicks=0;}if(++clicks>=4){giggle=n+2500;clicks=0;}return 0;}
 if(h==isl&&m==WM_RBUTTONUP){if(!ctl){double z=GetDpiForSystem()/96.0;RECT r={0,0,360*z,320*z};AdjustWindowRect(&r,WS_CAPTION|WS_SYSMENU,0);
   ctl=CreateWindowW(L"P",L"Pulau",WS_CAPTION|WS_SYSMENU|WS_VISIBLE,120,90,r.right-r.left,r.bottom-r.top,0,0,GetModuleHandleW(0),0);}SetTimer(ctl,1,30,0);SetForegroundWindow(ctl);return 0;}
 if(h==ctl&&m==WM_MOUSEWHEEL){page=(page+(GET_WHEEL_DELTA_WPARAM(wp)<0?1:2))%3;return 0;}
 if(h==ctl&&m==WM_TIMER){if(fabs(page-pos)>.001){pos+=(page-pos)*.22;if(fabs(page-pos)<.004)pos=page;InvalidateRect(h,0,0);}return 0;}
 if(h==ctl&&m==WM_LBUTTONUP){RECT r;GetClientRect(h,&r);int x=GET_X_LPARAM(lp)*720/r.right,y=GET_Y_LPARAM(lp)*640/r.bottom;
  if(y<96){page=(x-32)/222;page=page<0?0:page>2?2:page;}
  else if(y>=590){DestroyWindow(isl);return 0;}
  else if(y>=510){if(x<140)page=(page+2)%3;else if(x>580)page=(page+1)%3;}
  else if(y>=110){int q=(y-110)/100;if(q>3)return 0;int i=PG[page][q];
   if(i==TEMA)S[i]=(S[i]+1)%12;else if(i==AKS)S[i]=(S[i]+1)%4;else if(i==JAM)S[i]=(S[i]+1)%3;else if(i==UKURAN){S[i]+=x>560?5:-5;S[i]=S[i]<1?1:S[i]>100?100:S[i];}
   else if(i==TIMER){S[i]=S[i]>=60?0:S[i]+5;timerEnd=S[i]?n+S[i]*60000ULL:0;}else if(i==TES){lastDrink=n;thirst=0;say(L"Tes bunyi",L"alarm");}else S[i]=!S[i];
   apply();}
  InvalidateRect(h,0,0);return 0;}
 if(h==isl&&m==WM_TIMER){
  SYSTEMTIME s;GetLocalTime(&s);POINT p;RECT r;GetCursorPos(&p);GetWindowRect(h,&r);
  hover=PtInRect(&r,p)&&!(GetKeyState(VK_LBUTTON)<0)&&n-tc>1500?hover+1:0;
  if(!open_&&hover>20&&S[SHOLAT]){open_=1;}else if(open_&&!PtInRect(&r,p)){open_=0;}
  QUERY_USER_NOTIFICATION_STATE q=0;SHQueryUserNotificationState(&q);
  if(S[DND]&&q>=2&&q<=4){ShowWindow(h,SW_HIDE);return 0;} if(!IsWindowVisible(h))ShowWindow(h,SW_SHOWNA);
  layout();
  if(S[MINUM]&&!thirst&&n-lastDrink>=1200000){thirst=1;say(L"Minum dulu",L"minum");}
  if(!S[MINUM])thirst=0;
  if(timerEnd&&n>=timerEnd){timerEnd=0;S[TIMER]=0;say(L"Waktu habis",L"alarm");}
  if(s.wHour==22&&!s.wMinute&&wd!=s.wDay){wd=s.wDay;say(L"Waktunya tidur",L"tidur");}
  if(S[SHOLAT]){double t[5];prayer(t);for(int i=0;i<5;i++){int a=(int)t[i]*60+(int)(fmod(t[i],1)*60);
    if(a==s.wHour*60+s.wMinute&&pd!=a){pd=a;wchar_t b[40];swprintf(b,40,L"Waktu %ls",PN[i]);say(b,L"sholat");}}}
  InvalidateRect(h,0,0);return 0;}
 return DefWindowProcW(h,m,wp,lp);
}
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE pi,PWSTR cl,int sh){
 CreateMutexW(0,0,L"PulauSatu");if(GetLastError()==ERROR_ALREADY_EXISTS)return 0;
 SetProcessDPIAware();GetModuleFileNameW(0,dir,MAX_PATH);*wcsrchr(dir,L'\\')=0;
 swprintf(ini,MAX_PATH,L"%ls\\pulau.ini",dir);int v[NS];
 if(GetPrivateProfileStructW(L"pulau",L"s",v,sizeof v,ini))memcpy(S,v,sizeof S);
 S[TEMA]=(unsigned)S[TEMA]%12;S[AKS]=(unsigned)S[AKS]%4;S[JAM]=(unsigned)S[JAM]%3;
 WNDCLASSW c={0};c.lpfnWndProc=proc;c.hInstance=hi;c.lpszClassName=L"P";c.hCursor=LoadCursor(0,IDC_ARROW);RegisterClassW(&c);
 isl=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"P",L"",WS_POPUP,0,0,10,10,0,0,hi,0);
 lastDrink=GetTickCount64();apply();ShowWindow(isl,SW_SHOWNA);layout();SetTimer(isl,1,30,0);
 MSG m;while(GetMessageW(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}return 0;
}
