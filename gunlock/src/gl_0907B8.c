/* ROM 0x0907B8: Spawn a type-0x0B child at the parent's coordinates with a depth offset. */
#include "gl_auto.h"

/* ROM 0x03A51A: Allocate a child slot, alternating the direction of the scan. */
static void spawn_child(const f3mem_t *m, f3regs_t *r)
{
    uint32_t direction_addr = r->a[5] + 0x620Au;
    push_long(m, r, r->d[7]); /* 0x03A51A */
    uint8_t direction = (uint8_t)~rd8(m, direction_addr); /* 0x03A51C */
    wr8(m, direction_addr, direction);

    /* 0x03A520..0x03A534 / 0x03A540..0x03A552 */
    int reverse = (direction & 0x80u) != 0u;
    uint32_t slot = reverse ? 0x419988u : 0x418A08u;
    int stride = reverse ? -0x80 : 0x80;
    unsigned remaining = 32u;
    while (remaining != 0u && rd16(m, slot) != 0u) {
        slot += stride;
        --remaining;
    }

    if (remaining == 0u) {
        /* 0x03A538..0x03A53E / 0x03A556..0x03A55C (no capture reaches it yet, not counted). */
        slot = 0u;
    } else {
        uint16_t type = (uint16_t)r->d[3];
        wr16(m, slot, type); /* 0x03A55E */
        wr32(m, slot + 4u, rd32(m, 0x039434u + (int16_t)type * 4)); /* 0x03A560 */
        wr32(m, slot + 8u, r->d[0]);    /* 0x03A568 */
        wr32(m, slot + 0xCu, r->d[1]);
        wr32(m, slot + 0x10u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]); /* 0x03A56E */
        wr32(m, slot + 0x3Cu, 0u);      /* 0x03A572 */
        wr16(m, slot + 0x34u, 0u);      /* 0x03A576 */
        wr16(m, slot + 0x3Au, 0u);      /* 0x03A57A */
        wr16(m, slot + 0x24u, 0x7FFu);  /* 0x03A57E */
        wr16(m, slot + 0x26u, 0x7FFu);  /* 0x03A584 */
    }
    r->a[1] = slot;
    r->d[7] = rd32(m, r->a[7]); /* 0x03A58A */
    r->a[7] += 8u;              /* 0x03A58C..0x03A58E */
}

int Gl_0907B8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 8u);    /* 0x0907B8 */
    r->d[1] = rd32(m, r->a[4] + 0xCu);
    r->d[2] = rd32(m, r->a[4] + 0x10u);
    r->d[2] -= 0x100u;                  /* 0x0907BE */
    r->d[3] = set_word(r->d[3], 0xBu);  /* 0x0907C4 */
    r->d[4] = 0u;                       /* 0x0907C8 */
    push_long(m, r, 0x0907D0u);         /* 0x0907CA */
    spawn_child(m, r);
    r->a[7] += 4u;                      /* 0x0907D0..0x0907D4 */
    return 0;
}
