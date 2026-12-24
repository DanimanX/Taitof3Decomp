/* yield detector: hooks of -finstrument-functions. A callee that may yield is made to "yield" (r->pc = 0xA86) at one call
 * site; the caller must then return 0 at once, with r untouched. Real yields are watched the same way. */
#define NOI __attribute__((no_instrument_function))
#include <stdint.h>
typedef struct{uint32_t fn; uint8_t may;}yfn_t;
extern const yfn_t yd_tab[]; extern const int yd_n;       /* sorted by address; may: 1 = may yield, 2 = may be forced */
extern const yfn_t yd_ret[]; extern const int yd_rn;      /* return address of each exit hook -> where the result is: 0..9 = x19..x28, 10 = 0, 11 = -1, 99 = ? */
static signed char *yConv;                                /* result of each function (index in yd_tab) when it yields */
static int yLast; static f3regs_t *yR; static int yOn,yY,yDepth; static f3regs_t ySnap; static uintptr_t yForce,ySite,yFn;
static uintptr_t yCand[4096]; static int yNc;
static struct{uintptr_t s;int n;}yT[1<<17];                /* sites tested */
static int *NOI yt(uintptr_t s){unsigned h=(unsigned)(s>>2)*2654435761u>>15;while(yT[h].s&&yT[h].s!=s)h=(h+1)&((1<<17)-1);yT[h].s=s;return &yT[h].n;}
static int NOI yidx(const yfn_t*t,int n,uintptr_t f){int a=0,b=n-1;while(a<=b){int c=(a+b)/2;if(t[c].fn==f)return c;if(t[c].fn<f)a=c+1;else b=c-1;}return -1;}
static int NOI ymay(uintptr_t f){int i=yidx(yd_tab,yd_n,f);return i<0?0:yd_tab[i].may;}
static struct{uintptr_t a,b;int k;}yS[20000]; static int yNs; static const char*yName;
static uint32_t yPc[4096],yEsp[4096]; static uintptr_t yF66;
static int yHit,yAlt; static char yMsg[300];
static void NOI yflag(int k,uintptr_t where){
    snprintf(yMsg,sizeof yMsg,"%c%c site=%lx callee=%lx where=%lx %s","?RCGDV"[k],yY==2?'f':yY==3?'o':'r',(long)ySite,(long)yFn,(long)where,yName); yHit=k; yOn=0; siglongjmp(jb,99);}
static void NOI yprint(const char*t){int i;for(i=0;i<yNs;i++)if(yS[i].a==ySite&&yS[i].k==yHit)return; if(yNs<20000){yS[yNs].a=ySite;yS[yNs++].k=yHit;} printf("%s %s\n",t,yMsg);}
/* kinds: R=returned not 0, C=r->pc lost, G=goes on (calls something), D=registers changed */
void NOI __cyg_profile_func_enter(void*f,void*s);void NOI __cyg_profile_func_exit(void*f,void*s);
void __cyg_profile_func_enter(void*f,void*s){(void)f; if(!yOn)return; yDepth++; yLast=-9; if(yDepth<4096){yPc[yDepth]=yR->pc;yEsp[yDepth]=yR->a[7];} if(yY==3)return; if(yY)yflag(yR->pc==0xA86u?3:2,(uintptr_t)s);}
__asm__(".text\n.global __cyg_profile_func_exit\n__cyg_profile_func_exit:\n stp x29,x30,[sp,#-96]!\n mov x29,sp\n stp x19,x20,[sp,#16]\n stp x21,x22,[sp,#32]\n"
 " stp x23,x24,[sp,#48]\n stp x25,x26,[sp,#64]\n stp x27,x28,[sp,#80]\n add x2,sp,#16\n mov x3,x30\n bl yexit\n ldp x19,x20,[sp,#16]\n ldp x21,x22,[sp,#32]\n"
 " ldp x23,x24,[sp,#48]\n ldp x25,x26,[sp,#64]\n ldp x27,x28,[sp,#80]\n ldp x29,x30,[sp],#96\n ret\n");
