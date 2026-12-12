/* ROM 0x08905A: Release target locks and retire the current entry of a 24-byte object list. */
#include "gl_auto.h"

static void save_pair(const f3mem_t *m, f3regs_t *r)
{
    push_long(m,r,r->a[1]);
    push_long(m,r,r->a[0]);
}

static void restore_pair(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m,r->a[7]);
    r->a[1] = rd32(m,r->a[7]+4);
    r->a[7] += 8;
}

static int next_entry(const f3mem_t *m, f3regs_t *r, unsigned exit_pc)
{
    r->a[3] += 24; /* 0x089070, 0x08904A */
    uint16_t n = rd16(m,r->a[7])-1; /* 0x089074, 0x08904E */
    wr16(m,r->a[7],n);
    if ((int16_t)n >= 0) { /* 0x089076, 0x089050 */
        r->pc = 0x088F2C;
        return 0;
    }
    r->a[7] += 2; /* 0x08907A, 0x089054 */
    r->a[6] = rd32(m,r->a[7]); /* 0x08907C, 0x089056 */
    r->a[7] += 4;
    r->pc = exit_pc; /* explicit exit before 0x08907E or 0x089058 RTS */
    return 0;
}

int Gl_08905A(const f3mem_t *m, f3regs_t *r)
{
    save_pair(m,r); /* 0x08905A */
    r->a[0] = r->a[3]+4; /* 0x08905E */
    push_long(m,r,0x089068); /* 0x089062 */
    if (Gl_030884(m,r)<0) return -1;
    restore_pair(m,r); /* 0x089068 */
    wr16(m,r->a[3],0xFFFF); /* 0x08906C */
    return next_entry(m,r,0x08907E);
}

/* Alternative entries below are outside the captured retirement path. */
static uint32_t divs_word(uint32_t v, int16_t divisor)
{
    int64_t dividend = (int32_t)v;
    int64_t q = dividend/divisor;
    if (q < -32768 || q > 32767) return v;
    return ((uint32_t)(dividend%divisor)<<16) | (uint16_t)q;
}

