#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <gdiplus.h>
#include <mmsystem.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <winhttp.h>
#ifndef UPD_HOST
#define UPD_HOST L"api.github.com"
#define UPD_PORT 443
#define UPD_FLAG WINHTTP_FLAG_SECURE
#endif
#define UPD_PAGE L"https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest"
#define WM_UPD (WM_APP+1)
#include <math.h>
#include <string.h>
using namespace Gdiplus;
#define VER L"1.8"
#define T(tr,en) (lang?en:tr) // arayuz dili: 0 Turkce, 1 English
static int lang;
#include "basarim.h"
static HWND win; static HWND game; static HHOOK hk; static HMODULE dll; static HOOKPROC proc; static UINT ms,mr,mt,mb,ma,md; static int speed=100,sta,ani; static int admin,tab,conf=-1; static float sc; static signed char bs[BN]; static int sira[BN];
static wchar_t ini[MAX_PATH],dp[MAX_PATH],stat_[160]; static int was[6],fk[6]={6,7,8,9,10,11},amount[2]={40,10},vol=60,hot=-1,down=-1,capt=-1,edit=-1,fresh,about,okst; static DWORD sent; static int D=96; static Image*icon;
enum{B_MINUS,B_NUM,B_PLUS,B_KEY,B_GO, B2=5, B_INFO=10,B_VOL,B_CLOSE,B_SM,B_SP,B_KS,B_KF,B_KE,B_TOG,B_LINK,B_UPD,B_LANG,B_KI,B_TI,B_T0,B_T1,B_SB,B_N};
#define ROW(y) RectF(124,y+17,30,30),RectF(156,y+15,50,34),RectF(208,y+17,30,30),RectF(252,y+13,56,38),RectF(318,y+14,70,36)
static const int W0=420,H0=618,BY=48;
static const RectF R[B_N]={ROW(80),ROW(152),RectF(368,22,32,32),RectF(106,444,226,36),RectF(140,454,140,40),RectF(124,241,30,30),RectF(208,241,30,30),RectF(252,237,64,38),RectF(324,237,64,38),RectF(252,309,56,38),RectF(328,315,50,26),RectF(118,266,184,28),RectF(74,40,136,22),RectF(312,26,54,24),RectF(252,381,56,38),RectF(328,387,50,26),RectF(23,77,186,32),RectF(211,77,186,32),RectF(396,122,16,446)};
static const Color BG(255,17,26,33),CARD(255,25,37,46),LINE(255,43,59,70),BTN(255,36,51,61),BTNH(255,52,70,82),TX(255,238,234,222),DIM(255,150,167,176),GOLD(255,242,184,59),GOLD2(255,255,205,96),GOLD3(255,214,155,34),INK(255,33,24,6),GEM(255,94,204,222),GEM2(255,138,226,240),GEM3(255,58,160,184),GRN(255,104,196,136),RED(255,230,122,96);
static void snd(int id){ static BYTE*buf; HRSRC r=FindResourceW(0,MAKEINTRESOURCEW(id),L"WAVE"); if(!r||vol<=0)return; DWORD n=SizeofResource(0,r); PlaySoundW(0,0,0); free(buf); buf=(BYTE*)malloc(n); memcpy(buf,LockResource(LoadResource(0,r)),n);
  float a=vol/100.f; a*=a; short*p=(short*)(buf+44); for(DWORD i=0;i<(n-44)/2;i++)p[i]=(short)(p[i]*a); PlaySoundW((LPCWSTR)buf,0,SND_MEMORY|SND_ASYNC|SND_NODEFAULT); }
static void inv(){ InvalidateRect(win,0,FALSE); }
static void st(const wchar_t*t,int k){ if(lstrcmpW(stat_,t)||okst!=k){lstrcpynW(stat_,t,160);okst=k;inv();} }
// Surum kontrolu: acilista bir kez, arka planda. Sadece son surum numarasini okur, hicbir sey indirmez ya da gondermez.
static wchar_t newver[16]; static int updst; // 0 bilinmiyor, 1 guncel, 2 yeni surum var
static int vercmp(const wchar_t*a,const wchar_t*b){ for(int i=0;i<4;i++){ int x=0,y=0; while(*a>='0'&&*a<='9')x=x*10+*a++-'0'; while(*b>='0'&&*b<='9')y=y*10+*b++-'0'; if(x!=y)return x<y?-1:1; if(*a=='.')a++; if(*b=='.')b++; } return 0; }
static DWORD WINAPI updthread(LPVOID){ static char buf[65536]; DWORD n=0,k=0,code=0,cl=sizeof code; int ok=0;
  HINTERNET s=WinHttpOpen(L"KingdomTwoCrownsTrainer/" VER,WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,0,0,0),c=0,r=0; if(s){ WinHttpSetTimeouts(s,5000,5000,5000,8000); c=WinHttpConnect(s,UPD_HOST,UPD_PORT,0); }
  if(c)r=WinHttpOpenRequest(c,L"GET",L"/repos/popmarley/kingdom-two-crowns-trainer/releases/latest",0,0,0,UPD_FLAG);
  if(r&&WinHttpSendRequest(r,L"Accept: application/vnd.github+json\r\n",(DWORD)-1,0,0,0,0)&&WinHttpReceiveResponse(r,0)&&WinHttpQueryHeaders(r,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,0,&code,&cl,0)&&code==200){ while(n<sizeof buf-1&&WinHttpReadData(r,buf+n,sizeof buf-1-n,&k)&&k)n+=k; ok=1; }
  buf[n]=0; if(r)WinHttpCloseHandle(r); if(c)WinHttpCloseHandle(c); if(s)WinHttpCloseHandle(s); if(!ok)return 0;
  char*t=strstr(buf,"\"tag_name\""); if(!t||!(t=strchr(t+10,':')))return 0; while(*t&&*t!='"')t++; if(*t)t++; if(*t=='v'||*t=='V')t++;
  static wchar_t v[16]; int i=0; for(;i<12&&((*t>='0'&&*t<='9')||*t=='.');i++)v[i]=*t++; v[i]=0; if(i)PostMessageW(win,WM_UPD,0,(LPARAM)v); return 0; }
static int isgame(HWND h){ wchar_t c[64],p[MAX_PATH]; DWORD pid,n=MAX_PATH; if(!GetClassNameW(h,c,64)||lstrcmpW(c,L"UnityWndClass"))return 0;
  GetWindowThreadProcessId(h,&pid); HANDLE q=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,0,pid); if(!q)return 0;
  int ok=QueryFullProcessImageNameW(q,0,p,&n); CloseHandle(q); return ok&&!lstrcmpiW(PathFindFileNameW(p),L"KingdomTwoCrowns.exe"); }
