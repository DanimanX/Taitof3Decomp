/* ROM 0x0AC01A: initialize falling/scattering bonus object A4 into state 0x48
 * with randomized Y speed from 0x0AC09C (randomly negated), pick animation
 * from 0x0AC2BC using +0x2C and RNG, init animation via 0x0ABE70, and mark
 * visible/active via 0x0ABFC6. */
#include "bb_auto.h"

/* ROM 0x0ABE70: start animation script D2 (table 0x0AA418) on object A4,
 * set +0x25 bit 3, and step once via 0x0431AE. */
static int h_0ABE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d2 = (int16_t)(uint16_t)r->d[2];

    wr32(m, a4 + 0x38u, rd32(m, 0x000AA418u + (uint32_t)(int32_t)d2 * 4u)); /* 0x0ABE70 */
    wr16(m, a4 + 0x3Eu, 0xFFFFu);              /* 0x0ABE78 */
    wr16(m, a4 + 0x3Cu, 0u);                   /* 0x0ABE7E */
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x08u)); /* 0x0ABE82 */
    r->a[7] -= 4u; wr32(m, r->a[7], a4);       /* 0x0ABE88 pea (a4) */
    push_long(m, r, 0x000ABE90u);              /* 0x0ABE8A jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0ABE90 adda.w #4,a7 */
    r->a[7] += 4u;                             /* 0x0ABE94 rts */
    return 0;
}

int Bb_0AC01A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d1;
    uint16_t d2;

    wr8(m, a4 + 0x24u, 0x48u);                 /* 0x0AC01A */
    wr8(m, a4 + 0x0Eu, 0xD8u);                 /* 0x0AC020 */
    wr16(m, a4 + 0x12u, 0xF830u);              /* 0x0AC026 */
    push_long(m, r, 0x000AC032u);              /* 0x0AC02C jsr 0x00657A */
    if (Bb_00657A(m, r) < 0)
        return -1;
    d1 = rd32(m, a5 - 0x0AFAu) & 3u;           /* 0x0AC032-0x0AC036 */
    r->d[1] = d1;
    wr32(m, a4 + 0x28u, rd32(m, 0x000AC09Cu + d1 * 4u)); /* 0x0AC03C */
    push_long(m, r, 0x000AC04Au);              /* 0x0AC044 jsr 0x00657A */
    if (Bb_00657A(m, r) < 0)
        return -1;
    d1 = rd32(m, a5 - 0x0AFAu);                /* 0x0AC04A */
    d1 = (d1 & 0xFFFF0000u) | (d1 & 1u);       /* 0x0AC04E */
    r->d[1] = d1;
    if ((d1 & 0xFFFFu) == 0u)                  /* 0x0AC052 bne */
        wr32(m, a4 + 0x28u, (uint32_t)-(int32_t)rd32(m, a4 + 0x28u)); /* 0x0AC054 */
    d2 = (uint16_t)((rd16(m, a4 + 0x2Cu) & 7u) << 2); /* 0x0AC058-0x0AC060 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    push_long(m, r, 0x000AC068u);              /* 0x0AC062 jsr 0x00657A */
    if (Bb_00657A(m, r) < 0)
        return -1;
    d1 = rd32(m, a5 - 0x0AFAu);                /* 0x0AC068 */
    d1 = (d1 & 0xFFFF0000u) | (d1 & 3u);       /* 0x0AC06C */
    r->d[1] = d1;
    d2 = (uint16_t)(d2 + (uint16_t)d1);        /* 0x0AC070 */
    d2 = rd16(m, 0x000AC2BCu + (uint32_t)(int32_t)(int16_t)d2 * 2u); /* 0x0AC072 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    push_long(m, r, 0x000AC07Cu);              /* 0x0AC078 bsr.w 0x0ABE70 */
    if (h_0ABE70(m, r) < 0)
        return -1;
    /* 0x0AC07C bra.w 0x0ABFC6 */
    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0ABFC6 */
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ABFCC */
    r->a[7] += 4u;                             /* 0x0ABFD2 rts */
    return 0;
}
