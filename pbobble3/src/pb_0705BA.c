/* ROM 0x0705BA: (calls mid-instruction 0x006B44/0x006B6E): draw FREE PLAY / CREDIT / ENJOY status text at 0x61CE3C/0x61CE4A (task segments). */
#include "pb_auto.h"

int Pb_0705BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000705DEu: goto L_0705DE;
    case 0x000705FCu: goto L_0705FC;
    case 0x0007061Au: goto L_07061A;
    case 0x00070634u: goto L_070634;
    case 0x00070658u: goto L_070658;
    default: break;
    }

    if (rd8(m, a5 - 0x7F2Du) != 0u) {               /* 0x0705BA..0x0705BE tst.b -$7f2d(a5) ; bne.w $7063c */
        r->d[0] = set_word(r->d[0], 0x0008u);       /* 0x07063C move.w #$8, d0 */
        r->d[0] = set_word(r->d[0], 0x0002u);       /* 0x070640 move.w #$2, d0 */
        push_word(m, r, 0x0002u);                   /* 0x070644 move.w d0, -(a7) */
        push_long(m, r, 0x0061CE3Cu);               /* 0x070646 pea.l $61ce3c.l */
        push_long(m, r, 0x0007065Eu);               /* 0x07064C..0x070650 pea.l $7065e(pc) ; nop ("FREE PLAY") */
        push_long(m, r, 0x00070658u);               /* 0x070652 jsr $6b44.l (mid-instruction of 0x006B42) */
        r->pc = 0x00006B44u;
        return 0;
    }

    if (rd16(m, a5 - 0x7850u) == 0u) {              /* 0x0705C2..0x0705C6 tst.w -$7850(a5) ; bne.b $70604 */
        uint16_t d0w;
        push_word(m, r, 0x0008u);                   /* 0x0705C8 move.w #$8, -(a7) */
        push_long(m, r, 0x0061CE3Cu);               /* 0x0705CC pea.l $61ce3c.l */
        push_long(m, r, 0x00070668u);               /* 0x0705D2..0x0705D6 pea.l $70668(pc) ; nop ("CREDIT") */
        push_long(m, r, 0x000705DEu);               /* 0x0705D8 jsr $6b44.l (mid-instruction of 0x006B42) */
        r->pc = 0x00006B44u;
        return 0;

    L_0705DE:
        r->a[7] += 10u;                             /* 0x0705DE lea.l $a(a7), a7 */
        d0w = rd16(m, a5 - 0x7F70u);                /* 0x0705E2 move.w -$7f70(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, 0x0008u);                   /* 0x0705E6 move.w #$8, -(a7) */
        push_long(m, r, 0x0061CE4Au);               /* 0x0705EA pea.l $61ce4a.l */
        push_word(m, r, 0x0001u);                   /* 0x0705F0 move.w #$1, -(a7) */
        push_long(m, r, r->d[0]);                   /* 0x0705F4 move.l d0, -(a7) */
        push_long(m, r, 0x000705FCu);               /* 0x0705F6 jsr $6b6e.l (mid-instruction of 0x006B6C) */
        r->pc = 0x00006B6Eu;
        return 0;

    L_0705FC:
        r->a[7] += 12u;                             /* 0x0705FC lea.l $c(a7), a7 */
        goto L_07065C;                              /* 0x070600 bra.w $7065c */
    }

    push_word(m, r, 0x0008u);                       /* 0x070604 move.w #$8, -(a7) */
    push_long(m, r, 0x0061CE3Cu);                   /* 0x070608 pea.l $61ce3c.l */
    push_long(m, r, 0x00070679u);                   /* 0x07060E..0x070612 pea.l $70679(pc) ; nop ("         ") */
    push_long(m, r, 0x0007061Au);                   /* 0x070614 jsr $6b44.l (mid-instruction of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_07061A:
    r->a[7] += 10u;                                 /* 0x07061A lea.l $a(a7), a7 */
    push_word(m, r, 0x0008u);                       /* 0x07061E move.w #$8, -(a7) */
    push_long(m, r, 0x0061CE3Cu);                   /* 0x070622 pea.l $61ce3c.l */
    push_long(m, r, 0x0007066Fu);                   /* 0x070628..0x07062C pea.l $7066f(pc) ; nop ("ENJOY    ") */
    push_long(m, r, 0x00070634u);                   /* 0x07062E jsr $6b44.l (mid-instruction of 0x006B42) */
    r->pc = 0x00006B44u;
    return 0;

L_070634:
    r->a[7] += 10u;                                 /* 0x070634 lea.l $a(a7), a7 */
    goto L_07065C;                                  /* 0x070638 bra.w $7065c */

L_070658:
    r->a[7] += 10u;                                 /* 0x070658 lea.l $a(a7), a7 */

L_07065C:
    r->pc = rd32(m, r->a[7]);                       /* 0x07065C rts */
    r->a[7] += 4u;
    return 0;
}
