/* ROM 0x0865C4: one step of the shared effect coroutine: seed the 0x40-frame
 * countdown from the global speed word, tick the 0x49E5C/0x49E7C sub-emitter
 * and, once the countdown runs out, spawn effect type 0xC via 0x3A51A; then
 * fall into the common tail at 0x08664C. */
#include "gl_auto.h"

static uint32_t s_3A3B8(const f3mem_t *m, f3regs_t *r);
static uint32_t s_3A51A(const f3mem_t *m, f3regs_t *r);
static void s_49E5C(const f3mem_t *m, f3regs_t *r);
static int s_49E7C(const f3mem_t *m, f3regs_t *r);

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

/* ROM 0x49E5C: restart the sub-emitter state at A3: mode byte 0, frame count
 * from D0's low byte, phase counter 0. */
static void s_49E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    wr8(m, a3, 0u);                                 /* 0x49E5C sf.b (a3) */
    wr8(m, a3 + 1u, (uint8_t)r->d[0]);              /* 0x49E5E move.b d0,$1(a3) */
    wr16(m, a3 + 2u, 0u);                           /* 0x49E62 clr.w $2(a3) */
    r->a[7] += 4u;                                  /* 0x49E66 rts */
}

/* ROM 0x49E7C: tick the sub-emitter at A3 and emit its next particle through
 * 0x2D184 (mode byte clear) or 0x2DD84 (mode byte set). Tail-called. */
static int s_49E7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint16_t d5;
    uint8_t b;

    r->d[7] = 0u;                                   /* 0x49E7C moveq #$0,d7 */
    b = rd8(m, a3 + 1u);                            /* 0x49E88 tst.b $1(a3) ; bmi.b $49e86 */
    if (b & 0x80u) {
        r->a[7] += 4u;                              /* 0x49E86 rts */
        return 0;
    }
    if (rd8(m, a5 - 0x34EFu) == 0u ||               /* 0x49E8E tst.b -$34ef(a5) ; beq.b $49e80 */
        rd8(m, a5 - 0x5CE4u) != 0u) {               /* 0x49E94 tst.b -$5ce4(a5) ; bne.b $49e80 */
        wr16(m, a3 + 1u, 0xFFFFu);                  /* 0x49E80 move.w #$ffff,$1(a3) */
        r->a[7] += 4u;                              /* 0x49E86 rts */
        return 0;
    }
    b = (uint8_t)(b - 1u);                          /* 0x49E9A subq.b #$1,$1(a3) */
    wr8(m, a3 + 1u, b);
    if (b & 0x80u) {                                /* 0x49E9E bmi.b $49e86 */
        r->a[7] += 4u;                              /* 0x49E86 rts */
        return 0;
    }
    r->d[3] = 0xCu;                                 /* 0x49EA0 moveq #$c,d3 */
    r->d[5] = 0u;                                   /* 0x49EA2 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 1u); /* 0x49EA4 move.b $1(a3),d5 */
    d5 = (uint16_t)r->d[5];
    if (d5 > 0x11u) {                               /* 0x49EA8 cmpi.w #$11,d5 ; 0x49EAC bls.b $49eb6 */
        d5 = (uint16_t)((d5 & 1u) + 0x12u);         /* 0x49EAE andi.w #$1,d5 ; 0x49EB2 addi.w #$12,d5 */
    }
    d5 = rd16(m, 0x00049F26u + d5 * 2u);            /* 0x49EB6 move.w $6e(a16,d5.w*2),d5 */
    r->d[5] = set_word(r->d[5], d5);
    r->a[0] = rd32(m, 0x00049F1Au + (uint32_t)(uint16_t)r->d[7] * 4u); /* 0x49EBC movea.l $5c(a16,d7.w*4),a0 */
    wr16(m, a3 + 2u, (uint16_t)(rd16(m, a3 + 2u) + 1u)); /* 0x49EC2 addq.w #$1,$2(a3) */
    if (rd16(m, a3 + 2u) >= 0x000Au)                /* 0x49EC6 cmpi.w #$a,$2(a3) ; 0x49ECC bcs.b $49ed2 */
        wr16(m, a3 + 2u, 0u);                       /* 0x49ECE clr.w $2(a3) */
    if (rd8(m, a3) == 0u) {                         /* 0x49ED2 tst.b (a3) ; 0x49ED4 bne.b $49ef8 */
        push_long(m, r, r->d[1]);                   /* 0x49ED6 movem.l d0-d1,-(a7) */
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x00049EE0u);
        if (Gl_02D184(m, r) < 0)
            return -1;                              /* 0x49EDA jsr $2d184 */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x49EE0 movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[3] = 0xCu;                             /* 0x49EE4 moveq #$c,d3 */
        r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a3 + 2u) >> 1)); /* 0x49EE6..0x49EEA */
        r->a[0] = 0x000C0BF6u;                      /* 0x49EEC lea.l $c0bf6.l,a0 */
        return Gl_02D184(m, r);                     /* 0x49EF2 jmp $2d184.l */
    }
    push_long(m, r, r->d[1]);                       /* 0x49EF8 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00049F02u);
    if (Gl_02DD84(m, r) < 0)                        /* 0x49EFC jsr $2dd84 */
        return -1;
    r->d[0] = rd32(m, r->a[7]);                     /* 0x49F02 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[3] = 0xCu;                                 /* 0x49F06 moveq #$c,d3 */
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a3 + 2u) >> 1)); /* 0x49F08..0x49F0C */
    r->a[0] = 0x000C0BF6u;                          /* 0x49F0E lea.l $c0bf6.l,a0 */
    return Gl_02DD84(m, r);                         /* 0x49F14 jmp $2dd84.l */
}

