#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlwapi.h>
#include <string>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <cwctype>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "shell32.lib")

bool MapDriver();
bool StartClient();

#define WND_W 640
#define WND_H 412
#define PANEL_W 250
#define PAD 32
#define CLOSE_X 606
#define CLOSE_Y 12
#define CLOSE_S 24
#define ID_EDIT 1001
#define ID_BTN  1002

static const COLORREF C_BG=RGB(0x0A,0x0A,0x0A), C_PANEL=RGB(8,8,8), C_RIGHT=RGB(13,13,13);
static const COLORREF C_GOLD=RGB(0xC9,0xA2,0x27), C_BTN=RGB(0xE0,0xB5,0x3C);
static const COLORREF C_HOT=RGB(0xEF,0xC6,0x4F), C_DN=RGB(0xC7,0x9E,0x2E);
static const COLORREF C_GREY=RGB(0x7A,0x7A,0x7A), C_DIM=RGB(0x5A,0x5A,0x5A);
static const COLORREF C_RED=RGB(0xE0,0x5C,0x5C), C_FIELD=RGB(0x14,0x14,0x14);
static const COLORREF C_BORDER=RGB(0x2A,0x2A,0x2A), C_DIV=RGB(0x1E,0x1E,0x1E), C_WHITE=RGB(255,255,255);

enum State { ST_KEY, ST_READY };
static State g_state = ST_KEY;
static HWND g_hEdit=nullptr, g_hBtn=nullptr;
static HFONT g_fTitle, g_fSmall, g_fLabel, g_fBtn;
static HBRUSH g_brField, g_brBg;
static std::wstring g_hint = L"Enter your key.";
static COLORREF g_hintColor = C_GOLD;
static bool g_hover=false, g_down=false;
static int g_shakeStep=0;
static std::wstring g_hwid;
static wchar_t g_proc[260] = L"ROB RUN.exe";

static const unsigned char MAC_KEY[] = "3RB-REPLACE-THIS-WITH-YOUR-OWN-32-BYTE-SECRET-KEY";

struct Sha256 {
    uint32_t h[8]; uint64_t len; unsigned char buf[64]; size_t idx;
    Sha256(){Reset();}
    void Reset(){ h[0]=0x6a09e667;h[1]=0xbb67ae85;h[2]=0x3c6ef372;h[3]=0xa54ff53a;
        h[4]=0x510e527f;h[5]=0x9b05688c;h[6]=0x1f83d9ab;h[7]=0x5be0cd19;len=0;idx=0; }
    static uint32_t R(uint32_t x,int n){return (x>>n)|(x<<(32-n));}
    void Block(const unsigned char* p){
        static const uint32_t K[64]={0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,
        0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,
        0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,
        0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,
        0x06ca6351,0x14292967,0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,
        0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,
        0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,
        0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,
        0xbef9a3f7,0xc67178f2};
        uint32_t w[64];
        for(int i=0;i<16;i++) w[i]=(uint32_t)p[i*4]<<24|(uint32_t)p[i*4+1]<<16|(uint32_t)p[i*4+2]<<8|p[i*4+3];
        for(int i=16;i<64;i++){ uint32_t s0=R(w[i-15],7)^R(w[i-15],18)^(w[i-15]>>3);
            uint32_t s1=R(w[i-2],17)^R(w[i-2],19)^(w[i-2]>>10); w[i]=w[i-16]+s0+w[i-7]+s1; }
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],hh=h[7];
        for(int i=0;i<64;i++){ uint32_t S1=R(e,6)^R(e,11)^R(e,25); uint32_t ch=(e&f)^((~e)&g);
            uint32_t t1=hh+S1+ch+K[i]+w[i]; uint32_t S0=R(a,2)^R(a,13)^R(a,22); uint32_t mj=(a&b)^(a&c)^(b&c);
            uint32_t t2=S0+mj; hh=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2; }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=hh;
    }
    void Update(const void* d,size_t n){ const unsigned char* p=(const unsigned char*)d; len+=(uint64_t)n*8;
        while(n){ size_t t=64-idx; if(t>n)t=n; memcpy(buf+idx,p,t); idx+=t; p+=t; n-=t; if(idx==64){Block(buf);idx=0;} } }
    void Final(unsigned char out[32]){ uint64_t bits=len; unsigned char pad=0x80; Update(&pad,1);
        unsigned char z=0; while(idx!=56) Update(&z,1); unsigned char lb[8];
        for(int i=0;i<8;i++) lb[i]=(unsigned char)(bits>>(56-i*8)); Update(lb,8);
        for(int i=0;i<8;i++){ out[i*4]=(unsigned char)(h[i]>>24); out[i*4+1]=(unsigned char)(h[i]>>16);
            out[i*4+2]=(unsigned char)(h[i]>>8); out[i*4+3]=(unsigned char)h[i]; } }
};

