/* ROM 0x046F06: entry of the 0x046F06 sub-state: when bit 1 of A4+0x6C is set it
 * re-arms the 0x046F2A state, sets the A4+0x1DE step count from the A5-0x5CF0
 * frame word and clears A4+0x1DC, then falls straight into the 0x046F2A body. */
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

/* ROM 0x03C830: build one shadow sprite: pick the frame via 0x03C61C, scale the
 * 0x3C59C table entry by the sin/cos of D5 and store the two 0x14/0x18(a1)
 * offsets. A zero A5-0x34EF kills the record (long 0xFFFFFFFF at (a1), a1 = 0). */
static int sub_3C830(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03C834u);                                       /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] & 0x0003u); /* 0x03C834 andi.w #$3,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((r->d[4] & 0xFFFFu) << 4);                   /* 0x03C838 lsl.w #$4,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((r->d[4] & 0xFFFFu) + rd16(m, r->a[5] - 0x5CF0u)); /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              rd16(m, 0x0003C59Cu + (uint32_t)((uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x03C83E move.w $fd5c(pc,d4.w*2),d4 */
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
    r->d[0] = r->d[0] << 6;                                           /* 0x03C858 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C85C ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);                                /* 0x03C85E move.l d0,$14(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu);             /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x03C86Au);                                       /* 0x03C864 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[4]); /* 0x03C86A muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                                           /* 0x03C86C asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x03C870 ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                                /* 0x03C872 move.l d0,$18(a1) */
    r->a[7] += 4u;                                                    /* 0x03C878 rts (after tst.l a1) */
    return 0;
}

/* ROM 0x025676: push the continuation and tail-call 0x025930 after 0x0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                           /* 0x02567A bra.w $25930 */
}

/* ROM 0x04732E: "just hit" transition: award 0x2000, bump the A5-0x4732
 * counter, set A4+0x1ba and hand the record at A4+0x1C0 to 0x044BAA. */
static int sub_4732E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0x00002000u;                                            /* 0x04732E move.l #$2000,d0 */
    push_long(m, r, 0x04733Au);                                       /* 0x047334 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u,
         (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u));                 /* 0x04733A addq.w #$2,-$4732(a5) */
    wr8(m, a4 + 0x1BAu, 0xFFu);                                       /* 0x04733E st.b $1ba(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, r->a[5] - 0x7F0Au) & 0x0001u);        /* 0x047342 move.w -$7f0a(a5),d3 ; 0x047346 andi.w #$1 */
    r->a[0] = 0x00044C0Au;                                            /* 0x04734A lea.l $44c0a(pc),a0 */
    r->a[2] = a4 + 0x01C0u;                                           /* 0x04734E lea.l $1c0(a4),a2 */
    /* 0x047352 jmp $44baa(pc): 0x044BAA is not translated. */
    return -1;
}

/* ROM 0x047140: shared frame body: integrates A4+0x1C0..0x1C8 into the
 * position, runs the two hit boxes through 0x025676 plus the mask test
 * 0x0307F8, draws A4+0x1C0..0x1C8 through 0x02D904/0x029AB2 and
 * 0x02DB44/0x029BD8 and hands the sprite setup to 0x0306E6 or 0x030446. */
static int sub_47140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if (rd8(m, a4 + 0x23Fu) != 0u) {                                   /* 0x047140 tst.b $23f(a4) ; 0x047144 bne.b $4717c */
        goto l_4717C;
    }
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x047146 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0x00004400u;                                            /* 0x04714C addi.l #$4400,d0 */
    r->d[1] += rd32(m, a4 + 0x2D4u);                                   /* 0x047152 add.l $2d4(a4),d1 */
    r->d[2] += 0xFFFFE000u;                                            /* 0x047156 addi.l #$ffffe000,d2 */
    wr32(m, a4 + 0x1C0u, r->d[0]);                                     /* 0x04715C movem.l d0-d2,$1c0(a4) */
    wr32(m, a4 + 0x1C4u, r->d[1]);
    wr32(m, a4 + 0x1C8u, r->d[2]);
    goto l_4718E;                                                      /* 0x047162 bra.b $4718e */


    r->d[0] = rd32(m, a4 + 0x1CCu);                                    /* 0x047164 movem.l $1cc(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1D0u);
    r->d[2] = rd32(m, a4 + 0x1D4u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x04716A asr.l #$4,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x04716C asr.l #$4,d1 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 4);                       /* 0x04716E asr.l #$4,d2 */
    wr32(m, a4 + 0x1CCu, rd32(m, a4 + 0x1CCu) - r->d[0]);              /* 0x047170 sub.l d0,$1cc(a4) */
    wr32(m, a4 + 0x1D0u, rd32(m, a4 + 0x1D0u) - r->d[1]);              /* 0x047174 sub.l d1,$1d0(a4) */
    wr32(m, a4 + 0x1D4u, rd32(m, a4 + 0x1D4u) - r->d[2]);              /* 0x047178 sub.l d2,$1d4(a4) */

