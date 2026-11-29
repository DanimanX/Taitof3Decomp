/* ROM 0x001672: TRAP #9 handler — set/clear a per-slot "busy" bit in the
 * 16-long table at A5-0x7C80 and queue the argument in the matching word
 * table, for the 16 object slots:
 *
 *   001672  movem.l d0-d3/a4,-(a7)
 *   00167A  D2.w = word(A5-0x7D0E)          (the cursor slot)
 *   00167E  if D2.w > 0xF -> rte            (bhi)
 *   001686  D3 = long arg1 (0x1C(a7)) ; if D3.w > 0xF -> rte
 *   001692  A4 = A5-0x7CC0 ; D3.w *= 2 ; D0.w = D3.w*2 = slot*4
 *   00169C  D1 = long[A4-0x40 + D0.w]       (the slot's flag long)
 *   0016A0  if bit 30 of D1 is clear -> 0x16CE
 *   0016A6  bclr bit (D2.w) of D1 ; if it was already clear -> 0x16CE
 *   0016AA  if the low word of D1 is 0 (no other slot left in the group):
 *             D1 = ((D1&0x2000)|(D2.b)) << 16 and long[A4+D0.w] = arg2
 *   0016BE  long[A4-0x40+D0.w] = D1 ; word[A4+0x40+D3.w] |= bit (D2.w)
 *   0016CE  word[A4+0x40+D3.w] &= ~bit (D2.w)
 *           D0.w = (D0.w<<2) + (D2.w<<2) ; long[A4+0x60+D0.w] = arg2
 *   0016E4  movem.l (a7)+,d0-d3/a4 ; rte
 *
 * The argument longs sit above the exception frame: 0x1C(a7) = arg1 (slot),
 * 0x20(a7) = arg2 (the value queued). Play only reaches this handler through
 * the kernel, so the capture injects it as a real TRAP #9 with forced cursor
 * and table contents. */
#include "ea_auto.h"

int Ea_001672(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t p = sp - 20u, ea, d0i;
    uint16_t w;

    /* 0x001672 ori.w #$700,sr (already supervisor) ; 0x001676 movem.l */
    wr32(m, p + 0u, d0);
    wr32(m, p + 4u, d1);
    wr32(m, p + 8u, d2);
    wr32(m, p + 12u, d3);
    wr32(m, p + 16u, a4);

    d2 = (d2 & 0xFFFF0000u) | rd16(m, a5 - 0x7D0Eu);   /* 0x00167A */
    if ((uint16_t)d2 > 0x000Fu)                        /* 0x00167E bhi */
        goto L_16E4;
    d3 = rd32(m, sp + 0x08u);                          /* 0x001686 0x1C(a7) */
    if ((uint16_t)d3 > 0x000Fu)                        /* 0x00168A bhi */
        goto L_16E4;

    a4 = a5 - 0x7CC0u;                                 /* 0x001692 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + (uint16_t)d3); /* 0x001696 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d3;            /* 0x001698 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d0); /* 0x00169A */
    d0i = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d1 = rd32(m, a4 - 0x40u + d0i);                    /* 0x00169C */

    if ((d1 & 0x40000000u) == 0u)                      /* 0x0016A0 btst.b #$1e */
        goto L_16CE;
    if ((d1 & (1u << (d2 & 31u))) == 0u)               /* 0x0016A6 bclr.b d2,d1 */
        goto L_16CE;
    d1 &= ~(1u << (d2 & 31u));

    if ((d1 & 0xFFFFu) == 0u) {                        /* 0x0016AA tst.w / bne */
        d1 = (d1 << 16) | (d1 >> 16);                  /* 0x0016AE swap */
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x2000u);      /* 0x0016B0 andi.w #$2000 */
        d1 = (d1 & 0xFFFFFF00u) | (d2 & 0xFFu);        /* 0x0016B4 move.b d2,d1 */
        d1 = (d1 << 16) | (d1 >> 16);                  /* 0x0016B6 swap */
        wr32(m, a4 + d0i, rd32(m, sp + 0x0Cu));        /* 0x0016B8 0x20(a7) */
    }
    wr32(m, a4 - 0x40u + d0i, d1);                     /* 0x0016BE */
    ea = a4 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 + 0x40u;
    w = rd16(m, ea);                                   /* 0x0016C2 */
    d1 = (d1 & 0xFFFF0000u) | w;
    d1 |= 1u << (d2 & 31u);                            /* 0x0016C6 bset.b d2,d1 */
    wr16(m, ea, (uint16_t)d1);                         /* 0x0016C8 */
    goto L_16E4;

L_16CE:
    ea = a4 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 + 0x40u;
    w = rd16(m, ea);                                   /* 0x0016CE */
    d1 = (d1 & 0xFFFF0000u) | w;
    d1 &= ~(1u << (d2 & 31u));                         /* 0x0016D2 bclr.b d2,d1 */
    wr16(m, ea, (uint16_t)d1);                         /* 0x0016D4 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 2); /* 0x0016D8 asl.w */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 2); /* 0x0016DA asl.w */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d2); /* 0x0016DC */
    wr32(m, a4 + 0x60u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0,
         rd32(m, sp + 0x0Cu));                         /* 0x0016DE */

L_16E4:
    /* 0x0016E4 movem.l (a7)+,d0-d3/a4 ; 0x0016E8 rte */
    r->d[0] = rd32(m, p + 0u);
    r->d[1] = rd32(m, p + 4u);
    r->d[2] = rd32(m, p + 8u);
    r->d[3] = rd32(m, p + 12u);
    r->a[4] = rd32(m, p + 16u);
    r->a[7] = sp + 8u;                                 /* the rte pops the frame */
    return 0;
}
