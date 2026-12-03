/* ROM 0x0A7FF2: handle pending waypoint/turn check (bit 6 of +0x65) against target (+0x68, +0x6A). */
#include "bb_auto.h"

int Bb_0A7FF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (!(rd8(m, a6 + 0x65u) & 0x40u)) {               /* 0x0A7FF2-0x0A7FF8 */
        r->a[7] += 4u;                                 /* 0x0A8052 rts */
        return 0;
    }
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x40u)); /* 0x0A7FFA */
    uint16_t d0 = (uint16_t)(rd16(m, a6 + 0x06u) - rd16(m, a6 + 0x68u)); /* 0x0A8000-0x0A8004 */
    if ((int16_t)d0 <= 0)                              /* 0x0A8008 bgt */
        d0 = (uint16_t)(0u - d0);                      /* 0x0A800A neg.w */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 <= 4) {                            /* 0x0A800C-0x0A8010 bgt */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A8012 */
        d0 = rd16(m, a6 + 0x0Au);                      /* 0x0A8018 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == rd16(m, a6 + 0x6Au)) {               /* 0x0A801C-0x0A8020 */
            uint8_t flags = (uint8_t)(rd8(m, a6 + 0x65u) & 0x30u); /* 0x0A8022-0x0A8026 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | flags;
            if (flags == 0x30u) {                      /* 0x0A802A-0x0A802E */
                wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x80u)); /* 0x0A8030 */
            }
        }
    } else {
        if (rd8(m, a6 + 0x03u) & 0x01u)                /* 0x0A803A-0x0A8040 */
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x10u)); /* 0x0A8042 */
        else
            wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) & ~0x20u)); /* 0x0A804A */
    }
    r->a[7] += 4u;                                     /* 0x0A8036/0x0A8038/0x0A8048/0x0A8050/0x0A8052 */
    return 0;
}
