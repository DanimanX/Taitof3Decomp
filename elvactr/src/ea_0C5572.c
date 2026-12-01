/* ROM 0x0C5572: probe the slope/tile descriptor table for the cell just below
 * the one at (A4+0xA0, A4+0xA4) -- two 0x0BD5D8 lookups -- then walk the found
 * node's list downwards, convert the landing spot to view-relative coordinates
 * and push one 0x0003412E record onto the ring at (A5+0x1D14), decrementing the
 * free count at (A5+0x1CFA).  Returns 0, or -1 (moveq #$FF) when the second
 * lookup falls outside the table. */
#include "ea_auto.h"

/* ROM 0x0BD5D8: grid lookup.  D0 = x word, D1 = y word.  Converts them to
 * table indices ((D0.w - word(A5+0x998)) >> 2, (D1.w - word(A5+0x99A)) >> 1),
 * rejects an index >= word(A5+0x99C)/word(A5+0x99E), then follows the row
 * offsets of the table at (A5+0x984) and the 4-byte start-value list it points
 * at.  Success: D0 = the matched key word, A0 = the payload pointer.
 * Out of range: D0 = 0x8000, A0 = 0x0BD5AE.
 * Clobbers D0, D2 (pushed and popped), A0; leaves A5 alone.
 *
 *   0BD5D8  move.w d2,-(a7) ; d0 -= word(A5+0x998) ; asr.w #2,d0
 *   0BD5E0  cmp.w word(A5+0x99C),d0 ; bcc out
 *   0BD5E6  d2 = d1 - word(A5+0x99A) ; asr.w #1,d2
 *   0BD5EE  cmp.w word(A5+0x99E),d2 ; bcc out
 *   0BD5F4  a0 = long(A5+0x984)
 *   0BD5F8  d0.w = word(A0 + d0.w*2) ; neg.w d0
 *   0BD5FE  a0 += sext16(word(A0 + d0.w*2 - 2))   [brief ext word 0x02FE: scale 2]
 *   0BD602  subq.w #4,a0 ; addq.w #4,a0           [net no-op]
 *   0BD606  while (sext16(d1.w) < sext16(word(A0))) a0 += 4
 *   0BD60A  d0 = word(A0)+ ; a0 += sext16(word(A0)) ; pop d2 ; rts
 *   0BD612  d0 = 0x8000 ; a0 = 0x0BD5AE ; pop d2 ; rts */
static void sub_0BD5D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    int16_t  idx, idy, key, off;

    push_word(m, r, (uint16_t)d2);                      /* 0x0BD5D8 */

    idx = (int16_t)(uint16_t)d0;                        /* 0x0BD5DA sub.w / 0x0BD5DE asr.w #2 */
    idx = (int16_t)(idx - (int16_t)rd16(m, a5 + 0x0998u));
    idx = (int16_t)(idx >> 2);
    if ((uint32_t)(uint16_t)idx >= (uint32_t)rd16(m, a5 + 0x099Cu))  /* 0x0BD5E0 */
        goto out_of_range;

    idy = (int16_t)(uint16_t)d1;                        /* 0x0BD5E6 / 0x0BD5EC */
    idy = (int16_t)(idy - (int16_t)rd16(m, a5 + 0x099Au));
    idy = (int16_t)(idy >> 1);
    if ((uint32_t)(uint16_t)idy >= (uint32_t)rd16(m, a5 + 0x099Eu))  /* 0x0BD5EE */
        goto out_of_range;

    a0 = rd32(m, a5 + 0x0984u);                         /* 0x0BD5F4 movea.l $984(a5),a0 */

    /* 0x0BD5F8: move.w (A0,D0.w*2),D0 -- brief ext word 0x0200, scale 2 */
    key = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)idx * 2));
    /* 0x0BD5FC: neg.w d0 */
    key = (int16_t)(0 - key);
    /* 0x0BD5FE: adda.w -2(A0,D0.w*2),A0 -- brief ext word 0x02FE, scale 2 */
    off = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)key * 2) - 2u);
    a0 += (uint32_t)(int32_t)off;

    a0 -= 4u;                                           /* 0x0BD602 subq.w #4,a0 */
    a0 += 4u;                                           /* 0x0BD604 addq.w #4,a0 */

    /* 0x0BD606/0x0BD608: advance while the key is below this start value */
    while ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0))
        a0 += 4u;

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, a0);          /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);       /* 0x0BD60C adda.w (a0),a0 */

    r->d[2] = (d2 & 0xFFFF0000u) | rd16(m, r->a[7]);     /* 0x0BD60E move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[0] = a0;
    r->a[7] += 4u;                                       /* 0x0BD610 rts */
    return;

out_of_range:                                            /* 0x0BD612 */
    r->d[0] = (d0 & 0xFFFF0000u) | 0x8000u;               /* move.w #$8000,d0 */
    r->a[0] = 0x0BD5AEu;                                  /* movea.l #$bd5ae,a0 */
    r->d[2] = (d2 & 0xFFFF0000u) | rd16(m, r->a[7]);      /* 0x0BD61C move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                        /* 0x0BD61E rts */
}

