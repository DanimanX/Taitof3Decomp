/* ROM 0x0B9486: update targeting, the health display, and the boss hit timer. */
/* Stack fidelity: 0x0D1788 now writes its d0-d5/a0-a4 movem save at entry (always),
 * pushes the handler return 0x0D179C and sets d0/d4/a0/a1 as the ROM does. */
#include "bb_auto.h"

/* ROM 0x0D1788: update the boss health display. */
static int update_health(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t display = a5 + 0x6F0Eu;
    uint32_t sv[11];
    uint16_t d4;
    uint8_t state;

    for (int i = 0; i < 6; i++) sv[i] = r->d[i];
    for (int i = 0; i < 5; i++) sv[6 + i] = r->a[i];
    r->a[7] = sp - 44u;                                  /* 0x0D1788 movem.l d0-d5/a0-a4,-(a7) */
    for (int i = 0; i < 11; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);
    d4 = rd8(m, a5 + 0x6F1Au);                           /* 0x0D17B0-0x0D17B6 */
    r->d[4] = set_word(r->d[4], d4);
    state = rd8(m, display);                             /* 0x0D1790-0x0D1792 */
    r->d[0] = state;
    push_long(m, r, 0x000D179Cu);                        /* 0x0D1796 jsr handler */
    if (state == 0u) {                                  /* 0x0D17D4 */
        uint8_t ticks = (uint8_t)(rd8(m, display + 1u) - 1u);
        wr8(m, display + 1u, ticks);
        if (ticks & 0x80u) {                            /* 0x0D17D8 */
            uint8_t count = rd8(m, display + 8u);
            uint16_t shown;
            uint32_t dest;
            uint8_t half;

            wr8(m, display + 1u, 8u);                   /* 0x0D17DC */
            r->d[0] = count;                             /* 0x0D17E2-0x0D17E4 moveq/move.b */
            if (d4 != 0u)                                /* 0x0D17E8-0x0D17EC lsl.w d4,d0 */
                r->d[0] = (d4 >= 16u) ? 0u : (uint16_t)(count << d4);
            shown = (uint16_t)r->d[0];
            dest = rd32(m, display + 2u);
            half = rd8(m, display + 6u);
            if ((int16_t)shown >= (int16_t)rd16(m, display - 2u)) { /* 0x0D17E2-0x0D17F2 */
                if (half == 0u)
                    wr32(m, display + 2u, dest - 4u);   /* 0x0D17F4-0x0D17FA */
                wr8(m, display, 1u);                    /* 0x0D1802 */
            } else {
                r->a[0] = dest;                          /* 0x0D180E / 0x0D1836 */
                r->a[1] = half ? 0x00084C1Eu : 0x00084C22u; /* 0x0D1812 / 0x0D183A */
                push_long(m, r, half ? 0x084C1Eu : 0x084C22u); /* 0x0D1812-0x0D1818 / 0x0D183A-0x0D1840 */
                push_word(m, r, 0x56u);                 /* 0x0D181A / 0x0D1842 */
                push_long(m, r, dest);                  /* 0x0D181E / 0x0D1846 */
                push_long(m, r, half ? 0x0D184Eu : 0x0D1826u);
                Bb_01B434_copy(m, r);                  /* 0x0D1820 / 0x0D1848 */
                r->a[7] += 10u;                         /* 0x0D1826 / 0x0D184E lea $a(a7),a7 */
                wr8(m, display + 6u, (uint8_t)(half ^ 1u)); /* 0x0D182A / 0x0D1852 */
                wr8(m, display + 8u, (uint8_t)(count + 1u)); /* 0x0D1830 / 0x0D1858 */
                if (half)
                    wr32(m, display + 2u, dest + 4u);    /* 0x0D185C */
            }
        }
    } else if (state == 2u) {
        wr8(m, display + 6u, 0u);                       /* 0x0D18D6 */
    } else {
        return -1;                                     /* 0x0D1866 (no capture reaches it yet, not counted) */
    }
    for (int i = 0; i < 6; i++) r->d[i] = sv[i];         /* 0x0D179E movem.l (a7)+ */
    for (int i = 0; i < 5; i++) r->a[i] = sv[6 + i];
    r->a[7] = sp + 4u;                                  /* 0x0D17A2 rts */
    return 0;
}

int Bb_0B9486(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x0B948Cu);                         /* 0x0B9486 */
    if (Bb_0B08D0(m, r) < 0)
        return -1;
    push_long(m, r, 0x0B9492u);                         /* 0x0B948C */
    if (update_health(m, r) < 0)
        return -1;

    int16_t flash = (int16_t)rd16(m, a6 + 0x66u);        /* 0x0B9492-0x0B9498 */
    if (flash > 0) {
        wr8(m, a6 + 0xEu, 0xB2u);                       /* 0x0B949A */
        wr16(m, a6 + 0x66u, (uint16_t)(flash - 1));      /* 0x0B94A0 */
    } else if (flash == 0) {
        wr8(m, a6 + 0xEu, rd8(m, a5 + 0x6E3Bu));        /* 0x0B94A6 */
    }
    uint8_t flags = rd8(m, a6 + 3u);
    wr8(m, a6 + 3u, flags & ~0x10u);                     /* 0x0B94AC */
    if (flags & 0x10u) {                                /* 0x0B94B2 */
        uint16_t timer = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);

        wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u)); /* 0x0B94B6 */
        wr16(m, a6 + 0x60u, timer);                    /* 0x0B94BA */
        if (timer == 30u || timer == 20u || timer == 10u) { /* 0x0B94BE-0x0B94D4 */
            wr8(m, a5 + 0x6E3Du, rd8(m, a5 + 0x6E3Du) | 8u); /* 0x0B9500 */
            if (rd8(m, a5 + 0x207u) == 0u)             /* 0x0B9506-0x0B950A */
                return -1;                             /* 0x0B950C (no capture reaches it yet, not counted) */
        }
        if ((int16_t)timer <= 0)
            return -1;                                 /* 0x0B952A: leads to Line-A at 0x0B958C */
        if (timer == 9u) {                              /* 0x0B94DE-0x0B94E4 */
            wr8(m, a5 + 0x6E39u, 1u);                 /* 0x0B94E6 */
            wr8(m, a5 + 0x6E3Bu, 0x98u);              /* 0x0B94EC */
            wr8(m, a5 + 0x6E3Cu, 0x98u);              /* 0x0B94F2 */
        }
        wr16(m, a6 + 0x66u, 4u);                      /* 0x0B94F8 */
    }
    r->a[7] += 4u;                                     /* 0x0B94B4 / 0x0B94FE */
    return 0;
}
