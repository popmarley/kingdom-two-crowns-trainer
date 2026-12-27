// Oyunun icine yalnizca bir istek suresince girer: keseyi doldurur binek alanlarinin yerini soyler, suren insaatlari bitirir ya da basarim acar.
// Is bitince KingdomTwoCrownsTrainer.exe bu parcayi hemen cikarir; oyun kapanirken icinde hicbir sey kalmaz.
#include <windows.h>
#include <string.h>
typedef void *P;
// --- il2cpp ---
#define A(r,n,...) static r(*n)(__VA_ARGS__);
A(P,domain_get,void) A(P*,domain_get_assemblies,P,size_t*) A(P,assembly_get_image,P) A(const char*,image_get_name,P)
A(P,class_from_name,P,const char*,const char*) A(P,class_get_parent,P) A(P,class_get_method_from_name,P,const char*,int)
A(P,class_get_field_from_name,P,const char*) A(void,field_get_value,P,P,P) A(size_t,field_get_offset,P) A(P,field_get_parent,P) A(void,field_static_get_value,P,P) A(P,class_get_static_field_data,P) A(P,runtime_invoke,P,P,P*,P*) A(P,object_unbox,P) A(P,thread_current,void) A(P,class_get_type,P) A(P,type_get_object,P)
static int api(HMODULE g){
#define G(n) if(!(n=(P)GetProcAddress(g,"il2cpp_" #n))){return 0;}
  G(domain_get)G(domain_get_assemblies)G(assembly_get_image)G(image_get_name)G(class_from_name)G(class_get_parent)G(class_get_method_from_name)
  G(class_get_field_from_name)G(field_get_value)G(field_get_offset)G(field_get_parent)G(field_static_get_value)G(class_get_static_field_data)G(runtime_invoke)G(object_unbox)G(thread_current)G(class_get_type)G(type_get_object) return 1; }
static P cManagers,cKingdom,cPlayer,cWallet,cInst,fInst,mGet,mSet,mGet2,mSet2,fMover,fMul,fSteed,fSta,fTired,fInf,cMover,cSteed,fKingdom,fP[2],fLocal,fWallet;
static P meth(P c,const char*n,int k){ for(;c;c=class_get_parent(c)){P m=class_get_method_from_name(c,n,k); if(m)return m;} return 0; }
static int resolve(void){
  if(mSet) return 1;
  size_t n=0; P*a=domain_get_assemblies(domain_get(),&n); P img=0;
  for(size_t i=0;i<n;i++){P q=assembly_get_image(a[i]); if(q&&!strcmp(image_get_name(q),"Assembly-CSharp.dll"))img=q;}
  if(!img){return 0;}
#define C(v,n) if(!(v=class_from_name(img,"",n))){return 0;}
#define F(v,c,n) if(!(v=class_get_field_from_name(c,n))){return 0;}
  C(cManagers,"Managers")C(cKingdom,"Kingdom")C(cPlayer,"Player")C(cWallet,"Wallet")
  F(fKingdom,cManagers,"kingdom")F(fP[0],cKingdom,"playerOne")F(fP[1],cKingdom,"playerTwo")
  F(fLocal,cPlayer,"hasLocalAuthority")F(fWallet,cPlayer,"<wallet>k__BackingField")
  for(cInst=cManagers;cInst&&!(fInst=class_get_field_from_name(cInst,"_Inst"));cInst=class_get_parent(cInst)); if(!fInst||!(mGet=meth(cWallet,"get_Coins",0))){return 0;}
  if(!(mGet2=meth(cWallet,"get_Gems",0))||!(mSet2=meth(cWallet,"set_Gems",1)))return 0;
  if(!(mSet=meth(cWallet,"set_Coins",1))){return 0;}
  return 1; }
static P inst(void); static int locate(void); static int alive(P o){ return o && *(P*)((char*)o+0x10); } // Unity nesnesi yok edilmis mi
static int fill(int kind,int amount,int*out){ P mG,mS;
  
  if(!mSet){HMODULE g=GetModuleHandleW(L"GameAssembly.dll"); if(!g||!api(g))return 2;} if(!thread_current())return 3; if(!resolve())return 2; mG=kind?mGet2:mGet; mS=kind?mSet2:mSet;
  P ex=0,m=inst(),k=0; if(!alive(m)){return 1;}
  field_get_value(m,fKingdom,&k); if(!alive(k)){return 1;}
  int ok=0;
  for(int i=0;i<2;i++){
    P p=0,w=0; field_get_value(k,fP[i],&p); if(!alive(p))continue;
    unsigned char loc[8]={0}; field_get_value(p,fLocal,loc); if(!loc[0])continue; // online'da sadece kendi karakterin
    field_get_value(p,fWallet,&w); if(!alive(w))continue;
    P r=runtime_invoke(mG,w,0,&ex); if(ex||!r)continue;
    int c=*(int*)object_unbox(r), v=amount;
    if(c<v){ P arg[1]={&v}; runtime_invoke(mS,w,arg,&ex); if(ex){ex=0;continue;} r=runtime_invoke(mG,w,0,&ex); if(ex||!r){ex=0;continue;} c=*(int*)object_unbox(r); }
    if(!ok)*out=c; ok=1;
  }
  return ok?0:1;
}

