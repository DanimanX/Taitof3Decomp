/* ROM 0x045204: initialize the HUD/timer sprite and three player-score label sprites. */
#include "bb_auto.h"

static void init_hud_spr(const f3mem_t *m, uint32_t a6, uint8_t flags,
                         uint16_t x, uint16_t y, uint16_t tile)
{
    wr8(m, a6, flags);
    wr16(m, a6 + 6u, x);
    wr16(m, a6 + 0x0Au, y);
    wr16(m, a6 + 4u, tile);
    wr8(m, a6 + 0x0Eu, 0u);
    wr16(m, a6 + 0x10u, 0u);
    wr16(m, a6 + 0x12u, 0xF800u);
}

int Bb_045204(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    init_hud_spr(m, a5 - 0x7158u, 0x80u, 0x00A0u, 0x006Fu, 0x10C6u);    /* 0x045204-0x04522A */
    init_hud_spr(m, a5 - 0x70D8u, 0x84u, 0x0008u, 0xFFFFu, 0x10C1u);    /* 0x045230-0x045256 */
    init_hud_spr(m, a5 - 0x70B8u, 0x84u, 0x00D8u, 0xFFFFu, 0x10C2u);    /* 0x04525C-0x045282 */
    r->a[6] = a5 - 0x7098u;                                              /* 0x045288 */
    init_hud_spr(m, r->a[6], 0x84u, 0x0070u, 0xFFFFu, 0x10C0u);         /* 0x04528C-0x0452AE */
    r->a[7] += 4u;                                                       /* 0x0452B4 rts */
    return 0;
}
