/* ROM 0x0DA586: check target proximity and two tiles before arming the attack. */
#include "bb_auto.h"

/* ROM 0x002160: read the indexed tile into the caller's result word. */
static int h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    wr32(m, sp - 8u, r->d[0]);                  /* 0x002160 movem.l */
    wr32(m, sp - 4u, r->a[0]);
    uint32_t map = rd32(m, sp + 4u);            /* 0x002164 */
    uint16_t index = (uint16_t)(rd16(m, sp + 10u) * 36u +
                                rd16(m, sp + 12u)); /* 0x002168-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174-0x00217C */
    r->a[7] = sp + 4u;                         /* 0x002180-0x002184 */
    return 0;
}

/* Push the caller's tile coordinates and retrieve the word returned on the stack. */
static uint16_t map_tile(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    push_word(m, r, col);                       /* 0x0DA36C / 0x0DA3CC / 0x0DA460 / 0x0DA4BC / 0x0DA5F4 */
    push_word(m, r, row);                       /* 0x0DA376 / 0x0DA3D6 / 0x0DA46C / 0x0DA4C8 / 0x0DA5F6 */
    push_word(m, r, 0u);                        /* 0x0DA378 / 0x0DA3D8 / 0x0DA46E / 0x0DA4CA / 0x0DA5F8 */
    push_long(m, r, r->a[5] - 0xAD8u);         /* 0x0DA37C / 0x0DA3DC / 0x0DA472 / 0x0DA4CE / 0x0DA5FC */
    push_long(m, r, ret);                       /* 0x0DA380 / 0x0DA3E0 / 0x0DA476 / 0x0DA4D2 / 0x0DA600 */
    h_002160(m, r);
    uint16_t tile = rd16(m, r->a[7] + 4u);     /* 0x0DA386 / 0x0DA3E6 / 0x0DA47C / 0x0DA4D8 / 0x0DA606 */
    r->a[7] += 10u;                             /* 0x0DA38A / 0x0DA3EA / 0x0DA480 / 0x0DA4DC / 0x0DA60A */
    return tile;
}

int Bb_0DA586(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6], target = r->a[0];
    if (rd8(m, obj + 0x6Du) & 2u)              /* 0x0DA586-0x0DA58C */
        goto done;

    uint16_t timer = (uint16_t)(rd16(m, obj + 0x62u) - 1u);
    wr16(m, obj + 0x62u, timer);                /* 0x0DA590 */
    if (!(timer & 0x8000u))                     /* 0x0DA594 */
        goto done;
    wr16(m, obj + 0x62u, rd16(m, obj + 0x78u)); /* 0x0DA598 */

    uint16_t dy = (uint16_t)(rd16(m, obj + 0xAu) - rd16(m, target + 0xAu)); /* 0x0DA59E-0x0DA5A2 */
    if (dy & 0x8000u)                           /* 0x0DA5A6 */
        dy = (uint16_t)(0u - dy);               /* 0x0DA5A8 */
    r->d[0] = set_word(r->d[0], dy);
    uint16_t dx = (uint16_t)(rd16(m, obj + 6u) - rd16(m, target + 6u)); /* 0x0DA5AA-0x0DA5AE */
    if (dx & 0x8000u)                           /* 0x0DA5B2 */
        dx = (uint16_t)(0u - dx);               /* 0x0DA5B4 */
    r->d[1] = set_word(r->d[1], dx);
    if ((int16_t)dy > 0x10 || (dy == 0u && (int16_t)dx <= 0x40)) /* 0x0DA5B6-0x0DA5C6 */
        goto done;
    if ((rd8(m, obj + 2u) & 0x80u) || (rd8(m, obj + 0x6Du) & 1u)) /* 0x0DA5C8-0x0DA5D6 */
        goto done;

    uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 1u); /* 0x0DA5D8-0x0DA5DE */
    uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - 2u); /* 0x0DA5E0-0x0DA5E6 */
    r->d[1] = set_word(r->d[1], row);
    if (rd8(m, obj + 3u) & 1u)                 /* 0x0DA5E8-0x0DA5EE */
        col = (uint16_t)(col - 3u);             /* 0x0DA5F0 */

    r->d[3] = 1u;                              /* 0x0DA5F2 */
    for (;;) {
        r->d[0] = set_word(r->d[0], col);
        uint16_t tile = map_tile(m, r, col, row, 0x000DA606u);
        r->d[2] = set_word(r->d[2], tile);
        if (tile == 0u)                        /* 0x0DA60E-0x0DA610 */
            goto done;
        r->d[0] = set_word(r->d[0], ++col);     /* 0x0DA612 */
        uint16_t count = (uint16_t)r->d[3];     /* 0x0DA614 */
        r->d[3] = set_word(r->d[3], (uint16_t)(count - 1u));
        if (count == 0u)
            break;
    }
    wr8(m, obj + 0x6Du, rd8(m, obj + 0x6Du) | 3u); /* 0x0DA618-0x0DA61E */
    wr32(m, obj + 0x2Au, 0x000DA024u);         /* 0x0DA624 */
    wr16(m, obj + 0x2Eu, 0u);                  /* 0x0DA62C */

done:
    r->a[7] += 4u;                             /* 0x0DA630 */
    return 0;
}