static void Mac(const std::string& m, unsigned char out[32]) {
    unsigned char k[64]={0}; size_t kl=sizeof(MAC_KEY)-1; if(kl>64)kl=64; memcpy(k,MAC_KEY,kl);
    unsigned char ip[64],op[64]; for(int i=0;i<64;i++){ip[i]=k[i]^0x36;op[i]=k[i]^0x5c;}
    Sha256 s1; s1.Update(ip,64); s1.Update(m.data(),m.size());
    unsigned char in[32]; s1.Final(in);
    Sha256 s2; s2.Update(op,64); s2.Update(in,32); s2.Final(out);
}

static std::string Hex(const unsigned char* p,size_t n){ static const char* d="0123456789abcdef";
    std::string o; for(size_t i=0;i<n;i++){o+=d[p[i]>>4];o+=d[p[i]&15];} return o; }

static bool CtEq(const std::string& a,const std::string& b){ if(a.size()!=b.size())return false;
    unsigned char r=0; for(size_t i=0;i<a.size();i++) r|=(unsigned char)(a[i]^b[i]); return r==0; }

static std::wstring ExeDir(){ wchar_t p[MAX_PATH]; GetModuleFileNameW(nullptr,p,MAX_PATH);
    PathRemoveFileSpecW(p); return std::wstring(p)+L"\\"; }

static std::string ReadText(const std::wstring& path){
    HANDLE f=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
    if(f==INVALID_HANDLE_VALUE) return {}; char b[4096]={0}; DWORD n=0;
    ReadFile(f,b,sizeof(b)-1,&n,nullptr); CloseHandle(f); return std::string(b,n); }

static std::wstring Hwid(){
    Sha256 s; DWORD ser=0; wchar_t vol[MAX_PATH]={0};
    if(GetVolumeInformationW(L"C:\\",vol,MAX_PATH,&ser,nullptr,nullptr,nullptr,0)) s.Update(&ser,4);
    HKEY k; if(RegOpenKeyExW(HKEY_LOCAL_MACHINE,L"SOFTWARE\\Microsoft\\Cryptography",0,KEY_READ,&k)==ERROR_SUCCESS){
        wchar_t g[128]={0}; DWORD sz=sizeof(g);
        if(RegQueryValueExW(k,L"MachineGuid",nullptr,nullptr,(LPBYTE)g,&sz)==ERROR_SUCCESS) s.Update(g,wcslen(g));
        RegCloseKey(k); }
    int r[4]={0}; __cpuid(r,0); s.Update(r,sizeof(r));
    unsigned char d[32]; s.Final(d); std::string h=Hex(d,8);
    return std::wstring(h.begin(),h.end()); }

static void SetHint(const std::wstring& t,COLORREF c){ g_hint=t; g_hintColor=c; InvalidateRect(nullptr,nullptr,TRUE); }
static void Fail(const wchar_t* w){ SetHint(w,C_RED); g_shakeStep=0; SetTimer(nullptr,1,40,nullptr); }

