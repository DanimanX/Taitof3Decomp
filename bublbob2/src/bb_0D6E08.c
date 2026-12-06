/* ROM 0x0D6E08: initialize the enemy using its cached palette and start mode 1.
 * Fixed (stack compare): get_palette (ROM 0x01BC70) movem.l d0-d2/a0 frame added
 */
/* Stack fix: get_palette pushes the 0x01BC70 movem.l d0-d2/a0 frame. */
#include "bb_auto.h"

/* ROM 0x01BC70: obtain an existing palette slot or report an exhausted cache. */
static int get_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t globals = r->a[5];
    uint16_t key;
    uint8_t slot;

    push_movem(m, r, 0x0107u);                   /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    sp = r->a[7];
    r->d[1] = set_word(r->d[1], rd16(m, sp + 0x14u)); /* 0x01BC74 */
    key = (uint16_t)r->d[1];
    slot = rd8(m, globals + 0x32Bu + (uint32_t)(int32_t)(int16_t)key); /* 0x01BC78 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | slot;
    if (slot != 0u) {                            /* 0x01BC7E */
        wr16(m, sp + 0x14u, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x01BCCA–0x01BCCE */
    } else if (((uint8_t)(rd8(m, globals + 0x32Au) - 8u) & 0x80u) == 0u) { /* 0x01BC80–0x01BC8A */
        wr16(m, sp + 0x14u, 0u);                 /* 0x01BCD0 */
    } else {
        /* 0x01BC8C–0x01BCC8 (no capture reaches it yet, not counted): Line-A palette upload. */
        return -1;
    }

    r->d[0] = rd32(m, sp);                       /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;
    r->a[7] += 4u;                               /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: initialize timers from two cycling ROM tables. */
static void choose_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], globals = r->a[5];
    uint8_t first = rd8(m, globals + 0x6EC8u);
    uint8_t second = rd8(m, globals + 0x6EC9u);
    uint16_t first_timer, second_timer;

    /* 0x0C95AA–0x0C95B0 save and clear scratch registers. */
    if ((int8_t)first > 0x14) {                  /* 0x0C95B2–0x0C95B8 */
        first = 0u;
        wr8(m, globals + 0x6EC8u, first);        /* 0x0C95BA */
    }
    if ((int8_t)second > 0x14) {                 /* 0x0C95BE–0x0C95C4 */
        second = 0u;
        wr8(m, globals + 0x6EC9u, second);       /* 0x0C95C6 */
    }
    first_timer = rd16(m, 0x0C94F4u + first * 2u); /* 0x0C95CA–0x0C95CE */
    if (first_timer & 0x80u) {                   /* 0x0C95D4–0x0C95D6 */
        first_timer = rd16(m, 0x0C94F4u);        /* 0x0C95D8 */
        first = 0u;
        wr8(m, globals + 0x6EC8u, first);        /* 0x0C95DC */
    }
    wr16(m, object + 0x7Au, first_timer);        /* 0x0C95E0 */
    second_timer = rd16(m, 0x0C951Eu + second * 2u); /* 0x0C95E4–0x0C95E8 */
    if (second_timer & 0x80u) {                  /* 0x0C95EE–0x0C95F0 */
        second_timer = rd16(m, 0x0C951Eu);       /* 0x0C95F2 */
        second = 0u;
        wr8(m, globals + 0x6EC9u, second);       /* 0x0C95F6 */
    }
    wr16(m, object + 0x78u, second_timer);       /* 0x0C95FA */
    wr8(m, globals + 0x6EC8u, (uint8_t)(first + 1u)); /* 0x0C95FE */
    wr8(m, globals + 0x6EC9u, (uint8_t)(second + 1u)); /* 0x0C9602 */
    r->a[7] += 4u;                               /* 0x0C9606–0x0C960A */
}