// --- binek alanlarinin yeri. Degerleri KingdomTwoCrownsTrainer.exe disaridan okuyup yazar
typedef struct{ DWORD64 inst,inf; int kingdom,p[2],local,mover,mul,steed,sta,tired,ach,arr,sid,comp,boyut; } YER; static YER yer;
static int locate(void){
  if(!mSet){HMODULE g=GetModuleHandleW(L"GameAssembly.dll"); if(!g||!api(g))return 2;} if(!thread_current())return 3; if(!resolve())return 2;
  P img=0; size_t n=0; P*a=domain_get_assemblies(domain_get(),&n);
  for(size_t i=0;i<n;i++){P q=assembly_get_image(a[i]); if(q&&!strcmp(image_get_name(q),"Assembly-CSharp.dll"))img=q;}
  if(!img)return 2;
#undef C
#undef F
#define C(v,n) if(!(v=class_from_name(img,"",n)))return 2;
#define F(v,c,n) if(!(v=class_get_field_from_name(c,n)))return 2;
  C(cMover,"Mover")C(cSteed,"Steed")F(fMover,cPlayer,"<mover>k__BackingField")F(fMul,cMover,"_multiplier")F(fSteed,cPlayer,"_steed")
  F(fSta,cSteed,"<Stamina>k__BackingField")F(fTired,cSteed,"_tiredTimer")F(fInf,cPlayer,"DebugInfiniteStamina")
  char*si=class_get_static_field_data(field_get_parent(fInst)),*sp=class_get_static_field_data(field_get_parent(fInf)); // alan ust sinifta tanimli olabilir
  if(!si||!sp)return 1; // oyun henuz hazir degil
  // basarim listesi: bulunamazsa -1 kalir, digerleri calismaya devam eder
  int ac=-1,ar=-1,si_=-1,co=-1; P cM=class_from_name(img,"","AchievementManager"),cA=class_from_name(img,"","Achievement"),f1=class_get_field_from_name(cManagers,"achievements"),f2=cM?class_get_field_from_name(cM,"achievements"):0,f3=cA?class_get_field_from_name(cA,"steamID"):0,f4=cA?class_get_field_from_name(cA,"<Completed>k__BackingField"):0;
#define O(f) ((int)field_get_offset(f))
  if(f1&&f2&&f3&&f4){ac=O(f1);ar=O(f2);si_=O(f3);co=O(f4);}
  yer=(YER){(DWORD64)(si+O(fInst)),(DWORD64)(sp+O(fInf)),O(fKingdom),{O(fP[0]),O(fP[1])},O(fLocal),O(fMover),O(fMul),O(fSteed),O(fSta),O(fTired),ac,ar,si_,co,sizeof(YER)};
  return 0; }
