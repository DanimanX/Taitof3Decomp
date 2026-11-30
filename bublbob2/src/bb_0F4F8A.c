/* ROM 0x0F4F8A: append the byte at SP+4 to the 128-byte console ring at
 * A5-0x72AC (write index A5-0x722A, read index A5-0x7228); D0 = 1 when
 * stored, 0 when the ring is full. Same code as elvactr 0x00077C. */
#include "bb_auto.h"

int Bb_0F4F8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x72ACu;                 /* 0x0F4F8A */
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x722Au); /* 0x0F4F8E move.w */

    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0, rd8(m, r->a[7] + 4u)); /* 0x0F4F92 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u); /* 0x0F4F98 addq.w #1 */
    if ((uint16_t)d0 == 0x0080u)                /* 0x0F4F9A cmpi.w #$80 ; bne */
        d0 = 0u;                                /* 0x0F4FA0 moveq #0 */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7228u)) { /* 0x0F4FA2 cmp.w ; bne */
        d0 = 0u;                                /* 0x0F4FA8 */
    } else {
        wr16(m, a5 - 0x722Au, (uint16_t)d0);    /* 0x0F4FAC */
        d0 = 1u;                                /* 0x0F4FB0 */
    }
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0F4FB2 rts */
    return 0;
}
