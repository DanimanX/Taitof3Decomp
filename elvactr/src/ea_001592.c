/* ROM 0x001592: TRAP #6 handler, "release one wait bit of the running task".
 * It saves the whole register file, stores the current SP in the scheduler's
 * save slot, takes the running slot index from A5-0x7D0E, and uses the low
 * nibble of the caller's argument (the long right above the exception frame,
 * 0x44(a7)) as a bit number in the per-slot word table at A5-0x7C80. When the
 * bit was clear it sets it, stores the word, writes the bit number to the
 * status cell +1 and returns the per-slot long from A5-0x7C60 (the word table
 * +0x20) as D0 through the saved-D0 slot, then rte. When the bit was already
 * set it builds 0x6000|slot, sets the bit and yields to the scheduler at
 * 0x1820 (a path that never comes back through this rte).
 *
 *   001592  ori.w #$700,sr ; movem.l d0-d7/a0-a6,-(a7)
 *   00159A  A6 = long A5-0x7D08 ; long A6 = A7 ; A3 = long A5-0x7D04
 *   0015A4  D1.w = word A5-0x7D0E ; if D1.w > 0xF (unsigned) -> restore
 *   0015B0  D0.w = D1.w ; A4 = A5-0x7C80 ; D1.w += D1.w
 *   0015B8  D2.w = word (A4+D1.w) ; D3 = long 0x44(a7) & 0xF
 *   0015C4  bset D3,D2 ; bit was clear -> 0x15D8
 *   0015C8  D0.w |= 0x6000 ; swap D0 ; D0.w = 0 ; bset D3,D0
 *   0015D2  long D0 -> (A3) ; bra 0x1820 (scheduler)
 *   0015D8  word D2 -> (A4+D1.w) ; byte D3 -> 1(A3)
 *   0015E0  D1.w <<= 3 ; D3.w <<= 2 ; D1.w += D3.w
 *   0015E6  long (A4+0x20+D1.w) -> (A7)   (the saved D0)
 *   0015EA  movem.l (a7)+,d0-d7/a0-a6 ; rte */
#include "ea_auto.h"

int Ea_001592(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a3, a4, a6, d0, d1, d2, d3, bit;
    uint16_t idx;

    /* 0x001592 ori.w #$700,sr: the handler runs supervisor with IPL 7 already
     * (F3_INJECT_EXC frame carries the caller's SR; nothing to model here). */
    r->a[7] = sp - 60u;                                /* 0x001596 movem.l d0-d7/a0-a6 */
    wr32(m, sp - 60u, r->d[0]);
    wr32(m, sp - 56u, r->d[1]);
    wr32(m, sp - 52u, r->d[2]);
    wr32(m, sp - 48u, r->d[3]);
    wr32(m, sp - 44u, r->d[4]);
    wr32(m, sp - 40u, r->d[5]);
    wr32(m, sp - 36u, r->d[6]);
    wr32(m, sp - 32u, r->d[7]);
    wr32(m, sp - 28u, r->a[0]);
    wr32(m, sp - 24u, r->a[1]);
    wr32(m, sp - 20u, r->a[2]);
    wr32(m, sp - 16u, r->a[3]);
    wr32(m, sp - 12u, r->a[4]);
    wr32(m, sp - 8u, r->a[5]);
    wr32(m, sp - 4u, r->a[6]);

    a6 = rd32(m, a5 - 0x7D08u);                        /* 0x00159A movea.l */
    r->a[6] = a6;
    wr32(m, a6, r->a[7]);                              /* 0x00159E move.l a7,(a6) */
    a3 = rd32(m, a5 - 0x7D04u);                        /* 0x0015A0 movea.l */
    r->a[3] = a3;
    d1 = set_word(r->d[1], rd16(m, a5 - 0x7D0Eu));     /* 0x0015A4 */
    r->d[1] = d1;
    if ((uint16_t)d1 > 0x000Fu)                        /* 0x0015A8 cmpi.w #$f ; bhi */
        goto restore;

    d0 = set_word(r->d[0], (uint16_t)d1);              /* 0x0015B0 move.w d1,d0 */
    a4 = a5 - 0x7C80u;                                 /* 0x0015B2 lea -$7c80(a5),a4 */
    r->a[4] = a4;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x0015B6 add.w d1,d1 */
    r->d[1] = d1;
    idx = (uint16_t)d1;
    d2 = set_word(r->d[2], rd16(m, a4 + idx));         /* 0x0015B8 move.w (a4,d1.w),d2 */
    r->d[2] = d2;
    d3 = rd32(m, r->a[7] + 0x44u);                     /* 0x0015BC move.l $44(a7),d3 */
    d3 = set_word(d3, (uint16_t)(d3 & 0x000Fu));       /* 0x0015C0 andi.w #$f,d3 */
    r->d[3] = d3;
    bit = 1u << (d3 & 31u);                            /* 0x0015C4 bset D3,D2 */
    if ((d2 & bit) == 0u) {                            /* 0x0015C6 beq (bit was clear) */
        /* 0x0015D8 */
        wr16(m, a4 + idx, (uint16_t)(d2 | bit));
        r->d[2] = set_word(d2, (uint16_t)(d2 | bit));
        wr8(m, a3 + 1u, (uint8_t)d3);                  /* 0x0015DC move.b d3,$1(a3) */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3)); /* 0x0015E0 asl.w #3,d1 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 << 2)); /* 0x0015E2 asl.w #2,d3 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d3)); /* 0x0015E4 add.w d3,d1 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[3] = d3;
        wr32(m, r->a[7], /* 0x0015E6 long (a4,0x20,d1.w) -> the saved D0 */
             rd32(m, a4 + 0x20u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1));
    } else {
        /* 0x0015C8 */
        d0 = set_word(d0, (uint16_t)(d0 | 0x6000u));
        d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0015CC swap d0 */
        d0 = set_word(d0, 0u);                         /* 0x0015CE clr.w d0 */
        d0 |= (1u << (d3 & 31u));                      /* 0x0015D0 bset D3,D0 */
        wr32(m, a3, d0);                               /* 0x0015D2 move.l d0,(a3) */
        r->d[0] = d0;
        /* 0x0015D4 bra.w 0x1820: the scheduler takes over; this rte is not
         * reached, so the capture (and this translation) stops here. */
        return 0;
    }

restore:                                               /* 0x0015EA movem.l (a7)+ */
    r->d[0] = rd32(m, sp - 60u);
    r->d[1] = rd32(m, sp - 56u);
    r->d[2] = rd32(m, sp - 52u);
    r->d[3] = rd32(m, sp - 48u);
    r->d[4] = rd32(m, sp - 44u);
    r->d[5] = rd32(m, sp - 40u);
    r->d[6] = rd32(m, sp - 36u);
    r->d[7] = rd32(m, sp - 32u);
    r->a[0] = rd32(m, sp - 28u);
    r->a[1] = rd32(m, sp - 24u);
    r->a[2] = rd32(m, sp - 20u);
    r->a[3] = rd32(m, sp - 16u);
    r->a[4] = rd32(m, sp - 12u);
    r->a[5] = rd32(m, sp - 8u);
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp + 8u;                                 /* 0x0015EE rte pops the frame */
    return 0;
}