int Ea_0C5572(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;

    /* 0x0C5572/0x0C5574: moveq clears the whole register, add.w touches .w only */
    r->d[2] = (uint32_t)((4u + rd16(m, a4 + 0x00A0u)) & 0xFFFFu);
    r->d[3] = (uint32_t)((8u + rd16(m, a4 + 0x00A4u)) & 0xFFFFu);

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);        /* 0x0C557E move.w d3,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);        /* 0x0C5580 move.w d2,d0 */

    push_long(m, r, 0x0C5588u);                            /* 0x0C5582 jsr 0x0BD5D8 */
    sub_0BD5D8(m, r);

    /* 0x0C5588/0x0C558C: first probe missed -> nothing to do, return 0 */
    if ((r->d[0] & 0xFFFFu) != 0x8000u)
        goto ret_zero;

    /* 0x0C5590/0x0C5592: same x, y = D2 + D6 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[6]));   /* 0x0C5594 add.w d6,d0 */

    push_long(m, r, 0x0C559Cu);                            /* 0x0C5596 jsr 0x0BD5D8 */
    sub_0BD5D8(m, r);

    /* 0x0C559C/0x0C55A0: second probe missed -> -1 */
    if ((r->d[0] & 0xFFFFu) == 0x8000u)
        goto ret_minus1;

    /* 0x0C55A4/0x0C55A6: D4 = D2 + D6 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[2] + r->d[6]));

    /* 0x0C55A8..0x0C55AE: three word arguments, then the helper call.  The
     * words stay on the stack and are rewritten in place by the callee. */
    push_word(m, r, (uint16_t)r->d[4]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[3]);
    push_long(m, r, 0x0C55B4u);
    Ea_0BD790(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));          /* 0x0C55B4 move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                             /* 0x0C55B6 movea.l (a7)+,a0 */
    r->a[7] += 4u;

    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[3] + r->d[7])); /* 0x0C55B8/0x0C55BA */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));      /* 0x0C55BC subq.w #1,d0 */

    /* 0x0C55BE/0x0C55C0: if D5 > D0 (signed) clamp D5 to D0 */
    if ((int16_t)(uint16_t)r->d[5] > (int16_t)(uint16_t)r->d[0])
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);      /* 0x0C55C2 */

    /* 0x0C55CA..0x0C55D8: keep probing while the lookup still succeeds;
     * each success moves A0 to the found node and D4 to its key - 1. */
    for (;;) {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);      /* 0x0C55CA */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);      /* 0x0C55CC */
        push_long(m, r, 0x0C55D4u);                          /* 0x0C55CE jsr 0x0BD5D8 */
        sub_0BD5D8(m, r);
        if ((r->d[0] & 0xFFFFu) == 0x8000u)                  /* 0x0C55D4/0x0C55D8 */
            break;
        r->d[4] = set_word(r->d[4], (uint16_t)(rd16(m, r->a[0]) - 1u)); /* 0x0C55C6 */
    }

    /* 0x0C55DA/0x0C55DE: skip the 0x2F-word border */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 0x2Fu));
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 0x2Fu));
    /* 0x0C55E2/0x0C55E6: make both view-relative */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - rd16(m, a5 + 0x1BC4u)));
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - rd16(m, a5 + 0x1BC6u)));

    /* 0x0C55EA/0x0C55EE: ring full -> drop the record */
    if (!rd16(m, a5 + 0x1CFAu))
        goto ret_zero;

    /* 0x0C55F0: build the record upwards from the ring write pointer */
    a0 = rd32(m, a5 + 0x1D14u);
    a0 -= 2u; wr16(m, a0, 0x0000u);                        /* 0x0C55F4 */
    a0 -= 2u; wr16(m, a0, 0x0000u);                        /* 0x0C55F8 */
    a0 -= 2u; wr16(m, a0, 0x00C0u);                        /* 0x0C55FC */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[5]);              /* 0x0C5600 */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[4]);              /* 0x0C5602 */
    a0 -= 2u; wr16(m, a0, 0x0000u);                        /* 0x0C5604 */
    a0 -= 2u; wr16(m, a0, 0x0000u);                        /* 0x0C5608 */
    a0 -= 4u; wr32(m, a0, 0x0003412Eu);                    /* 0x0C560C */

    wr16(m, a5 + 0x1CFAu, (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u)); /* 0x0C5612 */
    wr32(m, a5 + 0x1D14u, a0);                             /* 0x0C5616 move.l a0,$1d14(a5) */
    r->a[0] = a0;

ret_zero:                                                  /* 0x0C561A moveq #0,d0 */
    r->d[0] = 0u;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    r->a[7] = sp + 4u;
    return 0;

ret_minus1:                                                /* 0x0C561E moveq #$ff,d0 */
    r->d[0] = 0xFFFFFFFFu;                                 /* moveq sign-extends */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
    r->a[7] = sp + 4u;
    return 0;
}