l_4717C:
    r->d[0] = rd32(m, a4 + 0x1CCu);                                    /* 0x04717C movem.l $1cc(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1D0u);
    r->d[2] = rd32(m, a4 + 0x1D4u);
    wr32(m, a4 + 0x1C0u, rd32(m, a4 + 0x1C0u) + r->d[0]);              /* 0x047182 add.l d0,$1c0(a4) */
    wr32(m, a4 + 0x1C4u, rd32(m, a4 + 0x1C4u) + r->d[1]);              /* 0x047186 add.l d1,$1c4(a4) */
    wr32(m, a4 + 0x1C8u, rd32(m, a4 + 0x1C8u) + r->d[2]);              /* 0x04718A add.l d2,$1c8(a4) */

l_4718E:
    if ((int16_t)rd16(m, a4 + 0x1B2u) < 0)                             /* 0x04718E tst.w $1b2(a4) ; 0x047192 bmi.w $47286 */
        goto l_47286;
    if (rd32(m, a4 + 0x1C8u) != 0u)                                    /* 0x047196 tst.l $1c8(a4) ; 0x04719A bne.w $4725a */
        goto l_4725A;
    if (rd8(m, a4 + 0x1BAu) == 0u) {                                   /* 0x04719E tst.b $1ba(a4) ; 0x0471A2 bne.b $471fc */
        r->d[2] = rd32(m, a4 + 0x1C0u);                                /* 0x0471A4 move.l $1c0(a4),d2 */
        r->d[4] = rd32(m, a4 + 0x1C4u);                                /* 0x0471A8 move.l $1c4(a4),d4 */
        r->d[3] = r->d[2];                                             /* 0x0471AC move.l d2,d3 */
        r->d[5] = r->d[4];                                             /* 0x0471AE move.l d4,d5 */
        r->d[2] -= 0x00000800u;                                        /* 0x0471B0 subi.l #$800,d2 */
        r->d[3] += 0x00000800u;                                        /* 0x0471B6 addi.l #$800,d3 */
        r->d[4] -= 0x00004800u;                                        /* 0x0471BC subi.l #$4800,d4 */
        r->d[5] -= 0x00002000u;                                        /* 0x0471C2 subi.l #$2000,d5 */
        push_long(m, r, 0x0471CEu);                                    /* 0x0471C8 jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x0471CE move.w d1,d0 */
        if ((r->d[1] & 0xFFFFu) == 0u) {                               /* 0x0471D0 beq.b $471fc */
            goto l_471FC;
        }
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                /* 0x0471D2 tst.b $6f(a4) ; 0x0471D6 bne */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x0471D8 andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);  /* 0x0471DC sub.w d0,$1b2(a4) */
            wr16(m, a4 + 0x1B2u, w);
            if ((int16_t)w < 0)                                        /* 0x0471E0 bmi.w $47356 */
                return -1;                    /* 0x047356: not translated */
            if ((int16_t)rd16(m, a4 + 0x1B2u) <= 0x23) {               /* 0x0471E4 cmpi.w #$23,$1b2(a4) ; 0x0471EA bgt */
                push_long(m, r, 0x0471F0u);                            /* 0x0471EC jsr $4732e(pc) */
                if (sub_4732E(m, r) < 0)
                    return -1;
            }
        }

        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)                         /* 0x0471F0 tst.w $1b8(a4) ; 0x0471F4 bpl */
            wr16(m, a4 + 0x1B8u, 0x0001u);                             /* 0x0471F6 move.w #$1,$1b8(a4) */
    }