/* 0x089080 and 0x0890DE (no capture reaches them yet, not counted) */
static inline int update_entry(const f3mem_t *m, f3regs_t *r, int small)
{
    uint32_t *d = r->d, *a = r->a;
    uint32_t p = a[3], b = a[5];
    int draw = 0;
    /* DATA 0x0890C6-0x0890DD: sound trigger bytes indexed at 0x089108 */
    if (!small) {
        uint8_t age = rd8(m,p+2); /* 0x0890DE, 0x0890E2 */
        d[7] = (d[7]&~255u)|age;
        if (age < 128) {
            d[7] = (d[7]&~255u)|++age; /* 0x0890E6 */
            if (age>=48) { /* 0x0890E8, 0x0890EC */
                wr16(m,p,65535); /* 0x0891A2 */
                goto next; /* 0x0891A6 */
            }
            wr8(m,p+2,age); /* 0x0890F0 */
            save_pair(m,r); /* 0x0890F4 */
            if (!(age&1)) { /* 0x0890F8, 0x0890FC */
                d[0] = set_word(d[0],age>>1); /* 0x089100..0x089104 */
                if (rd8(m,0x0890C6+(age>>1))) { /* 0x089108, 0x08910C */
                    push_word(m,r,0x58); /* 0x08910E */
                    push_long(m,r,0x089118); /* 0x089112 */
                    if ((int8_t)rd8(m,b-0x5D1C)<0 ||
                        (rd8(m,b-0x5D50) && rd8(m,b-0x5CF7))) return -1;
                    a[7]+=6; /* 0x089118 sound disabled */
                }
                uint32_t seed = rd32(m,b-0x7F0A); /* 0x08911A, 0x08911E */
                if (age>16 && !(age&2)) { /* 0x089120..0x08912A */
                    d[6]=((seed>>16)&0x3FFF)-0x1FFFu; /* 0x08912C, 0x089132 */
                    d[6]+=(int32_t)d[6]<0 ? -0x3000 : 0x3000; /* 0x089138..0x089148 */
                } else d[6]=((seed>>16)&0x7FFF)-0x3FFFu; /* 0x08914A, 0x089150 */
                d[5]=(seed&0x1FFF)-0xFFFu; /* 0x089156..0x089160 */
                d[0]=rd32(m,p+8)+d[5]; /* 0x089166, 0x08916C */
                d[1]=rd32(m,p+12)+d[6]; /* 0x08916E */
                d[2]=rd32(m,p+16);
                d[3]=0x4E; d[4]=0; /* 0x089170, 0x089172 */
                push_long(m,r,0x08917A); /* 0x089174 */
                return -1; /* 0x03A606 allocation */
            }
            wr32(m,p+12,rd32(m,p+12)+512); /* 0x08918E */
            restore_pair(m,r); /* 0x089196 */
            d[6]=set_word(d[6],0xF2); /* 0x08919A, 0x08919E */
        } else {
            if ((int16_t)rd16(m,p+22)<=-184) return Gl_08905A(m,r); /* 0x0891AA, 0x0891B0 */
            d[6]=set_word(d[6],0xF2); /* 0x0891B4 */
            save_pair(m,r); /* 0x0891B8 */
            a[0]=p+4; /* 0x0891BC */
            push_long(m,r,0x0891C6); /* 0x0891C0 */
            if (Gl_0307F8(m,r)<0) return -1;
            if ((uint16_t)d[1]) { /* 0x0891C6 */
                d[0]=set_word(d[0],d[1]&0x3FFF); /* 0x0891C8, 0x0891CA */
                uint16_t hp=rd16(m,p+20)-d[0]; /* 0x0891CE */
                wr16(m,p+20,hp);
                if ((int16_t)hp<0) { /* 0x0891D2 */
                    d[0]=4096; /* 0x0891D4 */
                    push_long(m,r,0x0891E0); /* 0x0891DA */
                    if (Gl_001F24(m,r)<0) return -1;
                    wr16(m,b-0x4732,rd16(m,b-0x4732)+3); /* 0x0891E0 */
                    a[0]=p+4; /* 0x0891E4 */
                    push_long(m,r,0x0891EE); /* 0x0891E8 */
                    if (Gl_030884(m,r)<0) return -1;
                    d[3]=23; /* 0x0891EE */
                    for (int i=0;i<3;i++) d[i]=rd32(m,p+8+4*i); /* 0x0891F0 */
                    d[2]-=2048; d[4]=256; /* 0x0891F6, 0x0891FC */
                    push_long(m,r,0x089208); /* 0x089202 */
                    return -1; /* 0x03A606 */
                }
                if (rd16(m,b-0x7F62)) d[6]=2; /* 0x089222..0x089228 */
            }
            restore_pair(m,r); /* 0x08922A */
        }
        draw = a[0]>a[1]; /* 0x08922E, 0x089230 */
    }
    if (draw) {
        for (unsigned i=0;i<11;i++) { /* 0x089234..0x0892CC */
            a[0]-=8;
            wr16(m,a[0],i==0 ? 0x7500 : (i&1 ? 0xCD00 : 0x7D00));
            a[0]-=8;
            wr16(m,a[0],rd16(m,0x0CBB5C+2*(i^1)));
        }
        a[0]-=8; /* 0x0892CE */
        d[6]=set_word(d[6],d[6]+0x900); /* 0x0892D0 */
        wr16(m,a[0],d[6]); /* 0x0892D4 */
        d[1]=rd8(m,p+3)<<6; /* 0x0892D6..0x0892DC */
    }
    /* Shared projection 0x089080..0x0890A0, 0x0892DE..0x0892EE, 0x089362..0x089382 */
    d[2]=set_word(d[2],rd16(m,p+17)+256);
    if (!(uint16_t)d[2]) return -1;
    d[0]=divs_word(rd32(m,p+8)-rd32(m,b-0x2968),d[2]);
    if (draw) {
        d[3]=set_word(d[3],d[0]); /* 0x0892F0 */
        uint32_t base=a[6]+(int16_t)d[1];
        d[0]=set_word(d[0],(d[0]-rd16(m,base+4))&4095); /* 0x0892F2, 0x0892F6 */
        a[0]-=2; wr16(m,a[0],d[0]); /* 0x0892FA */
    }
    uint32_t y=rd32(m,p+12)+rd32(m,a[4]+28); /* 0x0892FC, 0x089300 */
    wr32(m,p+12,y); /* 0x089304 */
    d[draw?0:1]=divs_word(y,d[2]); /* 0x089308 */
    wr16(m,p+22,d[draw?0:1]); /* 0x08930C */
    if (draw) {
        d[4]=set_word(d[4],d[0]); /* 0x08930A */
        d[0]=set_word(d[0],(d[0]-rd16(m,a[6]+14+(int16_t)d[1]))&4095); /* 0x089310, 0x089314 */
        a[0]-=2; wr16(m,a[0],d[0]); /* 0x089318 */
        d[0]=set_word(d[0],257*rd8(m,p+3)); /* 0x08931A..0x089320 */
        a[0]-=2; wr16(m,a[0],d[0]); /* 0x089324 */
    }
    if (small || (int8_t)rd8(m,p+2)<0) { /* 0x089326, 0x08932A, 0x089386, 0x08938A */
        save_pair(m,r); /* 0x0890A4, 0x08932E, 0x08938E */
        if (draw) {
            d[0]=set_word(d[0],d[3]); /* 0x089332 */
            d[1]=set_word(d[1],d[4]); /* 0x089334 */
        }
        /* 0x0890A8..0x0890BA, 0x089336..0x08934E, 0x089392..0x0893AA */
        d[2]=small ? 2 : set_word(rd32(m,p+20),2);
        d[3]=small ? 2 : 4;
        d[4]=(d[4]&~255u)|rd8(m,p+3);
        for (int i=0;i<3;i++) d[5+i]=rd32(m,p+8+4*i);
        a[0]=p+4;
        push_long(m,r,small ? 0x0890C0 : draw ? 0x089354 : 0x0893B0);
        if (Gl_030446(m,r)<0) return -1;
        restore_pair(m,r); /* 0x0890C0, 0x089354, 0x0893B0 */
    }
    if (draw) { a[0]-=2; wr16(m,a[0],rd16(m,0x0CBB70)); } /* 0x089358 */
next:
    return next_entry(m,r,0x089058); /* 0x0890C4, 0x08935E, 0x0893B4 */
}

