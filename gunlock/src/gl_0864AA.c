/* ROM 0x0864AA: one step of the shared sprite coroutine: install the resume
 * block at A4+0xA4, rewind the frame counter (A4+0xB0) and the sprite script
 * pointer at ROM 0x8699E, then run the common tail at 0x08664C. */
#include "gl_auto.h"

static uint32_t s_3A3B8(const f3mem_t *m, f3regs_t *r);

/* ROM 0x08664C: shared segment/sprite update (also the resume point stored at
 * A4+0xA4). Tail-called, so it pops the caller's return address itself. */
static int tail_8664C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4;
    uint16_t w;

    a4 = r->a[4];
    r->a[0] = a4 + 0xA8u;                           /* 0x08664C lea.l $a8(a4),a0 */
    push_long(m, r, 0x00086656u);                   /* 0x086650 jsr $307f8 */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    a4 = r->a[4];
    if ((uint16_t)r->d[1] == 0u)                    /* 0x086656 beq.b $86672 (tst.w d1) */
        goto L_86672;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x086658 move.w d1,d0 */
    w = (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);    /* 0x08665A andi.w #$3fff,d0 */
    r->d[0] = set_word(r->d[0], w);
    w = (uint16_t)(rd16(m, a4 + 0xAEu) - w);        /* 0x08665E sub.w d0,$ae(a4) */
    wr16(m, a4 + 0xAEu, w);
    if ((int16_t)w < 0)                             /* 0x086662 bmi.w $866ee */
        goto L_866EE;
    if ((int16_t)rd16(m, a4 + 0xACu) < 0) {         /* 0x086666 tst.w $ac(a4) ; bpl */
        wr16(m, a4 + 0xACu, 1u);                    /* 0x08666C move.w #$1,$ac(a4) */
    }

L_86672:
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x086672 move.w $46(a4),d3 */
    if ((int16_t)rd16(m, a4 + 0xACu) >= 0) {        /* 0x086676 tst.w $ac(a4) ; bmi */
        w = (uint16_t)(rd16(m, a4 + 0xACu) - 1u);   /* 0x08667C subq.w #$1,$ac(a4) */
        wr16(m, a4 + 0xACu, w);
        if ((int16_t)w >= 0)                        /* 0x086680 bmi */
            r->d[3] = set_word(r->d[3], 2u);        /* 0x086682 moveq #$2,d3 */
    }
    r->d[0] = rd32(m, a4 + 8u);                     /* 0x086684 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[0] += 0x00002000u;                         /* 0x08668A addi.l #$2000,d0 */
    r->d[1] -= 0x00001000u;                         /* 0x086690 subi.l #$1000,d1 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0xB2u)); /* 0x086696 move.w $b2(a4),d5 */
    r->a[0] = 0x000C4100u;                          /* 0x08669A lea.l $c4100.l,a0 */
    push_long(m, r, 0x000866A6u);                   /* 0x0866A0 jsr $2de44 */
    if (Gl_02DE44(m, r) < 0)
        return -1;
    a4 = r->a[4];
    w = rd16(m, a4 + 0xAEu);                        /* 0x0866A6 move.w $ae(a4),d2 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w < 0) {                           /* 0x0866AA bmi.b $866ec */
        r->a[7] += 4u;                              /* 0x0866EC rts */
        return 0;
    }

    {
        uint32_t idx = (uint16_t)rd16(m, a4 + 0xB2u);   /* 0x0866AC move.w $b2(a4),d0 */
        uint32_t t = 0x000869C6u + idx * 4u;            /* 0x0866B0 table (d0.w*4) */
        uint16_t dx = rd16(m, t);                       /* 0x0866B6 move.w (a0)+,d0 */
        uint16_t dy = rd16(m, t + 2u);                  /* 0x0866B8 move.w (a0),d1 */

        r->d[5] = set_word(r->d[5], dx);                /* 0x0866BA move.w d0,d5 */
        r->d[6] = set_word(r->d[6], dy);                /* 0x0866BC move.w d1,d6 */
        dx = (uint16_t)(dx + rd16(m, a4 + 0x24u));      /* 0x0866BE add.w $24(a4),d0 */
        dy = (uint16_t)(dy + rd16(m, a4 + 0x26u));      /* 0x0866C2 add.w $26(a4),d1 */
        r->d[0] = set_word(r->d[0], dx);
        r->d[1] = set_word(r->d[1], dy);
        r->d[2] = (r->d[2] << 16) | 2u;                 /* 0x0866C6 swap d2 ; 0x0866C8 move.w #$2,d2 */
        r->d[3] = 2u;                                   /* 0x0866CC moveq #$2,d3 */
        r->d[4] = 0u;                                   /* 0x0866CE moveq #$0,d4 */
        r->d[5] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5]; /* 0x0866D0 ext.l d5 */
        r->d[6] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6]; /* 0x0866D2 ext.l d6 */
        r->d[5] <<= 8;                                  /* 0x0866D4 asl.l #$8,d5 */
        r->d[6] <<= 8;                                  /* 0x0866D6 asl.l #$8,d6 */
        r->d[5] += rd32(m, a4 + 8u);                    /* 0x0866D8 add.l $8(a4),d5 */
        r->d[6] += rd32(m, a4 + 0xCu);                  /* 0x0866DC add.l $c(a4),d6 */
        r->d[7] = 0u;                                   /* 0x0866E0 moveq #$0,d7 */
        r->a[0] = a4 + 0xA8u;                           /* 0x0866E2 lea.l $a8(a4),a0 */
        return Gl_030446(m, r);                         /* 0x0866E6 jmp $30446.l */
    }