static BOOL CALLBACK en(HWND h,LPARAM l){ if(isgame(h)){*(HWND*)l=h;return FALSE;} return TRUE; }
static void ready(){ wchar_t t[160]; lstrcpyW(t,T(L"Oyun bağlı, tuşlar hazır.",L"Game connected, hotkeys ready.")); st(t,1); }
#ifdef TANI // yalnizca deneme surumu: oyun kapanirken ne oldugunu KingdomAltin_kayit.txt dosyasina yazar
#include <stdio.h>
static void kayit(const char*f,...){ wchar_t p[MAX_PATH]; lstrcpyW(p,ini); PathRemoveFileSpecW(p); PathAppendW(p,L"KingdomAltin_kayit.txt"); FILE*o=_wfopen(p,L"a"); if(!o)return; SYSTEMTIME t; GetLocalTime(&t); fprintf(o,"%02d:%02d:%02d.%03d ",t.wHour,t.wMinute,t.wSecond,t.wMilliseconds); va_list v; va_start(v,f); vfprintf(o,f,v); va_end(v); fputc(10,o); fclose(o); }
static DWORD WINAPI izle(LPVOID x){ HANDLE q=(HANDLE)x; HWND h=game; int w=1,g=0; DWORD gone=0; for(;;){ if(WaitForSingleObject(q,50)!=WAIT_TIMEOUT)break; int a=IsWindow(h)!=0,b=a&&IsHungAppWindow(h); if(a!=w){w=a;gone=GetTickCount();kayit("oyun penceresi %s",a?"var":"kapandi");} if(b!=g){g=b;kayit("oyun %s",b?"YANIT VERMIYOR":"yanit veriyor");} if(gone&&GetTickCount()-gone>30000){gone=0;kayit("pencere kapandi ama oyun 30 sn sonra hala calisiyor");} }
  DWORD c=0; GetExitCodeProcess(q,&c); kayit("oyun bitti, cikis kodu 0x%08lX",c); CloseHandle(q); return 0; }
#define KAYIT(...) kayit(__VA_ARGS__)
#else
#define KAYIT(...) ((void)0)
#endif
// --- Oyuna baglanti. Oyunun icindeki parca (hook.dll) yalnizca bir istek suresince durur, cevap gelince cikar.
static HANDLE gp; static DWORD yerAt; static int yerTry;
static void unhook(){ if(hk){ KAYIT("parca cikarildi");UnhookWindowsHookEx(hk);hk=0; if(IsWindow(game))PostMessageW(game,WM_NULL,0,0);} }
static int hook(){ if(!hk)KAYIT("parca giriyor"); if(!hk)hk=SetWindowsHookExW(WH_GETMESSAGE,proc,dll,GetWindowThreadProcessId(game,0)); return hk!=0; }
// --- Binek: oyunun disindan okunup yazilir, oyunun kodu calistirilmaz. Okuma basarisizsa (oyun kapaniyor) hicbir sey yapilmaz.
struct YER{ DWORD64 inst,inf; int kingdom,p[2],local,mover,mul,steed,sta,tired,ach,arr,sid,comp,boyut; }; static YER yer; static struct{DWORD64 mv;float base,last;} sp[2]; static int infOn;
static int rd(DWORD64 a,void*v,SIZE_T n){ SIZE_T k=0; return a>0xffff&&ReadProcessMemory(gp,(void*)a,v,n,&k)&&k==n; }
static int wr(DWORD64 a,const void*v,SIZE_T n){ SIZE_T k=0; return WriteProcessMemory(gp,(void*)a,v,n,&k)&&k==n; }
static DWORD64 obj(DWORD64 a){ DWORD64 o=0,c=0; return rd(a,&o,8)&&rd(o+16,&c,8)&&c?o:0; } // silinmis nesnelerde c sifirdir
static int ride(int pct,int en){ DWORD64 m,k; if(!(m=obj(yer.inst))||!(k=obj(m+yer.kingdom)))return 0; int ok=0;
  for(int i=0;i<2;i++){ DWORD64 p=obj(k+yer.p[i]),v,s; if(!p){sp[i].mv=0;continue;} BYTE loc=0; if(!rd(p+yer.local,&loc,1)||!loc)continue; ok=1; // online'da sadece kendi karakterin
    v=obj(p+yer.mover); float c; if(v&&(pct!=100||sp[i].mv==v)&&rd(v+yer.mul,&c,4)){ // oyun carpani degistirdiyse (orman, takviye) yeni taban odur
      if(sp[i].mv!=v||c!=sp[i].last)sp[i].base=c; float w=sp[i].base*pct/100.f; if(w!=c)wr(v+yer.mul,&w,4); sp[i].mv=pct==100?0:v; sp[i].last=w; }
    s=en?obj(p+yer.steed):0; if(s){ float o=1,z=0; if(rd(s+yer.sta,&c,4)&&c<1)wr(s+yer.sta,&o,4); if(rd(s+yer.tired,&c,4)&&c>0)wr(s+yer.tired,&z,4); } }
  if(ok&&en!=infOn){ BYTE b=(BYTE)en; if(wr(yer.inf,&b,1))infOn=en; } return ok; }
static int bsent,bfail,asent,dsent; static DWORD bAt,aAt; static void bos(){ if(hk&&!sent&&!asent&&!dsent&&!ani&&(!yerAt||yer.inst))unhook(); }
// --- Basarimlarin durumu: oyun uzerinden Steam'e sorulur. -1 bilinmiyor, 0 yapilmadi, 1 acildi
static DWORD dAt;
static void bassirala(const signed char*y){ if(!memcmp(y,bs,BN))return; memcpy(bs,y,BN); int q=0; for(int g=0;g<2;g++)for(int j=0;j<BN;j++)if((bs[j]==1)==g)sira[q++]=j; conf=-1; InvalidateRect(win,0,FALSE); }
static void bassor(int hemen){ DWORD t=GetTickCount(); if(!game||!gp){ signed char y[BN]; memset(y,-1,BN); bassirala(y); return; } if(!IsWindowVisible(game)||(dsent?t-dAt<5000:!hemen&&t-dAt<4000))return; if(hook()){dsent=1;dAt=t;PostMessageW(game,md,0,(LPARAM)win);} }
static void drop(){ bsent=asent=dsent=0; if(gp&&yer.inst&&IsWindow(game))ride(100,0); unhook(); if(gp)CloseHandle(gp); gp=0; game=0; sent=0; yer=YER(); yerAt=0; yerTry=0; infOn=0; sp[0].mv=sp[1].mv=0; }
static void find(){
  if(game&&IsWindow(game)&&gp)return; drop(); HWND h=0; EnumWindows(en,(LPARAM)&h);
  if(!h){st(T(L"Oyun bekleniyor. Kingdom Two Crowns'u aç.",L"Waiting for the game. Start Kingdom Two Crowns."),0);return;}
  DWORD pid=0; GetWindowThreadProcessId(h,&pid); gp=OpenProcess(PROCESS_VM_READ|PROCESS_VM_WRITE|PROCESS_VM_OPERATION,0,pid);
  if(!gp){st(GetLastError()==ERROR_ACCESS_DENIED&&!admin?T(L"Erişim yok. Trainer'ı yönetici olarak çalıştır.",L"Access denied. Run the trainer as administrator."):T(L"Oyuna bağlanılamadı. Oyunu ve programı yeniden aç.",L"Could not connect. Restart the game and the trainer."),2);return;} game=h; ready(); KAYIT("oyuna baglandi, hiz %d enerji %d",speed,sta);
#ifdef TANI
  if(HANDLE q=OpenProcess(SYNCHRONIZE|PROCESS_QUERY_LIMITED_INFORMATION,0,pid))CloseHandle(CreateThread(0,0,izle,q,0,0));
#endif
}
static void go(int k){ find(); if(game&&hook()){ sent=GetTickCount()|1; PostMessageW(game,ms,MAKEWPARAM(amount[k],k),(LPARAM)win);} else snd(21); }
static void ac(int i){ find(); if(game&&hook()){ asent=1; aAt=GetTickCount(); PostMessageW(game,ma,BA[i].no,(LPARAM)win); } else snd(21); }
static const wchar_t*IK[13]={L"F_Tusu",L"Miktar",L"ElmasTusu",L"ElmasMiktar",L"Ses",L"YavasTusu",L"HizliTusu",L"EnerjiTusu",L"BinekHizi",L"SinirsizEnerji",L"Dil",L"InsaatTusu",L"AnindaInsaat"}; static int*IV[13]={&fk[0],&amount[0],&fk[1],&amount[1],&vol,&fk[2],&fk[3],&fk[4],&speed,&sta,&lang,&fk[5],&ani};
static void save(){ wchar_t t[16]; for(int i=0;i<13;i++){wsprintfW(t,L"%d",*IV[i]); WritePrivateProfileStringW(L"Ayar",IK[i],t,ini);} }
static void setamt(int k,int v){ amount[k]=v<1?1:v>1000?1000:v; inv(); }
static void tick(){ int want=speed!=100||sta; if(!game||!gp||!IsWindowVisible(game)||!(want||infOn||sp[0].mv||sp[1].mv))return;
  if(yer.inst){ride(speed,sta);return;} DWORD t=GetTickCount(); if(yerTry>=10||(yerAt&&t-yerAt<2000))return; yerAt=t|1; if(hook())PostMessageW(game,mt,0,(LPARAM)win); }