static unsigned char yRep[60000];
void NOI yexit(void*f,void*s,uint64_t*g,uintptr_t pc){
    if(!yOn)return; yDepth--; if(yY==3)return;
    if(yY){ if(yR->pc!=0xA86u)yflag(2,(uintptr_t)f); if(memcmp(yR,&ySnap,sizeof ySnap))yflag(4,(uintptr_t)f);
        ySite=(uintptr_t)s; yFn=(uintptr_t)f; ++*yt(ySite); return; }   /* the yield goes up: the next caller is under test now */
    if(yDepth<1)return;
    int fi=yidx(yd_tab,yd_n,(uintptr_t)f); int may=fi<0?0:yd_tab[fi].may;
    if(!may&&fi>=0&&yLast==yDepth+1)may=2;                  /* thin wrapper call(m, r, ret, fn): its last act was a callee that may yield */
    if(may&&(uintptr_t)f==yF66&&yR->pc!=0xA86u&&yDepth>=1&&yDepth<4095&&yPc[yDepth+1]!=0x66DEu&&yPc[yDepth+1]!=0x690Au){ /* old contract: -1 at the wait, the caller does the pushes */
        int k=yidx(yd_ret,yd_rn,pc); k=k<0?99:yd_ret[k].may; int rc=k<10?(int)(uint32_t)g[k]:k==10?0:k==11?-1:-99;
        if(rc==-1&&yR->a[7]==yEsp[yDepth+1]){yY=3;ySite=(uintptr_t)s;yFn=(uintptr_t)f;++*yt(ySite);} return; }
    if(!may)return; yLast=(may&2)||yLast==yDepth+1?yDepth:-9;
    int k=yidx(yd_ret,yd_rn,pc); k=k<0?99:yd_ret[k].may; int rc=k<10?(int)(uint32_t)g[k]:k==10?0:k==11?-1:-99;
    if(yR->pc==0xA86u){ yY=1; if(rc!=-99&&!yRep[fi]){yRep[fi]=1;printf("YR %lx %d\n",(long)f,rc);} }
    else if((may&2)&&rc>=0){ int want=yAlt?1:yConv[fi]; if(rc!=want&&k>=10)return;
        int i;for(i=0;i<yNc;i++)if(yCand[i]==(uintptr_t)s)break; if(i==yNc&&yNc<4096)yCand[yNc++]=(uintptr_t)s;
        if(yForce!=(uintptr_t)s)return; yR->pc=0xA86u; yY=2; if(k<10)g[k]=(uint32_t)want; }
    else return;
    ySite=(uintptr_t)s;yFn=(uintptr_t)f;ySnap=*yR; if(yY==1)++*yt(ySite);
}
static void NOI yd_case(const fn_entry_t*e,f3mem_t*ma,uint8_t**aa,uint8_t**pp,const size_t*sz,const f3regs_t*r0,int v,int pi){
    if(!yConv){ yConv=calloc(60000,1); FILE*q=getenv("YCONV")?fopen(getenv("YCONV"),"r"):0; unsigned long a;int c; if(q){while(fscanf(q,"%lx %d",&a,&c)==2){int i=yidx(yd_tab,yd_n,a);if(i>=0)yConv[i]=(signed char)c;} fclose(q);} }
    if(!yF66)yF66=(uintptr_t)Kk_0066DE; yName=e->name; yNc=0; uintptr_t cand[4096]; int nc=0;
    for(int k=-1;k<nc;k++){
        if(k>=0&&*yt(cand[k])>=3)continue;
        char m0[300]; if(k>=0)++*yt(cand[k]);
        for(yAlt=0;yAlt<2;yAlt++){   /* 2nd run only after a finding: the helper may say "yielded" with 1 */
            for(int j=0;j<5;j++)memcpy(aa[j],pp[j],sz[j]);
            f3regs_t ra=*r0; f3_set_mmio_ports(0); int sig; volatile int rc=0; if(ra.pc==0xA86u)return;
            yR=&ra;yY=0;yDepth=0;yHit=0;yForce=k<0?0:cand[k];
            arm(getenv("NBR")?15:150); if((sig=sigsetjmp(jb,1))==0){yOn=1;rc=e->fn(ma,&ra); yOn=0; if(yY==3&&(rc!=0||ra.pc!=0xA86u))yflag(1,(uintptr_t)e->fn); if(yY&&yY!=3&&rc!=0)yflag(1,(uintptr_t)e->fn);} yOn=0; arm(0);
            if(k<0){ if(yHit)yprint("YF"); break; }
            if(yAlt==0){ if(!yHit)break; memcpy(m0,yMsg,300); continue; }
            int h=yHit; if(!h)yHit=9; else memcpy(yMsg,m0,300);
            if(!h)memcpy(yMsg,m0,300);
            yprint(h?"YF":"YA");
        } yAlt=0;
        if(k<0){nc=yNc;memcpy(cand,yCand,sizeof(uintptr_t)*(size_t)nc);}
    }
    (void)v;(void)pi;
}
static void NOI yd_end(void){for(int i=0;i<1<<17;i++)if(yT[i].s&&yT[i].n)printf("YT %lx %d\n",(long)yT[i].s,yT[i].n);}
