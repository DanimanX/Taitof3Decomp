/* ROM 0x066E94: clear playfield layer 1 tile/attr/scroll RAM (0x616000, 0x62A600, 0x628600, 0x624600) and A5 scroll regs. */
#include "pb_auto.h"

int Pb_066E94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t addr;
    uint16_t i;

    r->a[7] = save_sp;                              /* 0x066E94 movem.l d0-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);

    addr = 0x00616000u;                             /* 0x066E98..0x066EA6 */
    for (i = 0u; i <= 0x7FFu; i++) {
        wr32(m, addr, 0u);
        addr += 4u;
    }

    addr = 0x0062A600u;                             /* 0x066EAA..0x066EB6 */
    for (i = 0u; i <= 0xFFu; i++) {
        wr16(m, addr, 0u);
        addr += 2u;
    }

    for (i = 0u; i <= 0xFFu; i++) {                 /* 0x066EBA..0x066ED6 */
        wr16(m, 0x00628600u + (uint32_t)i * 2u, 0x0080u);
        wr16(m, 0x00624600u + (uint32_t)i * 2u, 0u);
    }

    wr16(m, a5 - 0x7EFAu, 0u);                      /* 0x066EDA move.w d2, -$7efa(a5) */
    wr16(m, a5 - 0x7EF6u, 0u);                      /* 0x066EDE move.w d2, -$7ef6(a5) */
    wr16(m, a5 - 0x7ED2u, 0u);                      /* 0x066EE2 move.w d2, -$7ed2(a5) */
    wr16(m, a5 - 0x7ECEu, 0u);                      /* 0x066EE6 move.w d2, -$7ece(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x066EEA movem.l (a7)+, d0-d2/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x066EEE rts */
    return 0;
}
