/* ROM 0x04578A: entry of the second shadow state; if A4+0x70 is clear it
 * publishes the position +0x2AC/+0x2B0 from A4+8/+0xC (+0x2800/+0xE00),
 * otherwise it arms sub-state 0x0457D4 with the sub-state 0x045790 tail. */
#include "gl_auto.h"

int Gl_04578A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x70u) == 0u) {                                   /* 0x04578A tst.b $70(a4) ; 0x04578E bne */
        r->d[0] = rd32(m, a4 + 0x08u);                                /* 0x045790 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[0] += 0x00002800u;                                       /* 0x045796 addi.l #$2800,d0 */
        r->d[1] += 0x00000E00u;                                       /* 0x04579C addi.l #$e00,d1 */
        wr32(m, a4 + 0x02ACu, r->d[0]);                               /* 0x0457A2 movem.l d0-d1,$2ac(a4) */
        wr32(m, a4 + 0x02B0u, r->d[1]);
        r->a[7] += 4u;                                                /* 0x0457A8 rts */
        return 0;
    }

    /* 0x0457AA: arm the sub-state cycle (no capture reaches it yet). */
    wr32(m, a4 + 0x02A8u, 0x000457D4u);
    wr32(m, a4 + 0x02B8u, 0x000001F0u);
    wr32(m, a4 + 0x02BCu, 0x00000380u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd8(m, r->a[5] - 0x7F07u);     /* 0x0457C2 move.b -$7f07(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((r->d[0] & 0xFFu) & 0x07u);   /* 0x0457C6 andi.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(0u - (r->d[0] & 0xFFFFu));                    /* 0x0457CA neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 0x20u);                 /* 0x0457CC addi.w #$20,d0 */
    wr16(m, a4 + 0x02A2u, (uint16_t)r->d[0]);                          /* 0x0457D0 move.w d0,$2a2(a4) */
    return -1;                                                        /* falls into 0x0457D4 (0xADDR no capture reaches it yet, not counted) */
}
