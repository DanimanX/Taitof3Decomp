/* ROM 0x0C0282: walk along the platform and turn when the route is blocked. */
/* Fixed: 0x0C06D2 pushes movem.l d0-d5/a0-a1 on every call, not only in its branch. */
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

/* Shared floor probe at 0x0C0292–0x0C031C and 0x0C04DC–0x0C0566. */
static void probe_along_floor(const f3mem_t *m, f3regs_t *r,
                              uint32_t return_right, uint32_t return_left)
{
    uint32_t a6 = r->a[6];
    bool left = rd8(m, a6 + 0x62u) != 0u;                           /* 0x0C0292–0x0C0296, 0x0C04DC–0x0C04E0 */
    if (!(rd8(m, a6 + 1u) & (left ? 8u : 4u))) {                   /* 0x0C0298–0x0C029E, 0x0C02DE–0x0C02E4, 0x0C04E2–0x0C04E8, 0x0C0528–0x0C052E */
        uint16_t row = (uint16_t)((rd16(m, a6 + 10u) >> 3) - 1u);
        r->d[3] = set_word(r->d[3], row);                           /* 0x0C02A0–0x0C02A6, 0x0C02E6–0x0C02EC, 0x0C04EA–0x0C04F0, 0x0C0530–0x0C0536 */
        r->d[2] = 1u;                                               /* 0x0C02A8, 0x0C02EE, 0x0C04F2, 0x0C0538 */
        for (int i = 1; i >= 0; --i) {
            uint16_t col = (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u + (left ? -i : i));
            r->d[1] = set_word(r->d[1], col);                       /* 0x0C02AA–0x0C02B4, 0x0C02F0–0x0C02FA, 0x0C04F4–0x0C04FE, 0x0C053A–0x0C0544 */
            uint8_t tile = map_cell(m, r, col, row, left ? return_left : return_right); /* 0x0C02B6–0x0C02CA, 0x0C02FC–0x0C0310, 0x0C0500–0x0C0514, 0x0C0546–0x0C055A */
            r->d[1] = set_word(r->d[1], tile);
            if (!tile)                                             /* 0x0C02CE–0x0C02D0, 0x0C0314–0x0C0316, 0x0C0518–0x0C051A, 0x0C055E–0x0C0560 */
                return;
            r->d[2] = (uint16_t)(i - 1);                            /* 0x0C02D2, 0x0C0318, 0x0C051C, 0x0C0562 */
        }
    }
    wr8(m, a6 + 0x62u, left ? 0u : 1u);                             /* 0x0C02D6–0x0C02DC, 0x0C031C, 0x0C0520–0x0C0526, 0x0C0566 */
}
/* ROM 0x0C06D2: consume the map-width check and select state 2 in narrow spaces. */
static void check_width(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];
    /* 0x0C06D2 movem.l d0-d5/a0-a1,-(a7): unconditional entry frame */
    push_movem(m, r, 0x033Fu);
    if (rd8(m, a6 + 0x6Cu) & 8u) {                                 /* 0x0C06D6–0x0C06DC */
        clear_bits(m, a6 + 0x6Cu, 8u);                              /* 0x0C06E0 */
        unsigned width = 0;                                        /* 0x0C06E6 */
        int16_t col = (int16_t)((rd16(m, a6 + 6u) >> 3) - 2u);      /* 0x0C06E8–0x0C06EE */
        uint16_t row = (uint16_t)((rd16(m, a6 + 10u) >> 3) - 1u);   /* 0x0C06F2–0x0C06F8 */
        do {
            r->d[0] = set_word(r->d[0], row);
            if (map_cell(m, r, (uint16_t)col, row, 0x0C070Au))      /* 0x0C06F0–0x0C0714 */
                break;
            ++width;                                               /* 0x0C0718 */
        } while (++col <= 0x24);                                    /* 0x0C0716, 0x0C071A–0x0C0720 */
        col = (int16_t)((rd16(m, a6 + 6u) >> 3) - 2u);             /* 0x0C0722–0x0C0728 */
        do {
            r->d[0] = set_word(r->d[0], row);
            if (map_cell(m, r, (uint16_t)col, row, 0x0C0744u))      /* 0x0C072A–0x0C074E */
                break;
            ++width;                                               /* 0x0C0752 */
        } while (--col >= 0);                                       /* 0x0C0750, 0x0C0754–0x0C0758 */
        if (width < 5u)                                             /* 0x0C075A–0x0C075E */
            wr8(m, a6 + 0x63u, 2u);                                 /* 0x0C0760 */
    }
    r->d[0] = rd32(m, r->a[7]);                                     /* 0x0C0766 movem.l (a7)+,d0-d5/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;                                              /* 0x0C076A rts */
}

int Bb_0C0282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    push_long(m, r, 0x0C0286u);                                    /* 0x0C0282 */
    check_width(m, r);
    clear_bits(m, a6 + 0x6Cu, 1u);                                  /* 0x0C0286 */
    set_bits(m, a6 + 0x6Cu, 2u);                                    /* 0x0C028C */
    probe_along_floor(m, r, 0x0C02C6u, 0x0C030Cu);                  /* 0x0C0292–0x0C031C */
    r->a[7] += 4u;                                                  /* 0x0C0320 */
    return 0;
}
