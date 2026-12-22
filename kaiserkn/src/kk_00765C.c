/* ROM 0x00765C: turn around: when the opponent (positions corrected by both half widths in the air) is behind A2, start action 9 or, crouched, 0xA. */
#include "kk_auto.h"

int Kk_00765C(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_0076EE;              /* 0x00765C tst.b $139a(a5) ; 0x007660 bne.w $76ee */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                              /* 0x007664 movea.l $6c(a2), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x007668 move.w $4(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 4u));              /* 0x00766C move.w $4(a1), d1 */
    if (rd16(m, rd32(m, r->a[2] + 0x6Cu) + 0x1Au) != 0u) goto L_0076A8; /* 0x007670 tst.w ([$6c, a2], $1a) ; 0x007678 bne.b $76a8 */
    if ((rd8(m, rd32(m, r->a[2] + 0x6Cu)) & 0x80u) == 0u) goto L_0076A8; /* 0x00767A btst.b #$7, ([$6c, a2]) ; 0x007684 beq.b $76a8 */
    if (rd16(m, r->a[2] + 0x5Au) == 8u) goto L_0076A8;               /* 0x007686 cmpi.w #$8, $5a(a2) ; 0x00768C beq.b $76a8 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_0076A0;          /* 0x00768E btst.b #$0, $c(a2) ; 0x007694 beq.b $76a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[2] + 0x1Cu))); /* 0x007696 add.w $1c(a2), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - rd16(m, r->a[1] + 0x1Cu))); /* 0x00769A sub.w $1c(a1), d1 */
    goto L_0076A8;                                                   /* 0x00769E bra.b $76a8 */
L_0076A0:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[2] + 0x1Cu))); /* 0x0076A0 sub.w $1c(a2), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, r->a[1] + 0x1Cu))); /* 0x0076A4 add.w $1c(a1), d1 */
L_0076A8:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[1]));      /* 0x0076A8 sub.w d1, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0076EE;                      /* 0x0076AA beq.b $76ee */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x8000u));      /* 0x0076AC andi.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 7)); /* 0x0076B0 lsr.w #$7, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0xCu));            /* 0x0076B2 move.w $c(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x100u));       /* 0x0076B6 andi.w #$100, d1 */
    if ((uint16_t)r->d[0] != (uint16_t)r->d[1]) goto L_0076EE;       /* 0x0076BA cmp.w d1, d0 ; 0x0076BC bne.b $76ee */
    if (rd16(m, r->a[2] + 0x58u) == 0u) goto L_0076DE;               /* 0x0076BE tst.w $58(a2) ; 0x0076C2 beq.b $76de */
    if (rd16(m, r->a[2] + 0x58u) != 3u) goto L_0076DE;               /* 0x0076C4 cmpi.w #$3, $58(a2) ; 0x0076CA bne.b $76de */
    wr16(m, r->a[2] + 0x5Au, 0xAu);                                  /* 0x0076CC move.w #$a, $5a(a2) */
    wr8(m, r->a[2], rd8(m, r->a[2]) | 0x08u);                        /* 0x0076D2 bset.b #$3, $0(a2) */
    wr16(m, r->a[2] + 0x96u, 0u);                                    /* 0x0076D8 clr.w $96(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0076DC rts */
    r->a[7] += 4u;
    return 0;
L_0076DE:
    wr16(m, r->a[2] + 0x5Au, 9u);                                    /* 0x0076DE move.w #$9, $5a(a2) */
    wr8(m, r->a[2], rd8(m, r->a[2]) | 0x08u);                        /* 0x0076E4 bset.b #$3, $0(a2) */
    wr16(m, r->a[2] + 0x96u, 0u);                                    /* 0x0076EA clr.w $96(a2) */
L_0076EE:
    r->pc = rd32(m, r->a[7]);                                        /* 0x0076EE rts */
    r->a[7] += 4u;
    return 0;
}