L_866EE:
    r->d[0] = 0x00005000u;                          /* 0x0866EE move.l #$5000,d0 */
    push_long(m, r, 0x000866FAu);                   /* 0x0866F4 jsr $1f24 */
    if (Gl_001F24(m, r) < 0)
        return -1;
    a4 = r->a[4];
    r->a[0] = a4 + 0xA8u;                           /* 0x0866FA lea.l $a8(a4),a0 */
    push_long(m, r, 0x00086704u);                   /* 0x0866FE jsr $30884 */
    if (Gl_030884(m, r) < 0)
        return -1;
    a4 = r->a[4];
    wr16(m, r->a[5] - 0x4732u,                      /* 0x086704 addq.w #$5,-$4732(a5) */
         (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 5u));
    wr16(m, a4 + 0x76u,                             /* 0x086708 addq.w #$1,$76(a4) */
         (uint16_t)(rd16(m, a4 + 0x76u) + 1u));
    wr32(m, a4 + 0xA4u, 0x00086740u);               /* 0x08670C move.l #$86740,$a4(a4) */
    wr16(m, a4 + 0xA0u, 0x001Cu);                   /* 0x086714 move.w #$1c,$a0(a4) */
    r->d[3] = 0xBu;                                 /* 0x08671A moveq #$b,d3 */
    r->d[4] = set_word(rd32(m, a4 + 0x46u), 1u);    /* 0x08671C move.l $46(a4),d4 ; 0x086720 move.w #$1,d4 */
    push_long(m, r, 0x0008672Au);                   /* 0x086724 jsr $3a3b8 */
    {
        uint32_t a1 = s_3A3B8(m, r);

        if (a1 != 0u) {                             /* 0x08672A beq.b $86740 */
            r->a[1] = a1;
            r->a[0] = a4 + 8u;                      /* 0x08672C lea.l $8(a4),a0 */
            wr32(m, a1 + 0x60u, r->a[0]);           /* 0x086730 move.l a0,$60(a1) */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xB2u)); /* 0x086734 move.w $b2(a4),d0 */
            wr32(m, a1 + 0x64u,                     /* 0x086738 move.l $18(a16,d0.w*4),$64(a1) */
                 rd32(m, 0x00086752u + (uint16_t)r->d[0] * 4u));
        }
    }
    w = (uint16_t)(rd16(m, a4 + 0xA0u) - 1u);       /* 0x086740 subq.w #$1,$a0(a4) */
    wr16(m, a4 + 0xA0u, w);
    if ((int16_t)w >= 0)                            /* 0x086744 bpl.w $86672 */
        goto L_86672;
    wr32(m, a4 + 0xA4u, 0x00086750u);               /* 0x086748 move.l #$86750,$a4(a4) */
    r->a[7] += 4u;                                  /* 0x086750 rts */
    return 0;
}

