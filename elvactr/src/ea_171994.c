/* ROM 0x171994: run the layer reset/rebuild at 0x006D96, then fill the 32x7
 * grid of 4-word cells at text-RAM 0x61C088 with the word
 * (D6 << 9) + D2 + 0x16, stepping D6 every 16 cells:
 *
 *   171994  movem.l d2-d6,-(a7)                  ; 5 longwords, SP -= 20
 *   171998  jsr $6d96.l                          ; layer clears (Ea_006D96)
 *   17199E  D2 = 0 ; D6 = 0x20 ; D4 = 0
 *   1719A4  D5 = 0                               (D4 back-edge target)
 *   1719A6  D3 = 0                               (D5 back-edge target)
 *   1719A8  D1 = 9 ; D0 = (D6 << 9) + D2 ; D0.w += 0x16
 *           A0 = D3 ; A0 += D4*4 ; D1 = A0 << 7 ; A0 = D1
 *           word[0x61C088 + A0 + D5*2] = D0.w
 *   1719C8  D3++ ; D0 = D3-4 ; blt 0x1719A8      (4 cells per row block)
 *   1719D0  D2++ ; if D2 >= 0xF { D6++ ; D2 = 0 }
 *   1719DC  D5++ ; D0 = 0x20 ; blt 0x1719A6      (0x20 words per row)
 *   1719E4  D4++ ; D0 = D4-7 ; blt 0x1719A4      (7 block rows)
 *   1719EC  movem.l (a7)+,d2-d6
 *   1719F0  rts
 *
 * The 0x1719C0 store is `31 80 5b 30 00 61 c0 88`: move.w D0,(d16,A0) with the
 * full-format extension word 0x5B30 (bit8 = 1; D/A = 0, REG = 101 -> D5, W/L = 1,
 * SCALE = 01 -> *2, BS = 0, IS = 0, BD SIZE = 11 -> 32-bit base displacement)
 * followed by the long displacement 0x0061C088, i.e. the address is
 * A0 + D5.l*2 + 0x61C088. The 0x1719B6 lea uses brief extension 0x4C00
 * (D4.w*4, sign-extended index; D4 stays 0..6, so A0 + D4*4).
 *
 * D0, D1 and A0 are not covered by the movem, so they keep the loop's last
 * values: D0 = 0 (the final subq.l #7 with D4 == 7), D1 = A0 =
 * (3 + 6*4) << 7 = 0xD80.
 *
 * No kernel call in this routine (or in the 0x006D96 chain it calls) yields:
 * the segment capture elvactr/work/ram/fn_171994 (injected at 0x0105B8, exit
 * "ret", i.e. post only when PC is the popped return address and SP is
 * entry SP + 4) shows pre and post in the same frame for all 20 pairs, so the
 * whole routine is one segment entry -> rts and r->pc is the popped return
 * address. 0x006D96 is already accepted (ea_auto.h) and pops its own return
 * address. */
#include "ea_auto.h"

int Ea_171994(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, d3, d4, d5, d6;
    uint32_t a0;

    r->a[7] = sp - 20u;                            /* 0x171994 movem.l d2-d6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);                /* d2 lands at the lowest address */
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);

    push_long(m, r, 0x0017199Eu);                  /* 0x171998 jsr $6d96.l */
    Ea_006D96(m, r);                               /* pops the return address itself */

    d2 = 0u;                                       /* 0x17199E moveq #$0,d2 */
    d6 = 0x20u;                                    /* 0x1719A0 moveq #$20,d6 */
    d4 = 0u;                                       /* 0x1719A2 moveq #$0,d4 */
    do {                                           /* 0x1719A4 (D4 back edge) */
        d5 = 0u;                                   /* 0x1719A4 moveq #$0,d5 */
        do {                                       /* 0x1719A6 (D5 back edge) */
            d3 = 0u;                               /* 0x1719A6 moveq #$0,d3 */
            do {                                   /* 0x1719A8 (D3 back edge) */
                d1 = 9u;                           /* 0x1719A8 moveq #$9,d1 */
                d0 = d6 << (d1 & 63u);             /* 0x1719AA move.l d6,d0 ; 0x1719AC lsl.l d1,d0 */
                d0 = (d0 + d2) & 0xFFFFFFFFu;      /* 0x1719AE add.l d2,d0 */
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0016u)); /* 0x1719B0 addi.w #$16,d0 */
                a0 = d3;                           /* 0x1719B4 movea.l d3,a0 */
                a0 = a0 + d4 * 4u;                 /* 0x1719B6 lea.l (a0,d4.l*4),a0 */
                d1 = (a0 << 7) & 0xFFFFFFFFu;      /* 0x1719BA move.l a0,d1 ; 0x1719BC lsl.l #$7,d1 */
                a0 = d1;                           /* 0x1719BE movea.l d1,a0 */
                /* 0x1719C0 move.w d0,$61c088(a0,d5.l*2) */
                wr16(m, 0x0061C088u + a0 + d5 * 2u, (uint16_t)d0);
                d3 = (d3 + 1u) & 0xFFFFFFFFu;      /* 0x1719C8 addq.l #$1,d3 */
                d0 = (d3 - 4u) & 0xFFFFFFFFu;      /* 0x1719CA move.l d3,d0 ; 0x1719CC subq.l #$4,d0 */
            } while ((int32_t)d0 < 0);             /* 0x1719CE blt.b $1719a8 */

            d2 = (d2 + 1u) & 0xFFFFFFFFu;          /* 0x1719D0 addq.l #$1,d2 */
            d0 = 0x0000000Fu;                      /* 0x1719D2 moveq #$f,d0 */
            if ((int32_t)d2 >= (int32_t)d0) {      /* 0x1719D4 cmp.l d0,d2 ; 0x1719D6 blt.b */
                d6 = (d6 + 1u) & 0xFFFFFFFFu;      /* 0x1719D8 addq.l #$1,d6 */
                d2 = 0u;                           /* 0x1719DA moveq #$0,d2 */
            }
            d5 = (d5 + 1u) & 0xFFFFFFFFu;          /* 0x1719DC addq.l #$1,d5 */
            d0 = 0x00000020u;                      /* 0x1719DE moveq #$20,d0 */
        } while ((int32_t)d5 < (int32_t)d0);       /* 0x1719E0 cmp.l d0,d5 ; 0x1719E2 blt.b */

        d4 = (d4 + 1u) & 0xFFFFFFFFu;              /* 0x1719E4 addq.l #$1,d4 */
        d0 = (d4 - 7u) & 0xFFFFFFFFu;              /* 0x1719E6 move.l d4,d0 ; 0x1719E8 subq.l #$7,d0 */
    } while ((int32_t)d0 < 0);                     /* 0x1719EA blt.b $1719a4 */

    r->d[0] = d0;                                  /* D0/D1/A0 are outside the movem */
    r->d[1] = d1;                                  /* 0x00000D80 */
    r->a[0] = a0;                                  /* 0x00000D80 */

    r->d[2] = rd32(m, r->a[7] + 0u);               /* 0x1719EC movem.l (a7)+,d2-d6 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x1719F0 rts */
    r->pc = rd32(m, sp);                           /* the rts pops the return address */
    return 0;
}
