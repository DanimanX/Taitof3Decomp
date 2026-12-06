/* ROM 0x0CC7AC: boss defeated / phase-3 state dispatcher: mark +0 bit 2,
 * +1 bit 7, hitbox +0x16=6, sprite +0x0E=0xAC, and dispatch +0x70 via 0x0CC7D2
 * (0x0CD2C0 init, 0x0CD328 spiral descent, 0x0CD3B8 fall off screen).
 * Stack fix: the 6-byte jsr at 0x0CC7C8 pushes 0x0CC7CE (was 0x0CC7D0). */
#include "bb_auto.h"

/* ROM 0x0CD2C0: boss phase-3 init step (+0x70 == 0). */
static int h_0CD2C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = rd32(m, a6 + 0x7Cu);
    uint16_t d0 = rd16(m, a0 + 6u);

    wr8(m, a6 + 0x71u, 0u);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    if (d0 < rd16(m, a6 + 6u))
        wr8(m, a6 + 0x71u, 1u);

    push_word(m, r, 0x0103u);
    push_word(m, r, 0x00A0u);
    push_word(m, r, 0u);
    push_long(m, r, 0x000CD2EAu);
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x0079u);
        push_word(m, r, 0x0079u);
        push_long(m, r, 0x000CD320u);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CD328: boss spiral descent (+0x70 == 1): move along angle +0x62 at
 * speed 0x20 via 0x0BDD3E, bounce at X<=0x10 or X>=0x130, advance +0x70 when
 * angle reaches 0xC0. */
static int h_0CD328(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x62u);
    uint32_t d1;

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CD328 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0CD32E */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                     /* 0x0CD33A */
    push_word(m, r, 0x0020u);                          /* 0x0CD33C */
    push_long(m, r, 0u);                               /* 0x0CD340 */
    push_long(m, r, 0u);                               /* 0x0CD346 */
    push_long(m, r, 0x000CD352u);                      /* 0x0CD34C jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);                        /* 0x0CD352 */
    d1 = rd32(m, r->a[7]);                             /* 0x0CD356 */
    r->a[7] += 0x0Cu;                                  /* 0x0CD358 */
    r->d[0] = d0;
    r->d[1] = d1;

    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);           /* 0x0CD35C */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1);     /* 0x0CD360 */
    if (rd8(m, a6 + 0x71u) == 0u)                      /* 0x0CD364 */
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) + 1u)); /* 0x0CD36A */
    else
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) - 1u)); /* 0x0CD370 */

    if ((int16_t)rd16(m, a6 + 6u) <= 0x0010) {         /* 0x0CD374-0x0CD37A bgt */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0);       /* 0x0CD37C */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d1); /* 0x0CD380 */
        wr8(m, a6 + 0x62u, 0x40u);                     /* 0x0CD384 */
        wr8(m, a6 + 0x71u, 1u);                        /* 0x0CD38A */
    }
    if ((int16_t)rd16(m, a6 + 6u) >= 0x0130) {         /* 0x0CD390-0x0CD396 blt */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0);       /* 0x0CD398 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d1); /* 0x0CD39C */
        wr8(m, a6 + 0x62u, 0x40u);                     /* 0x0CD3A0 */
        wr8(m, a6 + 0x71u, 0u);                        /* 0x0CD3A6 */
    }
    if (rd8(m, a6 + 0x62u) == 0xC0u)                   /* 0x0CD3AA */
        wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u)); /* 0x0CD3B2 */
    r->a[7] += 4u;                                     /* 0x0CD3B6 rts */
    return 0;
}

/* ROM 0x0CD3B8: boss fall off screen (+0x70 == 2). */
static int h_0CD3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x40u)); /* 0x0CD3B8 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x00018000u); /* 0x0CD3BE */
    if ((int16_t)rd16(m, a6 + 0x0Au) >= 0x0120)        /* 0x0CD3C6-0x0CD3CC blt */
        wr32(m, a6, 0u);                               /* 0x0CD3CE */
    r->a[7] += 4u;                                     /* 0x0CD3D0 rts */
    return 0;
}

int Bb_0CC7AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd8(m, a6 + 0x70u);

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));         /* 0x0CC7AC */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CC7B0 */
    wr16(m, a6 + 0x16u, 6u);                           /* 0x0CC7B6 */
    wr8(m, a6 + 0x0Eu, 0xACu);                         /* 0x0CC7BC */
    r->d[0] = d0;                                      /* 0x0CC7C2-0x0CC7C4 */
    push_long(m, r, 0x000CC7CEu);                      /* 0x0CC7C8 jsr ([$cc7d2,pc,d0.w*4]), next PC */
    switch (d0) {
    case 0:
        if (h_0CD2C0(m, r) < 0) return -1;
        break;
    case 1:
        if (h_0CD328(m, r) < 0) return -1;
        break;
    case 2:
        if (h_0CD3B8(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                     /* 0x0CC7D0 rts */
    return 0;
}
