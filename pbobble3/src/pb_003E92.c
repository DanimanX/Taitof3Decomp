/* ROM 0x003E92: clear cached FM note byte at (A2) and emit a 0x058F packet using (A0), 2(A0), and D0.b to C00480 ring. */
#include "pb_auto.h"

int Pb_003E92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];

    wr8(m, a2, 0u);                               /* 0x003E92 clr.b (a2) */
    a2 = a5 - 0x1AD4u;                            /* 0x003E94 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x058Fu);                         /* 0x003E98 move.w #$58f, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003E9C move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                  /* 0x003E9E move.b $2(a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, (uint8_t)r->d[0]);                 /* 0x003EA2 move.b d0, (a2)+ */
    a2 += 1u;
    r->a[2] = a2;

    push_long(m, r, 0x003EA8u);                   /* 0x003EA4 bsr.w $3c32 */
    if (Pb_003C32(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                /* 0x003EA8 rts */
    return 0;
}
