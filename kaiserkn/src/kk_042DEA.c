/* ROM 0x042DEA: compute and store playfield layer 1 or layer 3 scroll/zoom registers from A6-0x08/A6-0x20 via 0x029E20. */
#include "kk_auto.h"

int Kk_042DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d6w = rd16(m, a6 - 8u);                               /* 0x042DEA move.w -$8(a6),d6 */

    r->d[6] = set_word(r->d[6], d6w);
    if (rd16(m, a6 - 0x20u) == 0u) {                               /* 0x042DEE..0x042DF2 tst.w -$20(a6) ; bne.b $42e20 */
        r->d[2] = 0x00010000u | d6w;                               /* 0x042DF4..0x042DF8 */
        r->d[0] = set_word(r->d[0], 0x00A0u);                      /* 0x042DFA move.w #$a0,d0 */
        r->d[1] = set_word(r->d[1], 0x0039u);                      /* 0x042DFE move.w #$39,d1 */
        push_long(m, r, 0x00042E08u);                              /* 0x042E02 jsr $29e20.l */
        if (Kk_029E20(m, r) < 0) {
            return -1;
        }
        wr32(m, a5 - 0x7ED4u, r->d[0]);                            /* 0x042E08 move.l d0,-$7ed4(a5) */
        r->d[1] += 0x00080000u;                                    /* 0x042E0C addi.l #$80000,d1 */
        wr32(m, a5 - 0x7EDCu, r->d[1]);                            /* 0x042E12 move.l d1,-$7edc(a5) */
        wr8(m, a5 + 0x40CAu, (uint8_t)(r->d[2] & 0xFFu));          /* 0x042E16 move.b d2,$40ca(a5) */
        wr8(m, a5 + 0x40CFu, (uint8_t)(r->d[3] & 0xFFu));          /* 0x042E1A move.b d3,$40cf(a5) */
    } else {
        r->d[2] = 0x00030000u | d6w;                               /* 0x042E20..0x042E24 */
        r->d[0] = set_word(r->d[0], 0x00A0u);                      /* 0x042E26 move.w #$a0,d0 */
        r->d[1] = set_word(r->d[1], 0x0039u);                      /* 0x042E2A move.w #$39,d1 */
        push_long(m, r, 0x00042E34u);                              /* 0x042E2E jsr $29e20.l */
        if (Kk_029E20(m, r) < 0) {
            return -1;
        }
        wr32(m, a5 - 0x7EB4u, r->d[0]);                            /* 0x042E34 move.l d0,-$7eb4(a5) */
        r->d[1] += 0x00080000u;                                    /* 0x042E38 addi.l #$80000,d1 */
        wr32(m, a5 - 0x7EBCu, r->d[1]);                            /* 0x042E3E move.l d1,-$7ebc(a5) */
        wr8(m, a5 + 0x40CEu, (uint8_t)(r->d[2] & 0xFFu));          /* 0x042E42 move.b d2,$40ce(a5) */
        wr8(m, a5 + 0x40CBu, (uint8_t)(r->d[3] & 0xFFu));          /* 0x042E46 move.b d3,$40cb(a5) */
    }

    r->a[7] += 4u;                                                 /* 0x042E1E / 0x042E4A rts */
    return 0;
}
