/* ROM 0x0F4EF6: when the console ring (A5-0x72AC, read index A5-0x7228,
 * write index A5-0x722A) is not empty, send the next byte as command
 * 0x200 | byte<<1 through 0x0F4C1C and advance the read index (wraps at
 * 0x80); D0 = 1 when a byte was sent, else 0. Same code as elvactr 0x0006E8. */
#include "bb_auto.h"

int Bb_0F4EF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = rd16(m, a5 - 0x7228u);       /* 0x0F4EF6 move.w -$7228(a5),d0 */
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | idx;

    if (idx == rd16(m, a5 - 0x722Au)) {         /* 0x0F4EFA cmp.w ; beq */
        r->d[0] = 0u;                           /* 0x0F4F2C moveq #0 */
        r->a[7] += 4u;
        return 0;
    }
    r->a[7] -= 2u;                              /* 0x0F4F00 move.w d0,-(a7) */
    wr16(m, r->a[7], idx);
    r->a[0] = a5 - 0x72ACu;                     /* 0x0F4F02 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)idx); /* 0x0F4F06 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(((uint16_t)d0 << 1) | 0x0200u); /* 0x0F4F0A ; 0x0F4F0C */
    r->d[0] = d0;
    r->a[7] -= 2u;                              /* 0x0F4F10 move.w d0,-(a7) */
    wr16(m, r->a[7], (uint16_t)d0);
    push_long(m, r, 0x000F4F16u);               /* 0x0F4F12 bsr.w 0x0F4C1C */
    Bb_0F4C1C(m, r);
    r->a[7] += 2u;                              /* 0x0F4F16 addq.l #2,a7 */
    idx = rd16(m, r->a[7]);                     /* 0x0F4F18 move.w (a7)+,d0 */
    r->a[7] += 2u;
    idx = (uint16_t)(idx + 1u);                 /* 0x0F4F1A */
    if (idx == 0x0080u)                         /* 0x0F4F1C ; bne */
        idx = 0u;                               /* 0x0F4F22 moveq #0 */
    wr16(m, a5 - 0x7228u, idx);                 /* 0x0F4F24 */
    r->d[0] = 1u;                               /* 0x0F4F28 moveq #1 */
    r->a[7] += 4u;                              /* 0x0F4F2E rts */
    return 0;
}
