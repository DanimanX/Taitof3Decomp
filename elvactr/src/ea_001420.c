/* ROM 0x001420: TRAP #1 handler, the task creator. It picks a free slot from
 * the 16-bit task mask at A5-0x7D0C (arg2 = a requested slot, 0 = scan up from
 * slot 0, >= 0x10 = scan down from slot 15), marks it used, clears the
 * A5-0x7C80 per-slot word, stores (A5-0x7D0E)<<16 in the A5+0xC table slot and
 * builds a fake exception frame on the slot's stack from the ROM table at
 * 0x1910 so the scheduler can start the task at 0x13F2 with the caller's
 * D0-D7/A0-A6:
 *
 *   001420  movem.l d6-d7/a0-a1,-(a7) ; d6 = long[A5-0x7D0C]
 *   00142E  d0 = long at SP+0xC (arg2)
 *   001434  slot scan (up while d0 < 0x10, down from 15 when arg2 >= 0x10)
 *   001458  d7 = slot ; bset.l d7,d6 ; a used slot returns d0 = 0
 *   001462  long[A5-0x7D0C] = d6 ; word[A5-0x7C80 + slot*4] = 0xFFFF when
 *           slot*2 < 0x20 ; long[A5-0x7D0C+0xC + slot*4] = (A5-0x7D0E)<<16
 *   001488  a1 = long[0x1910 + slot*4]  (the slot's stack top)
 *   00148C  push arg3, 0x13F2, word 0, arg1, word 0x2000, A2-A6, then its own
 *           saved D6,D7,A0,A1 and finally D0-D5 (slot in D0)
 *   0014B6  long[A5-0x7D50 + slot*4] = the new SP
 *   0014BE  movem.l (a7)+,d6-d7/a0-a1 ; rte
 *
 * The handler's own frame at entry: (SP)..0xF = its saved D6,D7,A0,A1 (from
 * 0x001424), 0x10 = SR / 0x12 = PC / 0x16 = vector, and the arguments above:
 * 0x18(a7) = arg1, 0x1C(a7) = arg2 (slot), 0x20(a7) = arg3. */
#include "ea_auto.h"

int Ea_001420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a1p, a0p, p, a1t;
    uint32_t d0 = 0u, d6, d7 = r->d[7], bit;
    uint16_t slot;

    /* 0x001420 ori.w #$700,sr (supervisor already) */
    /* 0x001424 movem.l d6-d7/a0-a1,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, sp - 16u, r->d[6]);
    wr32(m, sp - 12u, r->d[7]);
    wr32(m, sp - 8u, r->a[0]);
    wr32(m, sp - 4u, r->a[1]);

    a1p = a5 - 0x7D0Cu;                                 /* 0x001428 */
    d6 = rd32(m, a1p);                                  /* 0x00142C */
    d0 = rd32(m, sp + 0x0Cu);                           /* 0x00142E 0x1C(a7) */
    if (d0 == 0u) {                                     /* 0x001432 bne */
L_1434:
        if ((d6 & (1u << (d0 & 31u))) == 0u)            /* 0x001434 btst/beq */
            goto L_1458;
        d0 = (d0 & 0xFFFF0000u) | ((d0 + 1u) & 0xFFFFu); /* 0x001438 */
        if ((uint16_t)d0 < 0x10u)                       /* 0x00143A/0x00143E */
            goto L_1434;
        d0 = 0u;                                        /* 0x001440 */
        goto L_14BE;
    }
    /* 0x001444: */
    if ((uint16_t)d0 < 0x10u)                           /* 0x001448 bcs */
        goto L_1458;
    d0 = 0x0Fu;                                         /* 0x00144A moveq */
L_144C:
    if ((d6 & (1u << (d0 & 31u))) == 0u)                /* 0x00144C */
        goto L_1458;
    d0 = (uint16_t)(d0 - 1u);                           /* 0x001450 dbra d0 */
    if (d0 != 0xFFFFu)
        goto L_144C;
    d0 = 0u;                                            /* 0x001454 */
    goto L_14BE;

