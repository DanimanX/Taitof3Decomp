/* ROM 0x094EEC: build active player bitmask in A5-0x03EE from A5+0x302D and character indices A5+0x305E/0x3060. */
#include "pb_auto.h"

int Pb_094EEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0u;                           /* 0x094EEC moveq #$0, d0 */
    uint8_t flags = rd8(m, a5 + 0x302Du);

    if ((flags & 0x01u) != 0u) {                /* 0x094EEE..0x094EF4 btst.b #$0, $302d(a5) ; beq.b $94efc */
        uint16_t d1w = rd16(m, a5 + 0x305Eu);   /* 0x094EF6 move.w $305e(a5), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        d0 |= (1u << (d1w & 31u));              /* 0x094EFA bset.b d1, d0 */
    }
    if ((flags & 0x02u) != 0u) {                /* 0x094EFC..0x094F02 btst.b #$1, $302d(a5) ; beq.b $94f0a */
        uint16_t d1w = rd16(m, a5 + 0x3060u);   /* 0x094F04 move.w $3060(a5), d1 */
        r->d[1] = set_word(r->d[1], d1w);
        d0 |= (1u << (d1w & 31u));              /* 0x094F08 bset.b d1, d0 */
    }

    r->d[0] = d0;
    wr16(m, a5 - 0x03EEu, (uint16_t)d0);        /* 0x094F0A move.w d0, -$3ee(a5) */
    r->a[7] += 4u;                              /* 0x094F0E rts */
    return 0;
}
