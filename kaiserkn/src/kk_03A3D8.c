/* ROM 0x03A3D8: roll PRNG via Kk_001FFA; if < 0x3333 branch to 0x03A636 (pick 1..3 + 0x30 and call Kk_02A96A), else branch to 0x03A650 (call Kk_02AB1E with D0.w = 0xD). */
#include "kk_auto.h"

int Kk_03A3D8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    push_long(m, r, 0x0003A3DCu);                                  /* 0x03A3D8 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w - 0x3333u));        /* 0x03A3DC subi.w #$3333, d0 */

    if (d0w < 0x3333u) {                                           /* 0x03A3E0 bcs.w $3a636 */
        do {                                                       /* 0x03A636..0x03A63E */
            push_long(m, r, 0x0003A63Au);                          /* 0x03A636 jsr $1ffa.w */
            if (Kk_001FFA(m, r) < 0) {
                return -1;
            }
            d0w = (uint16_t)(r->d[0] & 0x0003u);                   /* 0x03A63A andi.w #$3, d0 */
            r->d[0] = set_word(r->d[0], d0w);
        } while (d0w == 0u);                                       /* 0x03A63E beq.b $3a636 */

        r->a[4] = rd32(m, r->a[7]);                                /* 0x03A640 movea.l (a7)+, a4 */
        r->a[7] += 4u;
        d0w = (uint16_t)(d0w + 0x0030u);                           /* 0x03A642 addi.w #$30, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0003A64Cu);                              /* 0x03A646 jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
        /* 0x03A64C moveq #$0, d0 ; 0x03A64E jmp (a4) (no capture reaches it yet, not counted) */
    }

    r->d[0] = set_word(r->d[0], 0x000Du);                          /* 0x03A650 move.w #$d, d0 */
    push_long(m, r, 0x0003A65Au);                                  /* 0x03A654 jsr $2ab1e.l */
    r->pc = 0x0002AB1Eu;
    return Kk_02AB1E(m, r);
    /* 0x03A65A movea.l (a7)+, a4 .. 0x03A666 jmp (a4) (no capture reaches it yet, not counted) */
}
