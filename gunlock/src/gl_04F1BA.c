/* ROM 0x04F1BA: Spawn a shot at the three firing ticks of the dive. */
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

/* ROM 0x0424AE: Spawn a shot when a player is active and bind it to the parent. */
static void fire_shot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 24u;
    r->a[7] = sp; /* 0x0424AE */
    for (unsigned i = 0; i < 5u; ++i)
        wr32(m, sp + 4u * i, r->d[i]);
    wr32(m, sp + 20u, r->a[1]);

    uint8_t active = rd8(m, r->a[5] - 0x34EFu); /* 0x0424B2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] & 0xFF00u) | (active & 3u))); /* 0x0424B2..0x0424B6 */
    if ((active & 3u) != 0u) { /* 0x0424BA */
        r->d[2] = 0u; /* 0x0424BC */
        r->d[3] = set_word(r->d[3], 4u); /* 0x0424BE */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | 1u; /* 0x0424C2 */
        push_long(m, r, 0x0424CCu); /* 0x0424C6 */
        spawn_child(m, r);
        if (r->a[1] != 0u) { /* 0x0424CC */
            uint32_t slot = r->a[1];
            uint32_t parent = r->a[4];

            wr32(m, slot + 0x60u, parent); /* 0x0424CE */
            r->d[0] -= rd32(m, parent + 8u); /* 0x0424D2 */
            r->d[1] -= rd32(m, parent + 0xCu); /* 0x0424D6 */
            wr32(m, slot + 0x64u, r->d[0]); /* 0x0424DA */
            wr32(m, slot + 0x68u, r->d[1]); /* 0x0424DE */
            r->d[0] = 1u; /* 0x0424E2 */
        }
    }

    for (unsigned i = 0; i < 5u; ++i) /* 0x0424E4 */
        r->d[i] = rd32(m, sp + 4u * i);
    r->a[1] = rd32(m, sp + 20u);
    r->a[7] = sp + 28u; /* 0x0424E8 */
}

int Gl_04F1BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t tick = rd16(m, a4 + 0x70u);

    if (tick != 0x28u && tick != 0x48u && tick != 0x68u) { /* 0x04F1BA..0x04F1D0 */
        r->a[7] += 4u; /* 0x04F1D2 */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 8u); /* 0x04F1D4 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[1] -= 0x1200u; /* 0x04F1DA */
    r->d[3] = set_word(r->d[3], 1u); /* 0x04F1E0 */
    uint16_t index = rd16(m, r->a[5] - 0x5CF0u); /* 0x04F1EA */
    r->d[4] = rd16(m, 0x04F1FCu + (uint32_t)((int16_t)index * 2)); /* 0x04F1E4..0x04F1F2 */

    push_long(m, r, 0x04F1FAu); /* 0x04F1F4 */
    fire_shot(m, r);
    r->a[7] += 4u; /* 0x04F1FA */
    return 0;
}
