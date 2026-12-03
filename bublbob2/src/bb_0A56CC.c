/* ROM 0x0A56CC: tick the falling credit sprite, its bounce, and the background scroll offsets. */
#include "bb_auto.h"

/* ROM 0x0A5758: bounce off the floor with lower speed or retire the sprite. */
static int finish_fall(const f3mem_t *m, f3regs_t *r, int greater)
{
    uint32_t a5 = r->a[5], sprite = r->a[2];

    if (greater) {                            /* 0x0A5758 */
        uint8_t bounces = (uint8_t)(rd8(m, sprite + 0x19u) + 1u);
        uint32_t velocity;

        wr8(m, sprite + 0x19u, bounces);      /* 0x0A575C */
        if (bounces == 1u &&                 /* 0x0A5760–0x0A5788: $6F never equals $8B */
            (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
             rd8(m, a5 - 0x326Bu) == 2u)) {
            wr16(m, a5 - 0x32B4u, 0x6Fu);     /* 0x0A578A */
            push_word(m, r, 0x6Fu);           /* 0x0A5790 */
            push_long(m, r, 0x0A579Au);        /* 0x0A5794 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0A579A */
        }
        wr16(m, sprite + 0x1Cu, 0x90u);       /* 0x0A579C */
        velocity = rd32(m, sprite + 0x14u);   /* 0x0A57A2 / 0x0A57A6 */
        r->d[0] = velocity >> 2;              /* 0x0A57A8 */
        r->d[1] = velocity - r->d[0];         /* 0x0A57AA */
        if ((int8_t)bounces <= 5) {          /* 0x0A57AC / 0x0A57B2 */
            wr32(m, sprite + 0x14u, r->d[1]); /* 0x0A57B4 */
            wr8(m, sprite + 0x18u, 2u);       /* 0x0A57B8 */
        } else {
            wr8(m, sprite + 0x18u, 0u);       /* 0x0A5808 */
            push_long(m, r, 0x0850E6u);       /* 0x0A580C */
            push_word(m, r, 0x88u);           /* 0x0A5812 */
            push_long(m, r, 0x612114u);       /* 0x0A5816 */
            push_long(m, r, 0x0A5822u);       /* 0x0A581C */
            Bb_01B434_copy(m, r);
            r->a[7] += 10u;                   /* 0x0A5822 / 0x0A5826 */
        }
    }
    r->a[7] += 4u;                             /* 0x0A575A / 0x0A57BE / 0x0A5828 */
    return 0;
}

/* ROM 0x0A57C0: move the rebounding sprite upward and decelerate. */
static int rise(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sprite = r->a[2];
    uint32_t velocity = rd32(m, sprite + 0x14u); /* 0x0A57C0 */
    uint32_t y = rd32(m, sprite + 0xAu) - velocity;
    uint32_t scroll = a5 - 0x7D6Cu;
    uint8_t flags = rd8(m, a5 + 0x698Cu);

    r->d[0] = velocity;
    wr32(m, sprite + 0xAu, y);                /* 0x0A57C4 */
    if ((int16_t)(y >> 16) > 0x30 && (flags & 4u) == 0u) { /* 0x0A57C8–0x0A57D6 */
        uint32_t offset = rd32(m, scroll) + velocity;

        wr32(m, scroll, offset);              /* 0x0A57D8 */
        wr32(m, a5 - 0x7D64u, rd32(m, a5 - 0x7D64u) + velocity); /* 0x0A57DC */
        if ((int16_t)(offset >> 16) >= -96)   /* 0x0A57E0 / 0x0A57E6 */
            wr8(m, a5 + 0x698Cu, (uint8_t)(flags | 4u)); /* 0x0A57E8 */
    }
    velocity -= 0x8000u;
    wr32(m, sprite + 0x14u, velocity);         /* 0x0A57EE */
    if ((velocity >> 16) == 0u)               /* 0x0A57F6 / 0x0A57FC */
        wr8(m, sprite + 0x18u, 1u);            /* 0x0A5800 */
    r->a[7] += 4u;                             /* 0x0A57FE / 0x0A5806 */
    return 0;
}

