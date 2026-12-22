/* ROM 0x02AD9E: Predict relative position at D0 frames with wrapping fixed-point arithmetic. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_02AD9E(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = r->d[0];                                                 /* 0x02AD9E move.l d0, d1 */
    r->d[1] = r->d[1] - 1u;                                            /* 0x02ADA0 subq.l #$1, d1 */
    r->d[1] = r->d[1] * rd32(m, r->a[3] + 0x40u);                      /* 0x02ADA2 muls.l $40(a3), d1 */
    r->d[1] = (uint32_t)(r->d[1] << 1);                                /* 0x02ADA8 asl.l #$1, d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[3] + 0x3Cu);                      /* 0x02ADAA add.l $3c(a3), d1 */
    r->d[1] = r->d[1] * r->d[0];                                       /* 0x02ADAE muls.l d0, d1 */
    r->d[1] = r->d[1] + rd32(m, r->a[3] + 8u);                         /* 0x02ADB2 add.l $8(a3), d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                       /* 0x02ADB6 swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - rd16(m, r->a[2] + 8u))); /* 0x02ADB8 sub.w $8(a2), d1 */
    r->d[0] = r->d[0] * rd32(m, r->a[3] + 0x34u);                      /* 0x02ADBC muls.l $34(a3), d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[3] + 4u);                         /* 0x02ADC2 add.l $4(a3), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ADC6 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[2] + 4u))); /* 0x02ADC8 sub.w $4(a2), d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x02ADCC btst.b #$0, $c(a2); 0x02ADD2 beq.b $2add6 */
        r->d[0] = set_word(r->d[0], (uint16_t)-(uint16_t)r->d[0]);     /* 0x02ADD4 neg.w d0 */
    }
    return rts(m, r);                                                  /* 0x02ADD6 rts */
}
