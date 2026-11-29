/* ROM 0x00443C: look up the map column record for the object at A4 (its
 * +0x46 word in D1, its +0x4A-2 word in D0 after the exg) through 0x0BD620 and
 * leave the record address in A0.  The routine saves D0-D2 around the call and
 * its movem.l mask (0x0007) restores D1 as well, so the D1 it builds from the
 * compare is dead:
 *
 *   00443C  movem.l d0-d2,-(a7)
 *   004440  d2.w = d0.w ; d0 = w[A4+0x46] ; d1 = w[A4+0x4A]-2
 *   00444C  exg.l d1,d0 ; 00444E jsr 0x0BD620
 *   004454  cmp.w d0,d2 ; 004456 bge -> d1 = -1, else d1 = 0
 *   004460  movem.l (a7)+,d0-d2 ; rts
 *
 * 0x0BD620 scans the 0x990 column map sideways while D1 > w[A0] and returns
 * D0 = the record's first word with A0 = record+2+w[record+2]; off-map it sets
 * D0 = 0x7FFF and A0 = 0x0BD5AE. */
#include "ea_auto.h"

/* ROM 0x0BD620: column-record lookup for (D0 = y-2, D1 = x). D2 is scratch
 * (saved by the movem.w pair), D1 is only read. */
static void s_0BD620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2;
    uint32_t a0;

    /* 0x0BD620 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);

    /* 0x0BD622 sub.w $99a(a5),d0 ; 0x0BD626 asr.w #1 ; 0x0BD628 bcc 0x0BD67C */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x099Au));
    d0 = (uint16_t)((int16_t)d0 >> 1);
    if (d0 >= rd16(m, a5 + 0x099Eu))
        goto off_map;

    /* 0x0BD62E move.w d1,d2 ; 0x0BD630 sub.w $998(a5),d2 ; asr.w #2 ; bcc */
    d2 = d1;
    d2 = (uint16_t)(d2 - rd16(m, a5 + 0x0998u));
    d2 = (uint16_t)((int16_t)d2 >> 2);
    if (d2 >= rd16(m, a5 + 0x099Cu))
        goto off_map;

    /* 0x0BD63C movea.l $990(a5),a0 ; 0x0BD640 bra.b 0x0BD662 */
    a0 = rd32(m, a5 + 0x0990u);

    /* 0x0BD662 move.w (a0,d0.w*2),d0 ; 0x0BD666 neg.w d0 */
    d0 = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2));
    d0 = (uint16_t)(0u - d0);
    /* 0x0BD668 adda.w -2(a0,d0.w*2),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u
            + (uint32_t)((int32_t)(int16_t)d0 * 2));
    /* 0x0BD66C subq.w #4,a0 ; 0x0BD66E addq.w #4,a0 (cancel) */
    a0 -= 4u;
    a0 += 4u;
    /* 0x0BD670 cmp.w (a0),d1 ; 0x0BD672 bgt.b 0x0BD66E */
    while ((int16_t)d1 > (int16_t)rd16(m, a0))
        a0 += 4u;

    /* 0x0BD674 move.w (a0)+,d0 ; 0x0BD676 adda.w (a0),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a0));
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
    goto restore_d2;

off_map:
    /* 0x0BD67C move.w #$7fff,d0 ; 0x0BD680 movea.l #$bd5ae,a0 */
    r->d[0] = set_word(r->d[0], 0x7FFFu);
    r->a[0] = 0x000BD5AEu;

restore_d2:
    /* 0x0BD678 / 0x0BD686 move.w (a7)+,d2 ; 0x0BD67A / 0x0BD688 rts */
    r->a[7] += 2u;
    r->a[7] += 4u;
}

int Ea_00443C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t t;

    /* 0x00443C movem.l d0-d2,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);

    d2 = set_word(d2, (uint16_t)d0);                        /* 0x004440 move.w d0,d2 */
    d0 = set_word(d0, rd16(m, r->a[4] + 0x0046u));          /* 0x004442 */
    d1 = set_word(d1, (uint16_t)(rd16(m, r->a[4] + 0x004Au) - 2u)); /* 0x004446/0x00444A */
    t = d0;                                                 /* 0x00444C exg.l d1,d0 */
    d0 = d1;
    d1 = t;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x004454u);                             /* 0x00444E jsr 0x0BD620 */
    s_0BD620(m, r);

    /* 0x004454 cmp.w d0,d2 ; 0x004456 bge.b 0x00445C */
    if ((int16_t)(uint16_t)r->d[2] >= (int16_t)(uint16_t)r->d[0])
        r->d[1] = set_word(r->d[1], 0xFFFFu);               /* 0x00445C move.w #$ffff,d1 */
    else
        r->d[1] = set_word(r->d[1], 0u);                    /* 0x004458 clr.w d1 */

    /* 0x004460 movem.l (a7)+,d0-d2: mask 0x0007 brings D1 back too, so the word
     * above is dead and only A0 from the lookup survives. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                      /* 0x004464 rts */
    return 0;
}
