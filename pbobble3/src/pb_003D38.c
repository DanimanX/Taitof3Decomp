/* ROM 0x003D38: record channel byte and emit 0x381, 0x486, and 0x488 packets from A0[0..2] via Pb_003C32. */
#include "pb_auto.h"

int Pb_003D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint8_t b0 = rd8(m, a0);                        /* 0x003D38..0x003D3A moveq #0,d0 ; move.b (a0),d0 */
    uint16_t idx = (uint16_t)(b0 & 0x7Fu);          /* 0x003D3C andi.w #$7f, d0 */
    int rc;

    a2 = a5 - 0x1B54u;                              /* 0x003D40 lea.l -$1b54(a5), a2 */
    wr8(m, a2 + (uint32_t)idx, b0);                 /* 0x003D44 move.b (a0), (a2, d0.w) */

    a2 = a5 - 0x1AD4u;                              /* 0x003D48 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0381u);                           /* 0x003D4C move.w #$381, (a2)+ */
    a2 += 2u;
    wr8(m, a2, b0);                                 /* 0x003D50 move.b (a0), (a2)+ */
    a2 += 1u;
    r->d[0] = (uint32_t)idx;
    r->a[2] = a2;
    push_long(m, r, 0x00003D56u);                   /* 0x003D52 bsr.w $3c32 */
    if ((rc = Pb_003C32(m, r)) < 0) return rc;

    a2 = a5 - 0x1AD4u;                              /* 0x003D56 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0486u);                           /* 0x003D5A move.w #$486, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                         /* 0x003D5E move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                    /* 0x003D60 move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x00003D68u);                   /* 0x003D64 bsr.w $3c32 */
    if ((rc = Pb_003C32(m, r)) < 0) return rc;

    a2 = a5 - 0x1AD4u;                              /* 0x003D68 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0488u);                           /* 0x003D6C move.w #$488, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                         /* 0x003D70 move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                    /* 0x003D72 move.b $2(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x00003D7Au);                   /* 0x003D76 bsr.w $3c32 */
    if ((rc = Pb_003C32(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x003D7A rts */
    return 0;
}
