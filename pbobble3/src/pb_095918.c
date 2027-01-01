/* ROM 0x095918: run 32-frame mode-select intro/transition loop updating scroll and sprite layers, yielding each frame via trap #5. */
#include "pb_auto.h"

/* ROM 0x09609A: decrement the two 16.16 scroll/position values at A5-0x640 and A5-0x638 by 0x8000. */
static int sub_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x00008000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x00008000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                               /* 0x0960AA rts */
    return 0;
}

int Pb_095918(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cnt;
    int rc;

    switch (r->pc) {
    case 0x00095918u:
        goto L_095918;
    case 0x00095920u:
        goto L_095920;
    default:
        return -1;
    }

L_095918:
    wr16(m, a5 - 0x03F4u, 0x001Fu);                 /* 0x095918 move.w #$1f, -$3f4(a5) */
    r->pc = 0x0009591Eu;                            /* 0x09591E trap #$5 */
    return 0;

L_095920:
    push_long(m, r, 0x00095924u);                   /* 0x095920 bsr.w $9609a */
    if ((rc = sub_09609A(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00095928u);                   /* 0x095924 bsr.w $95aa4 */
    if ((rc = Pb_095AA4(m, r)) < 0) {
        return rc;
    }
    r->d[0] = 1u;                                   /* 0x095928 moveq #$1, d0 */
    push_long(m, r, 0x0009592Eu);                   /* 0x09592A bsr.w $959c6 */
    if ((rc = Pb_0959C6(m, r)) < 0) {
        return rc;
    }
    r->d[0] = 0u;                                   /* 0x09592E moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x0090u);           /* 0x095930 move.w #$90, d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);           /* 0x095934 move.w #$c0, d2 */
    push_long(m, r, 0x0009593Cu);                   /* 0x095938 bsr.w $960ac */
    if ((rc = Pb_0960AC(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00095940u);                   /* 0x09593C bsr.w $96154 */
    if ((rc = Pb_096154(m, r)) < 0) {
        return rc;
    }
    cnt = (int16_t)(rd16(m, a5 - 0x03F4u) - 1u);    /* 0x095940 subq.w #$1, -$3f4(a5) */
    wr16(m, a5 - 0x03F4u, (uint16_t)cnt);
    if (cnt >= 0) {                                 /* 0x095944 bpl.b $9591e */
        r->pc = 0x0009591Eu;                        /* 0x09591E trap #$5 */
        return 0;
    }
    r->pc = 0x00095946u;                            /* 0x095946 rts */
    return 0;
}
