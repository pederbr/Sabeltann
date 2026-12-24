/* Launcher for Kaptein Sabeltann. Starts the game's own Director engine (Xtras\Proj.dll).
   Options come from %APPDATA%\Sabeltann2\options.ini. The game talks to Windows through
   Iml32.dll, so the launcher answers some of its questions itself:
   - each game key can be given other keys on the keyboard
   - full screen is only a borderless window as big as the desktop. To play in a window, the launcher tells the
     game that the desktop is as big as the chosen window, and gives the window a title bar.
   The game gets a menu bar with settings. In full screen it appears when the mouse is at the top of the screen. */
#define W __stdcall
#define I __declspec(dllimport)
typedef void*P; typedef unsigned U; typedef unsigned char B;
I P W GetModuleHandleA(const char*); I U W GetModuleFileNameA(P,char*,U); I int W SetCurrentDirectoryA(const char*);
I P W LoadLibraryExA(const char*,P,U); I P W GetProcAddress(P,const char*); I void W ExitProcess(U); I char* W GetCommandLineA(void);
I U W GetEnvironmentVariableA(const char*,char*,U); I int W CreateDirectoryA(const char*,P); I P W CreateFileA(const char*,U,U,P,U,U,P);
I int W WriteFile(P,const void*,U,U*,P); I int W CloseHandle(P); I U W GetPrivateProfileIntA(const char*,const char*,int,const char*); I U W GetPrivateProfileStringA(const char*,const char*,const char*,char*,U,const char*);
I int W VirtualProtect(P,U,U,U*); I int W lstrcmpiA(const char*,const char*); I int W lstrlenA(const char*);
typedef struct{int l,t,r,b;}RC;
I int W GetSystemMetrics(int); I int W CallWindowProcA(P,P,U,U,int); I int W MoveWindow(P,int,int,int,int,int); I int W SetWindowLongA(P,int,int); I int W GetWindowLongA(P,int);
I int W AdjustWindowRectEx(RC*,U,int,U); I int W SystemParametersInfoA(U,U,P,U);
I int W WritePrivateProfileStringA(const char*,const char*,const char*,const char*);
typedef struct{U style;P proc;int a,b;P inst,icon,cur,bg;const char*menu,*name;}WC;
typedef struct{P h;U m,w;int l;U t;int x,y;}MSG;
typedef struct{P dc;int erase;RC rc;int a,b;B c[32];}PS;
I U W RegisterClassA(WC*); I P W CreateWindowExA(U,const char*,const char*,U,int,int,int,int,P,P,P,P); I int W DefWindowProcA(P,U,U,int);
I int W GetMessageA(MSG*,P,U,U); I int W TranslateMessage(MSG*); I int W DispatchMessageA(MSG*); I void W PostQuitMessage(int);
I int W DestroyWindow(P); I int W EnableWindow(P,int); I int W SetForegroundWindow(P); I int W ShowWindow(P,int); I int W InvalidateRect(P,RC*,int);
I P W BeginPaint(P,PS*); I int W EndPaint(P,PS*); I int W FillRect(P,RC*,P); I int W DrawTextA(P,const char*,int,RC*,U); I P W LoadCursorA(P,int);
I P W CreateMenu(void); I P W CreatePopupMenu(void); I int W AppendMenuA(P,U,U,const char*); I int W SetMenu(P,P); I P W GetMenu(P); I int W DestroyMenu(P);
I U W MapVirtualKeyA(U,U); I int W SetSysColors(int,const int*,const U*);
I U W WinExec(const char*,U); I U W GetTickCount(void); I U W GetCurrentProcessId(void); I U W GetCurrentThreadId(void); I P W OpenProcess(U,int,U); I U W WaitForSingleObject(P,U);
I int W GetCursorPos(int*); I int W GetWindowRect(P,RC*); I P W GetForegroundWindow(void); I U W GetWindowThreadProcessId(P,U*); I U W SetTimer(P,U,U,P);
I int W ShowCursor(int); I int W SetWindowPos(P,P,int,int,int,int,U); I int W IsWindow(P); I int W FrameRect(P,RC*,P); I P W LoadIconA(P,int);
I P W CreateSolidBrush(U); I P W CreatePen(int,int,U); I P W CreateFontA(int,int,int,int,int,U,U,U,U,U,U,U,U,const char*); I P W SelectObject(P,P); I int W DeleteObject(P);
I U W SetTextColor(P,U); I int W SetBkMode(P,int); I P W CreateCompatibleDC(P); I P W CreateCompatibleBitmap(P,int,int); I int W DeleteDC(P);
I int W BitBlt(P,int,int,int,int,P,int,int,U); I int W RoundRect(P,int,int,int,int,int,int);
I int W MessageBoxA(P,const char*,const char*,U); I short W GetAsyncKeyState(int);
void*memset(void*d,int c,U n){volatile B*p=d; while(n--)*p++=c; return d;}
void*memcpy(void*d,const void*s,U n){volatile B*p=d; const B*q=s; while(n--)*p++=*q++; return d;}
struct info{int ver,size;P cb,arg;char*tmp;int where;};
typedef int (W*PM)(P,P,char*,int,struct info*);

