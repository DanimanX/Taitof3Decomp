/* ROM 0x096732: dive phase of an object (state word A4+0xC8).  The first call
 * arms it (A4+0xC8 = 1, angle 0xC000, vertical speed -0x500 plus a value from
 * the RNG long A5-0x7F0A) and then the phase word A4+0xE8 walks: 0 = fall
 * towards +0x380 with the 1/128 ease, 1 = fall towards +0x220 calling
 * 0x097088 (then 0x096D7C once A4+0xC8 != 2), 2 = fall towards +0x200 calling
 * 0x096D7C every frame until A4+0xCE reaches 0x3C, 3 = 0x097282 until it
 * reaches 0x50, then the object returns to the caller's state machine. */
#include "gl_auto.h"

/* ROM 0x096D7C: scripted contact loop (translated in this file). */
static int sGl_096D7C(const f3mem_t *m, f3regs_t *r);

int Gl_096732(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    /* 0x096732 tst.w $c8(a4) ; 0x096736 bne $96774 */
    if (rd16(m, a4 + 0xC8u) == 0u) {
        /* 0x096738 move.w #$1, $c8(a4) ; 0x09673E move.w #$c000, $38(a4) ;
         * 0x096744 move.l #$0, $18(a4) ; 0x09674C move.l #$fffffb00, $1c(a4) */
        wr16(m, a4 + 0xC8u, 1u);
        wr16(m, a4 + 0x38u, 0xC000u);
        wr32(m, a4 + 0x18u, 0u);
        wr32(m, a4 + 0x1Cu, 0xFFFFFB00u);

        /* 0x096754 move.l -$7f0a(a5), d0 ; 0x096758 move.l d0, d1 ;
         * 0x09675A ror.l #3, d0 ; 0x09675C andi.l #$3f, d0 ;
         * 0x096762 subi.l #$1f, d0 ; 0x096768 add.l d0, $1c(a4) */
        d0 = rd32(m, r->a[5] - 0x7F0Au);
        d1 = d0;
        d0 = (d0 >> 3) | (d0 << 29);
        d0 &= 0x0000003Fu;
        d0 -= 0x1Fu;
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0);

        wr16(m, a4 + 0xE8u, 0u);                /* 0x09676C clr.w $e8(a4) */
        wr16(m, a4 + 0xCEu, 0u);                /* 0x096770 clr.w $ce(a4) */
    }

    /* 0x096774 cmpi.w #$1, $e8(a4) ; 0x09677A beq $967ba */
    if (rd16(m, a4 + 0xE8u) == 1u) {
        /* 0x0967BA move.l $1c(a4), d0 ; 0x0967BE move.l #$220, d1 ;
         * 0x0967C4 sub.l d0, d1 ; 0x0967C6 asr.l #7, d1 ; 0x0967C8 add.l d1, d0 ;
         * 0x0967CA move.l d0, $1c(a4) ; 0x0967CE add.l d0, $c(a4) */
        d0 = rd32(m, a4 + 0x1Cu);
        d1 = 0x00000220u;
        d1 -= d0;
        d1 = (uint32_t)((int32_t)d1 >> 7);
        d0 += d1;
        wr32(m, a4 + 0x1Cu, d0);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);

        /* 0x0967D2 jsr $97088(pc) */
        r->d[0] = d0;
        r->d[1] = d1;
        push_long(m, r, 0x0967D6u);
        Gl_097088(m, r);
        /* 0x0967D6 cmpi.w #$2, $c8(a4) ; 0x0967DC beq $9682e */
        if (rd16(m, a4 + 0xC8u) != 2u) {
            /* 0x0967DE jsr $96d7c(pc) ; 0x0967E2 addq.w #1, $e8(a4) */
            push_long(m, r, 0x0967E2u);
            sGl_096D7C(m, r);
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u));
        }
        r->a[7] += 4u;                          /* 0x09682E rts */
        return 0;
    }

    /* 0x09677C cmpi.w #$2, $e8(a4) ; 0x096782 beq $967e8 */
    if (rd16(m, a4 + 0xE8u) == 2u) {
        /* 0x0967E8 move.l $1c(a4), d0 ; 0x0967EC move.l #$200, d1 ;
         * 0x0967F2 sub.l d0, d1 ; 0x0967F4 asr.l #7, d1 ; 0x0967F6 add.l d1, d0 ;
         * 0x0967F8 move.l d0, $1c(a4) ; 0x0967FC add.l d0, $c(a4) */
        d0 = rd32(m, a4 + 0x1Cu);
        d1 = 0x00000200u;
        d1 -= d0;
        d1 = (uint32_t)((int32_t)d1 >> 7);
        d0 += d1;
        wr32(m, a4 + 0x1Cu, d0);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);

        /* 0x096800 btst.b #$1, $75(a4) ; 0x096806 beq $9680c */
        if ((rd8(m, a4 + 0x75u) & 0x02u) != 0u) {
            r->d[0] = d0;
            r->d[1] = d1;
            push_long(m, r, 0x09680Cu);         /* 0x096808 jsr $96d7c(pc) */
            sGl_096D7C(m, r);
        }
        /* 0x09680C addq.w #1, $ce(a4) ; 0x096810 cmpi.w #$3c, $ce(a4) ; 0x096816 bne $9682e */
        wr16(m, a4 + 0xCEu, (uint16_t)(rd16(m, a4 + 0xCEu) + 1u));
        if (rd16(m, a4 + 0xCEu) == 0x003Cu) {
            wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x096818 */
        }
        r->a[7] += 4u;                          /* 0x09682E rts */
        return 0;
    }

    /* 0x096784 cmpi.w #$3, $e8(a4) ; 0x09678A beq.w $9681e */
    if (rd16(m, a4 + 0xE8u) == 3u) {
        /* 0x09681E jsr $97282(pc) ; 0x096822 addq.w #1, $ce(a4) ;
         * 0x096826 cmpi.w #$50, $ce(a4) ; 0x09682C beq $96830 */
        r->d[0] = d0;
        r->d[1] = d1;
        push_long(m, r, 0x096822u);
        Gl_097282(m, r);
        wr16(m, a4 + 0xCEu, (uint16_t)(rd16(m, a4 + 0xCEu) + 1u));
        if (rd16(m, a4 + 0xCEu) == 0x0050u) {
            /* 0x096830 clr.l $e8(a4) ; 0x096834 addq.w #1, $ca(a4) ; 0x096838 rts */
            wr32(m, a4 + 0xE8u, 0u);
            wr16(m, a4 + 0xCAu, (uint16_t)(rd16(m, a4 + 0xCAu) + 1u));
        }
        r->a[7] += 4u;
        return 0;
    }

    /* ---- phase 0: 0x09678E ---- */
    /* 0x09678E move.l $1c(a4), d0 ; 0x096792 move.l #$380, d1 ;
     * 0x096798 sub.l d0, d1 ; 0x09679A asr.l #7, d1 ; 0x09679C add.l d1, d0 ;
     * 0x09679E move.l d0, $1c(a4) ; 0x0967A2 add.l d0, $c(a4) */
    d0 = rd32(m, a4 + 0x1Cu);
    d1 = 0x00000380u;
    d1 -= d0;
    d1 = (uint32_t)((int32_t)d1 >> 7);
    d0 += d1;
    wr32(m, a4 + 0x1Cu, d0);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);

    /* 0x0967A6 cmpi.l #$20, $1c(a4) ; 0x0967AE blt.w $9682e */
    if ((int32_t)rd32(m, a4 + 0x1Cu) >= 0x20) {
        wr16(m, a4 + 0xE8u, (uint16_t)(rd16(m, a4 + 0xE8u) + 1u)); /* 0x0967B2 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                              /* 0x09682E rts */
    return 0;
}

