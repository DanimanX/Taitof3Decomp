/* ROM 0x12DF4E: map the word at A5+0x34CE through the signed word table at
 * 0x12DF8C (word-indexed, scale 2, 9 entries) and push the result into the
 * sprite list -- forward from 0x626230 when A5-0x7EC2 is clear, backward from
 * 0x6263D0 when it is set.  D1 = 0, so exactly one word is written. */
#include "ea_auto.h"

int Ea_12DF4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;

    /* 0x12DF4E move.w $34ce(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x34CEu);
    /* 0x12DF52 move.w $12df8c(pc,d0.w),d0: base = the extension word,
     * word index, disp 0x38 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x12DF8Cu + ((int32_t)(int16_t)(uint16_t)d0) * 2);

    /* 0x12DF5A tst.w -$7ec2(a5) / bne */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        a0 = 0x626230u;                                /* 0x12DF62 lea $626230.l,a0 */
        d1 = (d1 & 0xFFFF0000u) | 0x0000u;             /* 0x12DF68 move.w #$0,d1 */
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);      /* 0x12DF6C move.w d0,d2 */
        do {
            wr16(m, a0, (uint16_t)d2);                 /* 0x12DF6E move.w d2,(a0)+ */
            a0 += 2u;
            d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu); /* 0x12DF70 dbra d1 */
        } while ((d1 & 0xFFFFu) != 0xFFFFu);
    } else {
        a0 = 0x6263D0u;                                /* 0x12DF78 lea $6263d0.l,a0 */
        d1 = (d1 & 0xFFFF0000u) | 0x0000u;             /* 0x12DF7E move.w #$0,d1 */
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);      /* 0x12DF82 move.w d0,d2 */
        do {
            a0 -= 2u;                                  /* 0x12DF84 move.w d2,-(a0) */
            wr16(m, a0, (uint16_t)d2);
            d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu); /* 0x12DF86 dbra d1 */
        } while ((d1 & 0xFFFFu) != 0xFFFFu);
    }

    /* 0x12DF8A rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
