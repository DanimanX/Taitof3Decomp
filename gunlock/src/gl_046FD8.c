/* ROM 0x046FD8: right-wing burst-fire countdown (0x03C830) and 0x047140 shared limb frame body. */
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

/* 0x04732E (no capture reaches it yet, not counted) */
static int sub_4732E(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = 0x00002000u;                                            /* 0x04732E move.l #$2000,d0 */
    push_long(m, r, 0x04733Au);                                       /* 0x047334 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u));    /* 0x04733A addq.w #$2,-$4732(a5) */
    wr8(m, a4 + 0x1BAu, 0xFFu);                                       /* 0x04733E st.b $1ba(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a5 - 0x7F0Au) & 1u)); /* 0x047342..047346 */
    r->a[0] = 0x00044C0Au;                                            /* 0x04734A lea.l $44c0a(pc),a0 */
    r->a[2] = a4 + 0x01C0u;                                           /* 0x04734E lea.l $1c0(a4),a2 */
    push_long(m, r, ret_pc);
    return Gl_044BAA(m, r);                                           /* 0x047352 jmp $44baa(pc) */
}

/* ROM 0x047140: shared right-wing frame body (integrates A4+0x1C0, hitboxes, projection, sprite). */
static int sub_47140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2;
    uint16_t w;

    if (rd8(m, a4 + 0x23Fu) == 0u) {                                  /* 0x047140 tst.b $23f(a4) ; 0x047144 bne $4717c */
        d0 = rd32(m, a4 + 8u) + 0x00004400u;                          /* 0x047146..04714C */
        r->d[1] = rd32(m, a4 + 12u) + rd32(m, a4 + 0x2D4u);           /* 0x047152 add.l $2d4(a4),d1 */
        d2 = rd32(m, a4 + 16u) + 0xFFFFE000u;                         /* 0x047156 addi.l #$ffffe000,d2 */
        wr32(m, a4 + 0x1C0u, d0);                                     /* 0x04715C movem.l d0-d2,$1c0(a4) */
        wr32(m, a4 + 0x1C4u, r->d[1]);
        wr32(m, a4 + 0x1C8u, d2);
    } else {
        /* 0x04717C (no capture reaches it yet, not counted) */
        d0 = rd32(m, a4 + 0x1CCu);
        r->d[1] = rd32(m, a4 + 0x1D0u);
        d2 = rd32(m, a4 + 0x1D4u);
        wr32(m, a4 + 0x1C0u, rd32(m, a4 + 0x1C0u) + d0);
        wr32(m, a4 + 0x1C4u, rd32(m, a4 + 0x1C4u) + r->d[1]);
        wr32(m, a4 + 0x1C8u, rd32(m, a4 + 0x1C8u) + d2);
    }

    if ((int16_t)rd16(m, a4 + 0x1B2u) < 0)                            /* 0x04718E tst.w $1b2(a4) ; 0x047192 bmi.w $47286 */
        goto draw;
    if (rd32(m, a4 + 0x1C8u) != 0u)                                   /* 0x047196 tst.l $1c8(a4) ; 0x04719A bne.w $4725a */
        goto scan;
    if (rd8(m, a4 + 0x1BAu) != 0u)                                    /* 0x04719E tst.b $1ba(a4) ; 0x0471A2 bne.b $471fc */
        goto box2;

    r->d[2] = rd32(m, a4 + 0x1C0u);                                   /* 0x0471A4..0x0471C2 */
    r->d[4] = rd32(m, a4 + 0x1C4u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00000800u;
    r->d[3] += 0x00000800u;
    r->d[4] -= 0x00004800u;
    r->d[5] -= 0x00002000u;
    push_long(m, r, 0x0471CEu);                                       /* 0x0471C8 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                   /* 0x0471CE move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                                    /* 0x0471D0 beq.b $471fc */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                               /* 0x0471D2 tst.b $6f(a4) ; 0x0471D6 bne */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x0471D8 andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1B2u, w);                                  /* 0x0471DC sub.w d0,$1b2(a4) */
            if ((int16_t)w < 0)
                return -1;                                            /* 0x047356 (no capture reaches it yet, not counted) */
            if ((int16_t)w <= 0x23) {                                 /* 0x0471E4 cmpi.w #$23 ; 0x0471EA bgt */
                if (sub_4732E(m, r, 0x0471F0u) < 0)                   /* 0x0471EC jsr $4732e(pc) */
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)                        /* 0x0471F0 tst.w $1b8(a4) ; 0x0471F4 bpl */
            wr16(m, a4 + 0x1B8u, 1u);                                 /* 0x0471F6 move.w #$1,$1b8(a4) */
    }

