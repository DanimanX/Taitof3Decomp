/* ROM 0x00F500: rasterize scanline perspective strip offsets and palette rows into line RAM. */
#include "gl_auto.h"

static int s_divs_w(uint32_t *dn, int16_t divisor)
{
    int32_t dividend = (int32_t)*dn;
    int32_t q, rem;

    if (divisor == 0)
        return 0;
    q = dividend / (int32_t)divisor;
    rem = dividend % (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return 1;
    *dn = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
    return 0;
}

int Gl_00F500(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint32_t a1, a2, a3, a0;
    int16_t div;
    int v;

    d5 = set_word(d5, 0x00E0u);                         /* 0x00F500 move.w #$e0,d5 */
    a1 = rd32(m, a5 - 0x2948u);                         /* 0x00F504 movea.l -$2948(a5),a1 */
    a2 = rd32(m, a5 - 0x5CC0u);                         /* 0x00F508 movea.l -$5cc0(a5),a2 */
    a3 = 0x0000FD6Cu;                                   /* 0x00F50C lea.l $fd6c(pc),a3 */

L_f510:
    d1 = rd32(m, a4);                                   /* 0x00F510 move.l (a4)+,d1 */
    a4 += 4u;
    d1 -= a1;                                           /* 0x00F512 sub.l a1,d1 */
    div = (int16_t)rd16(m, a4);                         /* 0x00F514 divs.w (a4)+,d1 */
    a4 += 2u;
    v = s_divs_w(&d1, div);
    if (v)                                              /* 0x00F516 bvs.b $f53c */
        goto L_f53c;
    d1 = set_word(d1, (uint16_t)d1 + (uint16_t)d4);     /* 0x00F518 add.w d4,d1 */
    if ((uint16_t)d1 >= (uint16_t)d5)                   /* 0x00F51A..0x00F51C cmp.w d5,d1 ; bcc */
        goto L_f548;
    d3 = set_word(d3, (uint16_t)d1);                    /* 0x00F51E move.w d1,d3 */
    a4 += 2u;                                           /* 0x00F520 addq.l #$2,a4 */
    {                                                   /* 0x00F522 dbra d7,$f582 */
        uint16_t c = (uint16_t)((uint16_t)d7 - 1u);
        d7 = set_word(d7, c);
        if (c != 0xFFFFu)
            goto L_f582;
    }
    goto L_f5fe;                                        /* 0x00F526 bra.w $f5fe */

L_f52a:
    d1 = rd32(m, a4);                                   /* 0x00F52A move.l (a4)+,d1 */
    a4 += 4u;
    d1 -= a1;                                           /* 0x00F52C sub.l a1,d1 */
    div = (int16_t)rd16(m, a4);                         /* 0x00F52E divs.w (a4)+,d1 */
    a4 += 2u;
    v = s_divs_w(&d1, div);
    if (v)                                              /* 0x00F530 bvs.b $f53c */
        goto L_f53c;
    d1 = set_word(d1, (uint16_t)d1 + (uint16_t)d4);     /* 0x00F532 add.w d4,d1 */
    if ((uint16_t)d1 >= (uint16_t)d5)                   /* 0x00F534..0x00F536 cmp.w d5,d1 ; bcc */
        goto L_f548;
    d6 = set_word(d6, (uint16_t)d6 - 1u);               /* 0x00F538 subq.w #$1,d6 */
    goto L_f590;                                        /* 0x00F53A bra.b $f590 */

L_f53c:
    d6 = set_word(d6, (uint16_t)d6 + 1u);               /* 0x00F53C addq.w #$1,d6 */
    a4 += 2u;                                           /* 0x00F53E addq.l #$2,a4 */
    {                                                   /* 0x00F540 dbra d7,$f510 */
        uint16_t c = (uint16_t)((uint16_t)d7 - 1u);
        d7 = set_word(d7, c);
        if (c != 0xFFFFu)
            goto L_f510;
    }
    goto L_f5fe;                                        /* 0x00F544 bra.w $f5fe */

L_f548:
    d6 = set_word(d6, (uint16_t)d6 + 1u);               /* 0x00F548 addq.w #$1,d6 */
    d1 = set_word(d1, (uint16_t)d1 - (uint16_t)d4);     /* 0x00F54A sub.w d4,d1 */
    if ((int16_t)(uint16_t)d1 < 0)                      /* 0x00F54C bmi.b $f55c */
        goto L_f55c;
    d3 = set_word(d3, 0x00DFu);                         /* 0x00F54E move.w #$df,d3 */
    a4 += 2u;                                           /* 0x00F552 addq.l #$2,a4 */
    {                                                   /* 0x00F554 dbra d7,$f52a */
        uint16_t c = (uint16_t)((uint16_t)d7 - 1u);
        d7 = set_word(d7, c);
        if (c != 0xFFFFu)
            goto L_f52a;
    }
    goto L_f5fe;                                        /* 0x00F558 bra.w $f5fe */

L_f55c:
    d3 = 0u;                                            /* 0x00F55C moveq #$0,d3 */
    a4 += 2u;                                           /* 0x00F55E addq.l #$2,a4 */
    {                                                   /* 0x00F560 dbra d7,$f52a */
        uint16_t c = (uint16_t)((uint16_t)d7 - 1u);
        d7 = set_word(d7, c);
        if (c != 0xFFFFu)
            goto L_f52a;
    }
    goto L_f5fe;                                        /* 0x00F564 bra.w $f5fe */

L_f568:
    if ((int16_t)(uint16_t)d1 <= (int16_t)(uint16_t)d4) /* 0x00F568..0x00F56A cmp.w d4,d1 ; ble */
        goto L_f578;
    d1 = set_word(d1, 0x00E0u);                         /* 0x00F56C move.w #$e0,d1 */
    if ((uint16_t)d3 != (uint16_t)d1)                   /* 0x00F570..0x00F572 cmp.w d3,d1 ; bne */
        goto L_f594;
    goto L_f5fe;                                        /* 0x00F574 bra.w $f5fe */

L_f578:
    d1 = 0xFFFFFFFFu;                                   /* 0x00F578 moveq #$ff,d1 */
    if ((uint16_t)d3 != (uint16_t)d1)                   /* 0x00F57A..0x00F57C cmp.w d3,d1 ; bne */
        goto L_f594;
    goto L_f5fe;                                        /* 0x00F57E bra.w $f5fe */

L_f582:
    d1 = rd32(m, a4);                                   /* 0x00F582 move.l (a4)+,d1 */
    a4 += 4u;
    d1 -= a1;                                           /* 0x00F584 sub.l a1,d1 */
    div = (int16_t)rd16(m, a4);                         /* 0x00F586 divs.w (a4)+,d1 */
    a4 += 2u;
    v = s_divs_w(&d1, div);
    if (v)                                              /* 0x00F588 bvs.b $f57e */
        goto L_f5fe;
    d1 = set_word(d1, (uint16_t)d1 + (uint16_t)d4);     /* 0x00F58A add.w d4,d1 */
    if ((uint16_t)d1 >= (uint16_t)d5)                   /* 0x00F58C..0x00F58E cmp.w d5,d1 ; bcc */
        goto L_f568;

L_f590:
    if ((uint16_t)d1 == (uint16_t)d3)                   /* 0x00F590..0x00F592 cmp.w d3,d1 ; beq */
        goto L_f5f2;

L_f594:
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)  /* 0x00F594 blt.b $f5c4 */
        goto L_f5c4;

    d2 = set_word(d2, rd16(m, a4));                     /* 0x00F596 move.w (a4)+,d2 */
    a4 += 2u;
    d0 = set_word(d0, (uint16_t)d6);                    /* 0x00F598 move.w d6,d0 */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d3);     /* 0x00F59A sub.w d3,d0 */
    do {
        int32_t off3 = (int32_t)(int16_t)d3 * 2;
        int32_t off2 = (int32_t)(int16_t)d2 * 2;
        wr8(m, a2 + 0x4000u + (uint32_t)off3, (uint8_t)d2); /* 0x00F59C move.b d2,$4000(a2,d3.w*2) */
        d0 = set_word(d0, (uint16_t)d0 & 0x01FFu);      /* 0x00F5A2 andi.w #$1ff,d0 */
        wr16(m, a2 + (uint32_t)off3, (uint16_t)d0);     /* 0x00F5A6 move.w d0,(a2,d3.w*2) */
        d0 = set_word(d0, (uint16_t)d0 - 1u);           /* 0x00F5AA subq.w #$1,d0 */
        wr16(m, a2 + 0x6000u + (uint32_t)off3, rd16(m, a3 + (uint32_t)off2)); /* 0x00F5AC */
        d3 = set_word(d3, (uint16_t)d3 + 1u);           /* 0x00F5B4 addq.w #$1,d3 */
    } while ((uint16_t)d3 != (uint16_t)d1);             /* 0x00F5B6..0x00F5B8 cmp.w d1,d3 ; bne */
    d6 = set_word(d6, (uint16_t)d6 + 1u);               /* 0x00F5BA addq.w #$1,d6 */
    {                                                   /* 0x00F5BC dbra d7,$f582 */
        uint16_t c = (uint16_t)((uint16_t)d7 - 1u);
        d7 = set_word(d7, c);
        if (c != 0xFFFFu)
            goto L_f582;
    }
    goto L_f5fe;                                        /* 0x00F5C0 bra.w $f5fe */

