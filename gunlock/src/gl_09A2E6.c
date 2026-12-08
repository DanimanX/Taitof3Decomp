/* ROM 0x09A2E6: count how many of the four 0x50-byte blocks at A4+0xC0 .. A4+0x1F0
 * have the word at their offset 0 equal to 1 (result in D0). */
#include "gl_auto.h"

int Gl_09A2E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3;
    uint32_t d0 = 0u;
    int32_t d7;
    int i;

    a3 = a4 + 0x00C0u;                             /* 0x09A2E6 lea.l $c0(a4),a3 */
    r->d[0] = 0u;                                  /* 0x09A2EA moveq #$0,d0 */
    d7 = 3;                                        /* 0x09A2EC move.w #$3,d7 */

    for (i = 0; i < 4; i++) {                      /* 0x09A2F0 .. 0x09A2FC */
        if (rd16(m, a3) == 1u)                     /* 0x09A2F0 cmpi.w #$1,(a3) */
            d0++;                                  /* 0x09A2F6 addq.w #$1,d0 (bne 0x09A2F8) */
        a3 += 0x0050u;                             /* 0x09A2F8 lea.l $50(a3),a3 */
        d7--;                                      /* 0x09A2FC dbra d7 (word decrement) */
    }

    r->d[0] = d0;                                  /* 0x09A300 tst.w d0 (flags only) */
    r->d[7] = (uint32_t)((uint16_t)d7);            /* dbra leaves 0xFFFF in the low word */
    r->a[3] = a3;
    r->a[7] = r->a[7] + 4u;                        /* 0x09A302 rts */
    return 0;
}