static void Validate(){
    wchar_t raw[128]={0}; GetWindowTextW(g_hEdit,raw,128); std::wstring key(raw);
    while(!key.empty()&&iswspace(key.front())) key.erase(key.begin());
    while(!key.empty()&&iswspace(key.back())) key.pop_back();
    for(auto& c:key) c=(wchar_t)towupper(c);
    if(key.size()<16){ Fail(L"Key is too short."); return; }
    std::string body=ReadText(ExeDir()+L"license.dat");
    if(body.empty()){ Fail(L"No license.dat found."); return; }
    auto fld=[&](const char* t)->std::string{ std::string s(t); size_t p=body.find(s);
        if(p==std::string::npos) return {}; p+=s.size(); size_t e=body.find_first_of("\r\n",p);
        return body.substr(p, e==std::string::npos?std::string::npos:e-p); };
    std::string ex=fld("EXP="), hw=fld("HWID="), sg=fld("SIG=");
    if(ex.empty()||hw.empty()||sg.empty()){ Fail(L"Malformed license.dat."); return; }
    std::wstring live=Hwid();
    if(!CtEq(hw,std::string(live.begin(),live.end()))){ Fail(L"Key is locked to another PC."); return; }
    if((long long)time(nullptr)>_strtoi64(ex.c_str(),nullptr,10)){ Fail(L"Key expired."); return; }
    std::string msg=std::string(key.begin(),key.end())+"|"+ex+"|"+hw;
    unsigned char mac[32]; Mac(msg,mac);
    if(!CtEq(Hex(mac,32),sg)){ Fail(L"Invalid key."); return; }
    g_hwid=live; g_state=ST_READY; SetHint(L"",C_GOLD);
    ShowWindow(g_hEdit,SW_HIDE);
    MapDriver();
    InvalidateRect(nullptr,nullptr,TRUE);
}

static void Track(HDC dc,const wchar_t* s,RECT r,COLORREF c,HFONT f,int tr){
    HGDIOBJ o=SelectObject(dc,f); SetTextColor(dc,c); SetBkMode(dc,TRANSPARENT);
    if(!tr) DrawTextW(dc,s,-1,&r,DT_LEFT|DT_SINGLELINE|DT_VCENTER);
    else for(const wchar_t* p=s;*p;++p){ wchar_t ch[2]={*p,0};
        DrawTextW(dc,ch,-1,&r,DT_LEFT|DT_SINGLELINE|DT_VCENTER|DT_NOCLIP); r.left+=tr; }
    SelectObject(dc,o); }

