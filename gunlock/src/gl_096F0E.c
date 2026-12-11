/* ROM 0x096F0E: scripted type-0x2B child spawner in state 3 driven by the
 * 8-byte entry table at 0x097C66 (count at 0x097C64) via 0x04221A. */
#include "gl_auto.h"

int Gl_096F0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t tbl;
    uint16_t d5, d6;

    if (rd16(m, a4 + 0xC8u) == 3u) {            /* 0x096F0E..0x096F14 */
        if ((rd8(m, a4 + 0x75u) & 0x01u) == 0u) { /* 0x096F18..0x096F1E */
            wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) | 0x01u)); /* 0x096F20 */
            r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5CF0u)); /* 0x096F26 */
            wr32(m, a4 + 0xF4u, 0x00097C66u);   /* 0x096F2A */
            tbl = 0x00097C66u;
            wr16(m, a4 + 0xFAu, rd16(m, tbl - 2u)); /* 0x096F32 */
            wr16(m, a4 + 0x7Cu, rd16(m, tbl));      /* 0x096F3C */
            wr16(m, a4 + 0x7Eu, 0u);            /* 0x096F44 */
        }
        while ((int16_t)rd16(m, a4 + 0x7Cu) < 0) { /* 0x096F48..0x096F4C */
            r->a[0] = 0x00097C66u;              /* 0x096F4E lea.l $97c66(pc),a0 */
            d5 = rd16(m, a4 + 0x7Eu);           /* 0x096F54 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF4u);
            uint32_t entry = tbl + (uint32_t)(int16_t)d5 * 8u;
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 4u) + rd32(m, a4 + 0x08u); /* 0x096F60..0x096F74 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 6u) + rd32(m, a4 + 0x0Cu); /* 0x096F68..0x096F78 */
            r->d[2] = 0u;                       /* 0x096F5C */
            r->d[3] = 0x0000002Bu;              /* 0x096F7C */
            d6 = rd16(m, a5 - 0x5CF0u);         /* 0x096F8A */
            r->d[6] = set_word(r->d[6], d6);
            r->d[4] = ((uint32_t)rd16(m, entry + 2u) << 16) |
                      rd16(m, 0x00097C44u + (uint32_t)(int16_t)d6 * 2u); /* 0x096F80..0x096F8E */
            push_long(m, r, 0x00096F9Au);       /* 0x096F94 jsr $4221a.l */
            if (Gl_04221A(m, r) < 0) return -1;
            wr16(m, a4 + 0x7Eu, (uint16_t)(rd16(m, a4 + 0x7Eu) + 1u)); /* 0x096F9A */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xFAu)); /* 0x096F9E */
            if ((uint16_t)r->d[0] <= rd16(m, a4 + 0x7Eu)) { /* 0x096FA2..0x096FA6 */
                wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x01u)); /* 0x096FB6 */
                break;
            }
            d5 = rd16(m, a4 + 0x7Eu);           /* 0x096FA8 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF4u);
            wr16(m, a4 + 0x7Cu, rd16(m, tbl + (uint32_t)(int16_t)d5 * 8u)); /* 0x096FAC */
        }
    }
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) - 1u)); /* 0x096FBC */
    r->a[7] += 4u;                              /* 0x096FC0 rts */
    return 0;
}
