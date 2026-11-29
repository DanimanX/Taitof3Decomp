/* ROM 0x167FF6: re-evaluate the object's row/column pair (A4+0x4A, A4+0x46)
 * through the grid query at 0xBD642, then store the (X - column) delta into
 * the object's fields at A4+0x74 and A4+0x7E.
 *
 *   167FF6  move.w $4a(a4),d1 ; move.w $46(a4),d0 ; jsr $bd642
 *   168004  d0.w -= $4a(a4) ; word -> $74(a4) and $7e(a4) ; rts
 *
 * The query (0xBD642) turns the pixel pair into one skip-list entry:
 * bucketed by (x - [A5+0x998])>>2 and (y - [A5+0x99A])>>1 against the limits
 * [A5+0x99C]/[A5+0x99E]; on an out-of-range pair it returns d0 = 0x7FFF with
 * a0 = 0xBD5AE (the sentinel list head). Otherwise it reads a word offset from
 * the bucket table, steps back into the node, then advances 4 bytes per node
 * while d1 > node->key, and returns d0 = node->value plus a0 = node + the
 * relative word that follows the key.
 *
 * d0/d1/d2/a0/a7 are the only registers that move; d2, a1..a6 and A5 survive. */
#include "ea_auto.h"

/* ROM 0xBD642: grid -> skip-list lookup described above.
 * Entered via "jsr", so A7 already holds the caller's return address:
 * the helper pops that address itself (rts) before returning. */
static void ea_bd642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t a0 = r->a[0];
    uint16_t d2 = (uint16_t)r->d[2];

    r->a[7] -= 2u;                                     /* 0x0BD642 move.w d2,-(a7) */
    wr16(m, r->a[7], d2);

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));       /* 0x0BD644 sub.w $998(a5),d0 */
    d0 = (uint16_t)(((int32_t)(int16_t)d0) >> 2);      /* 0x0BD648 asr.w #2,d0 */

    if (d0 >= rd16(m, a5 + 0x099Cu))                   /* 0x0BD64A cmp.w $99c(a5),d0 */
        goto out_of_range;                             /* 0x0BD64E bcc 0xBD67C */

    {   /* y bucket: 0x0BD650..0x0BD65C */
        uint16_t dy = (uint16_t)(d1 - rd16(m, a5 + 0x099Au)); /* sub.w $99a(a5),d2 */
        dy = (uint16_t)(((int32_t)(int16_t)dy) >> 1);         /* asr.w #1,d2 */
        if (dy >= rd16(m, a5 + 0x099Eu))               /* cmp.w $99e(a5),d2 */
            goto out_of_range;                         /* bcc 0xBD67C */
    }

    a0 = rd32(m, a5 + 0x0988u);                        /* 0x0BD65E movea.l $988(a5),a0 */
    d0 = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2));  /* 0x0BD662 move.w (a0,d0.w*2),d0 */
    d0 = (uint16_t)(0u - d0);                          /* 0x0BD666 neg.w d0 */
    /* 0x0BD668 adda.w -2(a0,d0.w),a0 (index still sign-extended 16-bit) */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)
              rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 2) - 2u);
    a0 = a0 - 4u;                                      /* 0x0BD66C subq.w #4,a0 */
    a0 = a0 + 4u;                                      /* 0x0BD66E addq.w #4,a0 */

    while ((int16_t)d1 > (int16_t)rd16(m, a0))         /* 0x0BD670 cmp.w (a0),d1 ; bgt 0xBD66E */
        a0 = a0 + 4u;                                  /* 0x0BD66E addq.w #4,a0 */

    d0 = rd16(m, a0);                                  /* 0x0BD674 move.w (a0)+,d0 */
    a0 = a0 + 2u;
    /* 0x0BD676 adda.w (a0),a0: relative word after the key */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    goto restore;

out_of_range:
    d0 = 0x7FFFu;                                      /* 0x0BD67C move.w #$7fff,d0 */
    a0 = 0x0BD5AEu;                                    /* 0x0BD680 movea.l #$bd5ae,a0 */

restore:
    d2 = rd16(m, r->a[7]);                             /* 0x0BD678/0x0BD686 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                     /* rts pops the caller's PC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
}

int Ea_167FF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t d0;

    d0 = rd16(m, a4 + 0x004Au);                        /* 0x167FF6 move.w $4a(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d0;

    d0 = rd16(m, a4 + 0x0046u);                        /* 0x167FFA move.w $46(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    push_long(m, r, 0x168004u);                        /* 0x167FFE jsr $bd642 */
    ea_bd642(m, r);

    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x004Au)); /* 0x168004 sub.w $4a(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a4 + 0x0074u, d0);                         /* 0x168008 move.w d0,$74(a4) */
    wr16(m, a4 + 0x007Eu, d0);                         /* 0x16800C move.w d0,$7e(a4) */

    r->a[7] = sp + 4u;                                 /* 0x168010 rts */
    return 0;
}