static void Logo(HDC dc){
    int cx=PANEL_W/2, cy=150; RECT b={cx-70,cy-55,cx+70,cy+55};
    HBRUSH br=CreateSolidBrush(RGB(0x12,0x12,0x12)); HGDIOBJ ob=SelectObject(dc,br);
    HPEN p=CreatePen(PS_SOLID,1,C_GOLD); HGDIOBJ op=SelectObject(dc,p);
    RoundRect(dc,b.left,b.top,b.right,b.bottom,10,10);
    SelectObject(dc,op); DeleteObject(p); SelectObject(dc,ob); DeleteObject(br);
    HFONT f=CreateFontW(38,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    HGDIOBJ of=SelectObject(dc,f); SetTextColor(dc,C_GOLD); SetBkMode(dc,TRANSPARENT);
    RECT t=b; DrawTextW(dc,L"3RB",-1,&t,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    SelectObject(dc,of); DeleteObject(f);
    POINT pts[7]={{cx-26,cy-38},{cx-26,cy-56},{cx-13,cy-44},{cx,cy-62},{cx+13,cy-44},{cx+26,cy-56},{cx+26,cy-38}};
    HBRUSH cb=CreateSolidBrush(C_GOLD); HGDIOBJ obb=SelectObject(dc,cb);
    HPEN cp=CreatePen(PS_SOLID,1,C_GOLD); HGDIOBJ opp=SelectObject(dc,cp);
    Polygon(dc,pts,7); SelectObject(dc,opp); DeleteObject(cp); SelectObject(dc,obb); DeleteObject(cb); }

static void Paint(HDC dc,RECT rc){
    FillRect(dc,&rc,g_brBg);
    RECT lp={0,0,PANEL_W,WND_H}; HBRUSH pb=CreateSolidBrush(C_PANEL); FillRect(dc,&lp,pb); DeleteObject(pb);
    Logo(dc);
    RECT cap={0,240,PANEL_W,264}; Track(dc,L"ROB RUN EDITION",cap,C_GOLD,g_fSmall,2);
    RECT fl={20,WND_H-26,240,WND_H-12}; Track(dc,L"3RB // 2026",fl,C_DIM,g_fSmall,0);
    RECT dv={PANEL_W,0,PANEL_W+1,WND_H}; HBRUSH db=CreateSolidBrush(C_DIV); FillRect(dc,&dv,db); DeleteObject(db);
    RECT rp={PANEL_W+1,0,WND_W,WND_H}; HBRUSH rb=CreateSolidBrush(C_RIGHT); FillRect(dc,&rp,rb); DeleteObject(rb);
    int x=PANEL_W+PAD;
    RECT eb={x,PAD,WND_W-PAD,PAD+14};
    Track(dc,g_state==ST_READY?L"ROOTCHAT // READY":L"ROOTCHAT // EXTERNAL LOADER",eb,C_GOLD,g_fSmall,2);
    if(g_state==ST_KEY){
        RECT ti={x,52,WND_W-PAD,104}; SelectObject(dc,g_fTitle); SetTextColor(dc,C_WHITE);
        SetBkMode(dc,TRANSPARENT); DrawTextW(dc,L"ROB RUN",-1,&ti,DT_LEFT|DT_SINGLELINE);
        RECT sb={x,106,WND_W-PAD,124}; Track(dc,L"v1.0 // single-file loader",sb,C_GREY,g_fSmall,0);
        RECT ru={x,136,x+96,137}; HBRUSH rbr=CreateSolidBrush(C_GOLD); FillRect(dc,&ru,rbr); DeleteObject(rbr);
        RECT lb={x,152,WND_W-PAD,166}; Track(dc,L"LICENSE KEY",lb,C_GOLD,g_fLabel,2);
        RECT fb={x,178,WND_W-PAD,212}; HBRUSH fbr=CreateSolidBrush(C_FIELD); FillRect(dc,&fb,fbr); DeleteObject(fbr);
        HPEN bp=CreatePen(PS_SOLID,1,C_BORDER); HGDIOBJ obp=SelectObject(dc,bp);
        HGDIOBJ onb=SelectObject(dc,GetStockObject(NULL_BRUSH));
        RoundRect(dc,fb.left,fb.top,fb.right,fb.bottom,6,6);
        SelectObject(dc,onb); SelectObject(dc,obp); DeleteObject(bp);
        RECT hb={x,220,WND_W-PAD,236}; Track(dc,g_hint.c_str(),hb,g_hintColor,g_fSmall,0);
        RECT ft={WND_W-PAD-140,WND_H-26,WND_W-PAD,WND_H-12}; Track(dc,L"Key locks to this PC",ft,C_DIM,g_fSmall,0);
    } else {
        RECT ti={x,52,WND_W-PAD,96}; SelectObject(dc,g_fTitle); SetTextColor(dc,C_WHITE);
        SetBkMode(dc,TRANSPARENT); DrawTextW(dc,g_proc,-1,&ti,DT_LEFT|DT_SINGLELINE);
        struct{const wchar_t* k;const wchar_t* v;} rows[]={{L"MODE",L"manual"},{L"MODULE",L"3rb.sys"},{L"STATUS",L"mapped"}};
        int y=104; for(auto& r:rows){ RECT a={x,y,x+70,y+14}; Track(dc,r.k,a,C_DIM,g_fLabel,2);
            RECT b2={x+80,y,WND_W-PAD,y+14}; Track(dc,r.v,b2,C_GREY,g_fSmall,0); y+=20; }
        RECT ft={WND_W-PAD-160,WND_H-26,WND_W-PAD,WND_H-12}; Track(dc,g_hwid.c_str(),ft,C_DIM,g_fSmall,0);
    }
    HPEN xp=CreatePen(PS_SOLID,2,C_GOLD); HGDIOBJ oxp=SelectObject(dc,xp);
    MoveToEx(dc,CLOSE_X+6,CLOSE_Y+6,nullptr); LineTo(dc,CLOSE_X+CLOSE_S-6,CLOSE_Y+CLOSE_S-6);
    MoveToEx(dc,CLOSE_X+CLOSE_S-6,CLOSE_Y+6,nullptr); LineTo(dc,CLOSE_X+6,CLOSE_Y+CLOSE_S-6);
    SelectObject(dc,oxp); DeleteObject(xp); }

static LRESULT CALLBACK Proc(HWND h,UINT m,WPARAM w,LPARAM l){
    switch(m){
    case WM_CREATE: {
        g_hEdit=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_VISIBLE|ES_UPPERCASE|ES_AUTOHSCROLL,
            0,0,10,10,h,(HMENU)ID_EDIT,nullptr,nullptr);
        SendMessageW(g_hEdit,WM_SETFONT,(WPARAM)g_fBtn,TRUE); SendMessageW(g_hEdit,EM_SETLIMITTEXT,64,0);
        g_hBtn=CreateWindowExW(0,L"BUTTON",L"ACTIVATE",WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,
            0,0,10,10,h,(HMENU)ID_BTN,nullptr,nullptr);
        SendMessageW(g_hBtn,WM_SETFONT,(WPARAM)g_fBtn,TRUE);
        int x=PANEL_W+PAD; MoveWindow(g_hEdit,x+6,184,WND_W-PAD-x-12,22,TRUE);
        MoveWindow(g_hBtn,x,246,WND_W-PAD-x,46,TRUE); return 0; }
    case WM_PAINT: { PAINTSTRUCT ps; HDC dc=BeginPaint(h,&ps); RECT rc; GetClientRect(h,&rc);
        HDC mem=CreateCompatibleDC(dc); HBITMAP bm=CreateCompatibleBitmap(dc,rc.right,rc.bottom);
        HGDIOBJ ob=SelectObject(mem,bm); Paint(mem,rc);
        BitBlt(dc,0,0,rc.right,rc.bottom,mem,0,0,SRCCOPY);
        SelectObject(mem,ob); DeleteObject(bm); DeleteDC(mem); EndPaint(h,&ps); return 0; }
    case WM_ERASEBKGND: return 1;
    case WM_DRAWITEM: { auto* d=(DRAWITEMSTRUCT*)l; if(d->CtlID!=ID_BTN) break;
        COLORREF c=g_down?C_DN:(g_hover?C_HOT:C_BTN);
        HBRUSH b=CreateSolidBrush(c); FillRect(d->hDC,&d->rcItem,b); DeleteObject(b);
        SetBkMode(d->hDC,TRANSPARENT); SetTextColor(d->hDC,RGB(0,0,0));
        HGDIOBJ of=SelectObject(d->hDC,g_fBtn);
        DrawTextW(d->hDC,g_state==ST_READY?L"LAUNCH":L"ACTIVATE",-1,(RECT*)&d->rcItem,
                  DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        SelectObject(d->hDC,of); return TRUE; }
    case WM_CTLCOLOREDIT: { HDC dc=(HDC)w; SetTextColor(dc,C_WHITE); SetBkColor(dc,C_FIELD);
        return (LRESULT)g_brField; }
    case WM_MOUSEMOVE: { POINT p={GET_X_LPARAM(l),GET_Y_LPARAM(l)};
        bool hot=p.x>=PANEL_W+PAD&&p.y>=246&&p.y<=292&&g_state==ST_KEY;
        if(hot!=g_hover){ g_hover=hot; InvalidateRect(g_hBtn,nullptr,TRUE); }
        TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,h,0}; TrackMouseEvent(&t); return 0; }
    case WM_MOUSELEAVE: g_hover=false; InvalidateRect(g_hBtn,nullptr,TRUE); return 0;
    case WM_LBUTTONDOWN: { POINT p={GET_X_LPARAM(l),GET_Y_LPARAM(l)};
        if(p.x>=CLOSE_X&&p.x<=CLOSE_X+CLOSE_S&&p.y>=CLOSE_Y&&p.y<=CLOSE_Y+CLOSE_S){ DestroyWindow(h); return 0; }
        g_down=true; InvalidateRect(g_hBtn,nullptr,TRUE); return 0; }
    case WM_LBUTTONUP: g_down=false; InvalidateRect(g_hBtn,nullptr,TRUE); return 0;
    case WM_COMMAND:
        if(LOWORD(w)==ID_BTN){ if(g_state==ST_KEY) Validate(); else StartClient(); }
        return 0;
    case WM_TIMER:
        if(w==1){ static const int sq[]={2,-2,2,-2,1,-1,0};
            MoveWindow(g_hEdit,PANEL_W+PAD+6+sq[g_shakeStep],184,WND_W-PAD-(PANEL_W+PAD)-12,22,TRUE);
            if(++g_shakeStep>6){ KillTimer(h,1); } } return 0;
    case WM_NCHITTEST: { LRESULT r=DefWindowProcW(h,m,w,l); if(r!=HTCLIENT) return r;
        POINT p={GET_X_LPARAM(l),GET_Y_LPARAM(l)}; ScreenToClient(h,&p);
        if(p.y<40&&!(p.x>=CLOSE_X&&p.x<=CLOSE_X+CLOSE_S)) return HTCAPTION; return HTCLIENT; }
    case WM_DESTROY: PostQuitMessage(0); return 0; }
    return DefWindowProcW(h,m,w,l); }

static bool Elevated(){ HANDLE t=nullptr; OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&t);
    TOKEN_ELEVATION e{}; DWORD n=0;
    bool r=GetTokenInformation(t,TokenElevation,&e,sizeof(e),&n)&&e.TokenIsElevated;
    if(t) CloseHandle(t); return r; }

