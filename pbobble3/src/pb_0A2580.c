/* ROM 0x0A2580: update both players' gameplay frame (AI/input, shooter, bubbles, physics, board/score) and set game state 0x41F772 = 7 if both P1/P2 flags at 0x41F83C/0x41F83D have bit 5 set. */
#include "pb_auto.h"

int Pb_0A2580(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A2586u);               /* 0x0A2580 jsr $a905c.l */
    if ((rc = Pb_0A905C(m, r)) < 0) return rc;

    push_long(m, r, 0x000A258Cu);               /* 0x0A2586 jsr $a81e8.l */
    if ((rc = Pb_0A81E8(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2592u);               /* 0x0A258C jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2598u);               /* 0x0A2592 jsr $b5072.l */
    if ((rc = Pb_0B5072(m, r)) < 0) return rc;

    push_long(m, r, 0x000A259Eu);               /* 0x0A2598 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25A4u);               /* 0x0A259E jsr $a8fc4.l */
    if ((rc = Pb_0A8FC4(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25AAu);               /* 0x0A25A4 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25B0u);               /* 0x0A25AA jsr $a2614.l */
    if ((rc = Pb_0A2614(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25B6u);               /* 0x0A25B0 jsr $a8436.l */
    if ((rc = Pb_0A8436(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25BCu);               /* 0x0A25B6 jsr $a829e.l */
    if ((rc = Pb_0A829E(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25C2u);               /* 0x0A25BC jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25C8u);               /* 0x0A25C2 jsr $b5096.l */
    if ((rc = Pb_0B5096(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25CEu);               /* 0x0A25C8 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25D4u);               /* 0x0A25CE jsr $a8fc4.l */
    if ((rc = Pb_0A8FC4(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25DAu);               /* 0x0A25D4 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25E0u);               /* 0x0A25DA jsr $a2614.l */
    if ((rc = Pb_0A2614(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25E6u);               /* 0x0A25E0 jsr $a8474.l */
    if ((rc = Pb_0A8474(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25ECu);               /* 0x0A25E6 jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25F2u);               /* 0x0A25EC jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A25F6u);               /* 0x0A25F2 bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    if ((rd8(m, 0x0041F83Cu) & 0x20u) != 0u &&  /* 0x0A25F6..0x0A25FE btst.b #$5, $41f83c.l ; beq.b $a2612 */
        (rd8(m, 0x0041F83Du) & 0x20u) != 0u) {  /* 0x0A2600..0x0A2608 btst.b #$5, $41f83d.l ; beq.b $a2612 */
        wr16(m, 0x0041F772u, 0x0007u);          /* 0x0A260A move.w #$7, $41f772.l */
    }

    r->a[7] += 4u;                              /* 0x0A2612 rts */
    return 0;
}
