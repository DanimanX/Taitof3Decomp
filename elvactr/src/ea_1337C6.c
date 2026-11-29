/* ROM 0x1337C6: send one of eight staged sound commands. When bit 0 of the
 * flag byte at A5-0x7854 is set and the word at A5-0x6104 has a nonzero low
 * three bits, the index picks four words from the table at ROM 0x133818
 * (stride 8) and the first one is queued through Sound_PlayCmd 0x002F3A.
 *
 *   1337C6  movem.l d0-d7/a0-a4,-(a7)
 *   1337CA  btst.b #0,A5-0x7854 ; beq done
 *   1337D4  d0.w = A5-0x6104 ; andi.w #7,d0 ; beq done
 *   1337E0  d1.w = word 0x133818(PC,d0.w*8)
 *   1337E4  nop ; nop ; 1337E8 beq done
 *   1337EC  d2.w = word 0x13381A(PC,d0.w*8)
 *   1337F0  nop ; nop
 *   1337F4  d3.w = word 0x13381C(PC,d0.w*8)
 *   1337F8  nop ; nop
 *   1337FC  d4.w = word 0x13381E(PC,d0.w*8)
 *   133800  nop ; nop
 *   133804  push d1.w ; jsr 0x2F3A ; addq.l #2,a7
 *   133812  movem.l (a7)+,d0-d7/a0-a4 ; rts
 *
 * All registers are restored; only the 0x2F3A command (DPRAM + its Work RAM
 * shadow) changes. The D2-D4 loads are not consumed by the call. */
#include "ea_auto.h"

int Ea_1337C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3],
             d4 = r->d[4];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3],
             a4 = r->a[4];
    uint32_t idx;

    /* 0x1337C6 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp - 52u;
    wr32(m, sp - 52u, d0);
    wr32(m, sp - 48u, d1);
    wr32(m, sp - 44u, d2);
    wr32(m, sp - 40u, d3);
    wr32(m, sp - 36u, d4);
    wr32(m, sp - 32u, d5);
    wr32(m, sp - 28u, d6);
    wr32(m, sp - 24u, d7);
    wr32(m, sp - 20u, a0);
    wr32(m, sp - 16u, a1);
    wr32(m, sp - 12u, a2);
    wr32(m, sp - 8u, a3);
    wr32(m, sp - 4u, a4);

    /* 0x1337CA btst.b #0,-$7854(a5) ; 0x1337D0 beq */
    if ((rd8(m, a5 - 0x7854u) & 1u) != 0u) {
        /* 0x1337D4..0x1337DC */
        d0 &= 0xFFFF0000u;
        d0 |= rd16(m, a5 - 0x6104u);
        d0 &= 0xFFFF0007u;                         /* andi.w #$7 */
        if ((d0 & 0xFFFFu) != 0u) {
            idx = d0 & 0xFFFFu;
            /* 0x1337E0 d1 = word 0x133818(PC,d0.w*8) */
            d1 &= 0xFFFF0000u;
            d1 |= rd16(m, 0x133818u + idx * 8u);
            if ((d1 & 0xFFFFu) != 0u) {             /* 0x1337E8 beq */
                d2 &= 0xFFFF0000u;                 /* 0x1337EC */
                d2 |= rd16(m, 0x13381Au + idx * 8u);
                d3 &= 0xFFFF0000u;                 /* 0x1337F4 */
                d3 |= rd16(m, 0x13381Cu + idx * 8u);
                d4 &= 0xFFFF0000u;                 /* 0x1337FC */
                d4 |= rd16(m, 0x13381Eu + idx * 8u);

                /* 0x133804..0x13380C: push the id word, call, drop it. */
                push_word(m, r, (uint16_t)d1);
                push_long(m, r, 0x0013380Cu);
                if (Ea_002F3A(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                     /* 0x13380C addq.l #2,a7 */
            }
        }
    }

    /* 0x133812 movem.l (a7)+,d0-d7/a0-a4 ; 0x133816 rts */
    r->d[0] = rd32(m, sp - 52u);
    r->d[1] = rd32(m, sp - 48u);
    r->d[2] = rd32(m, sp - 44u);
    r->d[3] = rd32(m, sp - 40u);
    r->d[4] = rd32(m, sp - 36u);
    r->d[5] = rd32(m, sp - 32u);
    r->d[6] = rd32(m, sp - 28u);
    r->d[7] = rd32(m, sp - 24u);
    r->a[0] = rd32(m, sp - 20u);
    r->a[1] = rd32(m, sp - 16u);
    r->a[2] = rd32(m, sp - 12u);
    r->a[3] = rd32(m, sp - 8u);
    r->a[4] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return 0;
}
