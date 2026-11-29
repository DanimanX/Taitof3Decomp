/* ROM 0x0CD73A: re-derive the four floor-contact corners of the object at A4
 * from its 0x44(A4) descriptor (0x0CD6EA) and probe each one against the
 * floor/collision grid (0x0BD516): a corner whose grid bit is set gets 0xFFFF
 * in its status word (A4+0x28/+0x2A/+0x38/+0x3A) and that block stops; a clear
 * corner clears its status word and is probed again one row lower -- a hit
 * there runs 0x0BD642, whose record replaces the corner X word and the status
 * word.
 *
 *   0CD73A  tst.w $4a(a4) ; bne 0CD74A
 *   0CD742  tst.w $4(a4) ; beq 0CD890         (both zero: nothing to do)
 *   0CD74A  bsr 0CD6EA                        (refresh $24/$2C/$34/$3C)
 *   0CD74C  tst.l $24(a4) ; beq 0CD7A0        (empty top-left gates TR)
 *   0CD754  TL: probe x=$24-1, y=$2C-1        -> status $28
 *   0CD7A0  BL: probe x=$34-1, y=$3C-1        -> status $38
 *   0CD7EC  tst.l $24(a4) ; beq 0CD842
 *   0CD7F4  TR: probe x=$26+1, y=$2C-1        -> status $2A
 *   0CD842  BR: probe x=$36+1, y=$3C-1        -> status $3A
 *   0CD890  rts
 *
 * The routine saves nothing: A4/A5/D2 survive, D0/D1/A0 are whatever the last
 * probe or floor record left behind, and every corner re-reads its position
 * from A4 (TL's record write feeds TR, BL's feeds BR). */
#include "ea_auto.h"

/* 0x0BD642 (not in ea_auto.h): the row-list twin of 0x0BD516. Same grid bias
 * (A5+0x998 /4, A5+0x99A /2) and range words (+0x99C / +0x99E), unsigned
 * compare. A0 = [A5+0x988]; the signed word at A0+2*col is a negative offset:
 * D0 is negated and A0 steps by the signed word at A0-2+2*D0. Then 4-byte
 * entries are scanned from A0 (the first compare is at A0 itself, so the ROM's
 * subq #4 / addq #4 pair is folded into the do/while) while D1.w is above the
 * entry key; the matched entry's key goes to D0 and A0 becomes
 * entry+2+word(entry+2). Out of range: D0.w = 0x7FFF, A0 = 0x0BD5AE. D2 is
 * saved and restored as a word. */
static void floor_record(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp0 = r->a[7];               /* the jsr return address is on top */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;
    int32_t idx;

    push_word(m, r, (uint16_t)d2);                              /* 0x0BD642 */

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u))); /* 0x0BD644 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2));           /* 0x0BD648 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))                  /* 0x0BD64A / 0x0BD64E bcc */
        goto out_of_range;

    d2 = set_word(d2, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au))); /* 0x0BD650 / 2 */
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1));           /* 0x0BD656 */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))                  /* 0x0BD658 / 0x0BD65C bcc */
        goto out_of_range;

    a0 = rd32(m, a5 + 0x0988u);                                 /* 0x0BD65E */
    idx = (int32_t)(int16_t)(uint16_t)d0;
    d0 = set_word(d0, rd16(m, a0 + (uint32_t)(idx * 2)));        /* 0x0BD662 (a0,d0.w*2) */
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));            /* 0x0BD666 neg.w */
    idx = (int32_t)(int16_t)(uint16_t)d0;
    a0 += (uint32_t)(int32_t)(int16_t)                           /* 0x0BD668 */
          rd16(m, a0 - 2u + (uint32_t)(idx * 2));                /* adda.w -2(a0,d0.w*2) */

    a0 -= 4u;                                                   /* 0x0BD66C subq.w #4 */
    for (;;) {                                                  /* 0x0BD66E addq.w #4 / cmp / bgt */
        a0 += 4u;
        if ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0))
            continue;
        break;
    }

    d0 = set_word(d0, rd16(m, a0));                             /* 0x0BD674 move.w (a0)+ */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);              /* 0x0BD676 adda.w (a0),a0 */
    goto store;

