/* ROM 0x09577C: 60-frame mode-select intro/fade-in loop; initializes countdown A5-0x3F4 to 0x3B, yields per frame via trap #$5, steps scroll/fade and draws mode icons, cursor, timer, and WAIT prompt. */
#include "pb_auto.h"

/* ROM 0x09609A: subtract 0x8000 from A5-0x640 and A5-0x638. */
static void sub_09609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0640u, rd32(m, a5 - 0x0640u) - 0x00008000u); /* 0x09609A subi.l #$8000, -$640(a5) */
    wr32(m, a5 - 0x0638u, rd32(m, a5 - 0x0638u) - 0x00008000u); /* 0x0960A2 subi.l #$8000, -$638(a5) */
    r->a[7] += 4u;                                              /* 0x0960AA rts */
}

int Pb_09577C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cnt;
    int rc;

    switch (r->pc) {
    case 0x0009577Cu: goto L_09577C;
    case 0x00095784u: goto L_095784;
    default: return -1;
    }

L_09577C:
    wr16(m, a5 - 0x03F4u, 0x003Bu);                 /* 0x09577C move.w #$3b, -$3f4(a5) */

L_095782:
    r->pc = 0x00095782u;                            /* 0x095782 trap #$5 */
    return 0;

L_095784:
    push_long(m, r, 0x00095788u);                   /* 0x095784 bsr.w $9609a */
    sub_09609A(m, r);

    push_long(m, r, 0x0009578Cu);                   /* 0x095788 bsr.w $95ae8 */
    if ((rc = Pb_095AE8(m, r)) < 0) return rc;

    r->d[0] = 1u;                                   /* 0x09578C moveq #$1, d0 */
    push_long(m, r, 0x00095792u);                   /* 0x09578E bsr.w $959ce */
    if ((rc = Pb_0959CE(m, r)) < 0) return rc;

    r->d[0] = 0u;                                   /* 0x095792 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x0090u);           /* 0x095794 move.w #$90, d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);           /* 0x095798 move.w #$c0, d2 */
    push_long(m, r, 0x000957A0u);                   /* 0x09579C bsr.w $960ac */
    if ((rc = Pb_0960AC(m, r)) < 0) return rc;

    push_long(m, r, 0x000957A4u);                   /* 0x0957A0 bsr.w $96154 */
    if ((rc = Pb_096154(m, r)) < 0) return rc;

    cnt = (int16_t)(rd16(m, a5 - 0x03F4u) - 1u);    /* 0x0957A4 subq.w #$1, -$3f4(a5) */
    wr16(m, a5 - 0x03F4u, (uint16_t)cnt);
    if (cnt >= 0) {                                 /* 0x0957A8 bpl.b $95782 */
        goto L_095782;
    }

    r->pc = 0x000957AAu;                            /* 0x0957AA rts */
    return 0;
}