// --- Aninda insaat: acikken saniyede bir, suren insaat varsa bitirilir
static void btick(){ if(!ani||!game||!gp||!IsWindowVisible(game))return; DWORD t=GetTickCount(); if(bsent?t-bAt<6000:t-bAt<900)return; if(hook()){bAt=t;bsent=1;PostMessageW(game,mb,0,(LPARAM)win);} }
static void setani(int v){ ani=v; bfail=0; bsent=0; st(v?T(L"Anında inşaat açık.",L"Instant build is on."):T(L"Anında inşaat kapalı.",L"Instant build is off."),1); snd(20); save(); bos(); inv(); }
static void setspeed(int v,int say){ speed=v<50?50:v>300?300:v; if(say){ wchar_t t[64]; wsprintfW(t,speed==100?T(L"Binek hızı normal.",L"Mount speed is normal."):T(L"Binek hızı %%%d.",L"Mount speed is %d%%."),speed); st(t,1); snd(20);} save(); inv(); }
static void setsta(int v){ sta=v; st(v?T(L"Bitmeyen enerji açık.",L"Unlimited stamina is on."):T(L"Bitmeyen enerji kapalı.",L"Unlimited stamina is off."),1); snd(20); save(); inv(); }
static void endedit(){ if(edit>=0){ if(amount[edit]<1)amount[edit]=1; edit=-1; save(); inv(); } }
static void rr(GraphicsPath&p,RectF r,float d){ p.AddArc(r.X,r.Y,d,d,180,90);p.AddArc(r.GetRight()-d,r.Y,d,d,270,90);p.AddArc(r.GetRight()-d,r.GetBottom()-d,d,d,0,90);p.AddArc(r.X,r.GetBottom()-d,d,d,90,90);p.CloseFigure(); }
static void box(Graphics&g,RectF r,float rad,Color f,Color*ln=0){ GraphicsPath p; rr(p,r,rad*2); SolidBrush b(f); g.FillPath(&b,&p); if(ln){Pen q(*ln,1);g.DrawPath(&q,&p);} }
static void txt(Graphics&g,const wchar_t*s,RectF r,float px,int bold,Color c,int al=0){
  static const wchar_t*fn=0,*fb=0; if(!fn){ const wchar_t*k[]={L"Segoe UI",L"Open Sans",L"Tahoma",L"Arial"}; fn=k[3]; for(int i=0;i<4;i++){FontFamily q(k[i]); if(q.IsAvailable()){fn=k[i];break;}} FontFamily q(L"Segoe UI Semibold"); if(q.IsAvailable())fb=L"Segoe UI Semibold"; }
  Font f(bold&&fb?fb:fn,px,bold&&!fb?FontStyleBold:0,UnitPixel); StringFormat sf(StringFormat::GenericTypographic()); sf.SetAlignment(al?StringAlignmentCenter:StringAlignmentNear); sf.SetLineAlignment(StringAlignmentCenter); sf.SetFormatFlags(StringFormatFlagsNoWrap); SolidBrush b(c); g.DrawString(s,-1,&f,r,&sf,&b); }
static void coin(Graphics&g,float x,float y,float r){ SolidBrush a(GOLD3),b(GOLD); g.FillEllipse(&a,x-r,y-r+1.6f,2*r,2*r); g.FillEllipse(&b,x-r,y-r,2*r,2*r); Pen p(GOLD3,1.4f); g.DrawEllipse(&p,x-r*.6f,y-r*.6f,r*1.2f,r*1.2f); }
static void gem(Graphics&g,float x,float y,float r){ PointF o[]={PointF(x-r*.6f,y-r*.8f),PointF(x+r*.6f,y-r*.8f),PointF(x+r*1.1f,y-r*.2f),PointF(x,y+r),PointF(x-r*1.1f,y-r*.2f)}; SolidBrush b(GEM); g.FillPolygon(&b,o,5);
  PointF s[]={PointF(x+r*.38f,y-r*.2f),PointF(x+r*1.1f,y-r*.2f),PointF(x,y+r)}; SolidBrush d(GEM3); g.FillPolygon(&d,s,3); PointF t[]={PointF(x-r*.6f,y-r*.8f),PointF(x+r*.6f,y-r*.8f),PointF(x+r*.38f,y-r*.2f),PointF(x-r*.38f,y-r*.2f)}; SolidBrush l(GEM2); g.FillPolygon(&l,t,4); }
static void pm(Graphics&g,int i,bool plus){ RectF r=R[i]; box(g,r,8,down==i?LINE:hot==i?BTNH:BTN); Pen p(TX,1.8f); p.SetStartCap(LineCapRound);p.SetEndCap(LineCapRound); float x=r.X+15,y=r.Y+15; g.DrawLine(&p,x-5,y,x+5,y); if(plus)g.DrawLine(&p,x,y-5,x,y+5); }
static void keycap(Graphics&g,int i,int k,const wchar_t*pre){ wchar_t t[24]; RectF r=R[i]; bool d=down==i; box(g,RectF(r.X,r.Y+4,r.Width,r.Height-4),8,Color(255,10,16,21)); RectF q(r.X,r.Y+(d?3:0),r.Width,r.Height-4); Color e=capt==k?GOLD:hot==i?Color(255,84,104,116):Color(255,60,79,91); box(g,q,8,Color(255,41,57,68),&e);
  if(capt==k)lstrcpyW(t,T(L"Tuşa bas",L"Press key")); else wsprintfW(t,L"%sF%d",pre,fk[k]); txt(g,t,q,capt==k?11.5f:16,1,capt==k?GOLD:TX,1); }
