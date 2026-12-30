/* ROM 0x003D04: emit 0x381 (channel a0[0]) and two 0x486 packets (a0[0],a0[1] and d2,a0[1]) via Pb_003C32. */
#include "pb_auto.h"

int Pb_003D04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;

    a2 = a5 - 0x1AD4u;                              /* 0x003D04 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0381u);                           /* 0x003D08 move.w #$381, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                         /* 0x003D0C move.b (a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003D12u);                     /* 0x003D0E bsr.w $3c32 */
    if (Pb_003C32(m, r) < 0) return -1;

    a2 = a5 - 0x1AD4u;                              /* 0x003D12 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0486u);                           /* 0x003D16 move.w #$486, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                         /* 0x003D1A move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                    /* 0x003D1C move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003D24u);                     /* 0x003D20 bsr.w $3c32 */
    if (Pb_003C32(m, r) < 0) return -1;

    a2 = a5 - 0x1AD4u;                              /* 0x003D24 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0486u);                           /* 0x003D28 move.w #$486, (a2)+ */
    a2 += 2u;
    wr8(m, a2, (uint8_t)r->d[2]);                   /* 0x003D2C move.b d2, (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                    /* 0x003D2E move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003D36u);                     /* 0x003D32 bsr.w $3c32 */
    if (Pb_003C32(m, r) < 0) return -1;

    r->a[7] += 4u;                                  /* 0x003D36 rts */
    return 0;
}