/* 0x08917A and 0x089208 after 0x03A606 (no capture reaches them yet, not counted) */
static inline void finish_effect(const f3mem_t *m, f3regs_t *r, int destroyed)
{
    uint32_t p=r->a[1];
    if (!(r->sr&4)) { /* 0x08917A, 0x089208 */
        wr32(m,p+24,0); /* 0x08917C, 0x08920A */
        wr32(m,p+28,destroyed ? 0 : rd32(m,r->a[5]-0x294C)); /* 0x089180, 0x089212 */
        wr32(m,p+32,destroyed ? 0 : 0xFFFFFF00u); /* 0x089186, 0x08920E */
    }
    if (destroyed) {
        wr8(m,r->a[3]+2,0); /* 0x089216 */
        restore_pair(m,r); /* 0x08921A */
        r->pc=0x08904A; /* 0x08921E */
    } else r->pc=0x08918E;
}

/* 0x0893B8 (no capture reaches it yet, not counted) */
static inline int spawn_row(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p=r->a[4];
    r->d[0]=set_word(r->d[0],(rd8(m,p+18)&63)-1); /* 0x0893B8..0x0893C0 */
    wr16(m,p+106,r->d[0]); /* 0x0893C2 */
    r->d[2]=rd8(m,p+65); /* 0x0893C6, 0x0893C8 */
    for (unsigned i=0;i<2;i++) { /* 0x0893CC..0x0893EC */
        push_long(m,r,i ? 0x0893E8 : 0x0893D6);
        r->a[0]=i ? 0x009EF6 : 0x009F76;
        int16_t trig=rd16(m,r->a[0]+2*rd8(m,p+64));
        r->a[7]+=4;
        r->d[0]=(trig*(int16_t)r->d[2])>>6;
        wr32(m,p+96+4*i,r->d[0]);
    }
    r->d[4]=(rd32(m,p+64)&0xFF00)|(rd8(m,p+18)&192); /* 0x0893F0..0x0893FE */
    wr32(m,p+108,r->d[4]); /* 0x089402 */
    r->d[7]=(uint16_t)(rd8(m,p+17)-1); /* 0x089406..0x08940C */
    if ((int16_t)r->d[7]<0) { /* 0x08940E */
        wr16(m,p,0); /* 0x08945A */
        r->a[7]+=4; /* 0x08945C */
        return 0;
    }
    wr16(m,p+104,r->d[7]); /* 0x089412 */
    wr32(m,p+4,0x08941E); /* 0x089416 */
    r->d[0]=rd32(m,p+8); r->d[1]=rd32(m,p+12); /* 0x08941E */
    r->d[3]=49; /* 0x089424 */
    r->d[4]=rd32(m,p+108); /* 0x089426 */
    push_long(m,r,0x089430); /* 0x08942A */
    return -1; /* 0x03A3B8 */
}

static inline void after_spawn(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p=r->a[4];
    uint16_t left=rd16(m,p+104)-1; /* 0x089430 */
    wr16(m,p+104,left);
    if ((int16_t)left<0) wr16(m,p,0); /* 0x089434, 0x08945A */
    else {
        r->d[0]+=rd32(m,p+96); /* 0x089436 */
        r->d[1]+=rd32(m,p+100); /* 0x08943A */
        wr32(m,p+8,r->d[0]); wr32(m,p+12,r->d[1]); /* 0x08943E */
        uint32_t v=r->d[4]; /* 0x089444..0x08944A */
        r->d[4]=(v&~0xFF00u)|((v+(rd8(m,p+67)<<8))&0xFF00);
        wr32(m,p+108,r->d[4]); /* 0x08944C */
        uint16_t delay=rd16(m,p+106); /* 0x089450 */
        wr16(m,p+52,delay);
        if ((int16_t)delay<0) { r->pc=0x08941E; return; } /* 0x089456 */
    }
    r->a[7]+=4; /* 0x089458, 0x08945C */
}

/* 0x08945E..0x0894CC overlaps the existing Gl_08945E translation. */
static inline int diving_enemy(const f3mem_t *m, f3regs_t *r)
{
    return Gl_08945E(m,r);
}