/* ROM 0x3A51A: allocate one of the 32 0x80-stride effect slots (alternating
 * direction each call) and initialise it from D0-D4 / D3's table entry.
 * Returns the slot in A1 (0 when all slots are busy). */
static uint32_t s_3A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;

    push_long(m, r, r->d[7]);                       /* 0x3A51A move.l d7,-(a7) */
    b = (uint8_t)(rd8(m, a5 + 0x620Au) ^ 0xFFu);    /* 0x3A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, b);
    if (b & 0x80u) {                                /* 0x3A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                           /* 0x3A540 lea.l $419a08.l,a1 */
        for (i = 0u; i < 0x20u; i++) {              /* 0x3A546 move.w #$1f,d7 */
            a1 -= 0x80u;                            /* 0x3A54A lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u)                  /* 0x3A54E tst.w (a1) ; beq.b $3a55e */
                goto found;
        }
    } else {
        a1 = 0x00418A08u;                           /* 0x3A522 lea.l $418a08.l,a1 */
        for (i = 0u; i < 0x20u; i++) {              /* 0x3A528 move.w #$1f,d7 */
            if (rd16(m, a1) == 0u)                  /* 0x3A52C tst.w (a1) ; beq.b $3a55e */
                goto found;
            a1 += 0x80u;                            /* 0x3A530 lea.l $80(a1),a1 */
        }
    }
    r->d[7] = rd32(m, r->a[7]);                     /* 0x3A556/0x3A538 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = 0u;                                   /* 0x3A53A/0x3A558 suba.l a1,a1 */
    r->a[7] += 4u;                                  /* rts */
    return 0u;

found:
    wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x3A55E move.w d3,(a1) */
    wr32(m, a1 + 4u,                               /* 0x3A560 move.l table(d3.w*4),$4(a1) */
         rd32(m, 0x00039434u + (uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 8u, r->d[0]);                      /* 0x3A568 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x3A56E move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                        /* 0x3A572 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                        /* 0x3A576 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                        /* 0x3A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x3A57E move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x3A584 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                     /* 0x3A58A move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                                   /* tst.l a1 (flags) */
    r->a[7] += 4u;                                  /* rts */
    return a1;
}

int Gl_0865C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    wr32(m, a4 + 0xA4u, 0x000865E6u);               /* 0x0865C4 move.l #$865e6,$a4(a4) */
    w = (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 1);     /* 0x0865CC move.w -$5cf0(a5),d0 */
    w = (uint16_t)(0u - w);                         /* 0x0865D0 lsr.w #$1,d0 ; 0x0865D2 neg.w d0 */
    w = (uint16_t)(w + 0x0040u);                    /* 0x0865D4 addi.w #$40,d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0xA0u, w);                         /* 0x0865D8 move.w d0,$a0(a4) */
    r->a[3] = a4 + 0xB8u;                           /* 0x0865DC lea.l $b8(a4),a3 */
    push_long(m, r, 0x000865E6u);                   /* 0x0865E0 jsr $49e5c */
    s_49E5C(m, r);

    if (rd8(m, a5 - 0x34EFu) == 0u)                 /* 0x0865E6 tst.b -$34ef(a5) ; beq.w $8649e */
        goto finish;
    w = (uint16_t)(rd16(m, a4 + 0xA0u) - 1u);       /* 0x0865EE subq.w #$1,$a0(a4) */
    wr16(m, a4 + 0xA0u, w);
    if ((int16_t)w >= 0) {                          /* 0x0865F2 bmi.b $86614 */
        r->d[0] = rd32(m, a4 + 8u);                 /* 0x0865F4 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[0] += 0x00002200u;                     /* 0x0865FA addi.l #$2200,d0 */
        r->d[1] -= 0x00003800u;                     /* 0x086600 subi.l #$3800,d1 */
        r->a[3] = a4 + 0xB8u;                       /* 0x086606 lea.l $b8(a4),a3 */
        push_long(m, r, 0x00086610u);               /* 0x08660A jsr $49e7c */
        if (s_49E7C(m, r) < 0)
            return -1;
        return tail_8664C(m, r);                    /* 0x086610 bra.w $8664c */
    }

    /* 0x086614 */
    r->d[0] = rd32(m, a4 + 8u);                     /* 0x086614 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[0] += 0x00002200u;                         /* 0x08661A addi.l #$2200,d0 */
    r->d[1] -= 0x00003800u;                         /* 0x086620 subi.l #$3800,d1 */
    r->d[3] = 0xCu;                                 /* 0x086626 moveq #$c,d3 */
    r->d[4] = 0x01000010u;                          /* 0x086628 move.l #$1000010,d4 */
    push_long(m, r, 0x00086634u);                   /* 0x08662E jsr $3a51a */
    {
        uint32_t a1 = s_3A51A(m, r);

        if (a1 == 0u)                               /* 0x086634 beq.w $8649e */
            goto finish;
        r->a[1] = a1;
        r->a[0] = a4 + 8u;                          /* 0x086638 lea.l $8(a4),a0 */
        wr32(m, a1 + 0x60u, r->a[0]);               /* 0x08663C move.l a0,$60(a1) */
        r->a[0] = a4 + 0xAEu;                       /* 0x086640 lea.l $ae(a4),a0 */
        wr32(m, a1 + 0x3Cu, r->a[0]);               /* 0x086644 move.l a0,$3c(a1) */
    }

finish:
    wr32(m, a4 + 0xA4u, 0x0008664Cu);               /* 0x08649E move.l #$8664c,$a4(a4) */
    return tail_8664C(m, r);                        /* 0x086648 bra.w $8649e */
}
