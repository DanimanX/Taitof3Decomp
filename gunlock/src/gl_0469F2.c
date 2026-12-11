/* ROM 0x0469F2: left-wing burst-fire countdown (0x03C830) and 0x046B56 shared limb frame body. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff,d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff,d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x03C830: spawn one effect sprite via 0x03C61C with scaled sin/cos velocity at A1+0x14/0x18. */
static int sub_3C830(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03C834u);                                       /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] & 0x0003u));       /* 0x03C834 andi.w #$3,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) << 4)); /* 0x03C838 lsl.w #$4,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) + rd16(m, r->a[5] - 0x5CF0u))); /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = set_word(r->d[4], rd16(m, 0x0003C59Cu + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x03C83E move.w $fd5c(pc,d4.w*2),d4 */
    if (rd8(m, r->a[5] - 0x34EFu) == 0u) {                            /* 0x03C844 tst.b -$34ef(a5) ; 0x03C848 beq.w $3c87a */
        wr32(m, r->a[1], 0xFFFFFFFFu);                                /* 0x03C87A move.l #$ffffffff,(a1) */
        r->a[1] = 0u;                                                 /* 0x03C880 suba.l a1,a1 */
        r->a[7] += 4u;                                                /* 0x03C884 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);             /* 0x03C84C move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);             /* 0x03C84E move.b d0,d1 */
    push_long(m, r, 0x03C856u);                                       /* 0x03C850 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[4]); /* 0x03C856 muls.w d4,d0 */
    r->d[0] <<= 6;                                                    /* 0x03C858 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C85C ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);                                /* 0x03C85E move.l d0,$14(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);             /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x03C86Au);                                       /* 0x03C864 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[4]); /* 0x03C86A muls.w d4,d0 */
    r->d[0] <<= 6;                                                    /* 0x03C86C asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C870 ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                                /* 0x03C872 move.l d0,$18(a1) */
    r->a[7] += 4u;                                                    /* 0x03C878 rts */
    return 0;
}

/* ROM 0x025676: push continuation and tail-call 0x025930 after 0x0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                           /* 0x02567A bra.w $25930 */
}

/* 0x046D44 (no capture reaches it yet, not counted) */
static int sub_46D44(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = 0x00002000u;                                            /* 0x046D44 move.l #$2000,d0 */
    push_long(m, r, 0x046D50u);                                       /* 0x046D4A jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u));    /* 0x046D50 addq.w #$2,-$4732(a5) */
    wr8(m, a4 + 0x18Au, 0xFFu);                                       /* 0x046D54 st.b $18a(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a5 - 0x7F0Au) & 1u)); /* 0x046D58..046D5C */
    r->a[0] = 0x00044C0Au;                                            /* 0x046D60 lea.l $44c0a(pc),a0 */
    r->a[2] = a4 + 0x0190u;                                           /* 0x046D64 lea.l $190(a4),a2 */
    push_long(m, r, ret_pc);
    return Gl_044BAA(m, r);                                           /* 0x046D68 jmp $44baa(pc) */
}

/* ROM 0x046B56: shared left-wing frame body (integrates A4+0x190, hitboxes, projection, sprite). */
static int sub_46B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2;
    uint16_t w;

    if (rd8(m, a4 + 0x20Fu) == 0u) {                                  /* 0x046B56 tst.b $20f(a4) ; 0x046B5A bne $46b92 */
        d0 = rd32(m, a4 + 8u) + 0xFFFFBC00u;                          /* 0x046B5C..0x046B62 */
        r->d[1] = rd32(m, a4 + 12u) + rd32(m, a4 + 0x2D0u);           /* 0x046B68 add.l $2d0(a4),d1 */
        d2 = rd32(m, a4 + 16u) + 0xFFFFE000u;                         /* 0x046B6C addi.l #$ffffe000,d2 */
        wr32(m, a4 + 0x190u, d0);                                     /* 0x046B72 movem.l d0-d2,$190(a4) */
        wr32(m, a4 + 0x194u, r->d[1]);
        wr32(m, a4 + 0x198u, d2);
    } else {
        /* 0x046B92 (no capture reaches it yet, not counted) */
        d0 = rd32(m, a4 + 0x19Cu);
        r->d[1] = rd32(m, a4 + 0x1A0u);
        d2 = rd32(m, a4 + 0x1A4u);
        wr32(m, a4 + 0x190u, rd32(m, a4 + 0x190u) + d0);
        wr32(m, a4 + 0x194u, rd32(m, a4 + 0x194u) + r->d[1]);
        wr32(m, a4 + 0x198u, rd32(m, a4 + 0x198u) + d2);
    }

    if ((int16_t)rd16(m, a4 + 0x182u) < 0)                            /* 0x046BA4 tst.w $182(a4) ; 0x046BA8 bmi.w $46c9c */
        goto draw;
    if (rd32(m, a4 + 0x198u) != 0u)                                   /* 0x046BAC tst.l $198(a4) ; 0x046BB0 bne.w $46c70 */
        goto scan;
    if (rd8(m, a4 + 0x18Au) != 0u)                                    /* 0x046BB4 tst.b $18a(a4) ; 0x046BB8 bne.b $46c12 */
        goto box2;

    r->d[2] = rd32(m, a4 + 0x190u);                                   /* 0x046BBA..0x046BD8 */
    r->d[4] = rd32(m, a4 + 0x194u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00000800u;
    r->d[3] += 0x00000800u;
    r->d[4] -= 0x00004800u;
    r->d[5] -= 0x00002000u;
    push_long(m, r, 0x046BE4u);                                       /* 0x046BDE jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                   /* 0x046BE4 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                                    /* 0x046BE6 beq.b $46c12 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                               /* 0x046BE8 tst.b $6f(a4) ; 0x046BEC bne */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046BEE andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x182u, w);                                  /* 0x046BF2 sub.w d0,$182(a4) */
            if ((int16_t)w < 0)
                return -1;                                            /* 0x046D6C (no capture reaches it yet, not counted) */
            if ((int16_t)w <= 0x23) {                                 /* 0x046BFA cmpi.w #$23 ; 0x046C00 bgt */
                if (sub_46D44(m, r, 0x046C06u) < 0)                   /* 0x046C02 jsr $46d44(pc) */
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0)                        /* 0x046C06 tst.w $188(a4) ; 0x046C0A bpl */
            wr16(m, a4 + 0x188u, 1u);                                 /* 0x046C0C move.w #$1,$188(a4) */
    }