#undef C
#undef F
static P image(const char*ad){ size_t n=0; P*a=domain_get_assemblies(domain_get(),&n); for(size_t i=0;i<n;i++){P q=assembly_get_image(a[i]); if(q&&!strcmp(image_get_name(q),ad))return q;} return 0; }
static P managers(int*r){ if(!mSet){HMODULE g=GetModuleHandleW(L"GameAssembly.dll"); if(!g||!api(g)){*r=2;return 0;}} if(!thread_current()){*r=3;return 0;} if(!resolve()){*r=2;return 0;} P m=inst(),k=0; if(!alive(m)){*r=1;return 0;} field_get_value(m,fKingdom,&k); if(!alive(k)){*r=1;return 0;} return m; }
#define AT(T,o,k) (*(T*)((char*)(o)+(k)))
// --- Suren insaatlari bitir: oyunun kendi UpdateBuildPoints fonksiyonu son puanla cagrilir (isci son vurusu yapmis gibi)
static P tCB,mFind,mUpd,mAuth; static int oPts,oCur,oSta,oScf;
static int build(int*out){ int r=0; *out=0; if(!managers(&r))return r;
  if(!tCB){ P a=image("Assembly-CSharp.dll"),u=image("UnityEngine.CoreModule.dll"),c,o,n,f[4]; if(!a||!u||!(c=class_from_name(a,"","ConstructionBuildingComponent"))||!(o=class_from_name(u,"UnityEngine","Object"))||!(n=class_from_name(a,"","NetworkBigBoss")))return 2;
    if(!(mFind=class_get_method_from_name(o,"FindObjectsOfType",2))||!(mUpd=class_get_method_from_name(c,"UpdateBuildPoints",1))||!(mAuth=class_get_method_from_name(n,"get_HasWorldAuth",0)))return 2;
    const char*ad[4]={"_buildPoints","_currentBuildPoints","_hasStarted","_scaffolding"}; int*ye[4]={&oPts,&oCur,&oSta,&oScf}; for(int i=0;i<4;i++){ if(!(f[i]=class_get_field_from_name(c,ad[i])))return 2; *ye[i]=(int)field_get_offset(f[i]); }
    if(!(tCB=class_get_type(c)))return 2; }
  P ex=0,b=runtime_invoke(mAuth,0,0,&ex); if(ex||!b)return 1; if(!*(char*)object_unbox(b))return 5; // online'da insaati yalnizca oyunu kuran yonetir
  char hepsi=1; P arg[2]={type_get_object(tCB),&hepsi},l=runtime_invoke(mFind,0,arg,&ex); if(ex||!l)return 1;
  size_t n=AT(size_t,l,0x18); for(size_t i=0;i<n;i++){ P o=AT(P,l,0x20+8*i); if(!alive(o)||!AT(char,o,oSta)||!alive(AT(P,o,oScf)))continue;
    float son=(float)AT(int,o,oPts); if(AT(float,o,oCur)>=son)continue; P v[1]={&son}; ex=0; runtime_invoke(mUpd,o,v,&ex); if(!ex)++*out; }
  return 0; }
// --- Basarimlar. Durum Steam'den sorulur: oyunun kendi "Completed" bilgisi sefer degisince sifirlaniyor.
static signed char dur[64]; // no -> -1 bilinmiyor, 0 yapilmadi, 1 acildi
static P mAc,mDur,fSteam,cSteam; static P yonet;
static P liste(int*r){ P m=managers(r); if(!m)return 0; if((*r=locate()))return 0; if(yer.ach<0){*r=2;return 0;} if(!alive(yonet=AT(P,m,yer.ach))){*r=1;return 0;}
  if(!mAc)for(P c=*(P*)yonet;c&&!mAc;c=class_get_parent(c))mAc=class_get_method_from_name(c,"UnlockAchievement",1);
  if(!mDur){ P a=image("Assembly-CSharp.dll"); if(!a||!(cSteam=class_from_name(a,"","SteamPlatformManager"))||!(fSteam=class_get_field_from_name(cSteam,"Inst"))||!(mDur=class_get_method_from_name(cSteam,"GetAchievementUnlocked",1))){*r=2;return 0;} }
  P l=AT(P,yonet,yer.arr); if(!l||!mAc){*r=2;return 0;} return l; }
static int numara(P o){ P s; if(!alive(o)||!(s=AT(P,o,yer.sid)))return 0; int k=AT(int,s,0x10),v=0; wchar_t*t=&AT(wchar_t,s,0x14); if(k<13||k>14||t[11]!='_')return 0; for(int j=12;j<k;j++)v=v*10+t[j]-'0'; return v; }
static int steam(P o){ P st=0,ex=0,b,arg[1]={o}; if(!class_get_static_field_data(cSteam))return -1; field_static_get_value(fSteam,&st); if(!alive(st))return -1; b=runtime_invoke(mDur,st,arg,&ex); return ex||!b?-1:*(char*)object_unbox(b)!=0; }
static int durum(void){ int r=0,ok=0; memset(dur,-1,sizeof dur); P l=liste(&r); if(!l)return r; size_t n=AT(size_t,l,0x18);
  for(size_t i=0;i<n;i++){ P o=AT(P,l,0x20+8*i); int v=numara(o); if(v>0&&v<64){dur[v]=(signed char)steam(o); ok|=dur[v]>=0;} } return ok?0:7; }
