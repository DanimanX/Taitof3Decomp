/* ROM 0x15554A: set the object's state word at A4+0x56 to 0x1A4, bump the
 * A5+0x3792 counter, clear A5+0x4DBC, then probe the two side-scan tables
 * with the cell (A4+0x46, A4+0x4A - 8): store the hits in A4+0xDA / A4+0xDC,
 * or, if either probe fails, re-arm the object with the handler at 0x15533E
 * and the scratch block at A4+0x34. */
#include "ea_auto.h"

/* 0x0BD5D8 (static helper, untranslated callee):
 * probe table A5+0x984 with (D0, D1) and walk it upwards; returns the entry
 * word in D0 low, the table cursor in A0, 0x8000 + 0x0BD5AE on failure. */
static void ea_bd5d8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];                 /* SP -> return address */
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2;
    uint32_t a0;

    sp -= 2u;                                                   /* 0x0BD5D8 move.w D2,-(SP) */
    wr16(m, sp, (uint16_t)r->d[2]);

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));                /* 0x0BD5DA sub.w */
    d0 = (uint16_t)((int16_t)d0 >> 2);                          /* 0x0BD5DE asr.w #2 */
    if (d0 >= rd16(m, a5 + 0x099Cu))                            /* 0x0BD5E0 cmp.w / bcc */
        goto fail;

    d2 = d1;                                                    /* 0x0BD5E6 move.w D1,D2 */
    d2 = (uint16_t)(d2 - rd16(m, a5 + 0x099Au));                /* 0x0BD5E8 sub.w */
    d2 = (uint16_t)((int16_t)d2 >> 1);                          /* 0x0BD5EC asr.w #1 */
    if (d2 >= rd16(m, a5 + 0x099Eu))                            /* 0x0BD5EE cmp.w / bcc */
        goto fail;

    a0 = rd32(m, a5 + 0x0984u);                                 /* 0x0BD5F4 movea.l $984(A5),A0 */
    d0 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u);      /* 0x0BD5F8 move.w (A0,D0.w*2),D0 */
    d0 = (uint16_t)(0u - d0);                                   /* 0x0BD5FC neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u - 2u); /* 0x0BD5FE adda.w -2(A0,D0.w*2),A0 */
    a0 -= 4u;                                                   /* 0x0BD602 subq.w #4,A0 */
    a0 += 4u;                                                   /* 0x0BD604 addq.w #4,A0 */

    while ((int16_t)rd16(m, a0) > (int16_t)d1)                  /* 0x0BD606 cmp.w (A0),D1 ; blt */
        a0 += 4u;

    d0 = rd16(m, a0);                                           /* 0x0BD60A move.w (A0)+,D0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);              /* 0x0BD60C adda.w (A0),A0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, sp);            /* 0x0BD60E move.w (SP)+,D2 */
    sp += 2u;
    r->a[7] = sp + 4u;                                          /* 0x0BD610 rts */
    return;

fail:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x8000u;                /* 0x0BD612 move.w #0x8000,D0 */
    r->a[0] = 0x000BD5AEu;                                      /* 0x0BD616 movea.l #0x0BD5AE,A0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, sp);            /* 0x0BD61C move.w (SP)+,D2 */
    sp += 2u;
    r->a[7] = sp + 4u;                                          /* 0x0BD61E rts */
}

/* 0x0BD642 (static helper, untranslated callee):
 * same probe against table A5+0x988, walking downwards; 0x7FFF + 0x0BD5AE
 * on failure. */
