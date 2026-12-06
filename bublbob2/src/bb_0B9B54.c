/* ROM 0x0B9B54: aim at target player (A5+0x6CFC) via 0x0BDC16/0x0BDD3E and spawn 4 fan projectiles. */
/* Stack fidelity: own d0-d1/d7/a0/a3 movem save, 0x0BDC16's d0-d4/a0-a2 save
 * (a7-32..-4) and 0x0174FE's d0-d2/a0 save inside 0x0B035C. */
#include "bb_auto.h"

/* ROM 0x0B035C: allocate an effect from the pool and clear its base fields. */
static uint32_t h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);        /* 0x0B035C */
    push_word(m, r, 0x40u);                    /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                    /* 0x0B0364 */
    push_long(m, r, 0u);                       /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                /* 0x0B036E */
    wr32(m, r->a[7] - 16u, r->d[0]);           /* 0x0174FE movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    Bb_0174FE(m, r);
    uint32_t slot = rd32(m, r->a[7]);          /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                            /* 0x0B0376 */
    if (slot != 0u) {                          /* 0x0B037A-0x0B0386 */
        wr32(m, slot, 0x8C000000u);            /* 0x0B0388-0x0B038A */
        wr16(m, slot + 4u, 0u);                /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                /* 0x0B0392 */
        wr32(m, slot + 0xAu, 0u);              /* 0x0B0396 */
        wr8(m, slot + 0xEu, 0u);               /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);             /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);        /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);              /* 0x0B03A8 */
    }
    r->sr = (uint16_t)((r->sr & ~1u) | (slot == 0u)); /* 0x0B0382 / 0x0B03AC */
    r->a[7] += 4u;                             /* 0x0B0386 / 0x0B03B0 */
    return slot;
}

/* ROM 0x0B9C52: play projectile sound 0x56 and spawn a sparkle at (slot+6, y) via 0x0AFC24. */
static int h_0B9C52(const f3mem_t *m, f3regs_t *r, uint16_t y)
{
    uint32_t a5 = r->a[5], slot = r->a[3];

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x0B9C52-0x0B9C64 */
        wr16(m, a5 - 0x32B4u, 0x56u);          /* 0x0B9C74 */
        push_word(m, r, 0x56u);                /* 0x0B9C7A */
        push_long(m, r, 0x0B9C84u);            /* 0x0B9C7E */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0B9C84 */
    }
    r->a[0] = slot;                            /* 0x0B9C86 */
    push_word(m, r, 0x134u);                   /* 0x0B9C88 */
    push_word(m, r, rd16(m, slot + 6u));       /* 0x0B9C8C */
    push_word(m, r, y);                        /* 0x0B9C90 */
    push_long(m, r, 0x0B9C98u);                /* 0x0B9C92 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0B9C98 */
    if ((r->sr & 1u) == 0u) {                  /* 0x0B9C9C */
        uint32_t sparkle = r->a[3];

        wr16(m, sparkle + 0x2Cu, 0u);          /* 0x0B9C9E */
        wr16(m, sparkle + 0x12u, (uint16_t)(rd16(m, r->a[0] + 0x12u) - 1u)); /* 0x0B9CA2-0x0B9CA8 */
    }
    r->a[7] += 4u;                             /* 0x0B9CAC */
    return 0;
}

