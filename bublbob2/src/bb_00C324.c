/* ROM 0x00C324: step 6 0x20-byte slots at A5-0x6F78: while timer +0x1D > 0,
 * decrement it, integrate 16.16 velocities (+0x14/+0x18 into +6/+0xA), and
 * add 0x404 to +0x10; otherwise clear byte +0. */
#include "bb_auto.h"

int Bb_00C324(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    uint32_t a0 = a5 - 0x6F78u;
    int i;

    wr32(m, sp - 12u, sv_d0);                  /* 0x00C324 movem.l d0-d1/a0,-(a7) */
    wr32(m, sp - 8u, sv_d1);
    wr32(m, sp - 4u, sv_a0);

    for (i = 5; i >= 0; i--) {                 /* 0x00C32C moveq #5,d0 ... dbra */
        uint8_t t = rd8(m, a0 + 0x1Du);        /* 0x00C32E tst.b $1d(a0) */

        if (t != 0u) {
            wr8(m, a0 + 0x1Du, (uint8_t)(t - 1u)); /* 0x00C334 */
            wr32(m, a0 + 0x06u, rd32(m, a0 + 0x06u) + rd32(m, a0 + 0x14u)); /* 0x00C338-0x00C33C */
            wr32(m, a0 + 0x0Au, rd32(m, a0 + 0x0Au) + rd32(m, a0 + 0x18u)); /* 0x00C340-0x00C344 */
            wr16(m, a0 + 0x10u, (uint16_t)(rd16(m, a0 + 0x10u) + 0x0404u)); /* 0x00C348 */
        } else {
            wr8(m, a0, 0u);                    /* 0x00C350 */
        }
        a0 += 0x20u;                           /* 0x00C354 */
    }

    r->d[0] = sv_d0;                           /* 0x00C35C movem.l (a7)+,d0-d1/a0 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                         /* 0x00C360 rts */
    return 0;
}