int Bb_0A56CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sprite = a5 - 0x6B78u;
    uint32_t delay_addr = a5 + 0x698Eu;
    uint8_t state = rd8(m, sprite + 0x18u);
    uint16_t delay;
    uint32_t velocity, y;
    uint16_t floor;

    r->a[2] = sprite;                         /* 0x0A56CC */
    if (state == 0u)                          /* 0x0A56D0 / 0x0A56D6 */
        goto out;

    delay = rd16(m, delay_addr);              /* 0x0A56DA */
    if (delay != 0u) {                        /* 0x0A56E0 */
        delay = (uint16_t)(delay - 1u);
        wr16(m, delay_addr, delay);           /* 0x0A582A */
        if (delay == 0u) {                    /* 0x0A582E */
            push_word(m, r, 0x76u);           /* 0x0A5830 */
            push_long(m, r, 0x0A583Au);        /* 0x0A5834 */
            if (Bb_0F44B6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0A583A */
        } else if (delay == 0x1Cu &&         /* 0x0A583C–0x0A5864: $79 never equals $8B */
                   (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
                    rd8(m, a5 - 0x326Bu) == 2u)) {
            wr16(m, a5 - 0x32B4u, 0x79u);     /* 0x0A5866 */
            push_word(m, r, 0x79u);           /* 0x0A586C */
            push_long(m, r, 0x0A5876u);        /* 0x0A5870 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0A5876 */
        }
        goto out;
    }

    if (state == 2u)                          /* 0x0A56E4 / 0x0A56EA */
        return rise(m, r);

    velocity = rd32(m, sprite + 0x14u);       /* 0x0A56EE */
    r->d[0] = velocity;
    y = rd32(m, sprite + 0xAu) + velocity;
    wr32(m, sprite + 0xAu, y);                /* 0x0A56F2 */
    uint8_t flags = rd8(m, a5 + 0x698Cu);

    if ((flags & 4u) == 0u && (int16_t)(y >> 16) > 0x30) { /* 0x0A56F6–0x0A5704 */
        uint32_t scroll = a5 - 0x7D6Cu;
        uint32_t offset = rd32(m, scroll) - velocity;

        wr32(m, scroll, offset);              /* 0x0A5706 */
        wr32(m, a5 - 0x7D64u, rd32(m, a5 - 0x7D64u) - velocity); /* 0x0A570A */
        if ((flags & 8u) && (int16_t)(offset >> 16) <= -95) { /* 0x0A570E–0x0A571C */
            wr16(m, delay_addr, 0u);          /* 0x0A571E */
            wr8(m, a5 + 0x698Cu, (uint8_t)(flags & ~8u)); /* 0x0A5724 */
            push_long(m, r, 0x084FC4u);       /* 0x0A572A */
            push_word(m, r, 0x88u);           /* 0x0A5730 */
            push_long(m, r, 0x612114u);       /* 0x0A5734 */
            push_long(m, r, 0x0A5740u);       /* 0x0A573A */
            Bb_01B434_copy(m, r);
            r->a[7] += 10u;                   /* 0x0A5740 / 0x0A5744 */
        }
    }
    wr32(m, sprite + 0x14u, velocity + 0x8000u); /* 0x0A5746 */
    floor = rd16(m, sprite + 0x1Cu);          /* 0x0A574E */
    r->d[1] = set_word(r->d[1], floor);
    r->d[0] = set_word(r->d[0], (uint16_t)(y >> 16));   /* 0x0A5752 */
    return finish_fall(m, r, (int16_t)(y >> 16) > (int16_t)floor); /* 0x0A5756 */

out:
    r->a[7] += 4u;                             /* 0x0A5828 / 0x0A5878 */
    return 0;
}