box2:
    r->d[2] = rd32(m, a4 + 0x190u);                                   /* 0x046C12..0x046C30 */
    r->d[4] = rd32(m, a4 + 0x194u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00002000u;
    r->d[5] += 0x00003800u;
    push_long(m, r, 0x046C3Cu);                                       /* 0x046C36 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                   /* 0x046C3C move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                                    /* 0x046C3E beq.b $46c70 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                               /* 0x046C40 tst.b $6f(a4) ; 0x046C44 bne */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046C46 andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x182u, w);                                  /* 0x046C4A sub.w d0,$182(a4) */
            if ((int16_t)w < 0)
                return -1;                                            /* 0x046D6C (no capture reaches it yet, not counted) */
            if (rd8(m, a4 + 0x18Au) == 0u && (int16_t)w <= 0x23) {    /* 0x046C52..0x046C5E */
                if (sub_46D44(m, r, 0x046C64u) < 0)                   /* 0x046C60 jsr $46d44(pc) */
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0)                        /* 0x046C64 tst.w $188(a4) ; 0x046C68 bpl */
            wr16(m, a4 + 0x188u, 1u);                                 /* 0x046C6A move.w #$1,$188(a4) */
    }

scan:
    r->a[0] = a4 + 0x1A8u;                                            /* 0x046C70 lea.l $1a8(a4),a0 */
    push_long(m, r, 0x046C7Au);                                       /* 0x046C74 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                    /* 0x046C7A beq.b $46c9c */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                               /* 0x046C7C tst.b $6f(a4) ; 0x046C80 bne */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x046C82..0x046C84 */
            w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x182u, w);                                  /* 0x046C88 sub.w d0,$182(a4) */
            if ((int16_t)w < 0)
                return -1;                                            /* 0x046D6C (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0)                        /* 0x046C90 tst.w $188(a4) ; 0x046C94 bpl */
            wr16(m, a4 + 0x188u, 1u);                                 /* 0x046C96 move.w #$1,$188(a4) */
    }

