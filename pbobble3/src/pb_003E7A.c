/* ROM 0x003E7A: look up cached FM note byte at A5-0x4A1 + (((*(A0)-1)<<3) + *(A0+2)) and, if nonzero, clear it and emit a 0x058F packet to C00480 ring. */
#include "pb_auto.h"

int Pb_003E7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0, a2;
    uint8_t v;

    d0 = rd8(m, a0);                              /* 0x003E7A-0x003E7C moveq #$0, d0 ; move.b (a0), d0 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));       /* 0x003E7E subi.w #$1, d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x003E82 asl.w #$3, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)); /* 0x003E84 add.b $2(a0), d0 */

    /* 0x003E88 lea.l $fb5f(a5, d0.w), a2 */
    a2 = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    v = rd8(m, a2);                               /* 0x003E8E move.b (a2), d0 */
    d0 = (d0 & 0xFFFFFF00u) | v;
    r->d[0] = d0;
    r->a[2] = a2;

    if (v != 0u) {                                /* 0x003E90 beq.b $3ea8 */
        wr8(m, a2, 0u);                           /* 0x003E92 clr.b (a2) */
        a2 = a5 - 0x1AD4u;                        /* 0x003E94 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x058Fu);                     /* 0x003E98 move.w #$58f, (a2)+ */
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));                   /* 0x003E9C move.b (a0), (a2)+ */
        a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 2u));              /* 0x003E9E move.b $2(a0), (a2)+ */
        a2 += 1u;
        wr8(m, a2, v);                            /* 0x003EA2 move.b d0, (a2)+ */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x003EA8u);               /* 0x003EA4 bsr.w $3c32 */
        if (Pb_003C32(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 4u;                                /* 0x003EA8 rts */
    return 0;
}