static void tog(Graphics&g,int i,int on){ RectF r=R[i]; box(g,r,12.9f,on?GRN:hot==i?BTNH:Color(255,50,68,79)); SolidBrush b(on?Color(255,255,255,255):DIM); float x=on?r.X+r.Width-23:r.X+3; g.FillEllipse(&b,x,r.Y+3,20.f,20.f); }
static void ridepanel(Graphics&g){ Color ln=LINE; wchar_t t[24];
  box(g,RectF(20,224,380,64),12,CARD,&ln); { Pen p(Color(255,176,190,198),4.2f); g.DrawArc(&p,36.5f,247.f,15.f,17.f,115,310); }
  txt(g,T(L"Hız",L"Speed"),RectF(64,244,58,24),15,1,TX); pm(g,B_SM,false); pm(g,B_SP,true); wsprintfW(t,T(L"%%%d",L"%d%%"),speed); txt(g,t,RectF(154,239,54,34),15,1,speed==100?TX:GOLD2,1); keycap(g,B_KS,2,L"−  "); keycap(g,B_KF,3,L"+  ");
  box(g,RectF(20,296,380,64),12,CARD,&ln); { PointF z[]={PointF(46.5f,317),PointF(36.5f,330.5f),PointF(43,330.5f),PointF(41,340),PointF(51.5f,326),PointF(45,326)}; SolidBrush b(sta?GRN:DIM); g.FillPolygon(&b,z,6); }
  txt(g,T(L"Bitmeyen binek enerjisi",L"Unlimited stamina"),RectF(64,316,185,24),14.5f,1,TX); keycap(g,B_KE,4,L""); tog(g,B_TOG,sta);
  box(g,RectF(20,368,380,64),12,CARD,&ln); { Color c=ani?GRN:DIM; Pen p(c,3.2f); p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound); g.DrawLine(&p,37.f,409.f,45.5f,399.f); SolidBrush b(c); GraphicsState q=g.Save(); g.TranslateTransform(47,395.5f); g.RotateTransform(40); g.FillRectangle(&b,-7.5f,-4.f,15.f,8.f); g.Restore(q); }
  txt(g,T(L"Anında inşaat",L"Instant build"),RectF(64,379,185,22),14.5f,1,TX); txt(g,T(L"Bina ve yükseltmeler beklemez",L"No wait for builds, upgrades"),RectF(64,400,186,18),11.8f,0,DIM); keycap(g,B_KI,5,L""); tog(g,B_TI,ani); }
static void row(Graphics&g,int k,float y){ int b=k*B2; Color ln=LINE; wchar_t t[24]; box(g,RectF(20,y,380,64),12,CARD,&ln);
  if(k)gem(g,44,y+32,9.5f); else coin(g,44,y+31.5f,9); txt(g,k?T(L"Elmas",L"Gems"):T(L"Altın",L"Coins"),RectF(64,y+20,58,24),15,1,TX);
  pm(g,b+B_MINUS,false); pm(g,b+B_PLUS,true);
  if(edit==k)box(g,R[b+B_NUM],7,BG,(Color*)&GOLD); else if(hot==b+B_NUM)box(g,R[b+B_NUM],7,BTN);
  wsprintfW(t,amount[k]?L"%d":L"",amount[k]); txt(g,t,R[b+B_NUM],19,1,TX,1);
  keycap(g,b+B_KEY,k,L"");
  int i=b+B_GO; box(g,R[i],10,k?(down==i?GEM3:hot==i?GEM2:GEM):(down==i?GOLD3:hot==i?GOLD2:GOLD)); txt(g,T(L"Doldur",L"Fill"),R[i],14.5f,1,k?Color(255,6,30,36):INK,1); }
enum{LY=158,LH=410,RH=74,B_AC=100}; static float scmax(){ return (float)(BN*RH-LH); }
static void uyar(Graphics&g,float x,float y,Color c){ PointF u[]={PointF(x,y-7),PointF(x+8,y+7),PointF(x-8,y+7)}; SolidBrush b(c); g.FillPolygon(&b,u,3); Pen p(BG,1.8f); g.DrawLine(&p,x,y-2.5f,x,y+2.2f); SolidBrush d(BG); g.FillEllipse(&d,x-1.1f,y+3.6f,2.2f,2.2f); }
static void basarimlar(Graphics&g){ Color ln=LINE; wchar_t t[80]; int n=0,var=0; for(int i=0;i<BN;i++){n+=bs[i]==1;var|=bs[i]>=0;}
  if(var){ wsprintfW(t,T(L"%d açıldı",L"%d unlocked"),n); SolidBrush a(GRN),b(RED); g.FillEllipse(&a,25.f,123.f,8.f,8.f); txt(g,t,RectF(39,117,100,20),13.5f,1,GRN); wsprintfW(t,T(L"%d yapılmadı",L"%d not done"),(int)BN-n); g.FillEllipse(&b,135.f,123.f,8.f,8.f); txt(g,t,RectF(149,117,130,20),13.5f,1,RED); }
  else txt(g,T(L"Durumları görmek için oyunda bir adaya gir.",L"Enter an island in the game to see the status."),RectF(24,117,370,20),13.5f,1,DIM);
  txt(g,T(L"Açılan başarım trainer ile geri alınamaz.",L"The trainer cannot undo an unlocked achievement."),RectF(24,136,370,18),12,0,DIM);
  GraphicsState q=g.Save(); g.SetClip(RectF(0,LY,420,LH)); for(int k=0;k<BN;k++){ float y=LY+k*RH-sc; if(y>LY+LH||y+RH<LY)continue; int i=sira[k],on=bs[i]==1; box(g,RectF(20,y,372,RH-8),10,CARD,&ln);
    { GraphicsState z=g.Save(); g.SetClip(RectF(20,y,5,RH-8),CombineModeIntersect); if(bs[i]>=0)box(g,RectF(20,y,24,RH-8),10,on?GRN:RED); g.Restore(z); }
    txt(g,BA[i].ad,RectF(36,y+6,270,20),14,1,TX); txt(g,T(BA[i].tr,BA[i].en),RectF(36,y+25,270,18),12,0,DIM); if(bs[i]>=0)txt(g,on?T(L"Açıldı",L"Unlocked"):T(L"Yapılmadı",L"Not done"),RectF(36,y+43,200,18),12.5f,1,on?GRN:RED);
    RectF r(312,y+18,70,30); if(on){ Pen p(GRN,2.6f); p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound); p.SetLineJoin(LineJoinRound); PointF c[]={PointF(340,y+33),PointF(345,y+38),PointF(355,y+27)}; g.DrawLines(&p,c,3); }
    else { int id=B_AC+k; bool a=bs[i]==0; box(g,r,8,!a?Color(255,29,41,50):conf==k?RED:down==id?GOLD3:hot==id?GOLD2:GOLD); txt(g,conf==k?T(L"Emin misin?",L"Sure?"):T(L"Aç",L"Unlock"),r,conf==k?11.5f:13.5f,1,a?INK:Color(255,96,112,121),1); } }
  g.Restore(q); float h=LH*(float)LH/(BN*RH),y=LY+(LH-h)*sc/scmax(); box(g,RectF(402,LY,5,LH),2.4f,Color(255,25,37,46)); box(g,RectF(402,y,5,h),2.4f,down==B_SB||hot==B_SB?DIM:LINE); }
