/* ROM 0x0DC1E6: advance the launched projectile and select its removal animation. */
#include "bb_auto.h"

static int removal_sound(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5];
    /* 0x0DC264–0x0DC270 and 0x0DC314–0x0DC320 compare unequal constants. */
    if (!rd8(m, a5 - 0x7E62u) && rd8(m, a5 + 0x21Cu) &&
        rd8(m, a5 - 0x326Bu) != 2u)             /* 0x0DC250–0x0DC262, 0x0DC300–0x0DC312 */
        return 0;
    wr16(m, a5 - 0x32B4u, 0x8Fu);              /* 0x0DC272, 0x0DC322 */
    push_word(m, r, 0x8Fu);                    /* 0x0DC278, 0x0DC328 */
    push_long(m, r, ret);                      /* 0x0DC27C, 0x0DC32C */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0DC282, 0x0DC332 */
    return 0;
}

int Bb_0DC1E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a0 = r->a[0];
    uint8_t flags;
    int16_t x, y;

    push_movem(m, r, 0x0103u);                 /* 0x0DC1E6 */
    r->a[0] = rd32(m, enemy + 0x6Eu);          /* 0x0DC1EA */
    wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 0x40u); /* 0x0DC1EE */
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) & ~0x40u); /* 0x0DC1F4 */
    wr16(m, enemy + 0x16u, 6u);                /* 0x0DC1FA */
    if (rd8(m, enemy + 3u) & 0x10u) {          /* 0x0DC200–0x0DC206 */
        wr8(m, enemy + 3u, rd8(m, enemy + 3u) & ~0x10u); /* 0x0DC208 */
        wr16(m, enemy + 0x60u, rd16(m, enemy + 0x60u) - 1u); /* 0x0DC20E */
    }
    flags = rd8(m, enemy + 1u);
    x = (int16_t)rd16(m, enemy + 6u);
    y = (int16_t)rd16(m, enemy + 0xAu);
    if ((int16_t)rd16(m, enemy + 0x60u) <= 5 || (flags & 1u) ||
        (!(flags & 2u) && (x < -16 || x > 0x150 || y < -16 || y >= 0xF0))) { /* 0x0DC212–0x0DC248 */
        wr32(m, r->a[4], 0x0DC356u);           /* 0x0DC24A */
        if (removal_sound(m, r, 0x0DC282u) < 0)
            return -1;
        r->d[0] = rd8(m, enemy + 0x72u);       /* 0x0DC284–0x0DC286 */
        wr32(m, enemy + 0x26u, rd32(m, 0x0DC3E8u + 4u * r->d[0])); /* 0x0DC28A */
        wr32(m, enemy + 0x2Au, rd32(m, enemy + 0x26u)); /* 0x0DC294 */
        wr16(m, enemy + 0x2Eu, 0);             /* 0x0DC29A */
        goto done;                             /* 0x0DC29E */
    }

    r->d[0] = rd8(m, enemy + 0x64u);           /* 0x0DC2A2–0x0DC2A4 */
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x0DC2A8 */
    push_word(m, r, 0x30u);                    /* 0x0DC2AA */
    push_long(m, r, 0);                        /* 0x0DC2AE */
    push_long(m, r, 0);                        /* 0x0DC2B4 */
    push_long(m, r, 0x0DC2C0u);                /* 0x0DC2BA */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);           /* 0x0DC2C0 */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0DC2C4 */
    r->a[7] += 12u;                            /* 0x0DC2C6 */
    wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[0]); /* 0x0DC2CA */
    wr32(m, enemy + 0xAu, rd32(m, enemy + 0xAu) + r->d[1]); /* 0x0DC2CE */
    wr8(m, enemy + 0x64u, rd8(m, enemy + 0x64u) +
        (rd8(m, enemy + 0x65u) ? -1 : 1));      /* 0x0DC2D2–0x0DC2DE */
    r->d[0] = rd32(m, enemy + 0x66u);          /* 0x0DC2E2 */
    r->d[1] = rd32(m, enemy + 0x6Au);          /* 0x0DC2E6 */
    wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[0]); /* 0x0DC2EA */
    wr32(m, enemy + 0xAu, rd32(m, enemy + 0xAu) + r->d[1]); /* 0x0DC2EE */
    if (rd8(m, enemy + 3u) & 0x10u) {          /* 0x0DC2F2–0x0DC2F8 */
        wr32(m, r->a[4], 0x0DC356u);           /* 0x0DC2FA */
        if (removal_sound(m, r, 0x0DC332u) < 0)
            return -1;
        r->d[0] = rd8(m, enemy + 0x72u);       /* 0x0DC334–0x0DC336 */
        wr8(m, enemy + 0xEu, 0);               /* 0x0DC33A */
        wr32(m, enemy + 0x26u, 0x0DBEDCu);      /* 0x0DC33E */
        wr32(m, enemy + 0x2Au, rd32(m, enemy + 0x26u)); /* 0x0DC346 */
        wr16(m, enemy + 0x2Eu, 0);             /* 0x0DC34C */
    }

done:
    r->d[0] = saved_d0;
    r->d[1] = saved_d1;
    r->a[0] = saved_a0;                        /* 0x0DC350 */
    r->a[7] = sp + 4u;                         /* 0x0DC354 */
    return 0;
}
