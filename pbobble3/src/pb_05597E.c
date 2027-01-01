/* ROM 0x05597E: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; calls 0x002E32 mid-routine inside Pb_002E0E which runs unlk a6 ; rts and never returns to 0x05599E): compute palette queue args from D0-D3/A0 and call 0x002E32. */
#include "pb_auto.h"

/* helper 0x002E32 (mid-routine inside Pb_002E0E): write 8-byte palette entry at 0x4130C0+D2.w, set A5-0x235E=2, increment A5-0x2360, then run movem/unlk a6/rts. */
static int sub_002E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = 0x004130C0u;                          /* 0x002E32 lea.l $4130c0.l, a2 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];

    a2 += (uint32_t)(int32_t)(int16_t)d2w;              /* 0x002E38 adda.w d2, a2 */
    d0w = (uint16_t)(d0w << 6);                         /* 0x002E3A lsl.w #$6, d0 */
    wr16(m, a2, d1w);                                   /* 0x002E3C move.w d1, (a2) */
    wr32(m, a2 + 2u, r->a[0]);                          /* 0x002E3E move.l a0, $2(a2) */
    wr16(m, a2 + 6u, d0w);                              /* 0x002E42 move.w d0, $6(a2) */
    wr16(m, a5 - 0x235Eu, 2u);                          /* 0x002E46 move.w #$2, -$235e(a5) */
    wr16(m, a5 - 0x2360u, (uint16_t)(rd16(m, a5 - 0x2360u) + 1u)); /* 0x002E4C addq.w #$1, -$2360(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x002E50 movem.l (a7)+, d0-d2/a0/a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;

    r->a[7] = r->a[6];                                  /* 0x002E54 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->sr &= 0xF0FFu;                                   /* 0x002E56 andi.w #$f0ff, sr */
    r->a[7] += 4u;                                      /* 0x002E5A rts */
    return 0;
}

int Pb_05597E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];

    r->a[7] = save_sp;                                  /* 0x05597E movem.l d0-d3/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, a0);

    d2w = (uint16_t)(d2w << 6);                         /* 0x055982 lsl.w #$6, d2 */
    d3w = (uint16_t)(d3w << 2);                         /* 0x055984 lsl.w #$2, d3 */
    d2w = (uint16_t)(d2w + d3w);                        /* 0x055986 add.w d3, d2 */
                                                        /* 0x055988 andi.w #$ffff, d2 */
    d0w = (uint16_t)(d0w << 2);                         /* 0x05598C lsl.w #$2, d0 */
    a0 += (uint32_t)(int32_t)(int16_t)d0w;              /* 0x05598E adda.w d0, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0;

    push_word(m, r, d1w);                               /* 0x055990 move.w d1, -(a7) */
    push_word(m, r, 0x0000u);                           /* 0x055992 clr.w -(a7) */
    push_long(m, r, r->d[2]);                           /* 0x055994 move.l d2, -(a7) */
    push_long(m, r, a0);                                /* 0x055996 move.l a0, -(a7) */
    push_long(m, r, 0x0005599Eu);                       /* 0x055998 jsr $2e32.l */
    sub_002E32(m, r);
    return 0;

    r->a[7] += 12u;                                     /* 0x05599E lea.l $c(a7), a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0559A2 movem.l (a7)+, d0-d3/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0559A6 rts */
    return 0;
}