static void scene(Graphics&g){ Color ln=LINE;
  if(about){
    if(icon)g.DrawImage(icon,RectF(172,84,76,76));
    txt(g,L"Kingdom Two Crowns Trainer",RectF(0,172,420,32),23,1,TX,1); txt(g,updst==1?T(L"Sürüm " VER L" (güncel)",L"Version " VER L" (up to date)"):T(L"Sürüm " VER,L"Version " VER),RectF(0,205,420,22),14,0,DIM,1); txt(g,T(L"Geliştirici: Pop Marley",L"Developer: Pop Marley"),RectF(0,240,420,24),15,0,TX,1);
    { Color c=hot==B_LINK?Color(255,160,214,255):Color(255,110,182,240); txt(g,L"github.com/popmarley",R[B_LINK],15,0,c,1); if(hot==B_LINK){Pen p(c,1);g.DrawLine(&p,138.f,290.f,282.f,290.f);} }
    txt(g,admin?T(L"Yönetici olarak çalışıyor.",L"Running as administrator."):T(L"Yönetici izni olmadan çalışıyor.",L"Running without administrator rights."),RectF(0,322,420,20),13,0,DIM,1);
    if(!admin){ txt(g,T(L"Oyuna bağlanamazsa: programı kapat, dosyaya sağ tıkla",L"If it cannot connect: close it, right-click the file"),RectF(0,346,420,20),13,0,TX,1); txt(g,T(L"ve \"Yönetici olarak çalıştır\" seçeneğini seç.",L"and choose \"Run as administrator\"."),RectF(0,366,420,20),13,0,TX,1); }
    txt(g,T(L"VAC korumalı bir oyuna girmeden önce trainer'ı kapat.",L"Close the trainer before playing a VAC-secured game."),RectF(0,394,420,20),13,0,GOLD,1); txt(g,T(L"Kullanım sorumluluğu sana aittir.",L"Use it at your own risk."),RectF(0,414,420,20),13,0,DIM,1);
    box(g,R[B_CLOSE],10,down==B_CLOSE?LINE:hot==B_CLOSE?BTNH:BTN); txt(g,T(L"Kapat",L"Close"),R[B_CLOSE],14.5f,1,TX,1); return; }
  if(icon)g.DrawImage(icon,RectF(20,18,42,42));
  txt(g,L"Kingdom Two Crowns Trainer",RectF(74,15,236,25),15.3f,1,TX); if(updst!=2)txt(g,T(L"Altın, elmas ve binek",L"Coins, gems and mount"),RectF(74,39,260,20),13,0,DIM);
  { RectF r=R[B_INFO]; Color c=hot==B_INFO?TX:DIM; Pen p(c,1.6f); g.DrawEllipse(&p,r.X+5,r.Y+5,22.f,22.f); SolidBrush b(c); g.FillEllipse(&b,r.X+14.6f,r.Y+10,2.8f,2.8f); Pen q(c,2.1f); g.DrawLine(&q,r.X+16,r.Y+14.8f,r.X+16,r.Y+21.5f); }
  { RectF r=R[B_LANG]; Color e=hot==B_LANG?Color(255,84,104,116):LINE; box(g,r,8,CARD,&e); RectF a(r.X+(lang?27:0),r.Y,27,r.Height); box(g,RectF(a.X+2,a.Y+2,23,a.Height-4),6,down==B_LANG?LINE:BTNH);
    txt(g,L"TR",RectF(r.X,r.Y,27,r.Height),12,1,lang?DIM:GOLD,1); txt(g,L"EN",RectF(r.X+27,r.Y,27,r.Height),12,1,lang?GOLD:DIM,1); }
  if(updst==2){ wchar_t t[40]; box(g,R[B_UPD],11,hot==B_UPD?GOLD2:GOLD); wsprintfW(t,T(L"Yeni sürüm: %s",L"Update: %s"),newver); txt(g,t,R[B_UPD],12.5f,1,INK,1); }
  box(g,RectF(20,74,380,38),11,CARD,&ln); for(int i=0;i<2;i++){ int b=B_T0+i; if(tab==i)box(g,R[b],8,BTNH); else if(hot==b)box(g,R[b],8,BTN); txt(g,i?T(L"Başarımlar",L"Achievements"):T(L"Hileler",L"Cheats"),R[b],14.5f,1,tab==i?TX:DIM,1); }
  if(tab)basarimlar(g); else {
  g.TranslateTransform(0,BY); row(g,0,80); row(g,1,152); ridepanel(g);
  g.TranslateTransform(0,216);
  box(g,RectF(20,224,380,44),12,CARD,&ln);
  g.TranslateTransform(-3,0); { SolidBrush b(vol?DIM:LINE); PointF s[]={PointF(36,242),PointF(40,242),PointF(46,237),PointF(46,255),PointF(40,250),PointF(36,250)}; g.FillPolygon(&b,s,6); Pen p(vol?DIM:LINE,1.6f); p.SetStartCap(LineCapRound);p.SetEndCap(LineCapRound); if(vol){g.DrawArc(&p,44.f,241.f,9.f,10.f,-50,100); if(vol>50)g.DrawArc(&p,43.f,237.5f,15.f,17.f,-50,100);} }
  g.TranslateTransform(3,0); txt(g,T(L"Ses",L"Sound"),RectF(64,234,56,24),15,1,TX);
  { RectF r=R[B_VOL]; r.Y-=216; float x0=r.X+8,x1=r.X+r.Width-8,y=246,x=x0+(x1-x0)*vol/100; box(g,RectF(x0-2,y-2.5f,x1-x0+4,5),2.4f,LINE); if(vol>1)box(g,RectF(x0-2,y-2.5f,x-x0+4,5),2.4f,GOLD); SolidBrush b((hot==B_VOL||down==B_VOL)?Color(255,255,255,255):TX); float q=down==B_VOL?8:7; g.FillEllipse(&b,x-q,y-q,2*q,2*q); }
  wchar_t t[16]; if(vol)wsprintfW(t,T(L"%%%d",L"%d%%"),vol); else lstrcpyW(t,T(L"Kapalı",L"Off")); txt(g,t,RectF(338,234,54,24),13.5f,0,DIM,1);
  g.TranslateTransform(0,-216-BY);
  if(!admin){ uyar(g,30,570,DIM); txt(g,T(L"Bağlanmazsa sağ tıklayıp yönetici olarak çalıştır.",L"If it won't connect, run it as administrator."),RectF(46,560,360,20),12,0,DIM); }
  uyar(g,30,552,GOLD); txt(g,T(L"CS2 gibi VAC'lı oyunlara girmeden önce trainer'ı kapat.",L"Close the trainer before playing VAC games like CS2."),RectF(46,542,360,20),12,0,TX); }
  SolidBrush b(okst==1?GRN:okst==2?RED:DIM); g.FillEllipse(&b,26.f,588.f,8.f,8.f); txt(g,stat_,RectF(46,580,360,24),13.5f,0,okst==0?DIM:TX); }
