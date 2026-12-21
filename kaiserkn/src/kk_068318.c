/* ROM 0x068318: decrease the scroll position by 5.5 each frame until it reaches
 * 0x71, wait 14 frames, start task 0x06859C and scroll back by 0.5 per frame. */
#include "kk_auto.h"

int Kk_068318(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t pos = r->a[5] - 0x7ED4u;

    switch (r->pc) {
    case 0x068318u: goto L_068318;
    case 0x068328u: goto L_068328;
    case 0x06833Au: goto L_06833A;
    case 0x06835Cu: goto L_06835C;
    default: return -1;
    }

L_068318:
    wr32(m, pos, rd32(m, pos) - 0x58000u);            /* 0x068318 subi.l #$58000,-$7ed4(a5) */
    push_word(m, r, 1u);                               /* 0x068320 move.w #1,-(a7) */
    push_long(m, r, 0x068328u);                        /* 0x068324 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_068328:
    r->a[7] += 2u;                                     /* 0x068328 addq.l #2,a7 */
    if (rd16(m, pos) != 0x71u)                         /* 0x06832A cmpi.w #$71,-$7ed4(a5) */
        goto L_068318;                                 /* 0x068330 bne.b $68318 */
    push_word(m, r, 14u);                              /* 0x068332 move.w #$e,-(a7) */
    push_long(m, r, 0x06833Au);                        /* 0x068336 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_06833A:
    r->a[7] += 2u;                                     /* 0x06833A addq.l #2,a7 */
    push_long(m, r, 0x06859Cu);                        /* 0x06833C move.l #$6859c,-(a7) */
    push_word(m, r, 0x2Bu);                            /* 0x068342 move.w #$2b,-(a7) */
    push_long(m, r, 0x06834Au);                        /* 0x068346 jsr $c56.w */
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x06834A addq.l #6,a7 */
L_06834C:
    wr32(m, pos, rd32(m, pos) + 0x8000u);              /* 0x06834C addi.l #$8000,-$7ed4(a5) */
    push_word(m, r, 1u);                               /* 0x068354 move.w #1,-(a7) */
    push_long(m, r, 0x06835Cu);                        /* 0x068358 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_06835C:
    r->a[7] += 2u;                                     /* 0x06835C addq.l #2,a7 */
    goto L_06834C;                                     /* 0x06835E bra.w $6834c */
}