l_471FC:
    r->d[2] = rd32(m, a4 + 0x1C0u);                                    /* 0x0471FC move.l $1c0(a4),d2 */
    r->d[4] = rd32(m, a4 + 0x1C4u);                                    /* 0x047200 move.l $1c4(a4),d4 */
    r->d[3] = r->d[2];                                                 /* 0x047204 move.l d2,d3 */
    r->d[5] = r->d[4];                                                 /* 0x047206 move.l d4,d5 */
    r->d[2] -= 0x00001000u;                                            /* 0x047208 subi.l #$1000,d2 */
    r->d[3] += 0x00001000u;                                            /* 0x04720E addi.l #$1000,d3 */
    r->d[4] -= 0x00002000u;                                            /* 0x047214 subi.l #$2000,d4 */
    r->d[5] += 0x00003800u;                                            /* 0x04721A addi.l #$3800,d5 */
    push_long(m, r, 0x047226u);                                        /* 0x047220 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);           /* 0x047226 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u)                                     /* 0x047228 beq.b $4725a */
        goto l_4725A;
    if (rd8(m, a4 + 0x6Fu) == 0u) {                                    /* 0x04722A tst.b $6f(a4) ; 0x04722E bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x047230 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);      /* 0x047234 sub.w d0,$1b2(a4) */
        wr16(m, a4 + 0x1B2u, w);
        if ((int16_t)w < 0)                                            /* 0x047238 bmi.w $47356 */
            return -1;                        /* 0x047356: not translated */
        if (rd8(m, a4 + 0x1BAu) == 0u) {                               /* 0x04723C tst.b $1ba(a4) ; 0x047240 bne */
            if ((int16_t)rd16(m, a4 + 0x1B2u) <= 0x23) {               /* 0x047242 cmpi.w #$23,$1b2(a4) ; 0x047248 bgt */
                push_long(m, r, 0x04724Eu);                            /* 0x04724A jsr $4732e(pc) */
                if (sub_4732E(m, r) < 0)
                    return -1;
            }
        }
    }

    if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)                             /* 0x04724E tst.w $1b8(a4) ; 0x047252 bpl */
        wr16(m, a4 + 0x1B8u, 0x0001u);                                 /* 0x047254 move.w #$1,$1b8(a4) */

l_4725A:
    r->a[0] = a4 + 0x01D8u;                                            /* 0x04725A lea.l $1d8(a4),a0 */
    push_long(m, r, 0x047264u);                                        /* 0x04725E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                                   /* 0x047264 beq.b $47286 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                /* 0x047266 tst.b $6f(a4) ; 0x04726A bne */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);   /* 0x04726C move.w d1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x04726E andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);  /* 0x047272 sub.w d0,$1b2(a4) */
            wr16(m, a4 + 0x1B2u, w);
            if ((int16_t)w < 0)                                        /* 0x047276 bmi.w $47356 */
                return -1;                    /* 0x047356: not translated */
        }
        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)                         /* 0x04727A tst.w $1b8(a4) ; 0x04727E bpl */
            wr16(m, a4 + 0x1B8u, 0x0001u);                             /* 0x047280 move.w #$1,$1b8(a4) */
    }