box2:
    r->d[2] = rd32(m, a4 + 0x1C0u);                                   /* 0x0471FC..0x04721A */
    r->d[4] = rd32(m, a4 + 0x1C4u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00002000u;
    r->d[5] += 0x00003800u;
    push_long(m, r, 0x047226u);                                       /* 0x047220 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                   /* 0x047226 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                                    /* 0x047228 beq.b $4725a */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                               /* 0x04722A tst.b $6f(a4) ; 0x04722E bne */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x047230 andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1B2u, w);                                  /* 0x047234 sub.w d0,$1b2(a4) */
            if ((int16_t)w < 0)
                return -1;                                            /* 0x047356 (no capture reaches it yet, not counted) */
            if (rd8(m, a4 + 0x1BAu) == 0u && (int16_t)w <= 0x23) {    /* 0x04723C..0x047248 */
                if (sub_4732E(m, r, 0x04724Eu) < 0)                   /* 0x04724A jsr $4732e(pc) */
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)                        /* 0x04724E tst.w $1b8(a4) ; 0x047252 bpl */
            wr16(m, a4 + 0x1B8u, 1u);                                 /* 0x047254 move.w #$1,$1b8(a4) */
    }

scan:
    r->a[0] = a4 + 0x1D8u;                                            /* 0x04725A lea.l $1d8(a4),a0 */
    push_long(m, r, 0x047264u);                                       /* 0x04725E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                    /* 0x047264 beq.b $47286 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                               /* 0x047266 tst.b $6f(a4) ; 0x04726A bne */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x04726C..0x04726E */
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1B2u, w);                                  /* 0x047272 sub.w d0,$1b2(a4) */
            if ((int16_t)w < 0)
                return -1;                                            /* 0x047356 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)                        /* 0x04727A tst.w $1b8(a4) ; 0x04727E bpl */
            wr16(m, a4 + 0x1B8u, 1u);                                 /* 0x047280 move.w #$1,$1b8(a4) */
    }

draw:
    r->d[3] = 0x0000002Au;                                            /* 0x047286 moveq #$2a,d3 */
    if (rd32(m, a4 + 0x1C8u) != 0u)                                   /* 0x047288 tst.l $1c8(a4) ; 0x04728C beq */
        r->d[3] = 0x00000030u;                                        /* 0x04728E moveq #$30,d3 */
    w = rd16(m, a4 + 0x1B8u);                                         /* 0x047290 tst.w $1b8(a4) ; 0x047294 bmi */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                                       /* 0x047296 subq.w #$1,$1b8(a4) */
        wr16(m, a4 + 0x1B8u, w);
        if ((int16_t)w >= 0)                                          /* 0x04729A bmi */
            r->d[3] = 0x00000002u;                                    /* 0x04729C moveq #$2,d3 */
    }

    r->a[0] = 0x000C1438u;                                            /* 0x04729E lea.l $c1438.l,a0 */
    r->d[0] = rd32(m, a4 + 0x1C0u);                                   /* 0x0472A4 movem.l $1c0(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1C4u);
    d2 = rd32(m, a4 + 0x1C8u);                                        /* 0x0472AA move.l $1c8(a4),d2 */
    r->d[2] = d2;
    if (d2 == 0u) {                                                   /* 0x0472AE bne.b $472b8 */
        push_long(m, r, 0x0472B6u);                                   /* 0x0472B0 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0472BEu);                                   /* 0x0472B8 jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C1426u;                                            /* 0x0472BE lea.l $c1426.l,a0 */
    r->d[5] = rd8(m, a4 + 0x1BAu) != 0u ? 1u : 0u;                    /* 0x0472C4..0472CC */
    r->d[0] = rd32(m, a4 + 0x1C0u);                                   /* 0x0472CE movem.l $1c0(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1C4u);
    d2 = rd32(m, a4 + 0x1C8u);                                        /* 0x0472D4 move.l $1c8(a4),d2 */
    r->d[2] = d2;
    if (d2 == 0u) {                                                   /* 0x0472D8 bne.b $472e2 */
        push_long(m, r, 0x0472E0u);                                   /* 0x0472DA jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] = d2 + 0x00000100u;                                   /* 0x0472E2 addi.l #$100,d2 */
        push_long(m, r, 0x0472EEu);                                   /* 0x0472E8 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x1BCu, (uint16_t)r->d[0]);                          /* 0x0472EE movem.w d0-d1,$1bc(a4) */
    wr16(m, a4 + 0x1BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x1BBu, (uint8_t)r->d[4]);                            /* 0x0472F4 move.b d4,$1bb(a4) */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x1B2u));                /* 0x0472F8 move.w $1b2(a4),d2 */
    if ((int16_t)(uint16_t)r->d[2] < 0) {                             /* 0x0472FC bmi.b $4732c */
        r->a[7] += 4u;                                                /* 0x04732C rts */
        return 0;
    }

    r->a[0] = a4 + 0x1D8u;                                            /* 0x0472FE lea.l $1d8(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BCu);       /* 0x047302 movem.w $1bc(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BEu);
    r->d[5] = rd32(m, a4 + 0x1C0u);                                   /* 0x047308 movem.l $1c0(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x1C4u);
    r->d[7] = rd32(m, a4 + 0x1C8u);
    if (r->d[7] == 0u)                                                /* 0x04730E tst.l d7 ; 0x047310 bne */
        return Gl_0306E6(m, r);                                       /* 0x047312 jmp $306e6.l */

    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                      /* 0x047318 swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                                  /* 0x04731A move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], 6u);                                  /* 0x04731E move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x1BBu);          /* 0x047322 move.b $1bb(a4),d4 */
    return Gl_030446(m, r);                                           /* 0x047326 jmp $30446.l */
}

