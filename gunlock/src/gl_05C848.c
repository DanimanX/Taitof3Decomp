/* ROM 0x05C848: object damage/bookkeeping tail: apply the collision layers D1 to
 * the energy word $36(a4) (death when it underflows), refresh $0C, queue two
 * 0x2A4D4 sprite entries (tables 0xC29EA, then 0xC29B6 or 0xC29D0 when $62(a4)
 * is set) and hand the position words back in $24/$26; below 0xFF48 it releases
 * the object through 0x30880, otherwise jumps into 0x3058A with D2 = 3. */
#include "gl_auto.h"

/* ROM 0x03A606: pop one free 0x80-byte slot from 0x41C608 upwards (or 0x41DE08
 * downwards when the A5+0x620D flag is set), initialise it for type D3 from the
 * 0x394B6 table and return it in A1 (0 = full). */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A606 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x620Du);        /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                       /* 0x03A62C lea.l $41de08.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A632 move.w #$2f, d7 */
        do {
            a1 -= 0x80u;                        /* 0x03A636 lea.l -$80(a1), a1 */
            if (rd16(m, a1) == 0u) {            /* 0x03A63A tst.w (a1) */
                found = 1;                      /* 0x03A63C beq.b $3a64a */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A63E dbra d7, $3a636 */
    } else {
        a1 = 0x0041C608u;                       /* 0x03A60E lea.l $41c608.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A614 move.w #$2f, d7 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A618 tst.w (a1) */
                found = 1;                      /* 0x03A61A beq.b $3a64a */
                break;
            }
            a1 += 0x80u;                        /* 0x03A61C lea.l $80(a1), a1 */
        } while (--d7 != 0xFFFFu);              /* 0x03A620 dbra d7, $3a618 */
    }

    if (found) {                                /* 0x03A64A */
        wr16(m, a1, d3);                        /* 0x03A64A move.w d3, (a1) */
        /* 0x03A64C move.l $ee66(pc, d3.w*4), 4(a1): table 0x394B6 + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x000394B6u + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A654 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A65A move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A65E clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A662 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A666 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A66A move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A670 move.w #$7ff, $26(a1) */
    } else {
        a1 = 0u;                                /* 0x03A628 / 0x03A644 suba.l a1, a1 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A676 move.l (a7)+, d7 */
    r->a[7] += 8u;                              /* pop d7, then the rts pops the return address */
    r->a[1] = a1;
    return 0;
}

/* ROM 0x0308B8: release the two lock-on halves at A4+0x3C (tables A5+0x4600 and
 * A5+0x5400, layer masks 0x4000 and 0x8000). */
static int sGl_0308B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x3Cu;                   /* 0x0308B8 lea.l $3c(a4), a0 */

    if (rd8(m, a0) != 0u) {                     /* 0x0308BC tst.b (a0) ; beq.b $308ce */
        if (rd8(m, a0) != 0u)                   /* 0x0308C0..0x0308C8 lea A5+0x4600, D1=0x4000, jsr */
            return -1;                          /* 0x0308C0 0x0308E4 lock-on release (no capture reaches it yet, not counted) */
        wr16(m, a0, 0u);                        /* 0x0308CC clr.w (a0) */
    }
    a0 += 2u;                                   /* 0x0308CE addq.l #$2, a0 */
    if (rd8(m, a0) != 0u) {                     /* 0x0308D0 tst.b (a0) ; beq.b $308e2 */
        return -1;                              /* 0x0308D4 0x0308E4 lock-on release (no capture reaches it yet, not counted) */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x0308E2 rts */
    return 0;
}

int Gl_05C848(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d3;

    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);     /* 0x05C848 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    push_long(m, r, 0x0005C856u);               /* 0x05C84E jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] == 0u)                /* 0x05C854 beq.b $5c86e (Z from tst.w d1) */
        goto queue_sprites;

    wr16(m, a4 + 0x34u, (uint16_t)r->d[1]);     /* 0x05C856 move.w d1, $34(a4) */
    wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1])); /* 0x05C85A sub.w d1, $36(a4) */
    if ((rd16(m, a4 + 0x36u) & 0x8000u) != 0u)  /* 0x05C85E bmi.w $5c8f0 */
        goto destroyed;
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u)  /* 0x05C862 tst.w $3a(a4) ; bpl.b $5c86e */
        wr16(m, a4 + 0x3Au, 0x0001u);           /* 0x05C868 move.w #$1, $3a(a4) */