out_of_range:
    d0 = set_word(d0, 0x7FFFu);                                 /* 0x0BD67C */
    a0 = 0x000BD5AEu;                                           /* 0x0BD680 movea.l #$bd5ae */

store:                                                          /* 0x0BD678 move.w (a7)+,d2 ; rts */
    d2 = set_word(d2, rd16(m, r->a[7]));
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;
}

/* One corner block. xo/yo are the object's position fields, fo its status
 * word, dx -1 for the left corners (+1 for the right ones, whose X is the high
 * word of the $24/$34 long), lo the record word the corner X is taken from.
 * First probe is (x, y-1): a set bit means the corner rests on the floor, so
 * the status is 0xFFFF and the block ends. Clear: status 0, probe (x, y); a
 * clear bit there ends the block, a set one means the corner hangs over a drop
 * and the 0x0BD642 record corrects X and the status. */
static void corner_block(const f3mem_t *m, f3regs_t *r,
                         uint32_t xo, uint32_t yo, uint32_t fo,
                         uint32_t dx, uint32_t lo,
                         uint32_t ret1, uint32_t ret2, uint32_t ret3)
{
    const uint32_t a4 = r->a[4];

    /* 0x0CD754 / 0x0CD7A0 / 0x0CD7F4 / 0x0CD842: probe (x, y-1) */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + yo) - 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + xo) + (uint16_t)dx));
    push_long(m, r, ret1);
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {                              /* beq not taken */
        wr16(m, a4 + fo, 0xFFFFu);                              /* move.w #$ffff,fo(a4) */
        return;
    }

    wr16(m, a4 + fo, 0u);                                       /* clr.w fo(a4) */
    /* second probe: same x, y without the -1 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + xo) + (uint16_t)dx));
    push_long(m, r, ret2);
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                                /* beq: nothing below */
        return;

    /* third probe -> floor record */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + xo) + (uint16_t)dx));
    push_long(m, r, ret3);
    floor_record(m, r);

    wr16(m, a4 + xo, rd16(m, r->a[0] + lo));                    /* move.w lo(a0),xo(a4) */
    wr16(m, a4 + fo, rd16(m, r->a[0] + lo + 4u));               /* move.w lo+4(a0),fo(a4) */
}

int Ea_0CD73A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x004Au) == 0u) {                          /* 0x0CD73A tst.w $4a(a4) */
        if (rd16(m, a4 + 0x0004u) == 0u)                        /* 0x0CD742 tst.w $4(a4) */
            goto done;                                          /* 0x0CD746 beq.w */
    }

    push_long(m, r, 0x0CD74Cu);                                 /* 0x0CD74A bsr.b */
    (void)Ea_0CD6EA(m, r);

    if (rd32(m, a4 + 0x0024u) != 0u)                            /* 0x0CD74C tst.l $24(a4) */
        corner_block(m, r, 0x0024u, 0x002Cu, 0x0028u, 0xFFFFFFFFu, 0u,
                     0x0CD766u, 0x0CD784u, 0x0CD796u);          /* 0x0CD754..0x0CD79A */

    corner_block(m, r, 0x0034u, 0x003Cu, 0x0038u, 0xFFFFFFFFu, 0u,
                 0x0CD7B2u, 0x0CD7D0u, 0x0CD7E2u);              /* 0x0CD7A0..0x0CD7E6 */

    if (rd32(m, a4 + 0x0024u) != 0u)                            /* 0x0CD7EC tst.l $24(a4) */
        corner_block(m, r, 0x0026u, 0x002Cu, 0x002Au, 1u, 2u,
                     0x0CD806u, 0x0CD824u, 0x0CD836u);          /* 0x0CD7F4..0x0CD83C */

    corner_block(m, r, 0x0036u, 0x003Cu, 0x003Au, 1u, 2u,
                 0x0CD854u, 0x0CD872u, 0x0CD884u);              /* 0x0CD842..0x0CD88A */

done:                                                           /* 0x0CD890 rts */
    r->a[7] += 4u;
    return 0;
}