/* ROM 0x3A3B8: allocate one of the 0x180-stride effect slots (alternating
 * direction each call) and initialise it from D0-D4 / D3's table entry.
 * Returns the slot in A1 (0 when all 48 slots are busy). */
static uint32_t s_3A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;

    push_long(m, r, r->d[7]);                       /* 0x3A3B8 move.l d7,-(a7) */
    b = (uint8_t)(rd8(m, a5 + 0x6209u) ^ 0xFFu);    /* 0x3A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if (b & 0x80u) {                                /* 0x3A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                           /* 0x3A3DE lea.l $418a08.l,a1 */
        for (i = 0u; i < 0x30u; i++) {              /* 0x3A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                           /* 0x3A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u)                  /* 0x3A3EC tst.w (a1) ; beq.b $3a3fc */
                goto found;
        }
    } else {
        a1 = 0x00414208u;                           /* 0x3A3C0 lea.l $414208.l,a1 */
        for (i = 0u; i < 0x30u; i++) {              /* 0x3A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                  /* 0x3A3CA tst.w (a1) ; beq.b $3a3fc */
                goto found;
            a1 += 0x180u;                           /* 0x3A3CE lea.l $180(a1),a1 */
        }
    }
    r->d[7] = rd32(m, r->a[7]);                     /* 0x3A3F4/0x3A3D6 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = 0u;                                   /* 0x3A3D8 suba.l a1,a1 */
    r->a[7] += 4u;                                  /* rts */
    return 0u;

found:
    wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x3A3FC move.w d3,(a1) */
    wr32(m, a1 + 4u,                               /* 0x3A3FE move.l table(d3.w*4),$4(a1) */
         rd32(m, 0x0003904Cu + (uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 8u, r->d[0]);                      /* 0x3A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x3A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                        /* 0x3A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                        /* 0x3A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                        /* 0x3A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x3A41C move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x3A422 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                     /* 0x3A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                                   /* tst.l a1 (flags) */
    r->a[7] += 4u;                                  /* rts */
    return a1;
}

int Gl_0864AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t w;

    wr32(m, a4 + 0xA4u, 0x000864BEu);               /* 0x0864AA move.l #$864be,$a4(a4) */
    wr16(m, a4 + 0xB0u, 0u);                        /* 0x0864B2 clr.w $b0(a4) */
    wr32(m, a4 + 0xB4u, 0x0008699Eu);               /* 0x0864B6 move.l #$8699e,$b4(a4) */

    w = (uint16_t)(rd16(m, a4 + 0xB0u) - 1u);       /* 0x0864BE subq.w #$1,$b0(a4) */
    wr16(m, a4 + 0xB0u, w);
    if ((int16_t)w < 0) {                           /* 0x0864C2 bpl.w $8664c */
        a0 = rd32(m, a4 + 0xB4u);                   /* 0x0864C6 movea.l $b4(a4),a0 */
        w = rd16(m, a0);                            /* 0x0864CA move.w (a0)+,$b0(a4) */
        wr16(m, a4 + 0xB0u, w);
        if ((int16_t)w < 0) {                       /* 0x0864CE bmi.b $8649e */
            wr32(m, a4 + 0xA4u, 0x0008664Cu);       /* 0x08649E move.l #$8664c,$a4(a4) */
        } else {
            wr16(m, a4 + 0xB2u, rd16(m, a0 + 2u));  /* 0x0864D0 move.w (a0)+,$b2(a4) */
            wr32(m, a4 + 0xB4u, a0 + 4u);           /* 0x0864D4 move.l a0,$b4(a4) */
        }
    }
    return tail_8664C(m, r);                        /* 0x0864D8 bra.w $8664c */
}
