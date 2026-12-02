/* ROM 0x00E93C: copy 12 active-slot bits (2 bytes x 6 bits) from A5+0x27E
 * into bit 2 ({5:1}) of the 12 sprite slots at A5-0x34B8 (0x20 bytes apart). */
#include "bb_auto.h"

int Bb_00E93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x027Eu;                /* 0x00E93C lea $27e(a5),a0 */
    uint32_t a1 = a5 - 0x34B8u;                /* 0x00E940 lea -$34b8(a5),a1 */
    uint32_t d0 = r->d[0], d2 = r->d[2];
    int i, j;

    for (i = 0; i < 2; i++) {                  /* 0x00E944 moveq #1,d1 */
        uint8_t b = rd8(m, a0++);              /* 0x00E948 move.b (a0)+,d0 */

        for (j = 0; j < 6; j++) {              /* 0x00E946 moveq #5,d3 */
            uint8_t c = b & 1u;                /* 0x00E94A ror.b #1,d0 */
            uint8_t d2b = c ? 0xFFu : 0x00u;   /* 0x00E94C scs.b d2 */

            b = (uint8_t)((b >> 1) | (c << 7));
            d0 = (d0 & 0xFFFFFF00u) | b;
            d2 = (d2 & 0xFFFFFF00u) | d2b;
            wr8(m, a1, (uint8_t)((rd8(m, a1) & ~0x04u) | ((d2b & 1u) << 2))); /* 0x00E94E bfins d2,(a1){5:1} */
            a1 += 0x20u;                       /* 0x00E952 lea $20(a1),a1 */
        }
    }
    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;                     /* 0x00E95A dbra d1 */
    r->d[2] = d2;
    r->d[3] = 0x0000FFFFu;                     /* 0x00E956 dbra d3 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x00E95E rts */
    return 0;
}
