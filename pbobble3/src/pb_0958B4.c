/* ROM 0x0958B4: run the 60-frame mode-select intro animation loop, updating scroll/objects and yielding each frame via trap #5. */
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

int Pb_0958B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t cnt;
    int rc;

    switch (r->pc) {
    case 0x000958B4u:
        goto L_0958B4;
    case 0x000958BCu:
        goto L_0958BC;
    default:
        return -1;
    }

L_0958B4:
    wr16(m, a5 - 0x03F4u, 0x003Bu);                 /* 0x0958B4 move.w #$3b, -$3f4(a5) */
    r->pc = 0x000958BAu;                            /* 0x0958BA trap #$5 */
    return 0;

L_0958BC:
    push_long(m, r, 0x000958C0u);                   /* 0x0958BC bsr.w $9609a */
    if ((rc = sub_09609A(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000958C4u);                   /* 0x0958C0 bsr.w $95aa4 */
    if ((rc = Pb_095AA4(m, r)) < 0) {
        return rc;
    }
    r->d[0] = 1u;                                   /* 0x0958C4 moveq #$1, d0 */
    push_long(m, r, 0x000958CAu);                   /* 0x0958C6 bsr.w $959c6 */
    if ((rc = Pb_0959C6(m, r)) < 0) {
        return rc;
    }
    r->d[0] = 0u;                                   /* 0x0958CA moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x0090u);           /* 0x0958CC move.w #$90, d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);           /* 0x0958D0 move.w #$c0, d2 */
    push_long(m, r, 0x000958D8u);                   /* 0x0958D4 bsr.w $960ac */
    if ((rc = Pb_0960AC(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000958DCu);                   /* 0x0958D8 bsr.w $96154 */
    if ((rc = Pb_096154(m, r)) < 0) {
        return rc;
    }
    cnt = (int16_t)(rd16(m, a5 - 0x03F4u) - 1u);    /* 0x0958DC subq.w #$1, -$3f4(a5) */
    wr16(m, a5 - 0x03F4u, (uint16_t)cnt);
    if (cnt >= 0) {                                 /* 0x0958E0 bpl.b $958ba */
        r->pc = 0x000958BAu;                        /* 0x0958BA trap #$5 */
        return 0;
    }
    wr16(m, a5 + 0x305Cu, rd16(m, a5 + 0x3038u));   /* 0x0958E2 move.w $3038(a5), $305c(a5) */
    r->pc = 0x000958E8u;                            /* 0x0958E8 rts */
    return 0;
}