L_f5c4:
    d2 = set_word(d2, rd16(m, a4));                     /* 0x00F5C4 move.w (a4)+,d2 */
    a4 += 2u;
    d0 = set_word(d0, (uint16_t)d6);                    /* 0x00F5C6 move.w d6,d0 */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d3);     /* 0x00F5C8 sub.w d3,d0 */
    do {
        int32_t off3 = (int32_t)(int16_t)d3 * 2;
        int32_t off2 = (int32_t)(int16_t)d2 * 2;
        wr8(m, a2 + 0x4000u + (uint32_t)off3, (uint8_t)d2); /* 0x00F5CA move.b d2,$4000(a2,d3.w*2) */
        d0 = set_word(d0, (uint16_t)d0 & 0x01FFu);      /* 0x00F5D0 andi.w #$1ff,d0 */
        wr16(m, a2 + (uint32_t)off3, (uint16_t)d0);     /* 0x00F5D4 move.w d0,(a2,d3.w*2) */
        d0 = set_word(d0, (uint16_t)d0 + 1u);           /* 0x00F5D8 addq.w #$1,d0 */
        wr16(m, a2 + 0x6000u + (uint32_t)off3, rd16(m, a3 + (uint32_t)off2)); /* 0x00F5DA */
        d3 = set_word(d3, (uint16_t)d3 - 1u);           /* 0x00F5E2 subq.w #$1,d3 */
    } while ((uint16_t)d3 != (uint16_t)d1);             /* 0x00F5E4..0x00F5E6 cmp.w d1,d3 ; bne */
    d6 = set_word(d6, (uint16_t)d6 + 1u);               /* 0x00F5E8 addq.w #$1,d6 */
    {                                                   /* 0x00F5EA dbra d7,$f582 */
        uint16_t c = (uint16_t)((uint16_t)d7 - 1u);
        d7 = set_word(d7, c);
        if (c != 0xFFFFu)
            goto L_f582;
    }
    goto L_f5fe;                                        /* 0x00F5EE bra.w $f5fe */

L_f5f2:
    d6 = set_word(d6, (uint16_t)d6 + 1u);               /* 0x00F5F2 addq.w #$1,d6 */
    a4 += 2u;                                           /* 0x00F5F4 addq.l #$2,a4 */
    {                                                   /* 0x00F5F6 dbra d7,$f582 */
        uint16_t c = (uint16_t)((uint16_t)d7 - 1u);
        d7 = set_word(d7, c);
        if (c != 0xFFFFu)
            goto L_f582;
    }

L_f5fe:
    a0 = rd32(m, a5 - 0x5CA0u);                         /* 0x00F5FE movea.l -$5ca0(a5),a0 */
    wr16(m, a0 - 2u, 0u);                               /* 0x00F602 clr.w -$2(a0) */
    wr16(m, a0 + 0x1C0u, 0u);                           /* 0x00F606 clr.w $1c0(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                      /* 0x00F60A rts */
    return 0;
}
