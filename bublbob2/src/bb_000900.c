/* ROM 0x000900: clear 32 x 32-byte blocks at A0 (1024 bytes) and two words per
 * 0x100-byte row in line/playfield attribute RAM starting at 0x61C000. */
#include "bb_auto.h"

int Bb_000900(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x0061C000u;                  /* 0x000900 lea.l $61c000.l,a1 */
    uint16_t d0 = 0x1Fu;                        /* 0x000906 move.w #$1f,d0 */
    int i;

    r->d[1] = 0u;                               /* 0x00090A moveq #0,d1 */
    for (;;) {
        for (i = 0; i < 8; i++) {               /* 0x00090C..0x00091A move.l d1,(a0)+ x8 */
            wr32(m, a0, 0u);
            a0 += 4u;
        }
        wr16(m, a1, 0u);                        /* 0x00091C move.w #0,(a1) */
        wr16(m, a1 + 0x80u, 0u);                /* 0x000920 move.w #0,$80(a1) */
        a1 += 0x100u;                           /* 0x000926 adda.w #$100,a1 */
        if (d0-- == 0u)                         /* 0x00092A dbra d0,$90c */
            break;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x00092E rts */
    return 0;
}
