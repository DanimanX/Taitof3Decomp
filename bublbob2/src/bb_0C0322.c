/* ROM 0x0C0322: time the pursuit and return to walking after it expires. */
#include "bb_auto.h"

#include <stdbool.h>

static void set_bits(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    wr8(m, addr, rd8(m, addr) | mask);
}

static void clear_bits(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    wr8(m, addr, rd8(m, addr) & (uint8_t)~mask);
}

/* ROM 0x002160: return map[row * 36 + col] in the caller's stack word. */
static uint8_t map_cell(const f3mem_t *m, f3regs_t *r, uint16_t col,
                        uint16_t row, uint32_t ret)
{
    uint32_t sp = r->a[7], map = r->a[5] - 0xAD8u;
    push_word(m, r, col);
    push_word(m, r, row);
    push_word(m, r, 0u);
    push_long(m, r, map);
    push_long(m, r, ret);
    push_long(m, r, r->a[0]);                                       /* 0x002160 */
    push_long(m, r, r->d[0]);
    uint16_t offset = (uint16_t)(rd16(m, r->a[7] + 0x12u) * 36u +
                                 rd16(m, r->a[7] + 0x14u));          /* 0x002168–0x002170 */
    uint8_t cell = rd8(m, rd32(m, r->a[7] + 0x0Cu) +
                           (uint32_t)(int32_t)(int16_t)offset);      /* 0x002164, 0x002174–0x002178 */
    wr16(m, r->a[7] + 0x10u, cell);                                 /* 0x00217C */
    r->a[7] = sp;                                                   /* 0x002180–0x002184 and argument cleanup */
    return cell;
}

static bool turn_at_wall(const f3mem_t *m, uint32_t a6)
{
    bool left = rd8(m, a6 + 0x62u) != 0u;                           /* 0x0C0376–0x0C037A, 0x0C03BC–0x0C03C0 */
    if (!(rd8(m, a6 + 1u) & (left ? 8u : 4u)))                     /* 0x0C037C–0x0C0382, 0x0C0390–0x0C0396, 0x0C03C2–0x0C03C8, 0x0C03D6–0x0C03DC */
        return false;
    wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) + 1u));        /* 0x0C0384, 0x0C0398, 0x0C03CA, 0x0C03DE */
    wr8(m, a6 + 0x62u, left ? 0u : 1u);                             /* 0x0C0388–0x0C038E, 0x0C039C, 0x0C03CE–0x0C03D4, 0x0C03E2–0x0C03E6 */
    return true;
}
/* ROM 0x0C0376: handle repeated turns while at or above the target height. */
static void track_turns(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    turn_at_wall(m, a6);                                           /* 0x0C0376–0x0C039C */
    if ((int8_t)rd8(m, a6 + 0x65u) > 5) {                          /* 0x0C03A0–0x0C03A6 */
        uint8_t timer = (uint8_t)(rd8(m, a6 + 0x6Du) - 1u);
        wr8(m, a6 + 0x6Du, timer);                                  /* 0x0C03A8 */
        if (timer & 0x80u) {                                       /* 0x0C03AC */
            set_bits(m, a6 + 0x6Cu, 4u);                             /* 0x0C03AE */
            wr8(m, a6 + 0x6Du, 0x7Fu);                              /* 0x0C03B4 */
        }
    }
    r->a[7] += 4u;                                                  /* 0x0C03BA */
}
/* ROM 0x0C03BC: look for a route upward after checking for a wall turn. */
static void seek_above(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    bool inspect_turns = turn_at_wall(m, a6);                       /* 0x0C03BC–0x0C03E6 */
    uint16_t y = rd16(m, a6 + 10u);
    if (!inspect_turns && (int16_t)y > 0x38) {                      /* 0x0C03E8–0x0C03EE */
        uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u);
        r->d[1] = set_word(r->d[1], col);                           /* 0x0C03F2–0x0C03F8 */
        r->d[2] = set_word(r->d[2], 4u);                             /* 0x0C03FA */
        for (int i = 4; i >= 0; --i) {
            uint16_t row = (uint16_t)((y >> 3) - 2u - i);
            r->d[0] = set_word(r->d[0], row);                        /* 0x0C03FE–0x0C040A */
            uint8_t tile = map_cell(m, r, col, row, 0x0C041Au);      /* 0x0C040C–0x0C041E */
            r->d[0] = set_word(r->d[0], tile);
            if (tile == 0u) {                                      /* 0x0C0422–0x0C0424 */
                uint8_t timer = (uint8_t)(rd8(m, a6 + 0x6Du) - 1u);
                wr8(m, a6 + 0x6Du, timer);                          /* 0x0C042E */
                if (timer & 0x80u) {                               /* 0x0C0432 */
                    set_bits(m, a6 + 0x6Cu, 4u);                     /* 0x0C0434 */
                    wr8(m, a6 + 0x6Du, 0x7Fu);                      /* 0x0C043A–0x0C0440 */
                } else {
                    inspect_turns = true;
                }
                break;
            }
            r->d[2] = set_word(r->d[2], (uint16_t)(i - 1));          /* 0x0C0426–0x0C042A */
        }
    }
    if (inspect_turns && (int8_t)rd8(m, a6 + 0x65u) > 5) {          /* 0x0C0442–0x0C0448 */
        set_bits(m, a6 + 0x6Cu, 4u);                                 /* 0x0C044A */
        wr8(m, a6 + 0x6Du, 0x7Fu);                                  /* 0x0C0450 */
    }
    r->a[7] += 4u;                                                  /* 0x0C0456 */
}
/* ROM 0x0C034E: reset the turn counter on height changes and choose a target-height handler. */
static void track_target_height(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->a[0] = rd32(m, a6 + 0x7Cu);                                 /* 0x0C034E */
    uint16_t y = rd16(m, a6 + 10u);
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x66u));               /* 0x0C0352 */
    if ((uint16_t)r->d[1] != y)                                    /* 0x0C0356–0x0C035A */
        wr8(m, a6 + 0x65u, 0u);                                     /* 0x0C035C */
    r->d[1] = set_word(r->d[1], y);                                 /* 0x0C0360 */
    if (y > rd16(m, r->a[0] + 10u)) {                              /* 0x0C0364–0x0C0368 */
        push_long(m, r, 0x0C0374u);                                 /* 0x0C0370 */
        seek_above(m, r);
    } else {
        push_long(m, r, 0x0C036Eu);                                 /* 0x0C036A */
        track_turns(m, r);
    }
    r->a[7] += 4u;                                                  /* 0x0C036E, 0x0C0374 */
}

int Bb_0C0322(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    set_bits(m, a6 + 0x6Cu, 2u);                                    /* 0x0C0322 */
    clear_bits(m, a6 + 0x6Cu, 1u);                                  /* 0x0C0328 */
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);
    wr16(m, a6 + 0x60u, timer);                                     /* 0x0C032E */
    if (timer & 0x8000u) {                                          /* 0x0C0332 */
        wr16(m, a6 + 0x60u, 0xF0u);                                 /* 0x0C0334 */
        wr8(m, a6 + 0x63u, 0u);                                     /* 0x0C033A */
        set_bits(m, a6 + 0x6Cu, 8u);                                 /* 0x0C0340 */
    } else {
        push_long(m, r, 0x0C034Cu);                                 /* 0x0C0348 */
        track_target_height(m, r);
    }
    r->a[7] += 4u;                                                  /* 0x0C0346, 0x0C034C */
    return 0;
}
