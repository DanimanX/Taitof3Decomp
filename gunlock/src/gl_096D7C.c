/* ROM 0x096D7C: scripted contact loop of an object in state 3: every fourth
 * frame it marks A4+0x75 bit 1 (A4+0x82 = 3 phases, A4+0x81 = 0x11 frames
 * each) and passes the index A4+0xFD over the eight-byte offset table at
 * 0x96E4E, testing the two target boxes (D4 = 0x50001, origin A4+8) with
 * 0x03C6B8 and pacing the calls with A4+0x80 / A4+0xFC. */
#include "gl_auto.h"

int Gl_096D7C(const f3mem_t *m, f3regs_t *r)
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

    /* 0x096DA8 tst.b $80(a4) ; 0x096DAC beq $96db6 ; 0x096DAE subq.b #1 ; bra $96e4c */
    if (rd8(m, a4 + 0x80u) != 0u) {
        wr8(m, a4 + 0x80u, (uint8_t)(rd8(m, a4 + 0x80u) - 1u));
        r->a[7] += 4u;                          /* 0x096E4C rts */
        return 0;
    }

    /* 0x096DB6 tst.b $fc(a4) ; 0x096DBA beq $96dc4 ; 0x096DBC subq.b #1 ; bra $96e4c */
    if (rd8(m, a4 + 0xFCu) != 0u) {
        wr8(m, a4 + 0xFCu, (uint8_t)(rd8(m, a4 + 0xFCu) - 1u));
        r->a[7] += 4u;                          /* 0x096E4C rts */
        return 0;
    }

    /* 0x096DC4 moveq #0, d4 ; 0x096DC6 move.b $fd(a4), d4 ;
     * 0x096DCA lea $96e4e(pc), a0 ; 0x096DD0 move.w (a0,d4.w*8), d0 ;
     * 0x096DD4 move.w $2(a0,d4.w), d1 */
    idx = (uint32_t)rd8(m, a4 + 0xFDu);
    a0 = 0x00096E4Eu;

    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u);        /* 0x096DD8 ext.l */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u + 2u);   /* 0x096DDA ext.l */
    d0 += rd32(m, a4 + 0x08u);                                      /* 0x096DDC */
    d1 += rd32(m, a4 + 0x0Cu);                                      /* 0x096DE0 */
    d4 = 0x00050001u;                                               /* 0x096DE4 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->a[0] = a4 + 0x08u;                                           /* 0x096DEA lea $8(a4), a0 */
    push_long(m, r, 0x096DF4u);                                     /* 0x096DEE jsr $3c6b8.l */
    Gl_03C6B8(m, r);

    /* 0x096DF4 moveq #0, d4 ; 0x096DF6 move.b $fd(a4), d4 ;
     * 0x096DFA lea $96e4e(pc), a0 ; 0x096E00 move.w $4(a0,d4.w), d0 ;
     * 0x096E04 move.w $6(a0,d4.w), d1 */
    idx = (uint32_t)rd8(m, a4 + 0xFDu);
    a0 = 0x00096E4Eu;
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u + 4u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a0 + idx * 8u + 6u);
    d0 += rd32(m, a4 + 0x08u);                                      /* 0x096E0C */
    d1 += rd32(m, a4 + 0x0Cu);                                      /* 0x096E10 */
    d4 = 0x00050001u;                                               /* 0x096E14 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->a[0] = a4 + 0x08u;                                           /* 0x096E1A */
    push_long(m, r, 0x096E24u);                                     /* 0x096E1E jsr $3c6b8.l */
    Gl_03C6B8(m, r);

    /* 0x096E24 move.b #$3, $fc(a4) ; 0x096E2A addq.b #1, $fd(a4) ;
     * 0x096E2E cmpi.b #$3, $fd(a4) ; 0x096E34 bne $96e4c */
    wr8(m, a4 + 0xFCu, 3u);
    wr8(m, a4 + 0xFDu, (uint8_t)(rd8(m, a4 + 0xFDu) + 1u));
    if (rd8(m, a4 + 0xFDu) != 3u) {
        r->a[7] += 4u;                          /* 0x096E4C rts */
        return 0;
    }

    /* 0x096E36 clr.w $fc(a4) ; 0x096E3A move.b $81(a4), $80(a4) ;
     * 0x096E40 subq.b #1, $82(a4) ; 0x096E44 bne $96e4c */
    wr16(m, a4 + 0xFCu, 0u);
    wr8(m, a4 + 0x80u, rd8(m, a4 + 0x81u));
    wr8(m, a4 + 0x82u, (uint8_t)(rd8(m, a4 + 0x82u) - 1u));
    if (rd8(m, a4 + 0x82u) != 0u) {
        r->a[7] += 4u;                          /* 0x096E4C rts */
        return 0;
    }

    /* 0x096E46 bclr.b #$1, $75(a4) */
    wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x02u));
    r->a[7] += 4u;                              /* 0x096E4C rts */
    return 0;
}
