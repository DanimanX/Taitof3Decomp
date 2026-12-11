/* ROM 0x001DF6: Draw decimal digits from right to left and restore the caller's saved D2.w. */
#include "gl_auto.h"

int Gl_001DF6(const f3mem_t *m, f3regs_t *r)
{
    do {
        uint32_t quotient = r->d[0] / 10u;
        if (quotient <= 0xFFFFu) {                          /* 0x001DF6 DIVU.W */
            uint32_t remainder = r->d[0] % 10u;
            r->d[0] = (remainder << 16) | quotient;
        }
        if (r->d[0] == 0u) {                               /* 0x001DFA..0x001DFC */
            do {
                r->a[0] -= 0x80u;                           /* 0x001E1C */
                wr16(m, r->a[0], 0u);                       /* 0x001E20 */
                r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
            } while ((uint16_t)r->d[2] != 0xFFFFu);          /* 0x001E22 */
            break;
        }
        /* 0x001DFE..0x001E04 Swap and add the ASCII digit base. */
        uint8_t digit = (uint8_t)((r->d[0] >> 16) + 0x30u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | digit;
        r->a[0] -= 0x80u;                                   /* 0x001E06 */
        wr16(m, r->a[0], (uint16_t)r->d[1]);                 /* 0x001E0A */
        r->d[0] &= 0xFFFFu;                                 /* 0x001E0C..0x001E0E */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
    } while ((uint16_t)r->d[2] != 0xFFFFu);                  /* 0x001E10 */

    r->a[0] += 0x280u;                                      /* 0x001E14 / 0x001E26 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));            /* 0x001E18 / 0x001E2A */
    r->a[7] += 6u;                                          /* 0x001E1A / 0x001E2C */
    return 0;
}
