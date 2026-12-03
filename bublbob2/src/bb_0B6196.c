/* ROM 0x0B6196: special name-entry match (indices 9..10): play sound 0x78
 * (via 0x0F42E6 when allowed), set unlock flag A5+0x6A9D+((D0-9)&7) = 1,
 * and replace the 8-byte name via 0x0B6180. */
#include "bb_auto.h"

int Bb_0B6196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;
    uint32_t off;

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {         /* 0x0B6196-0x0B61A8 */
        wr16(m, a5 - 0x32B4u, 0x0078u);        /* 0x0B61B8 */
        push_word(m, r, 0x0078u);              /* 0x0B61BE */
        push_long(m, r, 0x000B61C8u);          /* 0x0B61C2 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0B61C8 addq.l #2,a7 */
    } else {
        wr16(m, r->a[7] - 2u, 0x0078u);        /* 0x0B61AA-0x0B61B6 */
    }
    d0 = (uint16_t)(((uint16_t)r->d[0] - 9u) & 7u); /* 0x0B61CA-0x0B61CE */
    wr8(m, a5 + 0x6A9Du + (uint32_t)(int16_t)d0, 1u); /* 0x0B61D2 */
    d0 = (uint16_t)(d0 + 9u);                  /* 0x0B61DA */
    r->d[0] = set_word(r->d[0], d0);

    /* 0x0B6180: copy 8-byte replacement name from 0x0B59E4 + d0.w*8 */
    off = (uint32_t)((int32_t)(int16_t)r->d[4] * 8);
    wr32(m, a5 + 0x6DCCu + off, rd32(m, 0x000B59E4u + (uint32_t)(int16_t)d0 * 8u)); /* 0x0B6180 */
    wr32(m, a5 + 0x6DD0u + off, rd32(m, 0x000B59E8u + (uint32_t)(int16_t)d0 * 8u)); /* 0x0B618A */
    r->a[7] += 4u;                             /* 0x0B6194 rts */
    return 0;
}
