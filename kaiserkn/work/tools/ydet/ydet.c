/* ydet: driver of the yield detector. It runs every routine of tests/fn_auto.inc on the inputs of its captures, plain and
 * perturbed, and lets ydet.h watch what each caller does after a yield. Arguments: PART PARTS VARIANTS PAIRS [NAME,NAME..].
 * ENT=file: only the routines of the file, entered at each of the addresses listed there ("FUNC addr addr ..").
 * NBR=k (with ENT): run each routine on the states of the k captures nearest by address, also of other routines.
 * Built by ybuild.py; how to run it: see yrun.sh. */
#define main tf_main
#include "../../../../tests/test_fn.c"
#undef main
#include <setjmp.h>
#include <signal.h>
#include <time.h>
#include <sys/time.h>
static sigjmp_buf jb;
static void onsig(int s){siglongjmp(jb,s);}
static void arm(int ms){struct itimerval t={{0,0},{ms/1000,(ms%1000)*1000}};setitimer(ITIMER_REAL,&t,0);}
static uint32_t rs; static uint32_t rnd(void){rs^=rs<<13;rs^=rs>>17;rs^=rs<<5;return rs;}
typedef struct{uint8_t *w,*g,*s,*dp,*pal;}bufs;
static bufs nb(void){bufs b={malloc(F3_WRAM_SIZE),malloc(F3_GFX_SIZE),malloc(F3_SPR_SIZE),malloc(F3_DPRAM_SIZE),malloc(F3_PAL_SIZE)};return b;}
#define SZ {F3_WRAM_SIZE,F3_GFX_SIZE,F3_SPR_SIZE,F3_DPRAM_SIZE,F3_PAL_SIZE}
static uint32_t entry_of(const char*n){const char*p=strstr(n,"0x");return p?(uint32_t)strtoul(p,0,16):0;}
#include "ydet.h"
static int named(const char*n,const char*l){char b[600];snprintf(b,sizeof b,"%s",l);for(char*t=strtok(b,",");t;t=strtok(0,","))if(strstr(n,t))return 1;return 0;}
static uint32_t enF[6000]; static uint32_t *enL[6000]; static int enN[6000],enC;
static void en_load(void){ FILE*q=getenv("ENT")?fopen(getenv("ENT"),"r"):0; static char l[20000]; if(!q)return; while(fgets(l,sizeof l,q)&&enC<6000){ char*s=l; enF[enC]=(uint32_t)strtoul(s,&s,16); uint32_t*a=malloc(400*4); int n=0; for(;;){char*e; uint32_t x=(uint32_t)strtoul(s,&e,16); if(e==s)break; s=e; if(n<400)a[n++]=x;} enL[enC]=a; enN[enC++]=n; } fclose(q); }
int main(int ac,char**av)
{
    const int AN=getenv("AN")!=0; en_load();
    long rl; uint8_t*rom=slurp(GAME_ROM,&rl);
    int part=atoi(av[1]),parts=atoi(av[2]),NV=atoi(av[3]),NP=atoi(av[4]); const char*only=ac>5?av[5]:0;
    int rp_p=-1,rp_v=-1; const char*rp_c=0; if(ac>8){rp_c=av[6];rp_p=atoi(av[7]);rp_v=atoi(av[8]);}
    struct sigaction sa; memset(&sa,0,sizeof sa); sa.sa_handler=onsig; sa.sa_flags=SA_NODEFER;
    sigaction(SIGALRM,&sa,0);sigaction(SIGSEGV,&sa,0);sigaction(SIGBUS,&sa,0);sigaction(SIGFPE,&sa,0);
    bufs P=nb(),A=nb(); size_t sz[5]=SZ;
    setvbuf(stdout,0,_IOLBF,0);
    size_t nfn=sizeof fns/sizeof fns[0]; const fn_entry_t*tb=fns; int nbr=getenv("NBR")?atoi(getenv("NBR")):0;
    if(nbr&&enC){ fn_entry_t*W=malloc(sizeof(fn_entry_t)*(size_t)enC*(size_t)nbr); size_t n=0;   /* W: routine x state of a near capture */
        for(int i=0;i<enC;i++){ size_t own=nfn; for(size_t k=0;k<nfn;k++)if(entry_of(fns[k].name)==enF[i]){own=k;break;} if(own==nfn)continue;
            uint8_t*us=calloc(nfn,1); for(int j=0;j<nbr;j++){ size_t b=nfn; long bd=1L<<40; for(size_t k=0;k<nfn;k++)if(!us[k]){long d=labs((long)entry_of(fns[k].name)-(long)enF[i]); if(d<bd){bd=d;b=k;}} if(b==nfn)break; us[b]=1; W[n]=fns[own]; W[n].cap=fns[b].cap; n++; } free(us); }
        tb=W; nfn=n; }
    for(size_t q=0;q<nfn;q++){
        const fn_entry_t*e=&tb[q];
        if((int)(q%parts)!=part||(only&&!named(e->name,only)))continue;
        if(rp_c&&strcmp(e->cap,rp_c))continue;
        capture_t c; if(cap_load(&c,e->cap))continue;
        uint32_t f=entry_of(e->name); int en=-1; for(int i=0;i<enC;i++)if(enF[i]==f)en=i; if(enC&&en<0){cap_free(&c);continue;}
        if(f==0xA86||f==0xCFE){cap_free(&c);continue;}
        for(int pi=0;pi<c.pairs;pi+=(c.pairs>NP?(c.pairs+NP-1)/NP:1)){
            if(c.fpre[pi]!=c.fpost[pi]||c.eep)continue;
            if(rp_c&&pi!=rp_p)continue;
            for(int v=0;v<=NV;v++){
                if(nbr){ struct timespec ts; clock_gettime(CLOCK_MONOTONIC,&ts); double t=ts.tv_sec+ts.tv_nsec*1e-9; static size_t lq=(size_t)-1; static double t0; if(lq!=q){lq=q;t0=t;} if(t-t0>0.5)break; }
                if(rp_c&&v&&v!=rp_v)continue; 
                f3regs_t r={0};
                for(int k=0;k<8;k++){r.d[k]=c.pre[pi][k];r.a[k]=c.pre[pi][8+k];}
                r.pc=c.pcpre[pi]; if(nbr)r.pc=f; if(c.srpre)r.sr=c.srpre[pi];
                rs=0x9E3779B9u*(uint32_t)(v+1)^(uint32_t)(pi*7919+f)^0x5bd1e995u; if(!rs)rs=1; for(int k=0;k<5;k++)rnd();
                memcpy(P.w,cap_wram(&c,pi,0),F3_WRAM_SIZE);
                memset(P.g,0,F3_GFX_SIZE);memset(P.s,0,F3_SPR_SIZE);memset(P.dp,0,F3_DPRAM_SIZE);memset(P.pal,0,F3_PAL_SIZE);
                if(c.gfx)memcpy(P.g,cap_gfx(&c,pi,0),F3_GFX_SIZE);
                if(c.spr)memcpy(P.s,cap_spr(&c,pi,0),F3_SPR_SIZE);
                if(c.dpram)memcpy(P.dp,cap_dpram(&c,pi,0),F3_DPRAM_SIZE);
                if(c.pal)memcpy(P.pal,cap_pal(&c,pi,0),F3_PAL_SIZE);
                if(v){
                    for(int k=0;k<8;k++)r.d[k]=(r.d[k]&0xFFFFu)|(rnd()<<16);
                    if(v>1)for(int n=1+rnd()%5;n>0;n--){
                        static const int R[]={2,3,2,3,6,4,2,3}; uint32_t t=rnd();
                        uint32_t b=(t&0x300)==0?0x410000u-0x8000u+(rnd()%0x8000u):r.a[R[t&7]]+(rnd()%0xC0u);
                        if(b<0x400400u||b>=0x420000u||(b>=r.a[7]-0x200&&b<r.a[7]+0x40))continue;
                        static const uint8_t V[]={0,1,2,3,0xFF,0x80,0,4}; uint32_t w=b-0x400000u; uint32_t t2=rnd();
                        if(t2&8){w&=~1u;P.w[w]=(t2&16)?0:V[(t2>>5)&7];P.w[w+1]=(t2&256)?(uint8_t)(t2>>16):V[t2&7];}
                        else P.w[w]=V[t2&7];
                    }
                    if(AN&&(v%3)){ uint32_t o=r.a[2]-0x400000u; if(o>=0x8000u&&o<0x1FE00u){ /* synthetic animation tables */
                        for(int k=0;k<256;k++){uint32_t t=0x41A800u+0x1Au*(4+rnd()%4);uint8_t*q=P.w+0x1A000+4*k;q[0]=0;q[1]=0x41;q[2]=(uint8_t)(t>>8);q[3]=(uint8_t)t;}
                        for(int k=0;k<0x300;k+=2){uint32_t t=rnd();P.w[0x1A800+k]=0;P.w[0x1A801+k]=(t&3)?0:(uint8_t)(t>>8);}
                        for(int k=0;k<16;k++){ uint8_t*q=P.w+0x1A800+0x1A*k; uint32_t t=rnd(); int w=(t&15)<9?(int)((t>>4)&7):(t&15)<12?-1:(t&15)<14?-2:-3; q[0]=(uint8_t)(w>>8);q[1]=(uint8_t)w;
                            if(w==-2){uint32_t u=0x41A800u+0x1Au*(4+(t>>12)%8);q[2]=0;q[3]=0x41;q[4]=(uint8_t)(u>>8);q[5]=(uint8_t)u;} else {q[6]=(uint8_t)(t>>9)&3;q[7]=(uint8_t)(t>>16);} q[0x10]=(uint8_t)(t>>24); }
                        uint8_t*q=P.w+o+0x24;q[0]=0;q[1]=0x41;q[2]=0xA0;q[3]=0; P.w[o+0x62]=0; P.w[o+0x63]=(uint8_t)(rnd()&7);
                        if((r.a[4]>>16)<0x20||(rnd()&1)){ r.a[4]=0x41A800u+0x1Au*(4+rnd()%4); }
                        for(int k=0;k<4;k++)if(rnd()&1)P.w[o+k]=(uint8_t)rnd();
                        for(int n=rnd()%6;n>0;n--){uint32_t t=rnd();uint32_t w=o+((t>>4)%0xB4&~1u); if(w-o>=0x24&&w-o<0x28)continue; if((w-o>=0x6A&&w-o<0x70)||(w-o>=0x76&&w-o<0x7C)||w-o>=0xA8)continue; P.w[w]=0;P.w[w+1]=(t&1)?(uint8_t)(t>>16)&15:0;} } }
                    if(getenv("LINK")&&(v&1)){ uint32_t o=r.a[2]-0x400000u; if(o<0x1FE00u){ uint32_t q=((uint32_t)P.w[o+0x6C]<<24|P.w[o+0x6D]<<16|P.w[o+0x6E]<<8|P.w[o+0x6F])-0x400000u;
                        if(q<0x1FE00u&&q!=o){ memcpy(P.w+0x1B000,P.w+o,0x200); P.w[q+0x6C]=0;P.w[q+0x6D]=0x41;P.w[q+0x6E]=0xB0;P.w[q+0x6F]=0; } } }
                    if(v>2){int k=rnd()%8;uint32_t t=rnd();if(t&1)r.d[k]=(r.d[k]&0xFFFF0000u)|((t&2)?(t>>8)&0xFFFF:(t>>8)&15);}
                }
                if(v&&enC){
                    uint32_t t=rnd(); if(enN[en]&&(t&7))r.pc=enL[en][rnd()%(uint32_t)enN[en]];
                    if(t&8)P.w[0x113A9]|=1; if(t&16)P.w[0x113A9]&=0xFE;
                    if((t&0x60)==0x60)for(int k=0;k<8;k++){uint32_t u=rnd();if(u&1)r.d[k]=(u&2)?rnd():(u>>8)&0xFF;}
                    if(t&0x80)for(int n=rnd()%6;n>0;n--){ static const uint16_t O[]={0,1,2,3,4,5,8,9,0xA,0xC,0x34,0x38,0x3C,0x3D,0x58,0x59,0x5A,0x5B,0x5C,0x5D,0x5E,0x5F,0x62,0x63,0x64,0x65,0x67,0x96,0x9A,0xE4,0xE5,0x138,0x139,0x13A}; uint32_t u=rnd(); uint32_t o=r.a[2+(u&1)]+O[(u>>4)%34]-0x400000u; if(o<0x1FE00u)P.w[o]=(u&0x1000)?(uint8_t)(u>>16):(uint8_t)((u>>16)&3); }
                }
                uint8_t *pp[5]={P.w,P.g,P.s,P.dp,P.pal},*aa[5]={A.w,A.g,A.s,A.dp,A.pal};
                for(int k=0;k<5;k++)memcpy(aa[k],pp[k],sz[k]);
                f3mem_t ma={A.w,rom,A.dp,A.s,A.g,A.pal,0};
                yd_case(e,&ma,aa,pp,sz,&r,v,pi);
            }
        }
        cap_free(&c);
    }
    yd_end();
    printf("END\n"); return 0;
}