int Bb_0D6E08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], object = r->a[6], globals = r->a[5];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    uint16_t palette, serial, timer;

    wr32(m, sp - 8u, saved_d0);                  /* 0x0D6E08 */
    wr32(m, sp - 4u, saved_d1);
    r->a[7] = sp - 8u;
    push_long(m, r, 0x0D6EFCu);                  /* 0x0D6E0C */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x15u);      /* 0x0D6E10 */
    push_long(m, r, 0x0D6E1Au);                  /* 0x0D6E14 */
    if (get_palette(m, r) < 0)
        return -1;
    palette = rd16(m, r->a[7]);                  /* 0x0D6E1A */
    r->a[7] += 6u;                               /* 0x0D6E1C */
    if (palette == 0u) {                         /* 0x0D6E20–0x0D6E22 */
        wr32(m, object, 0u);                     /* 0x0D6E26 */
        goto out;                                /* 0x0D6E28 */
    }

    wr8(m, object + 0x0Eu, (uint8_t)palette);     /* 0x0D6E2C */
    wr8(m, object + 0x5Eu, (uint8_t)palette);     /* 0x0D6E30 */
    wr16(m, object + 4u, 0x14u);                 /* 0x0D6E34 */
    wr16(m, object + 0x10u, 0u);                 /* 0x0D6E3A */
    wr16(m, object + 0x12u, 0x100u);             /* 0x0D6E40 */
    wr8(m, object + 0x0Eu, 0u);                  /* 0x0D6E46 */
    wr16(m, object + 0x18u, 0x7F81u);            /* 0x0D6E4C */
    serial = rd16(m, globals + 0x6E7Au);         /* 0x0D6E52 */
    r->d[0] = (saved_d0 & 0xFFFF0000u) | (serial & 0x3Fu); /* 0x0D6E56 */
    wr16(m, object + 0x12u, (uint16_t)(0x100u + (serial & 0x3Fu))); /* 0x0D6E5A */
    wr16(m, globals + 0x6E7Au, (uint16_t)(serial + 2u)); /* 0x0D6E5E */
    push_long(m, r, 0x0D6E68u);                  /* 0x0D6E62 */
    choose_timers(m, r);

    wr16(m, object + 0x76u, 0u);                 /* 0x0D6E68 */
    wr16(m, object + 0x60u, 0u);                 /* 0x0D6E6C */
    wr16(m, object + 0x62u, 0u);                 /* 0x0D6E70 / 0x0D6EA6 */
    wr8(m, object + 0x64u, 0u);                  /* 0x0D6E74 / 0x0D6EAA */
    wr8(m, object + 0x65u, 0x40u);               /* 0x0D6E78 / 0x0D6EAE */
    wr8(m, object + 0x66u, 0u);                  /* 0x0D6E7C / 0x0D6ED6 */
    wr8(m, object + 0x67u, 0u);                  /* 0x0D6E80 / 0x0D6EA0 */
    wr8(m, object + 0x68u, 0x10u);               /* 0x0D6E84 / 0x0D6EB4 */
    wr8(m, object + 0x69u, 0u);                  /* 0x0D6E88 / 0x0D6EBA */
    wr8(m, object + 0x6Au, 0u);                  /* 0x0D6E8C / 0x0D6EBE */
    wr8(m, object + 0x6Bu, 0u);                  /* 0x0D6E90 */
    wr8(m, object + 0x6Cu, 0u);                  /* 0x0D6E94 / 0x0D6EC2 */
    wr8(m, object + 0x6Du, 0u);                  /* 0x0D6E98 */
    wr8(m, object + 0x6Eu, 0u);                  /* 0x0D6E9C */
    timer = rd16(m, object + 0x7Au);             /* 0x0D6EC6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(timer << 2); /* 0x0D6ECA */
    wr16(m, object + 0x60u, (uint16_t)r->d[0]);   /* 0x0D6ECC */
    wr16(m, object + 0x72u, rd16(m, object + 0x7Au)); /* 0x0D6ED0 */
    if (rd8(m, object) & 2u)                     /* 0x0D6EDA–0x0D6EDE */
        wr8(m, object + 0x66u, 1u);              /* 0x0D6EE0 */
    push_long(m, r, object);                     /* 0x0D6EE6 */
    r->a[7] -= 2u; wr16(m, r->a[7], 1u);         /* 0x0D6EE8 */
    push_long(m, r, 0x0D6EF2u);                  /* 0x0D6EEC */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x0D6EF2 */

out:
    r->d[0] = saved_d0;                          /* 0x0D6EF6 */
    r->d[1] = saved_d1;
    r->a[7] = sp + 4u;                           /* 0x0D6EFA */
    return 0;
}
