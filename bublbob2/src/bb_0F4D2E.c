/* ROM 0x0F4D2E: debug-console command: send the byte at SP+4 with the 0xC0
 * opcode bits set through the 0x0F4F8A ring, then the 0xFF terminator. */
#include "bb_auto.h"

int Bb_0F4D2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = sp - 4u, a7;

    wr32(m, a6, r->a[6]);                      /* 0x0F4D2E link.w a6,#0 */
    r->a[6] = a6;
    r->a[7] = a6;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a6 + 8u); /* 0x0F4D32 move.b 8(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] & 0xFFu) | 0xC0u); /* 0x0F4D36 ori.b #$c0 */
    r->a[7] -= 2u;                             /* 0x0F4D3A move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)r->d[0]);
    push_long(m, r, 0x000F4D40u);              /* 0x0F4D3C bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4D40 addq.l #2,a7 */
    r->a[7] -= 2u;                             /* 0x0F4D42 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4D4Au);              /* 0x0F4D46 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4D4A addq.l #2,a7 */
    a7 = r->a[6];                              /* 0x0F4D4C unlk a6 */
    r->a[6] = rd32(m, a7);
    r->a[7] = a7 + 4u;
    r->a[7] += 4u;                             /* 0x0F4D4E rts */
    return 0;
}
