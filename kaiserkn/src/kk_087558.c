/* ROM 0x087558: scale screen X offset around 0xA0 by A5+0x5694[D1.w], offset Y by A5-0x7ECC, and tail-call Kk_003E3C. */
#include "kk_auto.h"

int Kk_087558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint32_t scale_addr = a5 + 0x5694u + (uint32_t)((int32_t)(int16_t)r->d[1] * 2);
    int32_t prod;
    uint32_t d2l;

    d2w = (uint16_t)(d2w - 0x00A0u);                               /* 0x087558 subi.w #$a0,d2 */
    d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));                 /* 0x08755C sub.w -$7ec4(a5),d2 */
    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, scale_addr); /* 0x087560 muls.w $5694(a5,d1.w*2),d2 */
    d2l = (uint32_t)prod << 4;                                     /* 0x087566 asl.l #$4,d2 */
    d2l = (d2l >> 16) | (d2l << 16);                               /* 0x087568 swap d2 */
    r->d[2] = set_word(d2l, (uint16_t)(d2l + 0x00A0u));            /* 0x08756A addi.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu))); /* 0x08756E sub.w -$7ecc(a5),d3 */
    return Kk_003E3C(m, r);                                        /* 0x087572 jmp $3e3c.l */
}
