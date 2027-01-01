/* ROM 0x093C20: decrement object timer $2A(A4); when expired, spawn 8 sprites via Pb_09381E, reset timer to 0x293, and transition to state 0x00093C64. */
#include "pb_auto.h"

int Pb_093C20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer;
    int rc;

    timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u);     /* 0x093C20 subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093C24 bpl.b $93c18 */
        /* tail at 0x00093C18..0x00093C1E belongs to Pb_093B78 (not counted) */
        wr32(m, r->a[6], 0x00093C20u);
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = 0x000941E8u;                          /* 0x093C26 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093C2A move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093C2E move.w #$b0, d1 */
    r->d[4] = 1u;                                   /* 0x093C32 moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093C34 move.w #$1b0, d5 */
    r->d[6] = 1u;                                   /* 0x093C38 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0u);                /* 0x093C3A move.w #$0, d7 */
    wr16(m, a4 + 0x28u, 0x0007u);                   /* 0x093C3E move.w #$7, $28(a4) */
    wr32(m, a4 + 0x18u, 0xFFFF0000u);               /* 0x093C44 move.l #$ffff0000, $18(a4) */
    wr16(m, a4 + 0x26u, 0x001Eu);                   /* 0x093C4C move.w #$1e, $26(a4) */

    push_long(m, r, 0x00093C56u);                   /* 0x093C52 bsr.w $9381e */
    if ((rc = Pb_09381E(m, r)) < 0) return rc;

    wr16(m, a4 + 0x2Au, 0x0293u);                   /* 0x093C56 move.w #$293, $2a(a4) */
    wr32(m, r->a[6], 0x00093C64u);                  /* 0x093C5C move.l #$93c64, (a6) */
    r->a[7] += 4u;                                  /* 0x093C62 rts */
    return 0;
}