static void ea_bd642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];                 /* SP -> return address */
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2;
    uint32_t a0;

    sp -= 2u;                                                   /* 0x0BD642 move.w D2,-(SP) */
    wr16(m, sp, (uint16_t)r->d[2]);

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));                /* 0x0BD644 sub.w */
    d0 = (uint16_t)((int16_t)d0 >> 2);                          /* 0x0BD648 asr.w #2 */
    if (d0 >= rd16(m, a5 + 0x099Cu))                            /* 0x0BD64A cmp.w / bcc */
        goto fail;

    d2 = d1;                                                    /* 0x0BD650 move.w D1,D2 */
    d2 = (uint16_t)(d2 - rd16(m, a5 + 0x099Au));                /* 0x0BD652 sub.w */
    d2 = (uint16_t)((int16_t)d2 >> 1);                          /* 0x0BD656 asr.w #1 */
    if (d2 >= rd16(m, a5 + 0x099Eu))                            /* 0x0BD658 cmp.w / bcc */
        goto fail;

    a0 = rd32(m, a5 + 0x0988u);                                 /* 0x0BD65E movea.l $988(A5),A0 */
    d0 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u);      /* 0x0BD662 move.w (A0,D0.w*2),D0 */
    d0 = (uint16_t)(0u - d0);                                   /* 0x0BD666 neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u - 2u); /* 0x0BD668 adda.w -2(A0,D0.w*2),A0 */
    a0 -= 4u;                                                   /* 0x0BD66C subq.w #4,A0 */
    a0 += 4u;                                                   /* 0x0BD66E addq.w #4,A0 */

    while ((int16_t)rd16(m, a0) < (int16_t)d1)                  /* 0x0BD670 cmp.w (A0),D1 ; bgt */
        a0 += 4u;

    d0 = rd16(m, a0);                                           /* 0x0BD674 move.w (A0)+,D0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);              /* 0x0BD676 adda.w (A0),A0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, sp);            /* 0x0BD678 move.w (SP)+,D2 */
    sp += 2u;
    r->a[7] = sp + 4u;                                          /* 0x0BD67A rts */
    return;

fail:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;                /* 0x0BD67C move.w #0x7FFF,D0 */
    r->a[0] = 0x000BD5AEu;                                      /* 0x0BD680 movea.l #0x0BD5AE,A0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, sp);            /* 0x0BD686 move.w (SP)+,D2 */
    sp += 2u;
    r->a[7] = sp + 4u;                                          /* 0x0BD688 rts */
}

int Ea_15554A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d3, d4, v;

    wr16(m, a4 + 0x0056u, 0x01A4u);                             /* 0x15554A move.w #0x1A4,$56(A4) */

    v = rd16(m, a5 + 0x3792u);                                  /* 0x155550 addi.w #1,$3792(A5) */
    wr16(m, a5 + 0x3792u, (uint16_t)(v + 1u));

    wr16(m, a5 + 0x4DBCu, 0u);                                  /* 0x155556 move.w #0,$4DBC(A5) */

    d3 = rd16(m, a4 + 0x0046u);                                 /* 0x15555C move.w $46(A4),D3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    d4 = rd16(m, a4 + 0x004Au);                                 /* 0x155560 move.w $4A(A4),D4 */
    d4 = (uint16_t)(d4 - 8u);                                   /* 0x155564 subq.w #8,D4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d4;                     /* 0x155566 move.w D4,D1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d3;                     /* 0x155568 move.w D3,D0 */

    push_long(m, r, 0x00155570u);                               /* 0x15556A jsr 0x0BD5D8 */
    ea_bd5d8(m, r);

    if ((uint16_t)r->d[0] == 0x8000u)                           /* 0x155570 cmpi.w #0x8000,D0 ; beq */
        goto rearm;

    wr16(m, a4 + 0x00DAu, (uint16_t)r->d[0]);                   /* 0x155578 move.w D0,$DA(A4) */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d4;                     /* 0x15557C move.w D4,D1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d3;                     /* 0x15557E move.w D3,D0 */

    push_long(m, r, 0x00155586u);                               /* 0x155580 jsr 0x0BD642 */
    ea_bd642(m, r);

    if ((uint16_t)r->d[0] == 0x7FFFu)                           /* 0x155586 cmpi.w #0x7FFF,D0 ; beq */
        goto rearm;

    wr16(m, a4 + 0x00DCu, (uint16_t)r->d[0]);                   /* 0x15558E move.w D0,$DC(A4) */
    r->a[7] += 4u;                                              /* 0x155592 rts */
    return 0;

rearm:
    wr32(m, a4 + 0x001Cu, 0x0015533Eu);                         /* 0x155594 move.l #0x15533E,$1C(A4) */
    r->a[0] = a4 + 0x0034u;                                     /* 0x15559C lea.l $34(A4),A0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                             /* 0x1555A0 move.l A0,$20(A4) */
    wr16(m, a4 + 0x0044u, 0u);                                  /* 0x1555A4 clr.w $44(A4) */
    r->a[7] += 4u;                                              /* 0x1555A8 rts */
    return 0;
}
