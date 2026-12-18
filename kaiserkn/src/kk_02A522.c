/* ROM 0x02A522: initialize AI opponent pointers (A3, A2+0x114..0x11A), default callbacks (0x02A516/0x02A518), AI aggressiveness A2+0x110 from 0x02A51A[A5+0x13BC], and A2+0x66/0x68 = 0xFFFF. */
#include "kk_auto.h"

int Kk_02A522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if (a2 == 0x004131CCu) {                                       /* 0x02A522..0x02A528 cmpa.l #$4131cc,a2 ; bne.b $2a544 */
        /* 0x02A52A (no capture reaches it yet, not counted) */
        r->a[3] = a5 + 0x33CCu;                                    /* 0x02A52A lea.l $33cc(a5),a3 */
        wr16(m, a2 + 0x0114u, 0u);                                 /* 0x02A52E clr.w $114(a2) */
        wr32(m, a2 + 0x0116u, 0x0041138Au);                        /* 0x02A532 move.l #$41138a,$116(a2) */
        wr32(m, a2 + 0x011Au, 0x0041138Eu);                        /* 0x02A53A move.l #$41138e,$11a(a2) */
    } else {
        r->a[3] = a5 + 0x31CCu;                                    /* 0x02A544 lea.l $31cc(a5),a3 */
        wr16(m, a2 + 0x0114u, 0xFFD8u);                            /* 0x02A548 move.w #$ffd8,$114(a2) */
        wr32(m, a2 + 0x0116u, 0x0041138Cu);                        /* 0x02A54E move.l #$41138c,$116(a2) */
        wr32(m, a2 + 0x011Au, 0x00411390u);                        /* 0x02A556 move.l #$411390,$11a(a2) */
    }

    wr32(m, a2 + 0x0100u, 0x0002A516u);                            /* 0x02A55E move.l #$2a516,$100(a2) */
    wr32(m, a2 + 0x0104u, 0x0002A518u);                            /* 0x02A566 move.l #$2a518,$104(a2) */
    wr32(m, a2 + 0x010Cu, 0x0002A518u);                            /* 0x02A56E move.l #$2a518,$10c(a2) */
    wr32(m, a2 + 0x0108u, 0x0002A518u);                            /* 0x02A576 move.l #$2a518,$108(a2) */

    d0w = rd16(m, a5 + 0x13BCu);                                   /* 0x02A57E move.w $13bc(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x0110u, rd16(m, (uint32_t)(0x0002A51Au + (int32_t)(int16_t)d0w * 2))); /* 0x02A582 move.w $2a51a(pc,d0.w*2),$110(a2) */
    wr16(m, a2 + 0x0066u, 0xFFFFu);                                /* 0x02A588 move.w #$ffff,$66(a2) */
    wr16(m, a2 + 0x0068u, 0xFFFFu);                                /* 0x02A58E move.w #$ffff,$68(a2) */

    r->a[7] += 4u;                                                 /* 0x02A594 rts */
    return 0;
}
