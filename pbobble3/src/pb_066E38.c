/* ROM 0x066E38: clear playfield layer 0 tile/attr/scroll RAM (0x614000, 0x62A400, 0x628400, 0x624400) and A5 scroll regs. */
#include "pb_auto.h"

int Pb_066E38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t addr;
    uint16_t i;

    r->a[7] = save_sp;                              /* 0x066E38 movem.l d0-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);

    addr = 0x00614000u;                             /* 0x066E3C..0x066E4A */
    for (i = 0u; i <= 0x7FFu; i++) {
        wr32(m, addr, 0u);
        addr += 4u;
    }

    addr = 0x0062A400u;                             /* 0x066E4E..0x066E5A */
    for (i = 0u; i <= 0xFFu; i++) {
        wr16(m, addr, 0u);
        addr += 2u;
    }

    for (i = 0u; i <= 0xFFu; i++) {                 /* 0x066E5E..0x066E7A */
        wr16(m, 0x00628400u + (uint32_t)i * 2u, 0x0080u);
        wr16(m, 0x00624400u + (uint32_t)i * 2u, 0u);
    }

    wr16(m, a5 - 0x7F02u, 0u);                      /* 0x066E7E move.w d2, -$7f02(a5) */
    wr16(m, a5 - 0x7EFEu, 0u);                      /* 0x066E82 move.w d2, -$7efe(a5) */
    wr16(m, a5 - 0x7EDAu, 0u);                      /* 0x066E86 move.w d2, -$7eda(a5) */
    wr16(m, a5 - 0x7ED6u, 0u);                      /* 0x066E8A move.w d2, -$7ed6(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x066E8E movem.l (a7)+, d0-d2/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x066E92 rts */
    return 0;
}
