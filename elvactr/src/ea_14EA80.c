/* ROM 0x14EA80: append three sprite-list entries (0x34,0x10 / 0x34,0x70 /
 * 0x34,0xD0 ; gfx ptrs 0x50A32 / 0x4C89A / 0x48FD2) to the list at A5+0x1D04,
 * one entry per pass while the counter at A5+0x1CF2 is non-zero:
 *
 *   14EA80  movem.l {A0},-(SP)
 *   14EA84  D0 = word (A5+0x3750) ; 14EA88 if word (A5+0x1CF2) == 0 skip to 14EAB8
 *   14EA8E  entry A: words 0,0 ; word table(0x14EB26)[D0.w] ; 0x34 ; 0x10 ; 0,0 ;
 *           long 0x00050A32 ; (A5+0x1CF2)-- ; A5+0x1D04 = A0
 *   14EAB8  D0 = word (A5+0x3756) ; if word (A5+0x1CF2) == 0 skip to 14EAEC
 *   14EAC2  entry B: words 0,0 ; word table(0x14EB2A)[D0.w] ; 0x34 ; 0x70 ; 0,0 ;
 *           long 0x0004C89A ; (A5+0x1CF2)-- ; A5+0x1D04 = A0
 *   14EAEC  D0 = word (A5+0x375C) ; if word (A5+0x1CF2) == 0 skip to 14EB20
 *   14EAF6  entry C: words 0,0 ; word table(0x14EB2E)[D0.w] ; 0x34 ; 0xD0 ; 0,0 ;
 *           long 0x00048FD2 ; (A5+0x1CF2)-- ; A5+0x1D04 = A0
 *   14EB20  movem.l (SP)+,{A0} ; rts
 *
 * Only D0's low word (three .w loads) and the Work RAM sprite cursor/counter change;
 * A0 is saved and restored. The three word tables are the overlapping pairs
 * 0x14EB26 {0x0006,0x0000}, 0x14EB2A {0x0008,0x0002}, 0x14EB2E {0x000A,0x0004},
 * each indexed by the sign-extended D0.w at scale 2 (0x14EA96 is full format,
 * base = its extension word). */
#include "ea_auto.h"

int Ea_14EA80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a0;
    uint32_t idx;
    uint16_t v;

    wr32(m, sp - 4u, r->a[0]);                     /* 0x14EA80 movem.l {A0},-(SP) */
    r->a[7] = sp - 4u;

    d0 = rd16(m, a5 + 0x3750u);                    /* 0x14EA84 move.w A5+0x3750,D0 */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {             /* 0x14EA88 tst.w / 0x14EA8C beq */
        a0 = rd32(m, a5 + 0x1D04u);                /* 0x14EA8E movea.l A5+0x1D04,A0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EA92 clr.w -(A0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EA94 clr.w -(A0) */
        idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        v = rd16(m, (uint32_t)(0x14EB26 + (int32_t)(idx * 2u))); /* 0x14EA96 */
        a0 -= 2u; wr16(m, a0, v);
        a0 -= 2u; wr16(m, a0, 0x0034u);            /* 0x14EA9E */
        a0 -= 2u; wr16(m, a0, 0x0010u);            /* 0x14EAA2 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EAA6 clr.w -(A0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EAA8 clr.w -(A0) */
        a0 -= 4u; wr32(m, a0, 0x00050A32u);        /* 0x14EAAA move.l #$50A32,-(A0) */
        wr16(m, a5 + 0x1CF2u,                           /* 0x14EAB0 subq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                 /* 0x14EAB4 move.l A0,A5+0x1D04 */
    }

    d0 = rd16(m, a5 + 0x3756u);                    /* 0x14EAB8 move.w A5+0x3756,D0 */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {             /* 0x14EABC tst.w / 0x14EAC0 beq */
        a0 = rd32(m, a5 + 0x1D04u);                /* 0x14EAC2 movea.l A5+0x1D04,A0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EAC6 clr.w -(A0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EAC8 clr.w -(A0) */
        idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        v = rd16(m, (uint32_t)(0x14EB2A + (int32_t)(idx * 2u))); /* 0x14EACA */
        a0 -= 2u; wr16(m, a0, v);
        a0 -= 2u; wr16(m, a0, 0x0034u);            /* 0x14EAD2 */
        a0 -= 2u; wr16(m, a0, 0x0070u);            /* 0x14EAD6 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EADA clr.w -(A0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EADC clr.w -(A0) */
        a0 -= 4u; wr32(m, a0, 0x0004C89Au);        /* 0x14EADE move.l #$4C89A,-(A0) */
        wr16(m, a5 + 0x1CF2u,                           /* 0x14EAE4 subq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                 /* 0x14EAE8 move.l A0,A5+0x1D04 */
    }

    d0 = rd16(m, a5 + 0x375Cu);                    /* 0x14EAEC move.w A5+0x375C,D0 */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {             /* 0x14EAF0 tst.w / 0x14EAF4 beq */
        a0 = rd32(m, a5 + 0x1D04u);                /* 0x14EAF6 movea.l A5+0x1D04,A0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EAFA clr.w -(A0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EAFC clr.w -(A0) */
        idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        v = rd16(m, (uint32_t)(0x14EB2E + (int32_t)(idx * 2u))); /* 0x14EAFE */
        a0 -= 2u; wr16(m, a0, v);
        a0 -= 2u; wr16(m, a0, 0x0034u);            /* 0x14EB06 */
        a0 -= 2u; wr16(m, a0, 0x00D0u);            /* 0x14EB0A */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB0E clr.w -(A0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB10 clr.w -(A0) */
        a0 -= 4u; wr32(m, a0, 0x00048FD2u);        /* 0x14EB12 move.l #$48FD2,-(A0) */
        wr16(m, a5 + 0x1CF2u,                           /* 0x14EB18 subq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                 /* 0x14EB1C move.l A0,A5+0x1D04 */
    }

    /* 0x14EA84/0x14EAB8/0x14EAEC: the three .w loads replace only D0's low
     * word, so the entry high word survives (capture: 0x0041 kept). */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0x0000FFFFu);
    r->a[0] = rd32(m, sp - 4u);                    /* 0x14EB20 movem.l (SP)+,{A0} */
    r->a[7] = sp + 4u;                             /* 0x14EB24 rts pops the return PC */
    return 0;
}