L_1458:
    d7 = (d7 & 0xFFFF0000u) | ((uint16_t)d0);           /* 0x001458 move.w d0,d7 */
    bit = 1u << (d7 & 31u);                             /* 0x00145A bset.l d7,d6 */
    if ((d6 & bit) != 0u) {                             /* 0x00145C beq */
        d0 = 0u;                                        /* 0x00145E */
        goto L_14BE;
    }
    d6 |= bit;
    wr32(m, a1p, d6);                                   /* 0x001462 */
    a0p = a5 - 0x7C80u;                                 /* 0x001464 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + (uint16_t)d7); /* 0x001468 */
    if ((uint16_t)d7 < 0x20u)                           /* 0x00146A bcc */
        wr16(m, a0p + (uint16_t)d7, 0xFFFFu);           /* 0x001470 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + (uint16_t)d7); /* 0x001476 */
    d6 = (uint32_t)rd16(m, a5 - 0x7D0Eu) << 16;         /* 0x001478..0x00147E */
    wr32(m, a1p + 0x0Cu + (uint16_t)d7, d6);            /* 0x001480 */
    a1t = rd32(m, 0x1910u + (uint16_t)d7);              /* 0x001484/0x001488 */
    slot = (uint16_t)d7;

    /* 0x00148C..0x0014B2: build the task's start frame downwards from a1t */
    p = a1t;
    p -= 4u; wr32(m, p, rd32(m, sp + 0x10u));           /* 0x00148C 0x20(a7) */
    p -= 4u; wr32(m, p, 0x000013F2u);                   /* 0x001490 */
    p -= 2u; wr16(m, p, 0u);                            /* 0x001496 clr.w */
    p -= 4u; wr32(m, p, rd32(m, sp + 0x08u));           /* 0x001498 0x18(a7) */
    p -= 2u; wr16(m, p, 0x2000u);                       /* 0x00149C */
    /* 0x0014A0 movem.l a2-a6,-(a1): A2 at the lowest of the five */
    p -= 20u;
    wr32(m, p + 0u, r->a[2]);
    wr32(m, p + 4u, r->a[3]);
    wr32(m, p + 8u, r->a[4]);
    wr32(m, p + 12u, a5);
    wr32(m, p + 16u, r->a[6]);
    /* 0x0014A4..0x0014B0: the handler's own saved registers */
    p -= 4u; wr32(m, p, rd32(m, sp - 4u));              /* 0x0014A4 0x0C(a7) = A1 */
    p -= 4u; wr32(m, p, rd32(m, sp - 8u));              /* 0x0014A8 0x08(a7) = A0 */
    p -= 4u; wr32(m, p, rd32(m, sp - 12u));             /* 0x0014AC 0x04(a7) = D7 */
    p -= 4u; wr32(m, p, rd32(m, sp - 16u));             /* 0x0014B0 0x00(a7) = D6 */
    /* 0x0014B2 movem.l d0-d5,-(a1): D0 (the slot) at the lowest */
    p -= 24u;
    wr32(m, p + 0u, d0);
    wr32(m, p + 4u, r->d[1]);
    wr32(m, p + 8u, r->d[2]);
    wr32(m, p + 12u, r->d[3]);
    wr32(m, p + 16u, r->d[4]);
    wr32(m, p + 20u, r->d[5]);
    wr32(m, a5 - 0x7D50u + slot, p);                    /* 0x0014B6/0x0014BA */

L_14BE:
    r->d[0] = d0;                                       /* the slot / 0 */
    /* 0x0014BE movem.l (a7)+,d6-d7/a0-a1 ; 0x0014C2 rte */
    r->d[6] = rd32(m, sp - 16u);
    r->d[7] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 8u;                                  /* rte pops the frame */
    return 0;
}