draw:
    r->d[3] = 0x0000002Au;                                            /* 0x046C9C moveq #$2a,d3 */
    if (rd32(m, a4 + 0x198u) != 0u)                                   /* 0x046C9E tst.l $198(a4) ; 0x046CA2 beq */
        r->d[3] = 0x00000030u;                                        /* 0x046CA4 moveq #$30,d3 */
    w = rd16(m, a4 + 0x188u);                                         /* 0x046CA6 tst.w $188(a4) ; 0x046CAA bmi */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                                       /* 0x046CAC subq.w #$1,$188(a4) */
        wr16(m, a4 + 0x188u, w);
        if ((int16_t)w >= 0)                                          /* 0x046CB0 bmi */
            r->d[3] = 0x00000002u;                                    /* 0x046CB2 moveq #$2,d3 */
    }

    r->a[0] = 0x000C1432u;                                            /* 0x046CB4 lea.l $c1432.l,a0 */
    r->d[0] = rd32(m, a4 + 0x190u);                                   /* 0x046CBA movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    d2 = rd32(m, a4 + 0x198u);                                        /* 0x046CC0 move.l $198(a4),d2 */
    r->d[2] = d2;
    if (d2 == 0u) {                                                   /* 0x046CC4 bne.b $46cce */
        push_long(m, r, 0x046CCCu);                                   /* 0x046CC6 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x046CD4u);                                   /* 0x046CCE jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C141Au;                                            /* 0x046CD4 lea.l $c141a.l,a0 */
    r->d[5] = rd8(m, a4 + 0x18Au) != 0u ? 1u : 0u;                    /* 0x046CDA..046CE2 */
    r->d[0] = rd32(m, a4 + 0x190u);                                   /* 0x046CE4 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    d2 = rd32(m, a4 + 0x198u);                                        /* 0x046CEA move.l $198(a4),d2 */
    r->d[2] = d2;
    if (d2 == 0u) {                                                   /* 0x046CEE bne.b $46cf8 */
        push_long(m, r, 0x046CF6u);                                   /* 0x046CF0 jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] = d2 + 0x00000100u;                                   /* 0x046CF8 addi.l #$100,d2 */
        push_long(m, r, 0x046D04u);                                   /* 0x046CFE jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x18Cu, (uint16_t)r->d[0]);                          /* 0x046D04 movem.w d0-d1,$18c(a4) */
    wr16(m, a4 + 0x18Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x18Bu, (uint8_t)r->d[4]);                            /* 0x046D0A move.b d4,$18b(a4) */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x182u));                /* 0x046D0E move.w $182(a4),d2 */
    if ((int16_t)(uint16_t)r->d[2] < 0) {                             /* 0x046D12 bmi.b $46d42 */
        r->a[7] += 4u;                                                /* 0x046D42 rts */
        return 0;
    }

    r->a[0] = a4 + 0x1A8u;                                            /* 0x046D14 lea.l $1a8(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Cu);       /* 0x046D18 movem.w $18c(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Eu);
    r->d[5] = rd32(m, a4 + 0x190u);                                   /* 0x046D1E movem.l $190(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x194u);
    r->d[7] = rd32(m, a4 + 0x198u);
    if (r->d[7] == 0u)                                                /* 0x046D24 tst.l d7 ; 0x046D26 bne */
        return Gl_0306E6(m, r);                                       /* 0x046D28 jmp $306e6.l */

    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                      /* 0x046D2E swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                                  /* 0x046D30 move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], 6u);                                  /* 0x046D34 move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x18Bu);          /* 0x046D38 move.b $18b(a4),d4 */
    return Gl_030446(m, r);                                           /* 0x046D3C jmp $30446.l */
}

int Gl_0469F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x1ACu) - 1u);                        /* 0x0469F2 subq.w #$1,$1ac(a4) */
    wr16(m, a4 + 0x1ACu, w);
    if ((int16_t)w >= 0)                                              /* 0x0469F6 bpl.w $46b56 */
        return sub_46B56(m, r);

    w = (uint16_t)(rd16(m, a4 + 0x1AEu) - 1u);                        /* 0x0469FA subq.w #$1,$1ae(a4) */
    wr16(m, a4 + 0x1AEu, w);
    if ((int16_t)w < 0) {
        /* 0x046A48 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x184u, 0x00046B56u);
        wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~(1u << 2)));
        return sub_46B56(m, r);
    }

    w = (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 2);                       /* 0x046A00..046A04 */
    w = (uint16_t)(0u - w + 0x000Cu);                                 /* 0x046A06..046A08 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x1ACu, w);                                          /* 0x046A0C move.w d0,$1ac(a4) */

    r->d[0] = rd32(m, a4 + 0x190u) + 0x00000200u;                     /* 0x046A10..046A16 */
    r->d[1] = rd32(m, a4 + 0x194u) - 0x00001200u;                     /* 0x046A1C subi.l #$1200,d1 */
    r->d[4] = 0x00070000u;                                            /* 0x046A22 move.l #$70000,d4 */

    {
        uint16_t d5w = (uint16_t)(rd16(m, a4 + 0x1AEu) - 2u);         /* 0x046A28..046A2C */
        uint16_t d6w = d5w;                                           /* 0x046A2E move.w d5,d6 */
        uint8_t d5b = (uint8_t)((uint8_t)d5w << 4);                   /* 0x046A30 lsl.b #$4,d5 */
        uint8_t d6b = (uint8_t)((uint8_t)d6w << 2);                   /* 0x046A32 lsl.b #$2,d6 */
        d5b = (uint8_t)(d5b + d6b + 0xC0u);                           /* 0x046A34..046A36 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (d5w & 0xFF00u) | d5b;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (d6w & 0xFF00u) | d6b;
    }

    r->a[0] = a4 + 0x0008u;                                           /* 0x046A3A lea.l $8(a4),a0 */
    push_long(m, r, 0x046A44u);                                       /* 0x046A3E jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;
    return sub_46B56(m, r);                                           /* 0x046A44 bra.w $46b56 */
}
