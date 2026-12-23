// Oyunun icinde calisan kisim: sadece istenince keseyi doldurur
#include <windows.h>
#include <string.h>
typedef void *P;
// --- il2cpp ---
#define A(r,n,...) static r(*n)(__VA_ARGS__);
A(P,domain_get,void) A(P*,domain_get_assemblies,P,size_t*) A(P,assembly_get_image,P) A(const char*,image_get_name,P)
A(P,class_from_name,P,const char*,const char*) A(P,class_get_parent,P) A(P,class_get_method_from_name,P,const char*,int)
A(P,class_get_field_from_name,P,const char*) A(void,field_get_value,P,P,P) A(void,field_set_value,P,P,P) A(void,field_static_set_value,P,P) A(void,field_static_get_value,P,P) A(P,class_get_static_field_data,P) A(P,runtime_invoke,P,P,P*,P*) A(P,object_unbox,P) A(P,thread_current,void)
static int api(HMODULE g){
#define G(n) if(!(n=(P)GetProcAddress(g,"il2cpp_" #n))){return 0;}
  G(domain_get)G(domain_get_assemblies)G(assembly_get_image)G(image_get_name)G(class_from_name)G(class_get_parent)G(class_get_method_from_name)
  G(class_get_field_from_name)G(field_get_value)G(field_set_value)G(field_static_set_value)G(field_static_get_value)G(class_get_static_field_data)G(runtime_invoke)G(object_unbox)G(thread_current) return 1; }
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
static P inst(void); static int alive(P o){ return o && *(P*)((char*)o+0x10); } // Unity nesnesi yok edilmis mi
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

// --- binek: hiz carpani ve enerji. Altin/elmastan bagimsiz, alan yoksa sadece bu kisim calismaz
static int resolve2(void){ static int r; if(r)return r>0; P img=0; size_t n=0; P*a=domain_get_assemblies(domain_get(),&n);
  for(size_t i=0;i<n;i++){P q=assembly_get_image(a[i]); if(q&&!strcmp(image_get_name(q),"Assembly-CSharp.dll"))img=q;}
  r=-1; if(!img)return 0;
  C(cMover,"Mover")C(cSteed,"Steed")F(fMover,cPlayer,"<mover>k__BackingField")F(fMul,cMover,"_multiplier")F(fSteed,cPlayer,"_steed")
  F(fSta,cSteed,"<Stamina>k__BackingField")F(fTired,cSteed,"_tiredTimer")F(fInf,cPlayer,"DebugInfiniteStamina") r=1; return 1; }
static struct{P mv;float base,last;} sp[2]; static int infOn;
static int ride(int pct,int sta){
  if(!mSet){HMODULE g=GetModuleHandleW(L"GameAssembly.dll"); if(!g||!api(g))return 2;} if(!thread_current())return 3; if(!resolve()||!resolve2())return 2;
  P ex=0,m=inst(),k=0; if(!alive(m))return 1; field_get_value(m,fKingdom,&k); if(!alive(k))return 1;
  int ok=0;
  for(int i=0;i<2;i++){ P p=0,v=0,s=0; field_get_value(k,fP[i],&p); if(!alive(p)){sp[i].mv=0;continue;}
    unsigned char loc[8]={0}; field_get_value(p,fLocal,loc); if(!loc[0])continue; ok=1;
    field_get_value(p,fMover,&v);
    if(alive(v)&&(pct!=100||sp[i].mv==v)){ float c=1; field_get_value(v,fMul,&c); // oyun carpani degistirdiyse (orman, takviye) yeni taban odur
      if(sp[i].mv!=v||c!=sp[i].last)sp[i].base=c; float w=sp[i].base*pct/100.f; if(w!=c)field_set_value(v,fMul,&w); sp[i].mv=pct==100?0:v; sp[i].last=w; }
    field_get_value(p,fSteed,&s);
    if(sta&&alive(s)){ float c=1,o=1,z=0; field_get_value(s,fSta,&c); if(c<1)field_set_value(s,fSta,&o); field_get_value(s,fTired,&c); if(c>0)field_set_value(s,fTired,&z); }
  }
  if(ok&&sta!=infOn){ unsigned char b[8]={(unsigned char)sta}; field_static_set_value(fInf,b); infOn=sta; }
  return ok?0:1;
}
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
  if(__builtin_setjmp(jb)==0){ armed=1; r=ridef?ride(a,b):fill(a,b,out); armed=0; } else r=4;
  RemoveVectoredExceptionHandler(h); return r; }
static UINT ms,mr,mt;
__declspec(dllexport) LRESULT CALLBACK AltinHook(int n,WPARAM w,LPARAM l){
  MSG*m=(MSG*)l; if(!ms){ms=RegisterWindowMessageW(L"K2C_AltinDoldur");mr=RegisterWindowMessageW(L"K2C_AltinSonuc");mt=RegisterWindowMessageW(L"K2C_Binek");}
  if(n==HC_ACTION&&w==PM_REMOVE&&m->message==ms){ int c=0,k=HIWORD(m->wParam),r=guarded(0,k,LOWORD(m->wParam),&c); PostMessageW((HWND)m->lParam,mr,MAKEWPARAM(r,k),c); m->message=WM_NULL; }
  if(n==HC_ACTION&&w==PM_REMOVE&&m->message==mt){ int r=guarded(1,LOWORD(m->wParam),HIWORD(m->wParam),0); PostMessageW((HWND)m->lParam,mr,MAKEWPARAM(10+r,0),m->wParam); m->message=WM_NULL; }
  return CallNextHookEx(0,n,w,l); }
BOOL WINAPI DllMain(HINSTANCE i,DWORD r,P x){ return TRUE; }