static const char TEXT[]=
"; Settings for Kaptein Sabeltann. The game's menu changes this file. You can also edit it yourself.\r\n"
"\r\n"
"[display]\r\n"
"; yes = play in a window, no = full screen\r\n"
"window=no\r\n"
"; Size of the window, width x height.\r\n"
"size=1280x800\r\n"
"\r\n"
"[controls]\r\n"
"; Put a comma between keys to use more than one.\r\n"
"; Letters and digits are written as they are. Other keys: Up, Down, Left, Right, Space, Shift, Ctrl, Alt,\r\n"
"; Enter, Tab, Backspace, Insert, Delete, Home, End, PageUp, PageDown, Num0 to Num9, F1 to F12,\r\n"
"; RightMouse, MiddleMouse\r\n"
"; Menus always use the arrow keys, Enter and Space.\r\n"
"forward=Up, W\r\n"
"back=Down, S\r\n"
"left=Left, A\r\n"
"right=Right, D\r\n"
"action=Space\r\n"
"; Switches between the items you carry\r\n"
"item=Shift\r\n";

struct K{const char*n;B v;};
static const struct K KEYS[]={{"up",0x26},{"down",0x28},{"left",0x25},{"right",0x27},{"space",0x20},{"shift",0x10},{"ctrl",0x11},{"alt",0x12},
 {"enter",13},{"tab",9},{"backspace",8},{"insert",0x2d},{"delete",0x2e},{"home",0x24},{"end",0x23},{"pageup",0x21},{"pagedown",0x22},{"rightmouse",2},{"middlemouse",4}};
#define NG 6                      /* the first six are the keys the game uses, for: */
static const char*const WHAT[NG]={"forward","back","left","right","action","item"};
static B bind[NG][9]; static int window,ww,wh;
static char ini[340]; static int setwin,setw,seth;   /* the settings file, and the display settings in it */
#define STYLE 0x00ca0000          /* title bar, close and minimise */
#define NOSIZE 0x00050000         /* no drag edges or maximise: the engine crashes when its size changes */

static B vk(const char*s){
  U i,n=0,d=0; while(s[n])n++;
  if(n==1){char c=s[0]; if(c>='a'&&c<='z')c-=32; return (c>='A'&&c<='Z')||(c>='0'&&c<='9')?c:0;}
  for(i=0;i<sizeof KEYS/sizeof*KEYS;i++)if(!lstrcmpiA(s,KEYS[i].n))return KEYS[i].v;
  if((s[0]|32)=='f'&&n<4){for(i=1;i<n;i++){if(s[i]<'0'||s[i]>'9')return 0;d=d*10+s[i]-'0';} return d>=1&&d<=12?0x6f+d:0;}
  if(n==3&&s[0]=='#'){for(i=1;i<3;i++){char c=s[i]|32; d=d*16+(c>='a'?c-'a'+10:c-'0');} return d<255?d:0;}
  if(n==4&&(s[0]|32)=='n'&&(s[1]|32)=='u'&&(s[2]|32)=='m'&&s[3]>='0'&&s[3]<='9')return 0x60+s[3]-'0';
  return 0;
}
static short W key(int v){
  int g,i; short r=0;
  for(g=0;g<NG;g++)if(KEYS[g].v==v){for(i=0;bind[g][i];i++)r|=GetAsyncKeyState(bind[g][i]); return r;}
  return GetAsyncKeyState(v);
}
static int W metrics(int i){ return i==0?ww:i==1?wh:GetSystemMetrics(i); }
static P oldproc; static int ready;
/* ---- Settings window and menu bar ---- */
static const short SIZES[4][2]={{1024,640},{1280,800},{1440,900},{1600,1000}};
static const char*const SIZENAME[4]={"1024 x 640","1280 x 800","1440 x 900","1600 x 1000"};
static const char*const LABEL[NG]={"Walk forward","Walk back","Turn left","Turn right","Action","Switch item"};
static const B WASD[NG][2]={{0x26,'W'},{0x28,'S'},{0x25,'A'},{0x27,'D'},{0x20,0},{0x10,0}};
enum{FULL=1,WIN,SIZE0,BOX0=10,RESET=30,CANCEL,SAVE,LAST};
#define CW 620
#define CH 560
static struct{B b[NG][9]; int win,w,h,cap,open; const char*msg;} ui;
static P uiwin,game,bar;