// 4x4 buyuk cizip kucultme: her ekranda puruzsuz yazi ve kenar
static void paint(HDC dc){ enum{N=4}; RECT rc; GetClientRect(win,&rc); int w=rc.right,h=rc.bottom; if(w<1||h<1)return;
  static BYTE*big,*sm; static int cw,ch; if(cw!=w||ch!=h){ free(big);free(sm); big=(BYTE*)malloc(w*N*4*h*N); sm=(BYTE*)malloc(w*4*h); cw=w;ch=h; }
  { Bitmap bm(w*N,h*N,w*N*4,PixelFormat32bppRGB,big); Graphics g(&bm); g.SetSmoothingMode(SmoothingModeAntiAlias); g.SetTextRenderingHint(TextRenderingHintAntiAlias); g.SetInterpolationMode(InterpolationModeHighQualityBicubic); g.SetPixelOffsetMode(PixelOffsetModeHalf); g.Clear(BG); g.ScaleTransform(N*D/96.f,N*D/96.f); scene(g); }
  int bs=w*N*4; for(int y=0;y<h;y++)for(int x=0;x<w;x++){ unsigned a=8,b=8,c=8; for(int j=0;j<N;j++){BYTE*p=big+(y*N+j)*bs+x*N*4; for(int i=0;i<N;i++,p+=4){a+=p[0];b+=p[1];c+=p[2];}} BYTE*o=sm+(y*w+x)*4; o[0]=a>>4;o[1]=b>>4;o[2]=c>>4;o[3]=255; }
  BITMAPINFO bi={}; bi.bmiHeader.biSize=sizeof bi.bmiHeader; bi.bmiHeader.biWidth=w; bi.bmiHeader.biHeight=-h; bi.bmiHeader.biPlanes=1; bi.bmiHeader.biBitCount=32; SetDIBitsToDevice(dc,0,0,w,h,0,0,0,h,sm,&bi,DIB_RGB_COLORS); }
static int govde(int i){ return i<B_INFO||i==B_VOL||(i>=B_SM&&i<=B_TOG)||i==B_KI||i==B_TI; } // Hileler sekmesindeki dugmeler
static int hit(LPARAM l){ float x=GET_X_LPARAM(l)*96.f/D,y=GET_Y_LPARAM(l)*96.f/D;
  if(about)return R[B_CLOSE].Contains(x,y)?B_CLOSE:R[B_LINK].Contains(x,y)?B_LINK:-1;
  if(tab&&y>=LY&&y<LY+LH&&x>=312&&x<382){ float v=y-LY+sc; int k=(int)(v/RH); v-=k*RH; if(k>=0&&k<BN&&v>=18&&v<48&&bs[sira[k]]==0)return B_AC+k; }
  for(int i=0;i<B_N;i++){ if(i==B_CLOSE||i==B_LINK||(i==B_UPD&&updst!=2)||(i==B_SB&&!tab)||(govde(i)&&tab))continue; if(R[i].Contains(x,govde(i)?y-BY:y))return i; } return -1; }