l_47286:
    r->d[3] = 0x0000002Au;                                             /* 0x047286 moveq #$2a,d3 */
    if (rd32(m, a4 + 0x1C8u) != 0u)                                    /* 0x047288 tst.l $1c8(a4) ; 0x04728C beq */
        r->d[3] = 0x00000030u;                                         /* 0x04728E moveq #$30,d3 */
    if ((int16_t)rd16(m, a4 + 0x1B8u) >= 0) {                          /* 0x047290 tst.w $1b8(a4) ; 0x047294 bmi */
        w = (uint16_t)(rd16(m, a4 + 0x1B8u) - 1u);                     /* 0x047296 subq.w #$1,$1b8(a4) */
        wr16(m, a4 + 0x1B8u, w);
        if ((int16_t)w >= 0)                                           /* 0x04729A bmi.b $4729e */
            r->d[3] = 0x00000002u;                                     /* 0x04729C moveq #$2,d3 */
    }


    r->a[0] = 0x000C1438u;                                             /* 0x04729E lea.l $c1438.l,a0 */
    r->d[0] = rd32(m, a4 + 0x1C0u);                                    /* 0x0472A4 movem.l $1c0(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1C4u);
    r->d[2] = rd32(m, a4 + 0x1C8u);                                    /* 0x0472AA move.l $1c8(a4),d2 */
    if (r->d[2] == 0u) {                                               /* 0x0472AE bne.b $472b8 */
        push_long(m, r, 0x0472B6u);                                    /* 0x0472B0 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0472BEu);                                    /* 0x0472B8 jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C1426u;                                             /* 0x0472BE lea.l $c1426.l,a0 */
    r->d[5] = 0u;                                                      /* 0x0472C4 moveq #$0,d5 */
    if (rd8(m, a4 + 0x1BAu) != 0u)                                     /* 0x0472C6 tst.b $1ba(a4) ; 0x0472CA beq */
        r->d[5] = 1u;                                                  /* 0x0472CC moveq #$1,d5 */
    r->d[0] = rd32(m, a4 + 0x1C0u);                                    /* 0x0472CE movem.l $1c0(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1C4u);
    r->d[2] = rd32(m, a4 + 0x1C8u);                                    /* 0x0472D4 move.l $1c8(a4),d2 */
    if (r->d[2] == 0u) {                                               /* 0x0472D8 bne.b $472e2 */
        push_long(m, r, 0x0472E0u);                                    /* 0x0472DA jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += 0x00000100u;                                        /* 0x0472E2 addi.l #$100,d2 */
        push_long(m, r, 0x0472EEu);                                    /* 0x0472E8 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x1BCu, (uint16_t)r->d[0]);                           /* 0x0472EE movem.w d0-d1,$1bc(a4) */
    wr16(m, a4 + 0x1BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x1BBu, (uint8_t)r->d[4]);                             /* 0x0472F4 move.b d4,$1bb(a4) */
    if ((int16_t)rd16(m, a4 + 0x1B2u) < 0) {                           /* 0x0472F8 move.w $1b2(a4),d2 ; 0x0472FC bmi */
        r->a[7] += 4u;                                                 /* 0x04732C rts */
        return 0;
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x1B2u);          /* 0x0472F8 move.w $1b2(a4),d2 */
    r->a[0] = a4 + 0x01D8u;                                            /* 0x0472FE lea.l $1d8(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BCu);        /* 0x047302 movem.w $1bc(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BEu);
    r->d[5] = rd32(m, a4 + 0x1C0u);                                    /* 0x047308 movem.l $1c0(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x1C4u);
    r->d[7] = rd32(m, a4 + 0x1C8u);
    if (r->d[7] == 0u)                                                 /* 0x04730E tst.l d7 ; 0x047310 bne */
        return Gl_0306E6(m, r);                                        /* 0x047312 jmp $306e6.l */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                       /* 0x047318 swap d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0002u;                       /* 0x04731A move.w #$2,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0006u;                       /* 0x04731E move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x1BBu);           /* 0x047322 move.b $1bb(a4),d4 */
    return Gl_030446(m, r);                                            /* 0x047326 jmp $30446.l */
}

int Gl_046F06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t d0;

    /* 0x046F06 btst.b #$1,$6c(a4) ; 0x046F0C beq.w $47140 */
    if ((rd8(m, a4 + 0x6Cu) & (1u << 1)) == 0u)
        return sub_47140(m, r);
    wr32(m, a4 + 0x1B4u, 0x00046F2Au);                                 /* 0x046F10 move.l #$46f2a,$1b4(a4) */

    /* 0x046F18 move.w -$5cf0(a5),d0 ; 0x046F1C addq.w #$2 ; 0x046F1E lsr.w #$3 ;
     * 0x046F20 addq.w #$3 ; 0x046F22 move.w d0,$1de(a4) */
    d0 = (int16_t)rd16(m, r->a[5] - 0x5CF0u);
    d0 = (int16_t)(d0 + 2);
    d0 = (int16_t)((uint16_t)d0 >> 3);
    d0 = (int16_t)(d0 + 3);
    wr16(m, a4 + 0x1DEu, (uint16_t)d0);
    wr16(m, a4 + 0x1DCu, 0x0000u);                                     /* 0x046F26 clr.w $1dc(a4) */

    /* falls into the 0x046F2A body */
    /* 0x046F2A subq.w #$1,$1dc(a4) ; 0x046F2E bpl.w $47140 */
    wr16(m, a4 + 0x1DCu, (uint16_t)(rd16(m, a4 + 0x1DCu) - 1u));
    if ((int16_t)rd16(m, a4 + 0x1DCu) >= 0)
        return sub_47140(m, r);

    /* 0x046F32 subq.w #$1,$1de(a4) ; 0x046F36 bmi.b $46f9e */
    wr16(m, a4 + 0x1DEu, (uint16_t)(rd16(m, a4 + 0x1DEu) - 1u));
    if ((int16_t)rd16(m, a4 + 0x1DEu) < 0) {
        wr32(m, a4 + 0x1B4u, 0x00047140u);                             /* 0x046F9E move.l #$47140,$1b4(a4) */
        wr8(m, a4 + 0x6Cu,
            (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~(1u << 1)));      /* 0x046FA6 bclr.b #$1,$6c(a4) */
        return sub_47140(m, r);                                        /* 0x046FAC bra.w $47140 */
    }

    /* 0x046F38 move.w -$5cf0(a5),d0 ; 0x046F3C addq.w #$2 ; 0x046F3E asr.w #$2 ;
     * 0x046F40 neg.w ; 0x046F42 addi.w #$8 ; 0x046F46 move.w d0,$1dc(a4) */
    {
        int16_t d0 = (int16_t)rd16(m, r->a[5] - 0x5CF0u);
        d0 = (int16_t)(d0 + 2);
        d0 = (int16_t)(d0 >> 2);
        d0 = (int16_t)(-d0);
        d0 = (int16_t)(d0 + 8);
        wr16(m, a4 + 0x1DCu, (uint16_t)d0);
    }

    if (rd8(m, a4 + 0x1DFu) & 0x01u) {                                 /* 0x046F4A btst.b #$0,$1df(a4) ; 0x046F50 bne */
        r->d[0] = 0xFFFFF400u;                                         /* 0x046F64 move.l #$fffff400,d0 */
        r->d[1] = 0xFFFFC600u;                                         /* 0x046F6A move.l #$ffffc600,d1 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x00A4u;                   /* 0x046F70 move.b #$a4,d2 */
    } else {
        r->d[0] = 0xFFFFF100u;                                         /* 0x046F52 move.l #$fffff100,d0 */
        r->d[1] = 0xFFFFCF00u;                                         /* 0x046F58 move.l #$ffffcf00,d1 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x009Cu;                   /* 0x046F5E move.b #$9c,d2 */
    }

    if (rd8(m, a4 + 0x1BAu) != 0u) {                                   /* 0x046F74 tst.b $1ba(a4) ; 0x046F78 bne.b $46f9e */
        wr32(m, a4 + 0x1B4u, 0x00047140u);
        wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~(1u << 1)));
        return sub_47140(m, r);
    }

    r->d[0] += rd32(m, a4 + 0x1C0u);                                   /* 0x046F7A add.l $1c0(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x1C4u);                                   /* 0x046F7E add.l $1c4(a4),d1 */
    r->d[4] = 0u;                                                      /* 0x046F82 moveq #$0,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F0Au);     /* 0x046F84 move.b -$7f0a(a5),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((int8_t)(uint8_t)r->d[5] >> 3);                /* 0x046F88 asr.b #$3,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] & 0xFCu); /* 0x046F8A andi.b #$fc,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + (uint8_t)r->d[2]); /* 0x046F8E add.b d2,d5 */
    r->a[0] = a4 + 0x0008u;                                            /* 0x046F90 lea.l $8(a4),a0 */
    push_long(m, r, 0x046F9Au);                                        /* 0x046F94 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;
    return sub_47140(m, r);                                            /* 0x046F9A bra.w $47140 */
}