int WINAPI wWinMain(HINSTANCE hInst,HINSTANCE,LPWSTR,int){
    if(!Elevated()){ wchar_t p[MAX_PATH]; GetModuleFileNameW(nullptr,p,MAX_PATH);
        SHELLEXECUTEINFOW si{sizeof(si)}; si.lpVerb=L"runas"; si.lpFile=p; si.nShow=SW_NORMAL;
        if(ShellExecuteExW(&si)) return 0; }
    HANDLE mx=CreateMutexW(nullptr,TRUE,L"Global\\3RB_Loader");
    if(mx&&GetLastError()==ERROR_ALREADY_EXISTS){ HWND o=FindWindowW(L"ThreeRbWnd",nullptr);
        if(o){ ShowWindow(o,SW_RESTORE); SetForegroundWindow(o); } return 0; }

    g_fTitle=CreateFontW(-38,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_fSmall=CreateFontW(-11,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_fLabel=CreateFontW(-10,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_fBtn=CreateFontW(-13,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");
    g_brField=CreateSolidBrush(C_FIELD); g_brBg=CreateSolidBrush(C_BG);

    WNDCLASSEXW wc{sizeof(wc)}; wc.lpfnWndProc=Proc; wc.hInstance=hInst;
    wc.lpszClassName=L"ThreeRbWnd"; wc.hCursor=LoadCursor(nullptr,IDC_ARROW); wc.hbrBackground=g_brBg;
    RegisterClassExW(&wc);

    RECT r={0,0,WND_W,WND_H}; AdjustWindowRect(&r,WS_POPUP,FALSE);
    int w=r.right-r.left, h=r.bottom-r.top;
    int sx=(GetSystemMetrics(SM_CXSCREEN)-w)/2, sy=(GetSystemMetrics(SM_CYSCREEN)-h)/2;
    HWND win=CreateWindowExW(WS_EX_APPWINDOW,L"ThreeRbWnd",L"3RB Loader",WS_POPUP,sx,sy,w,h,
        nullptr,nullptr,hInst,nullptr);
    ShowWindow(win,SW_SHOW); UpdateWindow(win);
    MSG msg; while(GetMessageW(&msg,nullptr,0,0)){ if(IsDialogMessageW(win,&msg)) continue;
        TranslateMessage(&msg); DispatchMessageW(&msg); }
    return (int)msg.wParam; }