int Bb_0B9B54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a6 = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_d7 = r->d[7];
    uint32_t saved_a0 = r->a[0], saved_a3 = r->a[3];
    uint32_t target;

    r->a[7] -= 0x14u;                          /* 0x0B9B54 movem.l d0-d1/d7/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, saved_d0);
    wr32(m, r->a[7] + 4u, saved_d1);
    wr32(m, r->a[7] + 8u, saved_d7);
    wr32(m, r->a[7] + 12u, saved_a0);
    wr32(m, r->a[7] + 16u, saved_a3);
    r->a[0] = rd32(m, sp + 0x12u);             /* 0x0B9B58 */
    target = rd32(m, a5 + 0x6CFCu);            /* 0x0B9B5C */
    r->a[1] = target;
    if (target != 0xFFFFFFFFu) {               /* 0x0B9B60 */
        uint16_t angle, speed, d7;
        uint32_t d2;

        push_long(m, r, rd32(m, target + 6u)); /* 0x0B9B6A */
        push_long(m, r, rd32(m, target + 0xAu)); /* 0x0B9B6E */
        push_long(m, r, rd32(m, a6 + 6u));     /* 0x0B9B72 */
        push_long(m, r, rd32(m, a6 + 0xAu));   /* 0x0B9B76 */
        push_word(m, r, 0u);                   /* 0x0B9B7A */
        push_long(m, r, 0u);                   /* 0x0B9B7E */
        push_long(m, r, 0x0B9B8Au);            /* 0x0B9B84 */
        wr32(m, r->a[7] - 32u, r->d[0]);       /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
        wr32(m, r->a[7] - 28u, r->d[1]);
        wr32(m, r->a[7] - 24u, r->d[2]);
        wr32(m, r->a[7] - 20u, r->d[3]);
        wr32(m, r->a[7] - 16u, r->d[4]);
        wr32(m, r->a[7] - 12u, r->a[0]);
        wr32(m, r->a[7] - 8u, r->a[1]);
        wr32(m, r->a[7] - 4u, r->a[2]);
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        angle = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0xFFu); /* 0x0B9B8A-0x0B9B94 */
        r->d[0] = set_word(r->d[0], angle);    /* 0x0B9B92-0x0B9B94 */
        r->a[7] += 0x16u;                      /* 0x0B9B8E */
        speed = rd16(m, 0x0B9CC6u + (uint32_t)(angle >> 3) * 2u); /* 0x0B9B98-0x0B9B9C */
        r->d[1] = set_word(r->d[1], speed);    /* 0x0B9B9A */
        push_word(m, r, angle);                /* 0x0B9BA2 */
        push_word(m, r, speed);                /* 0x0B9BA4 */
        push_long(m, r, 0u);                   /* 0x0B9BA6 */
        push_long(m, r, 0u);                   /* 0x0B9BAC */
        push_long(m, r, 0x0B9BB8u);            /* 0x0B9BB2 */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        wr32(m, a5 + 0x6E28u, rd32(m, r->a[7] + 4u)); /* 0x0B9BB8 */
        d2 = rd32(m, r->a[7]);                 /* 0x0B9BBE */
        r->a[7] += 0xCu;                       /* 0x0B9BC0 */
        if ((uint8_t)angle >= 0x80u)           /* 0x0B9BC4-0x0B9BC8 */
            d2 = 0u;                           /* 0x0B9BCA */
        r->d[2] = d2;
        wr32(m, a5 + 0x6E2Cu, d2);             /* 0x0B9BCC */
        for (d7 = 3u; d7 != 0xFFFFu; d7--) {   /* 0x0B9BD0..0x0B9C48 */
            uint32_t slot;

            push_long(m, r, 0x0B9BDAu);        /* 0x0B9BD4 */
            slot = h_0B035C(m, r);
            if (slot != 0u) {                  /* 0x0B9BDA */
                uint16_t y16;

                wr8(m, slot + 2u, rd8(m, slot + 2u) | 0x40u); /* 0x0B9BDE */
                wr8(m, slot + 3u, rd8(m, slot + 3u) | 0x40u); /* 0x0B9BE4 */
                wr16(m, slot + 4u, rd16(m, 0x0B9CBEu + (uint32_t)d7 * 2u)); /* 0x0B9BEA */
                wr8(m, slot + 0x27u, rd8(m, 0x0B9B4Eu + (uint32_t)d7)); /* 0x0B9BF2 */
                wr8(m, slot + 0x26u, 0u);      /* 0x0B9BFA */
                wr16(m, slot + 0x18u, 0x6C6Cu); /* 0x0B9C00 */
                wr16(m, slot + 0x16u, 0u);     /* 0x0B9C06 */
                wr32(m, slot + 0x34u, rd32(m, sp + 0xEu)); /* 0x0B9C0A */
                wr8(m, slot + 0x14u, rd8(m, sp + 5u)); /* 0x0B9C10 */
                wr8(m, slot + 0x22u, 7u);      /* 0x0B9C16 */
                wr8(m, slot + 0xEu, 0u);       /* 0x0B9C1C */
                wr32(m, slot + 6u, rd32(m, sp + 0xAu)); /* 0x0B9C20 */
                wr32(m, slot + 0xAu, rd32(m, sp + 6u)); /* 0x0B9C26 */
                wr16(m, slot + 0xAu, (uint16_t)(rd16(m, slot + 0xAu) - 8u)); /* 0x0B9C2C */
                wr32(m, slot + 0x2Cu, rd32(m, a5 + 0x6E28u)); /* 0x0B9C30 */
                wr32(m, slot + 0x28u, rd32(m, a5 + 0x6E2Cu)); /* 0x0B9C36 */
                y16 = (uint16_t)(rd16(m, sp + 6u) - 0x10u); /* 0x0B9C3C-0x0B9C40 */
                r->d[1] = set_word(r->d[1], y16); /* 0x0B9C3C move.w $1a(a7),d1 ; 0x0B9C40 subi.w #$10,d1 */
                push_long(m, r, 0x0B9C48u);    /* 0x0B9C44 */
                if (h_0B9C52(m, r, y16) < 0)
                    return -1;
            }
        }
    }
    r->d[0] = saved_d0;                        /* 0x0B9C4C */
    r->d[1] = saved_d1;
    r->d[7] = saved_d7;
    r->a[0] = saved_a0;
    r->a[3] = saved_a3;
    r->a[7] = sp + 4u;                         /* 0x0B9C50 */
    return 0;
}
