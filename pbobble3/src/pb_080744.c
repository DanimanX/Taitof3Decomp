/* ROM 0x080744: player-select / continue countdown prompt task (yields via trap #5, draws PUSH START prompt via Pb_08A8A8, sets A5-0x46C on start/continue, and calls Pb_00282A). */
#include "pb_auto.h"

int Pb_080744(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    int rc;

    switch (r->pc) {
    case 0x00080744u: goto L_080744;
    case 0x0008074Cu: goto L_08074C;
    case 0x00080750u: goto L_080750;
    default: return -1;
    }

L_080744:
    push_long(m, r, 0x0008074Au);                   /* 0x080744 jsr $580c.l */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    r->pc = 0x0008074Au;                            /* 0x08074A trap #$5 */
    return 0;

L_08074C:
    r->d[0] = 0u;                                   /* 0x08074C moveq #$0, d0 */
L_08074E:
    r->pc = 0x0008074Eu;                            /* 0x08074E trap #$5 */
    return 0;

L_080750:
    push_long(m, r, r->d[0]);                       /* 0x080750 movem.l d0, -(a7) */
    d0w = (uint16_t)(rd16(m, a5 - 0x068Au) - 1u);   /* 0x080754..0x080758 move.w -$68a(a5), d0 ; subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, (uint32_t)(0x000807A8 + (int32_t)(int16_t)d0w * 4)); /* 0x08075A movea.l $807a8(pc, d0.w * 4), a0 */
    /* 0x08075E..0x080760 nop ; nop */
    r->d[0] = set_word(r->d[0], 0x0018u);           /* 0x080762 move.w #$18, d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);           /* 0x080766 move.w #$70, d1 */
    r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x08076A move.w #$126, d2 */
    push_long(m, r, 0x00080774u);                   /* 0x08076E jsr $8a8a8.l */
    if ((rc = Pb_08A8A8(m, r)) < 0) return rc;
    r->d[0] = rd32(m, r->a[7]);                     /* 0x080774 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if ((rd8(m, a5 - 0x06ABu) & 0x80u) != 0u) {     /* 0x080778..0x08077E btst.b #$7, -$6ab(a5) ; beq.b $80782 */
        r->d[0] = 1u;                               /* 0x080780 moveq #$1, d0 */
    }
    if (rd8(m, a5 - 0x0696u) != 0u &&               /* 0x080782..0x080786 tst.b -$696(a5) ; beq.b $80792 */
        (rd8(m, a5 - 0x06A7u) & 0x80u) != 0u) {     /* 0x080788..0x08078E btst.b #$7, -$6a7(a5) ; beq.b $80792 */
        r->d[0] = 2u;                               /* 0x080790 moveq #$2, d0 */
    }
    if ((uint16_t)r->d[0] == 0u) {                  /* 0x080792..0x080794 tst.w d0 ; beq.b $8074e */
        goto L_08074E;
    }
    wr16(m, a5 - 0x046Cu, (uint16_t)r->d[0]);       /* 0x080796 move.w d0, -$46c(a5) */
    if (rd8(m, a5 - 0x0690u) == 0u) {               /* 0x08079A..0x08079E tst.b -$690(a5) ; bne.b $807a6 */
        push_long(m, r, 0x000807A6u);               /* 0x0807A0 jsr $282a.l */
        if ((rc = Pb_00282A(m, r)) < 0) return rc;
    }
    r->pc = 0x000807A6u;                            /* 0x0807A6 rts */
    return 0;
}
