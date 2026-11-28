/* ROM 0x15934C: advance and draw the object's timed effects. */
#include "ea_auto.h"

/* 0x15925E, 0x1592D8: add the next left or right effect if it fits. */
static void add_effect(const f3mem_t *m, f3regs_t *r, int right)
{
    uint32_t a4 = r->a[4], state = r->a[1];
    uint32_t slot = rd32(m, state + 0x5AAu);
    uint32_t index_word = state + (right ? 0x5A8u : 0x5A6u);
    uint16_t index = rd16(m, index_word);
    r->a[0] = slot;
    r->a[2] = right ? 0x1595DCu : 0x1595D0u;
    uint16_t dx = rd16(m, r->a[2] + (uint32_t)(2 * (int16_t)index));
    r->d[0] = set_word(r->d[0], dx);
    if (dx != 0xFFFFu) {
        uint16_t bound = rd16(m, a4 + (right ? 0xC0u : 0xBEu));
        int fits = 1;
        if (bound != (right ? 0x7FEFu : 0x8010u)) {
            int16_t x = (int16_t)(rd16(m, a4 + 0x46u) + dx);
            r->d[1] = set_word(r->d[1], x);
            fits = right ? x < (int16_t)bound : x > (int16_t)bound;
        }
        if (fits) {                               /* 0x159290, 0x15930A */
            wr16(m, slot + 2u, dx);
            wr16(m, slot + 6u, 0);
            wr16(m, slot, 0xFFFFu);
            wr16(m, slot + 0x12u, 0);
            r->a[2] = rd32(m, state + 0x5A2u);
            wr32(m, slot + 0xEu, rd32(m, r->a[2] + 2u));
            wr16(m, slot + 0x16u, rd16(m, r->a[2]));
            wr32(m, state + 0x5AAu, slot + 0x24u);
            wr16(m, state + 0x5AEu, rd16(m, state + 0x5AEu) + 1u);
            wr16(m, index_word, index + 1u);
            if (!right)
                wr16(m, a4 + 0x70u, rd16(m, a4 + 0x70u) - 0x20u);
            wr16(m, a4 + 0x76u, rd16(m, a4 + 0x76u) + 0x20u);
        } else {
            wr16(m, index_word, 5);
        }
    }
    r->a[7] += 4u;
}

/* 0x1595F4: advance the object's vertical offset. */
static void advance_y(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], p = rd32(m, a4 + 0xC6u);
    if (p)
        wr16(m, a4 + 0xDCu, rd16(m, a4 + 0xDCu) + rd16(m, p + 0x1Au));
    uint16_t dy = rd16(m, r->a[5] + 0x1BC6u) - rd16(m, a4 + 0xD6u);
    r->d[0] = set_word(r->d[0], dy);
    if (dy)
        wr16(m, a4 + 0xDCu, rd16(m, a4 + 0xDCu) + dy);
    r->a[7] += 4u;
}

/* 0x1503F8: publish the object's translated collision bounds. */
static void publish_bounds(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], bounds = r->a[5] - 0xAE4u;
    uint16_t x = rd16(m, a4 + (rd16(m, a4 + 0xACu) ? 0x72u : 0x70u));
    uint16_t y = rd16(m, a4 + 0x74u);
    uint16_t dx = rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u);
    uint16_t dy = rd16(m, a4 + 0x4Au) + rd16(m, a4 + 0x54u);
    wr16(m, bounds, x + dx);
    wr16(m, bounds + 2u, x + dx + rd16(m, a4 + 0x76u));
    wr16(m, bounds + 4u, y + dy);
    wr16(m, bounds + 6u, y + dy + rd16(m, a4 + 0x78u));
    wr16(m, bounds + 8u, dx);
    wr16(m, bounds + 12u, rd16(m, a4 + 0xCCu) ? 0x0400u : 0u);
    r->d[0] = set_word(r->d[0], dx);
    r->d[1] = set_word(r->d[1], dy);
    r->a[7] += 4u;
}

/* 0x0A6870: test intersection with either rectangle of a controller record. */
static int overlaps(const f3mem_t *m, uint32_t box, int16_t x, int16_t y,
                    int16_t right, int16_t bottom)
{
    return x <= (int16_t)rd16(m, box + 2u) && y <= (int16_t)rd16(m, box + 6u) &&
           right >= (int16_t)rd16(m, box) && bottom >= (int16_t)rd16(m, box + 4u);
}

/* 0x0A66FE: publish collision signals to the controller and point lists. */
static void signal_controllers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], bounds = a5 - 0xAE4u;
    int16_t x = (int16_t)rd16(m, bounds), y = (int16_t)rd16(m, bounds + 4u);
    int16_t right = (int16_t)rd16(m, bounds + 2u);
    int16_t bottom = (int16_t)rd16(m, bounds + 6u);
    uint8_t flags = rd8(m, bounds + 12u);
    uint8_t signal = ((flags & 1u) ? 0x10u : 0u) | ((flags & 2u) ? 0x40u : 0u);
    r->d[0] = set_word(r->d[0], x);
    r->d[1] = set_word(r->d[1], y);
    push_movem(m, r, 0x00BCu);

    /* 0x0A6854: scan the controller rectangles. */
    push_long(m, r, 0x0A6734u);
    uint32_t p = a5 - 0x1568u;
    for (unsigned i = 0; i < 96u; ++i, p += 0x18u) {
        if (rd8(m, p + 0x13u) &&
            (overlaps(m, p, x, y, right, bottom) ||
             overlaps(m, p + 8u, x, y, right, bottom)))
            wr8(m, p + 0x10u, signal | ((flags & 4u) ? 8u : 0u));
    }
    r->a[7] += 4u;

    /* 0x0A6ACE: signal the active points inside these bounds. */
    if (flags & 1u) {
        push_long(m, r, 0x0A6740u);
        p = a5 - 0xA6Au;
        for (unsigned i = 0; i < 16u; ++i, p += 0x20u) {
            if (rd32(m, p)) {
                int16_t px = (int16_t)rd16(m, p + 4u), py = (int16_t)rd16(m, p + 8u);
                r->d[0] = set_word(r->d[0], px);
                r->d[1] = set_word(r->d[1], py);
                if (px >= x && px <= right && py >= y && py <= bottom)
                    wr16(m, p + 0xEu, 0xFFFFu);
            }
        }
        r->a[7] += 4u;
    }
    r->a[0] = p;
    r->a[7] += 24u;
}

