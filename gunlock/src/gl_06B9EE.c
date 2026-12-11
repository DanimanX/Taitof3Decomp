/* ROM 0x06B9EE: check the 4 slots at A4+0x140 (field +6 >= 0); if 0..1 active
 * or exactly 2 active at bits (0,2) or (1,3), set A5-0x5CE4 = 1; always D2 = 1. */
#include "gl_auto.h"

int Gl_06B9EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0, d1, a3;
    int16_t count;

    /* 0x06B9EE movem.l d0-d1/a3,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x06B9F2..0x06B9FA */
    a3 = r->a[4] + 0x140u;
    d0 = (r->d[0] & 0xFFFF0000u) | 3u;
    d1 = 0u;

    /* 0x06B9FC..0x06BA0E */
    for (int i = 0; i < 4; i++) {
        if ((int16_t)rd16(m, a3 + 6u) >= 0) {
            d1 += 0x00010000u;                      /* 0x06BA02 addi.l #$10000,d1 */
            d1 |= (1u << (d0 & 0x1Fu));             /* 0x06BA08 bset.b d0,d1 */
        }
        a3 += 0x30u;                                /* 0x06BA0A adda.w #$30,a3 */
        d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) - 1u) & 0xFFFFu);
    }

    /* 0x06BA12 swap d1 */
    d1 = (d1 >> 16) | (d1 << 16);
    count = (int16_t)(d1 & 0xFFFFu);
    if (count < 3) {                                /* 0x06BA14..0x06BA18 cmpi.w #3,d1 ; bge */
        if (count <= 1) {                           /* 0x06BA1A..0x06BA1E cmpi.w #1,d1 ; ble */
            wr16(m, r->a[5] - 0x5CE4u, 1u);         /* 0x06BA2E move.w #1,-$5ce4(a5) */
        } else {
            d1 = (d1 >> 16) | (d1 << 16);           /* 0x06BA20 swap d1 */
            if ((d1 & 0xFFFFu) == 0x000Au || (d1 & 0xFFFFu) == 0x0005u) {
                wr16(m, r->a[5] - 0x5CE4u, 1u);     /* 0x06BA2E move.w #1,-$5ce4(a5) */
            }
        }
    }

    /* 0x06BA34/0x06BA3C movem.l (a7)+,d0-d1/a3 ; moveq #1,d2 ; rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->d[2] = 1u;
    r->a[7] = sp + 4u;
    return 0;
}
