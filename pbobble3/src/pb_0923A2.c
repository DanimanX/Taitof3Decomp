/* ROM 0x0923A2: advance bouncing sprite object at A4, draw via Pb_002A70, and update continuation (A6). */
#include "pb_auto.h"

int Pb_0923A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4 + 0u);                  /* 0x0923A2 movem.l (a4), d0-d5 */
    uint32_t d1 = rd32(m, a4 + 4u);
    uint32_t d2 = rd32(m, a4 + 8u);
    uint32_t d3 = rd32(m, a4 + 12u);
    uint32_t d4 = rd32(m, a4 + 16u);
    uint32_t d5 = rd32(m, a4 + 20u);
    uint32_t d6;
    uint32_t d7;

    d3 += 0xFFFFF000u;                              /* 0x0923A6 addi.l #$fffff000, d3 */
    d1 += d3;                                       /* 0x0923AC add.l d3, d1 */
    d6 = d2;                                        /* 0x0923AE move.l d2, d6 */
    d6 = (uint32_t)((int32_t)d6 >> 4);              /* 0x0923B0 asr.l #$4, d6 */
    d2 -= d6;                                       /* 0x0923B2 sub.l d6, d2 */
    d0 += d2;                                       /* 0x0923B4 add.l d2, d0 */
    d4 = set_word(d4, (uint16_t)(d4 - 0x0010u));    /* 0x0923B6 subi.w #$10, d4 */
    d5 = set_word(d5, (uint16_t)d4);                /* 0x0923BA move.w d4, d5 */
    d5 = set_word(d5, (uint16_t)d5 >> 4);           /* 0x0923BC lsr.w #$4, d5 */
    d6 = 0u;                                        /* 0x0923BE moveq #$0, d6 */
    d6 = set_word(d6, (uint16_t)(0u - (uint16_t)d5)); /* 0x0923C0 sub.w d5, d6 */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x0923C2 swap d6 */
    if ((int32_t)d0 <= (int32_t)d6) {               /* 0x0923C4..0x0923C6 cmp.l d6, d0 ; bgt.w $923ce */
        d0 = d6;                                    /* 0x0923CA move.l d6, d0 */
        d2 = (uint32_t)(-(int32_t)d2);              /* 0x0923CC neg.l d2 */
    }

    d6 = 0u;                                        /* 0x0923CE moveq #$0, d6 */
    d6 = set_word(d6, 0x0130u);                     /* 0x0923D0 move.w #$130, d6 */
    d6 = set_word(d6, (uint16_t)(d6 + d5));         /* 0x0923D4 add.w d5, d6 */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x0923D6 swap d6 */
    if ((int32_t)d0 >= (int32_t)d6) {               /* 0x0923D8..0x0923DA cmp.l d6, d0 ; blt.w $923e2 */
        d0 = d6;                                    /* 0x0923DE move.l d6, d0 */
        d2 = (uint32_t)(-(int32_t)d2);              /* 0x0923E0 neg.l d2 */
    }

    d6 = d0;                                        /* 0x0923E2 move.l d0, d6 */
    d7 = d1;                                        /* 0x0923E4 move.l d1, d7 */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x0923E6 swap d6 */
    d7 = (d7 << 16) | (d7 >> 16);                   /* 0x0923E8 swap d7 */
    d5 = set_word(d5, (uint16_t)d4);                /* 0x0923EA move.w d4, d5 */
    d5 = set_word(d5, (uint16_t)d5 >> 5);           /* 0x0923EC lsr.w #$5, d5 */
    d6 = set_word(d6, (uint16_t)(d6 + d5));         /* 0x0923EE add.w d5, d6 */
    d7 = set_word(d7, (uint16_t)(d7 + d5));         /* 0x0923F0 add.w d5, d7 */
    d5 = set_word(d5, (uint16_t)d4);                /* 0x0923F2 move.w d4, d5 */
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 << 8)); /* 0x0923F4 lsl.w #$8, d5 */
    d5 = (d5 & 0xFFFFFF00u) | (d4 & 0xFFu);         /* 0x0923F6 move.b d4, d5 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;

    push_word(m, r, 0u);                            /* 0x0923F8 move.w #$0, -(a7) */
    push_word(m, r, 0x01ACu);                       /* 0x0923FC move.w #$1ac, -(a7) */
    push_word(m, r, (uint16_t)d7);                  /* 0x092400 move.w d7, -(a7) */
    push_word(m, r, (uint16_t)d6);                  /* 0x092402 move.w d6, -(a7) */
    push_word(m, r, (uint16_t)d5);                  /* 0x092404 move.w d5, -(a7) */
    push_long(m, r, 0x0001995Eu);                   /* 0x092406 move.l #$1995e, -(a7) */
    push_long(m, r, 0x00092412u);                   /* 0x09240C jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) {
        return -1;
    }
    r->a[7] += 14u;                                 /* 0x092412 lea.l $e(a7), a7 */

    if (rd8(m, a5 + 0x3026u) != 0u) {               /* 0x092416..0x09241A tst.b $3026(a5) ; bne.w $924aa */
        wr32(m, a6, 0u);                            /* 0x0924AA clr.l (a6) */
        r->a[7] += 4u;                              /* 0x0924AC rts */
        return 0;
    }

    if ((int16_t)(r->d[4] & 0xFFFFu) > 0) {         /* 0x09241E..0x092420 tst.w d4 ; bgt.w $92396 */
        wr32(m, a4 + 0u, r->d[0]);                  /* 0x092396 movem.l d0-d5, (a4) */
        wr32(m, a4 + 4u, r->d[1]);
        wr32(m, a4 + 8u, r->d[2]);
        wr32(m, a4 + 12u, r->d[3]);
        wr32(m, a4 + 16u, r->d[4]);
        wr32(m, a4 + 20u, r->d[5]);
        wr32(m, a6, 0x000923A2u);                   /* 0x09239A move.l #$923a2, (a6) */
        r->a[7] += 4u;                              /* 0x0923A0 rts */
        return 0;
    }

    r->d[4] = 0u;                                   /* 0x092424 moveq #$0, d4 */
    wr32(m, a4 + 0u, r->d[0]);                      /* 0x092426 movem.l d0-d4, (a4) */
    wr32(m, a4 + 4u, r->d[1]);
    wr32(m, a4 + 8u, r->d[2]);
    wr32(m, a4 + 12u, r->d[3]);
    wr32(m, a4 + 16u, r->d[4]);
    wr32(m, a6, 0x00092432u);                       /* 0x09242A move.l #$92432, (a6) */
    r->a[7] += 4u;                                  /* 0x092430 rts */
    return 0;
}