static int put(char*o,const char*s){int n=0; while((o[n]=s[n]))n++; return n;}
static int number(char*o,U v){char t[12]; int n=0,k=0; do t[n++]='0'+v%10; while(v/=10); while(n)o[k++]=t[--n]; o[k]=0; return k;}
/* The name of a key, for the file or for people */
static int keyname(B v,char*o,int people){
  U i; const char*H="0123456789abcdef"; o[1]=0;
  if((v>='A'&&v<='Z')||(v>='0'&&v<='9')){o[0]=v;return 1;}
  for(i=0;i<sizeof KEYS/sizeof*KEYS;i++)if(KEYS[i].v==v){int n=put(o,KEYS[i].n); o[0]-=32; return n;}
  if(v>=0x60&&v<=0x69){put(o,"Num0");o[3]+=v-0x60;return 4;}
  if(v>=0x70&&v<=0x7b){o[0]='F';return 1+number(o+1,v-0x6f);}
  if(people&&(i=MapVirtualKeyA(v,2)&0xff)>32){o[0]=i;return 1;}
  o[0]='#';o[1]=H[v>>4];o[2]=H[v&15];o[3]=0;return 3;
}
static int place(int id,RC*r){
  int x,y,w=130,h=30;
  if(id==FULL){x=150;y=86;} else if(id==WIN){x=290;y=86;}
  else if(id>=SIZE0&&id<SIZE0+4){x=150+110*(id-SIZE0);y=126;w=102;}
  else if(id>=BOX0&&id<BOX0+2*NG){x=290+150*((id-BOX0)&1);y=214+38*((id-BOX0)/2);w=140;}
  else if(id==RESET){x=30;y=504;w=170;h=34;} else if(id==CANCEL){x=350;y=504;w=110;h=34;} else if(id==SAVE){x=470;y=504;w=120;h=34;}
  else return 0;
  r->l=x;r->t=y;r->r=x+w;r->b=y+h; return 1;
}
static void text(P dc,const char*s,int x,int y,int w,int h,U color,U how){ RC r={x,y,x+w,y+h}; SetTextColor(dc,color); DrawTextA(dc,s,-1,&r,how|0x24|0x800); }
#define RGB(r,g,b) ((r)|(g)<<8|(b)<<16)
#define GOLD RGB(236,200,112)
#define PALE RGB(236,228,204)
#define DIM RGB(140,136,112)
static void paint(P h){
  PS ps; P sc=BeginPaint(h,&ps),dc=CreateCompatibleDC(sc),bm=CreateCompatibleBitmap(sc,CW,CH); RC all={0,0,CW,CH},r; char s[80]; int id,g;
  P oldb=SelectObject(dc,bm),bg=CreateSolidBrush(RGB(27,30,22)),box=CreateSolidBrush(RGB(50,53,38)),gold=CreateSolidBrush(GOLD),line=CreatePen(0,1,RGB(96,92,62)),lit=CreatePen(0,2,GOLD);
  P big=CreateFontA(-28,0,0,0,700,0,0,0,1,0,0,5,0,"Georgia"),small=CreateFontA(-15,0,0,0,400,0,0,0,1,0,0,5,0,"Segoe UI"),bold=CreateFontA(-15,0,0,0,700,0,0,0,1,0,0,5,0,"Segoe UI");
  P oldf=SelectObject(dc,big),oldp=SelectObject(dc,line),oldbr=SelectObject(dc,box);
  FillRect(dc,&all,bg); SetBkMode(dc,1);
  text(dc,"Settings",30,20,400,40,GOLD,0);
  SelectObject(dc,bold); text(dc,"Display",30,86,110,30,GOLD,0); text(dc,"Window size",30,126,110,30,ui.win?GOLD:DIM,0);
  text(dc,"Controls",30,180,200,28,GOLD,0); SelectObject(dc,small);
  text(dc,"Key",290,180,140,28,DIM,1); text(dc,"Other key",440,180,140,28,DIM,1);
  for(g=0;g<NG;g++)text(dc,LABEL[g],30,214+38*g,240,30,PALE,0);
  for(id=1;id<LAST;id++){ if(!place(id,&r))continue;
    int on=id==FULL?!ui.win:id==WIN?ui.win:id==SAVE, off=0; const char*c=s; s[0]=0;
    if(id==FULL)c="Full screen"; else if(id==WIN)c="Window"; else if(id==RESET)c="WASD + arrow keys"; else if(id==CANCEL)c="Cancel"; else if(id==SAVE)c="Save";
    else if(id<BOX0){int k=id-SIZE0; c=SIZENAME[k]; off=!ui.win; on=ui.win&&ui.w==SIZES[k][0]&&ui.h==SIZES[k][1];}
    else {B v=ui.b[(id-BOX0)/2][(id-BOX0)&1]; if(ui.cap==id)c="Press a key"; else if(v)keyname(v,s,1); else{c="+";off=1;}}
    SelectObject(dc,on?gold:box); SelectObject(dc,ui.cap==id?lit:line); RoundRect(dc,r.l,r.t,r.r,r.b,10,10);
    SelectObject(dc,on?bold:small); text(dc,c,r.l,r.t,r.r-r.l,r.b-r.t,on?RGB(27,30,22):ui.cap==id?GOLD:off?DIM:PALE,1); }
  FrameRect(dc,&all,gold);
  SelectObject(dc,small);
  text(dc,ui.cap?"Press the new key.   Esc = keep the old one   Delete = remove":ui.msg,30,452,560,36,ui.cap?GOLD:DIM,0);
  BitBlt(sc,0,0,CW,CH,dc,0,0,0xcc0020);
  SelectObject(dc,oldb);SelectObject(dc,oldf);SelectObject(dc,oldp);SelectObject(dc,oldbr);
  DeleteObject(bm);DeleteObject(bg);DeleteObject(box);DeleteObject(gold);DeleteObject(line);DeleteObject(lit);DeleteObject(big);DeleteObject(small);DeleteObject(bold);
  DeleteDC(dc); EndPaint(h,&ps);
}
static const char HINT[]="Click a key to change it. Menus always use the arrow keys, Enter and Space.";
static void preset(int arrows){ int g,i; for(g=0;g<NG;g++)for(i=0;i<9;i++)ui.b[g][i]=i<2&&!(i&&arrows)?WASD[g][i]:0; }
static void capture(B v){                       /* v was pressed for the box ui.cap */
  int g=(ui.cap-BOX0)/2,k=(ui.cap-BOX0)&1,a,i; B*me=&ui.b[g][k],old=*me; ui.cap=0; ui.msg=HINT;
  if(v==0x1b||v==old)return;
  if(v==0x2e){ if(!ui.b[g][1]){if(old)ui.msg="Each control needs at least one key.";return;} for(i=k;i<8;i++)ui.b[g][i]=ui.b[g][i+1]; return; }
  if(v==0x5b||v==0x5c||v==0x14||v==0x90||v==1){ui.msg="That key can't be used in the game.";return;}
  for(a=0;a<NG;a++)for(i=0;i<8;i++)if(ui.b[a][i]==v){            /* already used: swap the two */
    if(old)ui.b[a][i]=old;
    else if(a==g)return;
    else if(!ui.b[a][1]){ui.msg="That key is already used, and that control has no other key.";return;}
    else for(;i<8;i++)ui.b[a][i]=ui.b[a][i+1];
    ui.msg="That key was already used, so the other control changed too."; *me=v; return; }
  *me=v;
}
static void load(void){ int g,i; for(g=0;g<NG;g++)for(i=0;i<9;i++)ui.b[g][i]=bind[g][i]; ui.win=setwin;ui.w=setw;ui.h=seth;ui.cap=0;ui.msg=HINT; }
/* Saves the settings. Keys change at once. Returns 1 if the display setting is new; it is used at the next start. */
static int save(void){
  char s[160]; int g,i,n,ok=1,again=ui.win!=setwin||(ui.win&&(ui.w!=setw||ui.h!=seth));
  for(g=0;g<NG;g++){ for(n=i=0;i<8&&ui.b[g][i];i++){if(i)n+=put(s+n,", "); n+=keyname(ui.b[g][i],s+n,0);} ok&=WritePrivateProfileStringA("controls",WHAT[g],s,ini)!=0;
    for(i=0;i<9;i++)bind[g][i]=ui.b[g][i]; }
  ok&=WritePrivateProfileStringA("display","window",ui.win?"yes":"no",ini)!=0;
  n=number(s,ui.w); s[n++]='x'; number(s+n,ui.h); ok&=WritePrivateProfileStringA("display","size",s,ini)!=0;
  setwin=ui.win;setw=ui.w;seth=ui.h;
  if(!ok)MessageBoxA(uiwin,"The settings could not be saved.","Kaptein Sabeltann",48);
  return again;
}
static int W uiproc(P h,U m,U w,int l){
  RC r; int id,x=(short)l,y=l>>16;
  switch(m){
  case 0x0f: paint(h); return 0;
  case 0x14: return 1;
  case 0x201: case 0x203:
    if(ui.cap){ui.cap=0;}
    for(id=1;id<LAST;id++)if(place(id,&r)&&x>=r.l&&x<r.r&&y>=r.t&&y<r.b){
      if(id==FULL)ui.win=0; else if(id==WIN)ui.win=1;
      else if(id<BOX0){ui.win=1;ui.w=SIZES[id-SIZE0][0];ui.h=SIZES[id-SIZE0][1];}
      else if(id==RESET)preset(0); else if(id==CANCEL)ui.open=0; else if(id==SAVE)ui.open=2;
      else {ui.cap=id; if((id-BOX0)&1&&!ui.b[(id-BOX0)/2][0])ui.cap--;}
      break; }
    InvalidateRect(h,0,0); return 0;
  case 0x204: case 0x207: if(ui.cap){capture(m==0x204?2:4);InvalidateRect(h,0,0);} return 0;
  case 0x100: case 0x104:
    if(ui.cap)capture(w); else if(w==0x1b)ui.open=0; else if(w==13)ui.open=2;
    InvalidateRect(h,0,0); return 0;
  case 0x101: case 0x105: case 0x102: case 0x106: return 0;
  case 0x112: if((w&0xfff0)==0xf100)return 0; break;
  case 0x10: ui.open=0; return 0;
  }
  return DefWindowProcA(h,m,w,l);
}
/* The game can hide the mouse pointer. cursor(0) shows it and returns how to hide it again. */
static int cursor(int undo){ int n=0; if(undo){while(undo--)ShowCursor(0);return 0;} do n++; while(ShowCursor(1)<0); return n; }
static int settings(P owner){                   /* returns 1 if the display setting is new */
  static int made; MSG g; RC d={0,0,0,0}; P inst=GetModuleHandleA(0); int again=0,q=0,shown;
  if(uiwin){SetForegroundWindow(uiwin);return 0;}
  if(!made){WC c={0,uiproc,0,0,inst,0,LoadCursorA(0,32512),0,0,"SabeltannSettings"}; RegisterClassA(&c); made=1;}
  load(); ui.open=1;
  GetWindowRect(owner,&d);
  uiwin=CreateWindowExA(0,"SabeltannSettings","Kaptein Sabeltann",0x80000000,(d.l+d.r-CW)/2,(d.t+d.b-CH)/2,CW,CH,owner,0,inst,0);
  if(!uiwin)return 0;
  EnableWindow(owner,0); shown=cursor(0);
  ShowWindow(uiwin,5); SetForegroundWindow(uiwin);
  while(ui.open==1){ if(GetMessageA(&g,0,0,0)<=0){q=1;break;} TranslateMessage(&g); DispatchMessageA(&g); }
  if(ui.open==2&&!q)again=save();
  cursor(shown); EnableWindow(owner,1);
  DestroyWindow(uiwin); uiwin=0; SetForegroundWindow(owner);
  if(q)PostQuitMessage(0);
  return again;
}
enum{M_SET=100,M_QUIT,M_FULL,M_WASD,M_ARROWS,M_SIZE=110};
static int same(int arrows){ int g,i; for(g=0;g<NG;g++)for(i=0;i<3;i++)if(bind[g][i]!=(i<2&&!(i&&arrows)?WASD[g][i]:0))return 0; return 1; }
static void menu(P h){
  P bar=CreateMenu(),a=CreatePopupMenu(),b=CreatePopupMenu(),c=CreatePopupMenu(),old=GetMenu(h); int i;
  AppendMenuA(a,0,M_SET,"Settings..."); AppendMenuA(a,0x800,0,0); AppendMenuA(a,0,M_QUIT,"Quit");
  AppendMenuA(b,setwin?0:8,M_FULL,"Full screen"); AppendMenuA(b,0x800,0,0);
  for(i=0;i<4;i++)AppendMenuA(b,setwin&&setw==SIZES[i][0]&&seth==SIZES[i][1]?8:0,M_SIZE+i,SIZENAME[i]);
  AppendMenuA(c,same(0)?8:0,M_WASD,"WASD and arrow keys"); AppendMenuA(c,same(1)?8:0,M_ARROWS,"Arrow keys only"); AppendMenuA(c,0x800,0,0); AppendMenuA(c,0,M_SET,"Change keys...");
  AppendMenuA(bar,0x10,(U)a,"Game"); AppendMenuA(bar,0x10,(U)b,"View"); AppendMenuA(bar,0x10,(U)c,"Controls");
  SetMenu(h,bar); if(old)DestroyMenu(old);
}
/* Wine draws menus like Windows 95. Give them this game's colours and a readable font. Only for this Wine bottle. */
static void style(void){
  static const int what[]={4,30,7,13,29,14}; static const U color[]={RGB(27,30,22),RGB(27,30,22),PALE,RGB(236,200,112),RGB(236,200,112),RGB(27,30,22)};
  static union{B b[340]; int i[85];} m; int k;
  if(!GetProcAddress(GetModuleHandleA("ntdll.dll"),"wine_get_version"))return;
  SetSysColors(6,what,color); m.i[0]=340;
  if(!SystemParametersInfoA(0x29,340,&m,0))return;
  m.i[39]=26;                                                     /* menu height */
  for(k=160;k<=280;k+=120){m.i[k/4]=-15;m.i[k/4+4]=400;put((char*)m.b+k+28,"Segoe UI");}   /* menu and message fonts */
  SystemParametersInfoA(0x2a,340,&m,0);
}
static int quit(P h){ return MessageBoxA(h,"Do you want to quit?\n\nAnything since the last save will be lost.","Kaptein Sabeltann",0x24)==6; }
/* The game can't change its display while it runs. The Mac app starts it again when it exits with 77. */
static void restart(void){
  static char exe[330]; U n;
  if(GetEnvironmentVariableA("SABELTANN_RESTART",exe,9))ExitProcess(77);
  n=GetModuleFileNameA(0,exe+1,290); exe[0]='"'; n+=1; n+=put(exe+n,"\" restart "); number(exe+n,GetCurrentProcessId());
  WinExec(exe,1); ExitProcess(0);
}
static void command(P h,U id){                  /* h is the window with the menu bar */
  int again=0;
  if(id==M_QUIT){if(quit(game))ExitProcess(0);return;}
  if(id==M_SET)again=settings(game);
  else { load();
    if(id==M_FULL)ui.win=0; else if(id==M_WASD)preset(0); else if(id==M_ARROWS)preset(1);
    else if(id>=M_SIZE&&id<M_SIZE+4){ui.win=1;ui.w=SIZES[id-M_SIZE][0];ui.h=SIZES[id-M_SIZE][1];}
    again=save(); }
  menu(h);
  if(again&&MessageBoxA(game,"The new display setting is saved. The game must restart to use it.\n\nRestart now? Anything since the last save will be lost.","Kaptein Sabeltann",0x24)==6)restart();
}
/* Full screen: a menu bar over the top of the game, shown when the mouse is there and for a moment at the start */
static int barshown,tracking; static U until;
static int W barproc(P h,U m,U w,int l){
  if(m==0x111&&!l&&w>=100&&w<200){command(h,w);return 0;}
  if(m==0x211)tracking=1; if(m==0x212)tracking=0;
  if(m==0x21)return 3;                          /* a click here must not pause the game */
  if(m==0x10)return 0;
  return DefWindowProcA(h,m,w,l);
}
static void W tick(P a,U b,U c,U d){
  int p[2],want,in,sw=GetSystemMetrics(0),front;   /* full screen is always the main screen, from 0,0 */
  if(tracking||uiwin||!IsWindow(game)||!GetCursorPos(p))return;
  front=GetWindowThreadProcessId(GetForegroundWindow(),0)==GetCurrentThreadId();
#ifdef TEST
  p[0]=GetPrivateProfileIntA("t","x",500,"C:\\cur.ini");p[1]=GetPrivateProfileIntA("t","y",500,"C:\\cur.ini");
  front=1;
#endif
  in=p[0]>=0&&p[0]<sw&&p[1]>=0;
  want=front&&((int)(until-GetTickCount())>0||(in&&p[1]<(barshown?48:4)));
  if(want==!!barshown)return;
  if(want){
    if(!bar){ WC k={0,barproc,0,0,GetModuleHandleA(0),0,LoadCursorA(0,32512),0,0,"SabeltannMenu"}; RegisterClassA(&k);
      bar=CreateWindowExA(0x08000088,"SabeltannMenu","",0x80000000,0,0,10,10,game,0,k.inst,0); menu(bar); }
    RC s={0,0,sw,0}; AdjustWindowRectEx(&s,0x80000000,1,0);
    SetWindowPos(bar,(P)-1,0,0,sw,s.b-s.t,0x50); barshown=cursor(0);
  } else { ShowWindow(bar,0); cursor(barshown); barshown=0; }
}
static int W proc(P h,U m,U w,int l){
  if(m==5&&ready)return 0;   /* minimising: the engine must not see the size change, or it crashes */
  if(m==0x10){ if(quit(h))ExitProcess(0); return 0; }
  if(m==0x111&&!l&&w>=100&&w<200){command(h,w);return 0;}
  if(m==0x112&&(w&0xfff0)==0xf100)return 0;   /* Alt must not open the menu, it can be a game key */
  return CallWindowProcA(oldproc,h,m,w,l);
}
static int W move(P h,int x,int y,int w,int ht,int paint){
  if(h==game&&window)return 1;       /* the player decides from here on. Passing these on makes the engine resize in circles. */
  int s=GetWindowLongA(h,-16);
  if(!window){                                          /* full screen: only remember which window is the game */
    if(w>=GetSystemMetrics(0)&&ht>=GetSystemMetrics(1)&&!(s&0x40000000)&&h!=game){ if(!game){until=GetTickCount()+12000;SetTimer(0,0,100,tick);} game=h; bar=0; barshown=0; }
    return MoveWindow(h,x,y,w,ht,paint); }
  if(w<ww||ht<wh||s&0x40000000)return MoveWindow(h,x,y,w,ht,paint);   /* not the game window at full size */
  game=h; s=(s&0x7fffffff&~NOSIZE)|STYLE; SetWindowLongA(h,-16,s);
  RC a={0,0,ww,wh},d={0,0,0,0}; int e=GetWindowLongA(h,-20); AdjustWindowRectEx(&a,s,1,e); SystemParametersInfoA(0x30,0,&d,0);
  w=a.r-a.l; ht=a.b-a.t; x=d.l+(d.r-d.l-w)/2; y=d.t+(d.b-d.t-ht)/2; if(x<d.l)x=d.l; if(y<d.t)y=d.t;
  oldproc=(P)SetWindowLongA(h,-4,(int)proc); ready=1; menu(h); ready=0;
  s=MoveWindow(h,x,y,w,ht,paint); ready=1; return s;
}
static int num(const char**s){ int v=0; while(**s&&(**s<'0'||**s>'9'))(*s)++; while(**s>='0'&&**s<='9'&&v<10000)v=v*10+*(*s)++-'0'; return v; }
static void options(void){
  static char b[200],bad[60]; char*p=ini; U n=GetEnvironmentVariableA("APPDATA",p,300),i,k; int g;
  if(!n||n>=300)n=0;
  const char*s="\\Sabeltann2"; for(i=0;(p[n+i]=s[i]);i++); n+=i; CreateDirectoryA(p,0);
  s="\\options.ini"; for(i=0;(p[n+i]=s[i]);i++);
  P f=CreateFileA(p,0x40000000,0,0,1,0x80,0);               /* only if it does not exist yet */
  if(f!=(P)-1){WriteFile(f,TEXT,sizeof TEXT-1,&i,0);CloseHandle(f);}
  GetPrivateProfileStringA("display","window","no",b,200,p); window=setwin=(b[0]|32)=='y'||b[0]=='1';
  { RC d={0,0,0,0},a={0,0,0,0}; int mw,mh; GetPrivateProfileStringA("display","size","1280x800",b,200,p); s=b; ww=num(&s); wh=num(&s);
    if(ww<640||wh<480){ww=1280;wh=800;}
    setw=ww;seth=wh;
    SystemParametersInfoA(0x30,0,&d,0); AdjustWindowRectEx(&a,STYLE,1,0x100);          /* keep it inside the screen */
    mw=d.r-d.l-(a.r-a.l); mh=d.b-d.t-(a.b-a.t); if(ww>mw&&mw>=640)ww=mw; if(wh>mh&&mh>=480)wh=mh; }
  for(g=0;g<NG;g++){
    GetPrivateProfileStringA("controls",WHAT[g],KEYS[g].n,b,200,p); k=0;
    for(i=0;b[i];){ char w[24]; U m=0;
      while(b[i]==' '||b[i]==','||b[i]=='\t')i++;
      while(b[i]&&b[i]!=','&&b[i]!=';'){if(m<23&&b[i]!=' '&&b[i]!='\t')w[m++]=b[i];i++;} w[m]=0;
      if(b[i]==';')b[i]=0;
      if(m){B v=vk(w); if(v&&k<8)bind[g][k++]=v; else if(!v&&!bad[0])for(m=0;(bad[m]=w[m]);m++);} }
    if(!k)bind[g][0]=KEYS[g].v; }
  if(bad[0]){static char t[300]; const char*q[]={"The options file has a key name that I don't know:\n\n",bad,"\n\nThe game will start without it. The options file lists the names you can use."}; U z=0;
    for(g=0;g<3;g++)for(i=0;q[g][i];i++)t[z++]=q[g][i]; MessageBoxA(0,t,"Kaptein Sabeltann",48);}
}
static void hook(P mod,const char*fn,P to){
  char*m=mod; U*d=(U*)(m+*(U*)(m+*(U*)(m+0x3c)+0x80)),*t,o; P real=GetProcAddress(GetModuleHandleA("user32.dll"),fn);
  for(;d[3];d+=5)for(t=(U*)(m+d[4]);*t;t++)if((P)*t==real){VirtualProtect(t,4,4,&o);*t=(U)to;VirtualProtect(t,4,o,&o);}
}
void W start(void){
  static char dir[300],dll[340]; static struct info in; P inst=GetModuleHandleA(0),m;
  U n=GetModuleFileNameA(inst,dir,260); while(n&&dir[n-1]!='\\')n--; dir[n]=0;
  SetCurrentDirectoryA(dir);
  char*c=GetCommandLineA(); int q=0; while(*c&&(q||*c>' ')){if(*c=='"')q=!q;c++;} while(*c&&*c<=' ')c++;
  options(); style();
  if(c[0]=='r'&&c[1]=='e'&&c[2]=='s'){                   /* "restart 123": wait until the old copy (process 123) has closed */
    const char*z=c; P o=OpenProcess(0x100000,0,num(&z)); if(o){WaitForSingleObject(o,15000);CloseHandle(o);} c+=lstrlenA(c); }
  U i; for(i=0;i<n;i++)dll[i]=dir[i];
  const char*s="Xtras\\Proj.dll"; while((dll[i++]=*s++)); 
  P h=LoadLibraryExA(dll,0,8); PM f=h?(PM)GetProcAddress(h,"ProjectorMain"):0;
  if(!f){MessageBoxA(0,"Could not load Xtras\\Proj.dll","Kaptein Sabeltann",16);ExitProcess(1);}
  if((m=GetModuleHandleA("Iml32.dll"))){hook(m,"GetAsyncKeyState",key); hook(m,"MoveWindow",move); if(window)hook(m,"GetSystemMetrics",metrics);}
  in.ver=1;in.size=0x18;in.where=3;
  ExitProcess(f(inst,0,c,1,&in));
}
