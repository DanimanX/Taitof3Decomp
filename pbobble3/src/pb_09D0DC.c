/* ROM 0x09D0DC: task state holding HUD/banner display for 15 frames, then triggering sound 0x32 and transitioning to 09D11C. */
#include "pb_auto.h"

int Pb_09D0DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t cnt;
    int rc;

    r->d[1] = 3u;                                   /* 0x09D0DC moveq #$3, d1 */
    push_long(m, r, 0x0009D0E2u);                   /* 0x09D0DE bsr.w $9d20c */
    if ((rc = Pb_09D20C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009D0E6u);                   /* 0x09D0E2 bsr.w $9d324 */
    if ((rc = Pb_09D324(m, r)) < 0) {
        return rc;
    }

    r->d[1] = set_word(r->d[1], 0x01A2u);           /* 0x09D0E6 move.w #$1a2, d1 */
    r->d[2] = set_word(r->d[2], 0x01A3u);           /* 0x09D0EA move.w #$1a3, d2 */
    r->d[3] = set_word(r->d[3], 1u);                /* 0x09D0EE move.w #$1, d3 */
    push_long(m, r, 0x0009D0F6u);                   /* 0x09D0F2 bsr.w $9d29e */
    if ((rc = Pb_09D29E(m, r)) < 0) {
        return rc;
    }

    cnt = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);     /* 0x09D0F6 subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x09D0FA bpl.b $9d0d4 */
        r->pc = 0x0009D0D4u;
        return 0;
    }

    wr8(m, a5 - 0x03EEu, 0xFFu);                    /* 0x09D0FC st.b -$3ee(a5) */
    push_word(m, r, 0x0032u);                       /* 0x09D100 move.w #$32, -(a7) */
    push_long(m, r, 0x0009D10Au);                   /* 0x09D104 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09D10A lea.l $2(a7), a7 */
    wr16(m, a4 + 0x28u, 0x003Bu);                   /* 0x09D10E move.w #$3b, $28(a4) */
    wr32(m, a6, 0x0009D11Cu);                       /* 0x09D114 move.l #$9d11c, (a6) */
    r->pc = 0x0009D11Au;                            /* 0x09D11A rts */
    return 0;
}
