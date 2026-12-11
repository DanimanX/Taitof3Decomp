/* ROM 0x095F12: clear the five 8-byte sprite/effect records at A4+0xA0..A4+0xBF
 * (D0-D2 zero, D3 = byte A4+0x38 moved into the high word), advancing A3 past
 * the block. */
#include "gl_auto.h"

int Gl_095F12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0xA0u;
    uint16_t dw;

    r->d[0] = 0u;                                       /* 0x095F16 moveq #$0,d0 */
    r->d[1] = 0u;                                       /* 0x095F18 moveq #$0,d1 */
    r->d[2] = 0u;                                       /* 0x095F1A moveq #$0,d2 */
    r->d[3] = 0u;                                       /* 0x095F1C moveq #$0,d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x095F1E move.b $38(a4),d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);        /* 0x095F22 swap d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0003u;        /* 0x095F24 move.w #$3,d4 */

    do {
        wr16(m, a3 + 0u, (uint16_t)r->d[0]);            /* 0x095F28 movem.w d0-d3,(a3) */
        wr16(m, a3 + 2u, (uint16_t)r->d[1]);
        wr16(m, a3 + 4u, (uint16_t)r->d[2]);
        wr16(m, a3 + 6u, (uint16_t)r->d[3]);
        a3 += 8u;                                       /* 0x095F2C lea $8(a3),a3 */
        dw = (uint16_t)((uint16_t)r->d[4] - 1u);        /* 0x095F30 dbra d4,$95f28 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | dw;
        if (dw == 0xFFFFu)
            break;
    } while (1);

    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x095F34 rts */
    return 0;
}
