#define W __stdcall
#define I __declspec(dllimport)
typedef void*P; typedef unsigned U;
I P W GetModuleHandleA(const char*); I U W GetModuleFileNameA(P,char*,U); I int W SetCurrentDirectoryA(const char*);
I P W LoadLibraryExA(const char*,P,U); I P W GetProcAddress(P,const char*); I void W ExitProcess(U); I char* W GetCommandLineA(void);
I int W MessageBoxA(P,const char*,const char*,U);
struct info{int ver,size;P cb,arg;char*tmp;int where;};
typedef int (W*PM)(P,P,char*,int,struct info*);
void W start(void){
  static char dir[300],dll[340]; static struct info in; P inst=GetModuleHandleA(0);
  U n=GetModuleFileNameA(inst,dir,260); while(n&&dir[n-1]!='\\')n--; dir[n]=0;
  SetCurrentDirectoryA(dir);
  U i; for(i=0;i<n;i++)dll[i]=dir[i];
  const char*s="Xtras\\Proj.dll"; while((dll[i++]=*s++)); 
  P h=LoadLibraryExA(dll,0,8); PM f=h?(PM)GetProcAddress(h,"ProjectorMain"):0;
  if(!f){MessageBoxA(0,"Could not load Xtras\\Proj.dll","Kaptein Sabeltann",16);ExitProcess(1);}
  char*c=GetCommandLineA(); int q=0; while(*c&&(q||*c>' ')){if(*c=='"')q=!q;c++;} while(*c&&*c<=' ')c++;
  in.ver=1;in.size=0x18;in.where=3;
  ExitProcess(f(inst,0,c,1,&in));
}
