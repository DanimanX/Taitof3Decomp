/* ROM 0x064AB0: tick of the walking enemy: spends the 0x030798 collision
 * damage and the 0x025632 projectile hit points from $36(A4), keeps the
 * $3a/$3b(A4) flash flags, spawns through 0x02DB44 + 0x02C0DE and tail-jumps
 * to 0x030738 while the object stays on screen (else 0x030880 + clear). */
#include "gl_auto.h"

int Gl_064AB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) + 1u);                        /* 0x064AB0 addq.w #$1, $60(a4) */
    wr16(m, a4 + 0x60u, w);
    wr8(m, a4 + 0x3Bu, 0x00u);                                       /* 0x064AB4 sf.b $3b(a4) */
    push_long(m, r, 0x00064ABEu);                                    /* 0x064AB8 jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {                                   /* 0x064ABE beq.b $64acc (tst.w d1) */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);     /* 0x064AC0 sub.w d1, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                   /* 0x064AC4 bmi.w $64b5e */
            r->d[0] = 0x00000300u;                                   /* 0x064B5E move.l #$300, d0 */
            push_long(m, r, 0x00064B6Au);                            /* 0x064B64 jsr $308b8.l */
            return -1;                                               /* 0x0308B8 not translated */
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                                   /* 0x064AC8 st.b $3b(a4) */
    }
    push_long(m, r, 0x00064AD2u);                                    /* 0x064ACC jsr $25632.l */
    if (Gl_025632(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                  /* 0x064AD2 move.w d1, d0 */
    if ((uint16_t)r->d[1] != 0u) {                                   /* 0x064AD4 beq.b $64ae6 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3FFFu)); /* 0x064AD6 andi.w #$3fff, d0 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);     /* 0x064ADA sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                   /* 0x064ADE bmi.w $64b76 */
            r->d[0] = 0x00000300u;                                   /* 0x064B76 move.l #$300, d0 */
            push_long(m, r, 0x00064B82u);                            /* 0x064B7C jsr $1f24.l */
            if (Gl_001F24(m, r) < 0) return -1;
            push_long(m, r, 0x00064B88u);                            /* 0x064B82 jsr $30880.l */
            return -1;                                               /* 0x030880 not translated */
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                                   /* 0x064AE2 st.b $3b(a4) */
    }
    if ((rd8(m, a4 + 0x3Au) == 0u) && (rd8(m, a4 + 0x3Bu) != 0u)) { /* 0x064AE6 tst.b $3a ; 0x064AEA bne ; 0x064AEC tst.b $3b ; 0x064AF0 beq */
        wr8(m, a4 + 0x3Au, 0xFFu);                                   /* 0x064AF2 st.b $3a(a4) */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x46u) & 0x00C0u)); /* 0x064AF6 move.w $46(a4),d3 */
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 2u));        /* 0x064AFA andi.w #$c0 ; 0x064AFE addq.w #2 */
    } else {
        wr8(m, a4 + 0x3Au, 0x00u);                                   /* 0x064B02 sf.b $3a(a4) */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));            /* 0x064B06 move.w $46(a4), d3 */
    }
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x064B0A movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[5] = 0x00000000u;                                           /* 0x064B10 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x064B12 move.b $38(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5]) + 8u) & 0x00FFu)); /* 0x064B16 addq.b #8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[5] & 0x00FFu) >> 4);          /* 0x064B18 lsr.b #$4, d5 */
    r->a[0] = 0x000C2484u;                                           /* 0x064B1A lea.l $c2484.l, a0 */
    push_long(m, r, 0x00064B26u);                                    /* 0x064B20 jsr $2db44.l */
    if (Gl_02DB44(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                          /* 0x064B26 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x064B2C movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00064B38u);                                    /* 0x064B32 jsr $2c0de.l */
    if (Gl_02C0DE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));                /* 0x064B38 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00C8u)); /* 0x064B3C addi.w #$c8, d0 */
    if ((uint16_t)r->d[0] > 0x0190u) goto L64B94;                    /* 0x064B40 cmpi.w #$190 ; 0x064B44 bhi.w */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));                /* 0x064B48 move.w $26(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0110u)); /* 0x064B4C addi.w #$110, d0 */
    if ((uint16_t)r->d[0] > 0x0220u) goto L64B94;                    /* 0x064B50 cmpi.w #$220 ; 0x064B54 bhi.w */
    if (Gl_030738(m, r) < 0) return -1;                              /* 0x064B58 jmp $30738.l */
    return 0;

L64B94:
    push_long(m, r, 0x00064B9Au);                                    /* 0x064B94 jsr $30880.l */
    (void)a5;
    return -1;                                                       /* 0x030880 not translated */
}
