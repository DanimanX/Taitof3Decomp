/* ROM 0x0B5F5A: shift high-score table entries down from rank D0 (0..4)
 * to make room for a new entry at rank D0. */
#include "bb_auto.h"

int Bb_0B5F5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1 = (uint16_t)(4u - (uint16_t)r->d[0]); /* 0x0B5F5A-0x0B5F5E */

    r->d[1] = set_word(r->d[1], d1);
    if (!(d1 & 0x8000u)) {                     /* 0x0B5F60 bmi.b 0x0B5FC6 */
        uint16_t d2 = 5u;                      /* 0x0B5F62 */

        do {
            int32_t idx = (int16_t)d2;

            wr32(m, a5 + 0x6D6Cu + (uint32_t)(idx * 4), rd32(m, a5 + 0x6D68u + (uint32_t)(idx * 4))); /* 0x0B5F66 */
            wr16(m, a5 + 0x6D8Cu + (uint32_t)(idx * 2), rd16(m, a5 + 0x6D8Au + (uint32_t)(idx * 2))); /* 0x0B5F70 */
            wr16(m, a5 + 0x6D98u + (uint32_t)(idx * 2), rd16(m, a5 + 0x6D96u + (uint32_t)(idx * 2))); /* 0x0B5F7A */
            wr32(m, a5 + 0x6DCCu + (uint32_t)(idx * 8), rd32(m, a5 + 0x6DC4u + (uint32_t)(idx * 8))); /* 0x0B5F84 */
            wr32(m, a5 + 0x6DD0u + (uint32_t)(idx * 8), rd32(m, a5 + 0x6DC8u + (uint32_t)(idx * 8))); /* 0x0B5F8E */
            wr8(m, a5 + 0x6DFCu + (uint32_t)idx, rd8(m, a5 + 0x6DFBu + (uint32_t)idx)); /* 0x0B5F98 */
            wr8(m, a5 + 0x6E02u + (uint32_t)idx, rd8(m, a5 + 0x6E01u + (uint32_t)idx)); /* 0x0B5FA2 */
            wr16(m, a5 + 0x6DA4u + (uint32_t)(idx * 2), rd16(m, a5 + 0x6DA2u + (uint32_t)(idx * 2))); /* 0x0B5FAC */
            wr8(m, a5 + 0x6E08u + (uint32_t)idx, rd8(m, a5 + 0x6E07u + (uint32_t)idx)); /* 0x0B5FB6 */
            d2 = (uint16_t)(d2 - 1u);          /* 0x0B5FC0 */
            d1 = (uint16_t)(d1 - 1u);          /* 0x0B5FC2 dbra */
        } while (d1 != 0xFFFFu);
        r->d[1] = set_word(r->d[1], d1);
        r->d[2] = set_word(r->d[2], d2);
    }
    r->a[7] += 4u;                             /* 0x0B5FC6 rts */
    return 0;
}
