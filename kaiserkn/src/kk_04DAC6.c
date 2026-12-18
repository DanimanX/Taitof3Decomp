/* ROM 0x04DAC6: initialize animation slot +4(A2) from script A0 via 0x04DAD0 and randomize delays via 0x04DB6C. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at A5-0x1E40 into D0.w. */
static int sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x1E40u);               /* 0x001FFA move.w -$1e40(a5), d0 */

    d0 ^= 0x9630u;                                    /* 0x001FFE eori.w #$9630, d0 */
    d0 = (uint16_t)(d0 - 0x6553u);                    /* 0x002002 subi.w #$6553, d0 */
    d0 = (uint16_t)((d0 << 2) | (d0 >> 14));          /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0);                        /* 0x002008 move.w d0, -$1e40(a5) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                    /* 0x00200C rts */
    return 0;
}

/* ROM 0x04DAD0: set up animation slot A1 = A2+4 from A0 relative to A6 and find end of script. */
static int sKk_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                            /* 0x04DAD0 lea.l $4(a2), a1 */
    uint32_t d0 = a0 - a6;                            /* 0x04DAD4..0x04DAD6 move.l a0, d0 ; sub.l a6, d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                        /* 0x04DAD8 move.w d0, (a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                 /* 0x04DADA move.b $1(a0), $4(a1) */
    wr8(m, a1 + 5u, 0u);                              /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                             /* 0x04DAE4 clr.w $2(a1) */

    do {
        w = (int16_t)rd16(m, a0);                     /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                 /* 0x04DAEA bpl.b $4dae8 */

    d0 = a0 - a6;                                     /* 0x04DAEC..0x04DAEE move.l a0, d0 ; sub.l a6, d0 */
    wr16(m, a2 + 2u, (uint16_t)d0);                   /* 0x04DAF0 move.w d0, $2(a2) */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                    /* 0x04DAF4 rts */
    return 0;
}

/* ROM 0x04DB6C: seed random initial timer +2(A1) and loop counter +5(A1) from parameters at A4. */
static int sKk_04DB6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    r->a[7] -= 8u;                                    /* 0x04DB6C movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    push_long(m, r, 0x0004DB74u);                     /* 0x04DB70 jsr $1ffa.w */
    sKk_001FFA(m, r);
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 4u);  /* 0x04DB74 move.w $4(a4), d1 */
    d0 = (uint32_t)(uint16_t)r->d[0] * (uint32_t)(uint16_t)d1; /* 0x04DB78 mulu.w d1, d0 */
    d0 = (d0 >> 16) | (d0 << 16);                     /* 0x04DB7A swap d0 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 6u);       /* 0x04DB7C move.w $6(a4), d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1); /* 0x04DB80 add.w d1, d0 */
    wr16(m, a1 + 2u, (uint16_t)d0);                   /* 0x04DB82 move.w d0, $2(a1) */
    r->d[0] = d0;
    r->d[1] = d1;

    push_long(m, r, 0x0004DB8Au);                     /* 0x04DB86 jsr $1ffa.w */
    sKk_001FFA(m, r);
    d1 = rd8(m, a4 + 8u);                             /* 0x04DB8A..0x04DB8C moveq #0, d1 ; move.b $8(a4), d1 */
    d0 = (uint32_t)(uint16_t)r->d[0] * (uint32_t)(uint16_t)d1; /* 0x04DB90 mulu.w d1, d0 */
    d0 = (d0 >> 16) | (d0 << 16);                     /* 0x04DB92 swap d0 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 9u);        /* 0x04DB94 move.b $9(a4), d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1); /* 0x04DB98 add.w d1, d0 */
    wr8(m, a1 + 5u, (uint8_t)d0);                     /* 0x04DB9A move.b d0, $5(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                  /* 0x04DB9E movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                   /* pop d0-d1 and 0x04DBA2 rts */
    return 0;
}

int Kk_04DAC6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0004DACAu);                     /* 0x04DAC6 jsr $4dad0(pc) */
    sKk_04DAD0(m, r);

    push_long(m, r, 0x0004DACEu);                     /* 0x04DACA jsr $4db6c(pc) */
    sKk_04DB6C(m, r);

    r->a[7] += 4u;                                    /* 0x04DACE rts */
    return 0;
}