/* ROM 0x096D7C: scripted contact loop of an object in state 3, shared with
 * 0x096732 (a static copy so this file stands alone). */
static int sGl_096D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint32_t d0, d1, d4;
    uint32_t idx;

    /* 0x096D7C cmpi.w #$3, $c8(a4) ; 0x096D82 bne.w $96e4c */
    if (rd16(m, a4 + 0xC8u) != 3u) {
        r->a[7] += 4u;                          /* 0x096E4C rts */
        return 0;
    }
    /* 0x096D86 btst.b #$1, $75(a4) ; 0x096D8C bne $96da8 */
    if ((rd8(m, a4 + 0x75u) & 0x02u) == 0u) {
        /* 0x096D8E bset.b #$1, $75(a4) ; 0x096D94 move.b #$3, $82(a4) ;
         * 0x096D9A move.b #$11, $81(a4) ; 0x096DA0 clr.b $80(a4) ;
         * 0x096DA4 clr.w $fc(a4) */
        wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) | 0x02u));
        wr8(m, a4 + 0x82u, 3u);
        wr8(m, a4 + 0x81u, 0x11u);
        wr8(m, a4 + 0x80u, 0u);
        wr16(m, a4 + 0xFCu, 0u);
    }
    /* 0x096DA8 tst.b $80(a4) ; 0x096DAC beq ; 0x096DAE subq.b #1 ; bra $96e4c */
    if (rd8(m, a4 + 0x80u) != 0u) {
        wr8(m, a4 + 0x80u, (uint8_t)(rd8(m, a4 + 0x80u) - 1u));
        r->a[7] += 4u;
        return 0;
    }
    /* 0x096DB6 tst.b $fc(a4) ; 0x096DBA beq ; 0x096DBC subq.b #1 ; bra $96e4c */
    if (rd8(m, a4 + 0xFCu) != 0u) {
        wr8(m, a4 + 0xFCu, (uint8_t)(rd8(m, a4 + 0xFCu) - 1u));
        r->a[7] += 4u;
        return 0;
    }
    /* 0x096DC4 moveq #0,d4 ; 0x096DC6 move.b $fd(a4),d4 ; 0x096DCA lea $96e4e(pc),a0 ;
     * 0x096DD0 move.w (a0,d4.w*8),d0 ; 0x096DD4 move.w $2(a0,d4.w),d1 */
    idx = (uint32_t)rd8(m, a4 + 0xFDu);
    a0 = 0x00096E4Eu;
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u + 2u);
    d0 += rd32(m, a4 + 0x08u);
    d1 += rd32(m, a4 + 0x0Cu);
    d4 = 0x00050001u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->a[0] = a4 + 0x08u;
    push_long(m, r, 0x096DF4u);
    Gl_03C6B8(m, r);
    /* 0x096DF4 moveq #0,d4 ; 0x096DF6 move.b $fd(a4),d4 ; 0x096DFA lea $96e4e(pc),a0 ;
     * 0x096E00 move.w $4(a0,d4.w),d0 ; 0x096E04 move.w $6(a0,d4.w),d1 */
    idx = (uint32_t)rd8(m, a4 + 0xFDu);
    a0 = 0x00096E4Eu;
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u + 4u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u + 6u);
    d0 += rd32(m, a4 + 0x08u);
    d1 += rd32(m, a4 + 0x0Cu);
    d4 = 0x00050001u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->a[0] = a4 + 0x08u;
    push_long(m, r, 0x096E24u);
    Gl_03C6B8(m, r);
    /* 0x096E24 move.b #$3, $fc(a4) ; 0x096E2A addq.b #1, $fd(a4) ;
     * 0x096E2E cmpi.b #$3, $fd(a4) ; 0x096E34 bne $96e4c */
    wr8(m, a4 + 0xFCu, 3u);
    wr8(m, a4 + 0xFDu, (uint8_t)(rd8(m, a4 + 0xFDu) + 1u));
    if (rd8(m, a4 + 0xFDu) != 3u) {
        r->a[7] += 4u;
        return 0;
    }
    /* 0x096E36 clr.w $fc(a4) ; 0x096E3A move.b $81(a4), $80(a4) ;
     * 0x096E40 subq.b #1, $82(a4) ; 0x096E44 bne $96e4c */
    wr16(m, a4 + 0xFCu, 0u);
    wr8(m, a4 + 0x80u, rd8(m, a4 + 0x81u));
    wr8(m, a4 + 0x82u, (uint8_t)(rd8(m, a4 + 0x82u) - 1u));
    if (rd8(m, a4 + 0x82u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x02u)); /* 0x096E46 bclr.b */
    r->a[7] += 4u;                              /* 0x096E4C rts */
    return 0;
}
