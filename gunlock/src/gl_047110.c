/* ROM 0x047110: limb timer at 0x1DC: while it runs, ease the 0x2D4 lift towards 0x1000 by 1/8; when it
 * runs out, install 0x047140 as the callback, clear bit 7 of 0x6C and set the lift to 0x1000; then the
 * 0x047140 frame body (move, two hit boxes 0x025676 and the mask 0x0307F8, draw, sprite setup; a kill
 * scores 0x5000, kills both limbs and re-arms the body). */
#include "gl_auto.h"

/* 0x025676 jsr $256aa(pc) ; 0x02567A bra.w $25930 */
static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0) return -1;
    return Gl_025930(m, r);
}

/* ROM 0x047140 body (whole span 0x047140..0x0473A1, entered from 0x047110). */
static int body_47140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

l_47140:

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

    /* 0x047164..0x04717A: separate entry 0x047164 (damped 0x1CC velocity), reached only through
     * its own callback, not from 0x047110; kept for the whole 0x047140 span. */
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
        if (sGl_025676(m, r) < 0)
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
                goto l_47356;
            if ((int16_t)rd16(m, a4 + 0x1B2u) <= 0x23) {               /* 0x0471E4 cmpi.w #$23,$1b2(a4) ; 0x0471EA bgt */
                push_long(m, r, 0x0471F0u);                            /* 0x0471EC jsr $4732e(pc) */
                if (Gl_04732E(m, r) < 0)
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
    if (sGl_025676(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);           /* 0x047226 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u)                                     /* 0x047228 beq.b $4725a */
        goto l_4725A;
    if (rd8(m, a4 + 0x6Fu) == 0u) {                                    /* 0x04722A tst.b $6f(a4) ; 0x04722E bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x047230 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]);      /* 0x047234 sub.w d0,$1b2(a4) */
        wr16(m, a4 + 0x1B2u, w);
        if ((int16_t)w < 0)                                            /* 0x047238 bmi.w $47356 */
            goto l_47356;
        if (rd8(m, a4 + 0x1BAu) == 0u) {                               /* 0x04723C tst.b $1ba(a4) ; 0x047240 bne */
            if ((int16_t)rd16(m, a4 + 0x1B2u) <= 0x23) {               /* 0x047242 cmpi.w #$23,$1b2(a4) ; 0x047248 bgt */
                push_long(m, r, 0x04724Eu);                            /* 0x04724A jsr $4732e(pc) */
                if (Gl_04732E(m, r) < 0)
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
                goto l_47356;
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
l_47356:
    r->d[0] = 0x00005000u;                                             /* 0x047356 move.l #$5000,d0 */
    push_long(m, r, 0x00047362u);                                      /* 0x04735C jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u, (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 5u)); /* 0x047362 addq.w #$5,-$4732(a5) */
    r->a[0] = 0x00046758u;                                             /* 0x047366 lea.l $46758(pc),a0 */
    push_long(m, r, 0x0004736Eu);                                      /* 0x04736A jsr $46128(pc) */
    if ((int16_t)rd16(m, a4 + 0x13Au) >= 0)                            /* 0x046128 tst.w $13a(a4) ; 0x04612C bmi.b $46132 */
        wr32(m, a4 + 0x13Cu, r->a[0]);                                 /* 0x04612E move.l a0,$13c(a4) */
    r->a[7] += 4u;                                                     /* 0x046132 rts */
    wr16(m, a4 + 0x13Au, 0xFFFFu);                                     /* 0x04736E move.w #$ffff,$13a(a4) */
    r->a[0] = 0x000478E6u;                                             /* 0x047374 lea.l $478e6(pc),a0 ; 0x047378 nop */
    push_long(m, r, 0x0004737Eu);                                      /* 0x04737A jsr $47758(pc) */
    if (Gl_047758(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x212u, 0xFFFFu);                                     /* 0x04737E move.w #$ffff,$212(a4) */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F0Au);     /* 0x047384 move.b -$7f0a(a5),d3 */
    r->d[3] &= 0xFFFF0001u;                                            /* 0x047388 andi.w #$1,d3 */
    r->a[0] = 0x00044DA0u;                                             /* 0x04738C lea.l $44da0(pc),a0 */
    r->a[2] = a4 + 0x1C0u;                                             /* 0x047390 lea.l $1c0(a4),a2 */
    push_long(m, r, 0x00047398u);                                      /* 0x047394 jsr $44baa(pc) */
    if (Gl_044BAA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x1B4u, 0x000473A6u);                                 /* 0x047398 move.l #$473a6,$1b4(a4) */
    wr16(m, a4 + 0x1DCu, 0x0010u);                                     /* 0x0473A0 move.w #$10,$1dc(a4) */
    /* 0x0473A6 subq.w #$1,$1dc(a4) ; 0x0473AA bpl.w $47140: 0x10 - 1 is never negative here */
    wr16(m, a4 + 0x1DCu, 0x000Fu);
    goto l_47140;
}


int Gl_047110(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x1DCu) - 1u);              /* 0x047110 subq.w #$1,$1dc(a4) */

    wr16(m, a4 + 0x1DCu, w);
    if ((int16_t)w >= 0) {                                             /* 0x047114 bmi.b $4712a */
        r->d[0] = rd32(m, a4 + 0x2D4u);                                /* 0x047116 move.l $2d4(a4),d0 */
        r->d[0] -= 0x00001000u;                                        /* 0x04711A subi.l #$1000,d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                   /* 0x047120 asr.l #$3,d0 */
        wr32(m, a4 + 0x2D4u, rd32(m, a4 + 0x2D4u) - r->d[0]);          /* 0x047122 sub.l d0,$2d4(a4) */
        return body_47140(m, r);                                       /* 0x047126 bra.w $47140 */
    }
    wr32(m, a4 + 0x1B4u, 0x00047140u);                                 /* 0x04712A move.l #$47140,$1b4(a4) */
    wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & 0x7Fu));         /* 0x047132 bclr.b #$7,$6c(a4) */
    wr32(m, a4 + 0x2D4u, 0x00001000u);                                 /* 0x047138 move.l #$1000,$2d4(a4) */
    return body_47140(m, r);                                           /* falls into 0x047140 */
}
