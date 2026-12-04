/* ROM 0x0F4E4E: debug-console command 0xE2: queue 0xE2, the byte at SP+4 and
 * 0xFF through the 0x0F4F8A ring, then pump 0x0F4EF6 until the ring is empty. */
#include "bb_auto.h"

int Bb_0F4E4E(const f3mem_t *m, f3regs_t *r)
{
    uint8_t arg = rd8(m, r->a[7] + 4u);

    r->a[7] -= 2u;                             /* 0x0F4E4E move.b #$e2,-(a7) */
    wr8(m, r->a[7], 0xE2u);
    push_long(m, r, 0x000F4E56u);              /* 0x0F4E52 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E56 addq.l #2,a7 */
    r->a[7] -= 2u;                             /* 0x0F4E58 move.b 4(a7),-(a7) */
    wr8(m, r->a[7], arg);
    push_long(m, r, 0x000F4E60u);              /* 0x0F4E5C bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E60 addq.l #2,a7 */
    r->a[7] -= 2u;                             /* 0x0F4E62 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4E6Au);              /* 0x0F4E66 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E6A addq.l #2,a7 */
    for (;;) {                                 /* 0x0F4E6C bsr.w 0x0F4EF6 */
        push_long(m, r, 0x000F4E70u);
        Bb_0F4EF6(m, r);
        if (r->d[0] != 0u)                     /* 0x0F4E70 tst.l d0 ; beq */
            break;
    }
    r->a[7] += 4u;                             /* 0x0F4E74 rts */
    return 0;
}
