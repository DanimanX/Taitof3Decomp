/* ROM 0x0C6B0A: queue a directional guidance marker. */
#include "ea_auto.h"

/* 0x0C6B4E: insert a record into the backwards-growing sprite queue. */
static void queue_sprite(const f3mem_t *m, f3regs_t *r, uint32_t sprite,
                         uint16_t x, uint16_t y, uint16_t color,
                         uint16_t flip_x, uint16_t flip_y)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 + 0x1D00u);
    wr16(m, a0 -= 2u, flip_x);
    wr16(m, a0 -= 2u, flip_y);
    wr16(m, a0 -= 2u, color);
    wr16(m, a0 -= 2u, y);
    wr16(m, a0 -= 2u, x);
    wr16(m, a0 -= 2u, 0);
    wr16(m, a0 -= 2u, 0);
    wr32(m, a0 -= 4u, sprite);
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);
    r->a[0] = a0;
}

/* 0x0C6B0A: select and position a directional marker. */
int Ea_0C6B0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((int16_t)rd16(m, a5 + 0x1C1Au) >= 0)
        goto done;

    /* 0x0C6B12: stagger the last ten frames. */
    uint16_t step = (uint16_t)(rd16(m, a5 + 0x1C18u) - 10u);
    r->d[1] = set_word(r->d[1], step);
    if ((int16_t)step < 0) {
        if (step & 1u)
            goto done;
        step = 0;
    }
    r->d[1] = (uint32_t)((int16_t)step * 17);

    /* 0x0C6B2A: test the direction bits in the same order as the byte shifts. */
    uint16_t direction = rd16(m, a5 + 0x1C20u);
    uint8_t bits = (uint8_t)(direction << 4);
    uint16_t x, y;
    uint32_t sprite;
    int16_t distance = (int16_t)r->d[1];
    if (bits & 0x80u) {                              /* 0x0C6BD2 */
        x = (uint16_t)(0x90 - distance);
        y = 0x80;
        sprite = 0x34276u;
        r->d[1] = set_word(r->d[1], x);
    } else if ((bits <<= 1) & 0x80u) {               /* 0x0C6BA2 */
        x = (uint16_t)(0x90 + distance);
        y = 0x80;
        sprite = 0x34262u;
        r->d[1] = set_word(r->d[1], x);
    } else {
        bits <<= 1;
        x = 0x90;
        y = (uint16_t)(0x80 + ((bits & 0x80u) ? -distance : distance));
        sprite = (bits & 0x80u) ? 0x3423Au : 0x3424Eu; /* 0x0C6B70 / 0x0C6B40 */
        r->d[1] = set_word(r->d[1], y);
    }
    r->d[6] = set_word(r->d[6], (uint16_t)((direction & 0xFF00u) | bits));
    if (rd16(m, a5 + 0x1CF0u) != 0)
        queue_sprite(m, r, sprite, x, y, rd16(m, a5 + 0x1C28u), 0, 0);

done:
    r->a[7] += 4u;                                  /* 0x0C6C02 */
    return 0;
}