static void setsc(float v){ float m=scmax(); sc=v<0?0:v>m?m:v; inv(); }
static void sbar(LPARAM l){ float y=GET_Y_LPARAM(l)*96.f/D,h=LH*(float)LH/(BN*RH); setsc((y-LY-h/2)/(LH-h)*scmax()); }
static void settab(int v){ endedit(); capt=-1; conf=-1; tab=v; hot=-1; if(v)bassor(1); inv(); }
static void setvol(LPARAM l){ float x=GET_X_LPARAM(l)*96.f/D,x0=R[B_VOL].X+8,x1=R[B_VOL].X+R[B_VOL].Width-8; int v=(int)((x-x0)*100/(x1-x0)+.5f); vol=v<0?0:v>100?100:v; inv(); }
static void setlang(){ endedit(); capt=-1; lang=!lang; save(); if(game&&gp)ready(); else find(); inv(); }
static void setabout(int v){ endedit(); about=v; hot=-1; capt=-1; inv(); }
static int keyof(int i){ return i==B_KS?2:i==B_KF?3:i==B_KE?4:i==B_KI?5:i>=0&&i<10&&i%B2==B_KEY?i/B2:-1; }
static void setkey(int k,int f){ for(int j=0;j<6;j++)if(j!=k&&fk[j]==f)fk[j]=fk[k]; fk[k]=f; for(int j=0;j<6;j++)was[j]=1; capt=-1; save(); if(game)ready(); inv(); }
static int isbtn(int i,int a){ return i>=0&&i<10&&i%B2==a; }
static LRESULT CALLBACK wp(HWND h,UINT m,WPARAM w,LPARAM l){
  if(mr&&m==mr){ wchar_t t[160]; int c=LOWORD(w),k=HIWORD(w); KAYIT("cevap %d",c); if(c>=70){ dsent=0; signed char d[64],y[BN]; memset(y,-1,BN); if(c==70&&gp&&rd((DWORD64)l,d,sizeof d))for(int j=0;j<BN;j++)y[j]=d[BA[j].no]; bassirala(y); bos(); return 0; }
    if(c>=50){ asent=0; int r=c-50,i=0; for(int j=0;j<BN;j++)if(BA[j].no==k)i=j; if(!r){ wsprintfW(t,T(L"Açıldı: %s",L"Unlocked: %s"),BA[i].ad); st(t,1); snd(20); signed char y[BN]; memcpy(y,bs,BN); y[i]=1; bassirala(y); } else { st(r==1?T(L"Önce bir adaya gir, sonra tekrar dene.",L"Enter an island first, then try again."):r==7?T(L"Steam yanıt vermiyor. Steam açık mı?",L"Steam is not responding. Is it running?"):T(L"Başarım açılamadı.",L"Could not unlock the achievement."),2); snd(21); } bos(); return 0; }
    if(c>=30){ bsent=0; int r=c-30; if(!r){ bfail=0; if(l>0){ wsprintfW(t,T(L"%d inşaat anında bitti.",L"%d construction(s) finished."),(int)l); st(t,1); } } else if(r!=1&&ani&&++bfail>=3){ ani=0; save(); bos(); st(r==5?T(L"Online'da bunu yalnızca oyunu kuran açabilir.",L"Online, only the host can use instant build."):T(L"Anında inşaat bu oyun sürümünde çalışmıyor.",L"Instant build does not work with this version."),2); snd(21); } return 0; }
    if(c>=10){ if(c==10&&gp){ YER y; if(rd((DWORD64)l,&y,sizeof y)&&y.boyut==sizeof y)yer=y; KAYIT("binek yeri %s, ride=%d",yer.inst?"alindi":"ALINAMADI",yer.inst?ride(speed,sta):-1); } else if((c==12||c==14)&&++yerTry==10)st(T(L"Binek ayarı bu oyun sürümünde çalışmıyor.",L"Mount options do not work with this game version."),2); yerAt=GetTickCount()|1; if(!sent&&!asent&&!dsent&&!ani)unhook(); return 0; } sent=0; if(!ani&&!asent&&!dsent)unhook(); if(c==0){wsprintfW(t,k?T(L"Doldu. Kesende %d elmas var.",L"Done. You now have %d gems."):T(L"Doldu. Kesende %d altın var.",L"Done. You now have %d coins."),(int)l);st(t,1);snd(20);}
    else {st(c==1?T(L"Önce bir adaya gir, sonra tekrar bas.",L"Enter an island first, then try again."):c==4?T(L"Oyunla bağlantı koptu. Oyunu yeniden başlat.",L"Connection lost. Restart the game."):T(L"Bu oyun sürümü desteklenmiyor.",L"This game version is not supported."),2);snd(21);} return 0; }
  switch(m){
  case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);paint(d);EndPaint(h,&p);return 0;}
  case WM_ERASEBKGND:return 1;
  case WM_UPD: lstrcpynW(newver,(wchar_t*)l,16); updst=vercmp(VER,newver)<0?2:1; inv(); return 0;
  case WM_DPICHANGED:{ D=LOWORD(w); RECT*r=(RECT*)l; SetWindowPos(h,0,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE); inv(); return 0; }
  case WM_TIMER: if(w==1){ find(); if(tab)bassor(0); if(hk&&!sent&&!asent&&!ani&&(!dsent||GetTickCount()-dAt>5000)&&GetTickCount()-yerAt>1500)unhook(); if(asent&&GetTickCount()-aAt>4000){asent=0;snd(21);st(T(L"Oyundan yanıt gelmedi. İkisini de yeniden aç.",L"The game did not respond. Restart both."),2);} if(sent&&GetTickCount()-sent>4000){sent=0;unhook();snd(21);st(T(L"Oyundan yanıt gelmedi. İkisini de yeniden aç.",L"The game did not respond. Restart both."),2);} }
    else if(w==2){ tick(); btick(); for(int k=0;k<6;k++){int d=(GetAsyncKeyState(VK_F1+fk[k]-1)&0x8000)!=0; if(d&&!was[k]&&capt<0&&game&&GetForegroundWindow()==game){ if(k<2)go(k); else if(k==4)setsta(!sta); else if(k==5)setani(!ani); else setspeed(speed+(k==3?10:-10),1); } was[k]=d;} }
    else if(w==3){ SetTimer(h,3,70,0); if(down==hot&&(down==B_SM||down==B_SP))setspeed(speed+(down==B_SP?10:-10),0); else if(down>=0&&down<10&&down==hot)setamt(down/B2,amount[down/B2]+(isbtn(down,B_PLUS)?1:-1)); } return 0;
  case WM_MOUSEMOVE:{ if(down==B_VOL){setvol(l);return 0;} if(down==B_SB){sbar(l);return 0;} int i=hit(l); if(i!=hot){hot=i;inv();} TRACKMOUSEEVENT t={sizeof t,TME_LEAVE,h,0};TrackMouseEvent(&t);return 0;}
  case WM_MOUSELEAVE: if(hot>=0){hot=-1;inv();} return 0;
  case WM_SETCURSOR: if(LOWORD(l)==HTCLIENT){SetCursor(LoadCursor(0,isbtn(hot,B_NUM)?IDC_IBEAM:hot>=0?IDC_HAND:IDC_ARROW));return 1;} break;
  case WM_LBUTTONDOWN: { int i=hit(l); SetFocus(h); endedit(); if(keyof(i)<0)capt=-1; down=hot=i; SetCapture(h); if(isbtn(i,B_PLUS)||isbtn(i,B_MINUS)){setamt(i/B2,amount[i/B2]+(isbtn(i,B_PLUS)?1:-1));SetTimer(h,3,400,0);} if(i==B_SM||i==B_SP){setspeed(speed+(i==B_SP?10:-10),0);SetTimer(h,3,400,0);} if(i==B_VOL)setvol(l); if(i==B_SB)sbar(l); if(conf>=0&&i!=B_AC+conf)conf=-1; if(isbtn(i,B_NUM)){edit=i/B2;fresh=1;} inv(); return 0; }
  case WM_LBUTTONUP: { int i=hit(l),d=down; down=-1; KillTimer(h,3); ReleaseCapture(); if(d==B_VOL){save();snd(20);} else if(isbtn(d,B_PLUS)||isbtn(d,B_MINUS))save(); if(i>=0&&i==d){ if(isbtn(i,B_GO))go(i/B2); if(keyof(i)>=0)capt=capt==keyof(i)?-1:keyof(i); if(i==B_TOG)setsta(!sta); if(i==B_TI)setani(!ani); if(i==B_T0||i==B_T1)settab(i-B_T0); if(i>=B_AC){ int q=i-B_AC; if(conf==q){conf=-1;ac(sira[q]);} else conf=q; } if(i==B_INFO)setabout(1); if(i==B_LANG)setlang(); if(i==B_CLOSE)setabout(0); if(i==B_UPD)ShellExecuteW(h,L"open",UPD_PAGE,0,0,SW_SHOWNORMAL); if(i==B_LINK)ShellExecuteW(h,L"open",L"https://github.com/popmarley",0,0,SW_SHOWNORMAL);} inv(); return 0; }
  case WM_CAPTURECHANGED: down=-1; KillTimer(h,3); return 0;
  case WM_KILLFOCUS: endedit(); capt=-1; inv(); return 0;
  case WM_MOUSEWHEEL: { if(about)return 0; POINT p={GET_X_LPARAM(l),GET_Y_LPARAM(l)}; ScreenToClient(h,&p); float y=p.y*96.f/D-BY; int s=GET_WHEEL_DELTA_WPARAM(w)>0?5:-5; if(tab){conf=-1;setsc(sc-GET_WHEEL_DELTA_WPARAM(w)*RH/120.f);return 0;} if(y>=80&&y<144)setamt(0,amount[0]+s); else if(y>=152&&y<216)setamt(1,amount[1]+s); else if(y>=224&&y<288)setspeed(speed+s*2,0); else if(y>=440&&y<484){vol+=s;vol=vol<0?0:vol>100?100:vol;inv();} save(); return 0; }
  case WM_SYSKEYDOWN: case WM_KEYDOWN: if(capt>=0){ if(w>=VK_F1&&w<=VK_F12){setkey(capt,(int)w-VK_F1+1);return 0;} if(w==VK_ESCAPE){capt=-1;inv();return 0;} } else if(edit>=0&&(w==VK_RETURN||w==VK_ESCAPE))endedit(); else if(w==VK_ESCAPE&&about)setabout(0); break;
  case WM_CHAR: if(edit>=0){ int&a=amount[edit]; if(w>='0'&&w<='9'){a=(fresh?0:a)*10+(int)w-'0'; if(a>1000)a=1000; fresh=0;} else if(w==8){a=fresh?0:a/10;fresh=0;} inv(); } return 0;
  case WM_DESTROY: endedit(); save(); drop(); PostQuitMessage(0); return 0; }
  return DefWindowProcW(h,m,w,l); }
