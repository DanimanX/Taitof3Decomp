/* ROM 0x0907E4: draw 20 horizontal RLE tile strips at 0x613000..0x61304C via Pb_0053A0. */
#include "pb_auto.h"

static int draw_strip(const f3mem_t *m, f3regs_t *r, uint32_t dst, uint32_t tile, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0u);                            /* clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* move.w #$24, -(a7) */
    push_long(m, r, dst);                           /* pea.l dst.l */
    push_long(m, r, tile);                          /* move.l #tile, -(a7) */
    push_long(m, r, ret_pc);                        /* jsr $53a0.l */
    rc = Pb_0053A0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* lea.l $10(a7), a7 */
    return 0;
}

int Pb_0907E4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t base_addrs[20] = {
        0x0907E4u, 0x090804u, 0x090824u, 0x090844u, 0x090864u,
        0x090884u, 0x0908A4u, 0x0908C4u, 0x0908E4u, 0x090904u,
        0x090924u, 0x090944u, 0x090964u, 0x090984u, 0x0909A4u,
        0x0909C4u, 0x0909E4u, 0x090A04u, 0x090A24u, 0x090A44u,
    };
    /* Strip 0:  0x0907E4..0x090800   Strip 1:  0x090804..0x090820
     * Strip 2:  0x090824..0x090840   Strip 3:  0x090844..0x090860
     * Strip 4:  0x090864..0x090880   Strip 5:  0x090884..0x0908A0
     * Strip 6:  0x0908A4..0x0908C0   Strip 7:  0x0908C4..0x0908E0
     * Strip 8:  0x0908E4..0x090900   Strip 9:  0x090904..0x090920
     * Strip 10: 0x090924..0x090940   Strip 11: 0x090944..0x090960
     * Strip 12: 0x090964..0x090980   Strip 13: 0x090984..0x0909A0
     * Strip 14: 0x0909A4..0x0909C0   Strip 15: 0x0909C4..0x0909E0
     * Strip 16: 0x0909E4..0x090A00   Strip 17: 0x090A04..0x090A20
     * Strip 18: 0x090A24..0x090A40   Strip 19: 0x090A44..0x090A60 */
    uint32_t i;

    for (i = 0u; i < 20u; i++) {
        uint32_t ret_pc = base_addrs[i] + 0x1Cu;
        int rc = draw_strip(m, r, 0x00613000u + i * 4u, 0x000242A8u + i * 8u, ret_pc);
        if (rc < 0) {
            return rc;
        }
    }

    r->a[7] += 4u;                                  /* 0x090A64 rts */
    return 0;
}