int Gl_046FD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x1DCu) - 1u);                        /* 0x046FD8 subq.w #$1,$1dc(a4) */
    wr16(m, a4 + 0x1DCu, w);
    if ((int16_t)w >= 0)                                              /* 0x046FDC bpl.w $47140 */
        return sub_47140(m, r);

    w = (uint16_t)(rd16(m, a4 + 0x1DEu) - 1u);                        /* 0x046FE0 subq.w #$1,$1de(a4) */
    wr16(m, a4 + 0x1DEu, w);
    if ((int16_t)w < 0) {
        /* 0x047030 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x1B4u, 0x00047140u);
        wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~(1u << 3)));
        return sub_47140(m, r);
    }

    w = (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 2);                       /* 0x046FE6..046FEA */
    w = (uint16_t)(0u - w + 0x000Cu);                                 /* 0x046FEC..046FEE */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x1DCu, w);                                          /* 0x046FF2 move.w d0,$1dc(a4) */

    r->d[0] = rd32(m, a4 + 0x1C0u) - 0x00000200u;                     /* 0x046FF6..046FFC */
    r->d[1] = rd32(m, a4 + 0x1C4u) - 0x00001200u;                     /* 0x047002 subi.l #$1200,d1 */
    r->d[4] = 0x00070000u;                                            /* 0x047008 move.l #$70000,d4 */

    {
        uint16_t d5w = (uint16_t)(0u - rd16(m, a4 + 0x1DEu) + 2u);    /* 0x04700E..047014 */
        uint16_t d6w = d5w;                                           /* 0x047016 move.w d5,d6 */
        uint8_t d5b = (uint8_t)((uint8_t)d5w << 4);                   /* 0x047018 lsl.b #$4,d5 */
        uint8_t d6b = (uint8_t)((uint8_t)d6w << 2);                   /* 0x04701A lsl.b #$2,d6 */
        d5b = (uint8_t)(d5b + d6b + 0xC0u);                           /* 0x04701C..04701E */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (d5w & 0xFF00u) | d5b;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (d6w & 0xFF00u) | d6b;
    }

    r->a[0] = a4 + 0x0008u;                                           /* 0x047022 lea.l $8(a4),a0 */
    push_long(m, r, 0x04702Cu);                                       /* 0x047026 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;
    return sub_47140(m, r);                                           /* 0x04702C bra.w $47140 */
}