static int unpack(){ HRSRC r=FindResourceW(0,MAKEINTRESOURCEW(10),(LPCWSTR)RT_RCDATA); if(!r)return 0; DWORD n=SizeofResource(0,r),k; void*d=LockResource(LoadResource(0,r));
  wchar_t t[MAX_PATH]; GetTempPathW(MAX_PATH,t); wsprintfW(dp,L"%sKingdomAltin_%lu.dll",t,GetCurrentProcessId());
  HANDLE f=CreateFileW(dp,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); if(f==INVALID_HANDLE_VALUE)return 0; WriteFile(f,d,n,&k,0); CloseHandle(f);
  dll=LoadLibraryW(dp); proc=dll?(HOOKPROC)(void*)GetProcAddress(dll,"AltinHook"):0; return proc!=0; }
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int){
  lang=PRIMARYLANGID(GetUserDefaultUILanguage())!=LANG_TURKISH; // ilk acilista Windows dili, sonra kayitli secim
  CreateMutexW(0,0,L"KingdomAltinTek"); if(GetLastError()==ERROR_ALREADY_EXISTS){HWND o=FindWindowW(L"KingdomAltin",0); if(o){ShowWindow(o,SW_RESTORE);SetForegroundWindow(o);} return 0;}
  if(!unpack()){MessageBoxW(0,T(L"Program başlatılamadı. Antivirüs engellemiş olabilir.",L"The trainer could not start. Your antivirus may have blocked it."),L"Kingdom Two Crowns Trainer",MB_ICONERROR);return 1;}
  GetModuleFileNameW(0,ini,MAX_PATH); PathRenameExtensionW(ini,L".ini"); ms=RegisterWindowMessageW(L"K2C_AltinDoldur"); mr=RegisterWindowMessageW(L"K2C_AltinSonuc"); mt=RegisterWindowMessageW(L"K2C_Binek"); mb=RegisterWindowMessageW(L"K2C_Insaat"); ma=RegisterWindowMessageW(L"K2C_Basarim"); md=RegisterWindowMessageW(L"K2C_Durum"); memset(bs,-1,BN); for(int i=0;i<BN;i++)sira[i]=i;
  { HANDLE t; TOKEN_ELEVATION e={}; DWORD n; if(OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&t)){ if(GetTokenInformation(t,TokenElevation,&e,sizeof e,&n))admin=e.TokenIsElevated!=0;
#ifdef DENE_YETKISIZ
    admin=0;
#endif
    CloseHandle(t); } }
  ULONG_PTR tk; GdiplusStartupInput gi; GdiplusStartup(&tk,&gi,0);
  { HRSRC r=FindResourceW(0,MAKEINTRESOURCEW(11),(LPCWSTR)RT_RCDATA); IStream*s=SHCreateMemStream((BYTE*)LockResource(LoadResource(0,r)),SizeofResource(0,r)); if(s)icon=Image::FromStream(s); }
  { static const int lo[13]={1,1,1,1,0,1,1,1,50,0,0,1,0},up[13]={12,1000,12,1000,100,12,12,12,300,1,1,12,1}; for(int i=0;i<13;i++){ int v=GetPrivateProfileIntW(L"Ayar",IK[i],*IV[i],ini); if(v>=lo[i]&&v<=up[i])*IV[i]=v; } }
  for(int i=1;i<6;i++)for(int f=1,again=1;again;f++){ again=0; for(int j=0;j<i;j++)if(fk[j]==fk[i])again=1; if(again)fk[i]=(fk[i]+0)%12+1; }
  HDC dc=GetDC(0); D=GetDeviceCaps(dc,LOGPIXELSX); ReleaseDC(0,dc);
  WNDCLASSEXW w={sizeof w}; w.lpfnWndProc=wp; w.hInstance=hi; w.lpszClassName=L"KingdomAltin"; w.hIcon=(HICON)LoadImageW(hi,MAKEINTRESOURCEW(1),IMAGE_ICON,MulDiv(32,D,96),MulDiv(32,D,96),0); w.hIconSm=(HICON)LoadImageW(hi,MAKEINTRESOURCEW(1),IMAGE_ICON,MulDiv(16,D,96),MulDiv(16,D,96),0); RegisterClassExW(&w);
  DWORD sty=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX; win=CreateWindowW(L"KingdomAltin",L"Kingdom Two Crowns Trainer",sty,CW_USEDEFAULT,CW_USEDEFAULT,400,300,0,0,hi,0);
  { typedef UINT(WINAPI*G)(HWND); typedef BOOL(WINAPI*A)(LPRECT,DWORD,BOOL,DWORD,UINT); HMODULE u=GetModuleHandleW(L"user32.dll"); G g=(G)(void*)GetProcAddress(u,"GetDpiForWindow"); A a=(A)(void*)GetProcAddress(u,"AdjustWindowRectExForDpi"); if(g&&g(win))D=g(win);
    RECT r={0,0,MulDiv(W0,D,96),MulDiv(H0,D,96)}; if(!a||!a(&r,sty,0,0,D))AdjustWindowRect(&r,sty,0); SetWindowPos(win,0,0,0,r.right-r.left,r.bottom-r.top,SWP_NOMOVE|SWP_NOZORDER); }
  if(HMODULE dw=LoadLibraryW(L"dwmapi.dll")){ typedef HRESULT(WINAPI*F)(HWND,DWORD,LPCVOID,DWORD); F f=(F)(void*)GetProcAddress(dw,"DwmSetWindowAttribute"); if(f){BOOL t=1;f(win,20,&t,4);COLORREF c=RGB(17,26,33);f(win,35,&c,4);} }
  // Yonetici olarak calisirken, normal yetkiyle calisan oyundan gelen cevap mesajina izin ver
  { typedef BOOL(WINAPI*C)(HWND,UINT,DWORD,void*); C c=(C)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"),"ChangeWindowMessageFilterEx"); if(c)c(win,mr,1,0); }
  if(HANDLE t=CreateThread(0,0,updthread,0,0,0))CloseHandle(t);
  find(); SetTimer(win,1,1000,0); SetTimer(win,2,30,0); ShowWindow(win,SW_SHOW); SetFocus(win);
  MSG m; while(GetMessageW(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}
  PlaySoundW(0,0,0); FreeLibrary(dll); for(int i=0;i<20&&!DeleteFileW(dp);i++)Sleep(100); return 0; }