// Oyunun kendi UnlockAchievement fonksiyonu; kayit dosyasina dokunmaz. no: ACHIEVEMENT_no
static int unlock(int no){ int r=0; P l=liste(&r); if(!l)return r; size_t n=AT(size_t,l,0x18);
  for(size_t i=0;i<n;i++){ P o=AT(P,l,0x20+8*i); if(numara(o)!=no)continue; r=steam(o); if(r)return r<0?7:0; P arg[1]={o},ex=0; runtime_invoke(mAc,yonet,arg,&ex); return !ex&&steam(o)==1?0:6; }
  return 6; }
// Yonetici nesnesini sadece bellekten oku: oyun kapanirken kod calistirmak cokmeye yol aciyordu
static P inst(void){ P v=0; if(!class_get_static_field_data(cInst))return 0; field_static_get_value(fInst,&v); return v; }
// Koruma: bu parca hata verirse oyunu cokertme, bir daha hicbir seye dokunma
static int dead; static volatile int armed; static DWORD who; static void*jb[5]; static __attribute__((aligned(16))) char stk[8192];
static void __attribute__((noreturn,noinline)) back(void){ __builtin_longjmp(jb,1); }
static LONG CALLBACK veh(EXCEPTION_POINTERS*e){ DWORD c=e->ExceptionRecord->ExceptionCode;
  if(!armed||GetCurrentThreadId()!=who||(c!=EXCEPTION_ACCESS_VIOLATION&&c!=EXCEPTION_ILLEGAL_INSTRUCTION&&c!=EXCEPTION_PRIV_INSTRUCTION&&c!=EXCEPTION_BREAKPOINT))return EXCEPTION_CONTINUE_SEARCH;
  armed=0; dead=1; e->ContextRecord->Rip=(DWORD64)back; e->ContextRecord->Rsp=(DWORD64)(stk+sizeof stk-72)&~15ull; e->ContextRecord->Rsp-=8; return EXCEPTION_CONTINUE_EXECUTION; }
static int __attribute__((noinline)) guarded(int ridef,int a,int b,int*out){
  static int r; static P h; if(dead)return 4; who=GetCurrentThreadId(); h=AddVectoredExceptionHandler(1,veh); if(!h)return 4;
  if(__builtin_setjmp(jb)==0){ armed=1; r=ridef==1?locate():ridef==2?build(out):ridef==3?unlock(a):ridef==4?durum():fill(a,b,out); armed=0; } else r=4;
  RemoveVectoredExceptionHandler(h); return r; }
static UINT ms,mr,mt,mb,ma,md;
__declspec(dllexport) LRESULT CALLBACK AltinHook(int n,WPARAM w,LPARAM l){
  MSG*m=(MSG*)l; if(!ms){ms=RegisterWindowMessageW(L"K2C_AltinDoldur");mr=RegisterWindowMessageW(L"K2C_AltinSonuc");mt=RegisterWindowMessageW(L"K2C_Binek");mb=RegisterWindowMessageW(L"K2C_Insaat");ma=RegisterWindowMessageW(L"K2C_Basarim");md=RegisterWindowMessageW(L"K2C_Durum");}
  if(n==HC_ACTION&&w==PM_REMOVE&&m->message==ms){ int c=0,k=HIWORD(m->wParam),r=guarded(0,k,LOWORD(m->wParam),&c); PostMessageW((HWND)m->lParam,mr,MAKEWPARAM(r,k),c); m->message=WM_NULL; }
  if(n==HC_ACTION&&w==PM_REMOVE&&m->message==mt){ int r=guarded(1,0,0,0); PostMessageW((HWND)m->lParam,mr,MAKEWPARAM(10+r,0),(LPARAM)&yer); m->message=WM_NULL; }
  if(n==HC_ACTION&&w==PM_REMOVE&&m->message==mb){ int c=0,r=guarded(2,0,0,&c); PostMessageW((HWND)m->lParam,mr,MAKEWPARAM(30+r,0),c); m->message=WM_NULL; }
  if(n==HC_ACTION&&w==PM_REMOVE&&m->message==ma){ int k=(int)m->wParam,r=guarded(3,k,0,0); PostMessageW((HWND)m->lParam,mr,MAKEWPARAM(50+r,k),0); m->message=WM_NULL; }
  if(n==HC_ACTION&&w==PM_REMOVE&&m->message==md){ int r=guarded(4,0,0,0); PostMessageW((HWND)m->lParam,mr,MAKEWPARAM(70+r,0),(LPARAM)dur); m->message=WM_NULL; }
  return CallNextHookEx(0,n,w,l); }
BOOL WINAPI DllMain(HINSTANCE i,DWORD r,P x){ return TRUE; }