queue_sprites:
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u)); /* 0x05C86E move.l $14(a4),d0 ; 0x05C872 sub.l -$2964(a5),d0 ; 0x05C876 move.l d0,$c(a4) */
    d3 = rd16(m, a4 + 0x46u);                   /* 0x05C87A move.w $46(a4), d3 */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) == 0u) { /* 0x05C87E tst.w $3a(a4) ; bmi.b $5c88c */
        wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) - 1u)); /* 0x05C884 subq.w #$1, $3a(a4) */
        if ((rd16(m, a4 + 0x3Au) & 0x8000u) == 0u) /* 0x05C888 bmi.b $5c88c */
            d3 = 0x0002u;                       /* 0x05C88A moveq #$2, d3 */
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x05C88C movem.w $48(a4),d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x64u)); /* 0x05C892 add.w $64(a4), d1 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | ((uint8_t)rd8(m, a4 + 0x8Cu) >> 4); /* 0x05C896 moveq #$0,d5 ; 0x05C898 move.b $8c(a4),d5 ; 0x05C89C lsr.w #$4,d5 */
    r->a[0] = 0x000C29EAu;                      /* 0x05C89E lea.l $c29ea.l, a0 */
    push_long(m, r, 0x0005C8AAu);               /* 0x05C8A4 jsr $2a4d4.l */
    Gl_02A4D4(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x05C8AA movem.w $48(a4),d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x70u); /* 0x05C8B0 move.w $70(a4), d5 */
    if (rd8(m, a4 + 0x62u) != 0u)               /* 0x05C8B4..0x05C8BE lea $c29b6 / tst.b $62(a4) ; beq */
        r->a[0] = 0x000C29D0u;                  /* 0x05C8C0 lea.l $c29d0.l, a0 */
    else
        r->a[0] = 0x000C29B6u;                  /* 0x05C8B4 lea.l $c29b6.l, a0 */
    push_long(m, r, 0x0005C8CCu);               /* 0x05C8C6 jsr $2a4d4.l */
    Gl_02A4D4(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x05C8CC movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    if ((int16_t)rd16(m, a4 + 0x26u) >= (int16_t)0xFF48) /* 0x05C8D0 cmpi.w #$ff48, $26(a4) ; bge.b $5c8e2 */
        goto live;

    r->a[0] = a4 + 0x3Cu;                       /* 0x05C8D8 jsr $30880.l (lea $3c(a4),a0) */
    push_long(m, r, 0x0005C8DEu);
    Gl_030884(m, r);
    wr16(m, a4, 0u);                            /* 0x05C8DE clr.w (a4) */
    r->a[7] += 4u;                              /* 0x05C8E0 rts */
    return 0;

live:
    r->d[4] = 0u;                               /* 0x05C8E2 moveq #$0, d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0003u; /* 0x05C8E4 move.w #$3, d2 */
    return Gl_03058A(m, r);                     /* 0x05C8E8 jmp $3058a.l */

destroyed:
    r->d[0] = 0x00000200u;                      /* 0x05C8F0 move.l #$200, d0 */
    push_long(m, r, 0x0005C8F8u);               /* 0x05C8F4 jsr $308b8.l */
    sGl_0308B8(m, r);
    push_long(m, r, 0x0005C8FCu);               /* 0x05C8F8 jsr $27cae.l */
    Gl_027CAE(m, r);
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u)); /* 0x05C8FC addq.w #$1, -$4732(a5) */
    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x05C900 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[2] = r->d[2] - 0x00000100u;            /* 0x05C906 subi.l #$100, d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0010u; /* 0x05C90C move.w #$10, d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((rd16(m, a5 - 0x7F08u) & 1u) + 1u); /* 0x05C910..0x05C918 */
    push_long(m, r, 0x0005C920u);               /* 0x05C91A jsr $3a606.l */
    sGl_03A606(m, r);
    if (rd8(m, a4 + 0x41u) != 0x07u) {          /* 0x05C920 cmpi.b #7, $41(a4) ; beq.b $5c93a */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x05C928 movem.w $48(a4),d0-d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0010u; /* 0x05C92E moveq #$10, d3 */
        r->d[4] = 0x00000004u;                  /* 0x05C930 moveq #$4, d4 */
        push_long(m, r, 0x0005C938u);           /* 0x05C932 jsr $3a606.l */
        sGl_03A606(m, r);
        wr16(m, a4, 0u);                        /* 0x05C938 clr.w (a4) */
    }
    r->a[7] += 4u;                              /* 0x05C93A rts */
    return 0;
}
