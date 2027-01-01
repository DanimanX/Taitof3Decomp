/* ROM 0x09D09E: task state drawing HUD icons and rotating banner highlight via 09D1EE table before advancing to 09D0DC. */
#include "pb_auto.h"

int Pb_09D09E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint16_t cnt;
    int16_t next_w;
    int rc;

    r->d[1] = 3u;                                   /* 0x09D09E moveq #$3, d1 */
    push_long(m, r, 0x0009D0A4u);                   /* 0x09D0A0 bsr.w $9d20c */
    if ((rc = Pb_09D20C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009D0A8u);                   /* 0x09D0A4 bsr.w $9d324 */
    if ((rc = Pb_09D324(m, r)) < 0) {
        return rc;
    }

    r->d[1] = set_word(r->d[1], 0x01A2u);           /* 0x09D0A8 move.w #$1a2, d1 */
    r->d[2] = set_word(r->d[2], 0x01A3u);           /* 0x09D0AC move.w #$1a3, d2 */
    r->a[0] = rd32(m, a4 + 0x1Cu);                  /* 0x09D0B0 movea.l $1c(a4), a0 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[0]));  /* 0x09D0B4 move.w (a0), d3 */
    push_long(m, r, 0x0009D0BAu);                   /* 0x09D0B6 bsr.w $9d29e */
    if ((rc = Pb_09D29E(m, r)) < 0) {
        return rc;
    }

    cnt = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);     /* 0x09D0BA subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x09D0BE bpl.b $9d096 */
        r->pc = 0x0009D096u;
        return 0;
    }

    r->a[0] = rd32(m, a4 + 0x1Cu);                  /* 0x09D0C0 movea.l $1c(a4), a0 */
    r->a[0] += 2u;                                  /* 0x09D0C4 addq.w #$2, a0 */
    wr32(m, a4 + 0x1Cu, r->a[0]);                   /* 0x09D0C6 move.l a0, $1c(a4) */
    next_w = (int16_t)rd16(m, r->a[0]);             /* 0x09D0CA tst.w (a0) */
    if (next_w >= 0) {                              /* 0x09D0CC bpl.b $9d090 */
        r->pc = 0x0009D090u;
        return 0;
    }

    wr16(m, a4 + 0x28u, 0x000Eu);                   /* 0x09D0CE move.w #$e, $28(a4) */
    wr32(m, a6, 0x0009D0DCu);                       /* 0x09D0D4 move.l #$9d0dc, (a6) */
    r->pc = 0x0009D0DAu;                            /* 0x09D0DA rts */
    return 0;
}
