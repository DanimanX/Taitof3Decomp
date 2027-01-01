/* ROM 0x09D062: draw player HUD icons, tiles, and banner, then decrement $28(a4) and advance (a6) to 09D09E when negative. */
#include "pb_auto.h"

int Pb_09D062(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;
    int rc;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30F8u)); /* 0x09D062 move.w $30f8(a5), d0 */
    r->d[1] = 0u;                                   /* 0x09D066 moveq #$0, d1 */
    r->d[1] |= 1u << (r->d[0] & 31u);               /* 0x09D068 bset.b d0, d1 */
    push_long(m, r, 0x0009D06Eu);                   /* 0x09D06A bsr.w $9d20c */
    if ((rc = Pb_09D20C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009D072u);                   /* 0x09D06E bsr.w $9d324 */
    if ((rc = Pb_09D324(m, r)) < 0) {
        return rc;
    }
    r->d[1] = set_word(r->d[1], 0x01A2u);           /* 0x09D072 move.w #$1a2, d1 */
    r->d[2] = set_word(r->d[2], 0x01A2u);           /* 0x09D076 move.w #$1a2, d2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);           /* 0x09D07A move.w #$ffff, d3 */
    push_long(m, r, 0x0009D082u);                   /* 0x09D07E bsr.w $9d29e */
    if ((rc = Pb_09D29E(m, r)) < 0) {
        return rc;
    }

    cnt = (uint16_t)(rd16(m, r->a[4] + 0x28u) - 1u); /* 0x09D082 subq.w #$1, $28(a4) */
    wr16(m, r->a[4] + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x09D086 bpl.b $9d05a */
        wr32(m, r->a[6], 0x0009D062u);              /* re-arm 09D05A..09D060 (separate row, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, r->a[4] + 0x1Cu, 0x0009D1EEu);          /* 0x09D088 move.l #$9d1ee, $1c(a4) */
    wr16(m, r->a[4] + 0x28u, 0x0005u);              /* 0x09D090 move.w #$5, $28(a4) */
    wr32(m, r->a[6], 0x0009D09Eu);                  /* 0x09D096 move.l #$9d09e, (a6) */
    r->a[7] += 4u;                                  /* 0x09D09C rts */
    return 0;
}