/* 0x159134: dispose of expired effects or signal collisions before drawing. */
static int finish_effects(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    r->a[0] = rd32(m, a4 + 0xDEu);
    if (!rd16(m, r->a[0] + 0x5AEu)) {
        wr16(m, r->a[0], 0);
        return Ea_003B96(m, r);
    }
    r->a[2] = a5 + 0x3794u;
    push_long(m, r, 0x159152u);
    publish_bounds(m, r);
    wr8(m, a5 - 0xAD8u, rd8(m, a5 - 0xAD8u) | 1u);
    push_long(m, r, 0x15915Eu);
    signal_controllers(m, r);
    return Ea_003AAC(m, r);
}

int Ea_15934C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t state = rd32(m, a4 + 0xDEu);
    r->a[1] = state;

    /* 0x15934C: tick the eleven effect slots and queue live frames for drawing. */
    r->a[0] = state + 2u;
    for (unsigned i = 11; i > 0; --i, r->a[0] += 0x24u) {
        r->d[5] = set_word(r->d[5], i);
        uint32_t slot = r->a[0];
        if (!rd16(m, slot))
            continue;
        uint16_t x = rd16(m, slot + 2u) + rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u) - 0x22u;
        uint16_t y = rd16(m, slot + 6u) + rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u) - 0x1Eu;
        r->d[2] = set_word(r->d[2], x);
        r->d[1] = set_word(r->d[1], y);
        uint16_t timer = rd16(m, slot + 0x16u);
        wr16(m, slot + 0x16u, timer - 1u);
        if ((int16_t)timer <= 1) {                 /* 0x159386 */
            uint16_t index = rd16(m, slot + 0x12u) + 1u;
            wr16(m, slot + 0x12u, index);
            int16_t doubled = (int16_t)(index * 2u);
            r->d[0] = set_word(r->d[0], doubled);
            r->a[2] = rd32(m, state + 0x5A2u);
            uint32_t frame = r->a[2] + (uint32_t)(8 * doubled);
            wr32(m, slot + 0xEu, rd32(m, frame + 2u));
            wr16(m, slot + 0xAu, rd16(m, frame + 6u));
            wr16(m, slot + 0xCu, rd16(m, frame + 8u));
            timer = rd16(m, frame);
            wr16(m, slot + 0x16u, timer);
            if ((int16_t)timer <= 0) {
                wr16(m, slot, 0);
                wr16(m, state + 0x5AEu, rd16(m, state + 0x5AEu) - 1u);
                continue;
            }
        }
        /* 0x1593BC: build the 18-byte draw command backwards. */
        x -= rd16(m, slot + 0xAu);
        y -= rd16(m, slot + 0xCu);
        r->d[2] = set_word(r->d[2], x);
        r->d[1] = set_word(r->d[1], y);
        uint16_t room = rd16(m, a5 + 0x1CF0u);
        if (room) {
            uint32_t end = rd32(m, a5 + 0x1D00u);
            wr16(m, end - 2u, 0);
            wr16(m, end - 4u, 0);
            wr16(m, end - 6u, 12);
            wr16(m, end - 8u, y);
            wr16(m, end - 10u, x);
            wr16(m, end - 12u, 0);
            wr16(m, end - 14u, 0);
            r->a[3] = end - 18u;
            wr32(m, r->a[3], rd32(m, slot + 0xEu));
            wr16(m, a5 + 0x1CF0u, room - 1u);
            wr32(m, a5 + 0x1D00u, r->a[3]);
        }
    }
    r->d[5] = set_word(r->d[5], 0);

    /* 0x1593FA: spawn the next effect pair when the delay reaches zero. */
    uint16_t delay = rd16(m, state + 0x5B0u) - 1u;
    wr16(m, state + 0x5B0u, delay);
    if (!delay) {
        r->a[2] = 0x1595E8u;
        int16_t index = (int16_t)rd16(m, state + 0x5A6u);
        r->d[1] = set_word(r->d[1], index);
        wr16(m, state + 0x5B0u, rd16(m, r->a[2] + (uint32_t)(2 * index)));
        push_long(m, r, 0x159416u);
        add_effect(m, r, 0);
        push_long(m, r, 0x15941Au);
        add_effect(m, r, 1);
    }
    push_long(m, r, 0x15941Eu);
    advance_y(m, r);

    /* 0x003AA6: tail-dispatch through the object's final handler slot. */
    r->a[0] = rd32(m, a4 + 0x18u);
    switch (r->a[0]) {
    case 0x159134u: return finish_effects(m, r);
    case 0x003AACu: return Ea_003AAC(m, r);
    case 0x003B96u: return Ea_003B96(m, r);
    default: return -1;
    }
}
