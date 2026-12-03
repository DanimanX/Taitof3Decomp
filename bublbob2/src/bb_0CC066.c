/* ROM 0x0CC066: when bit 7 of +0x2(A6) is set, switch boss animation to
 * 0xCB1DC, set +0xE=0xAC, +0x10=0xF0F0, and advance state +0x67. */
#include "bb_auto.h"

int Bb_0CC066(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 2u) & 0x80u) {             /* 0x0CC066 btst #7,$2(a6) ; beq */
        wr32(m, a6 + 0x26u, 0x000CB1DCu);      /* 0x0CC06E */
        wr32(m, a6 + 0x2Au, 0x000CB1DCu);      /* 0x0CC076 */
        wr16(m, a6 + 0x2Eu, 0u);               /* 0x0CC07E */
        wr8(m, a6 + 0x0Eu, 0xACu);             /* 0x0CC082 */
        wr16(m, a6 + 0x10u, 0xF0F0u);          /* 0x0CC088 */
        wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u)); /* 0x0CC08E */
    }
    r->a[7] += 4u;                             /* 0x0CC092 rts */
    return 0;
}
