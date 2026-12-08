/* ROM 0x0649FA: one tick of the small projectile/shot object: advances the
 * $60(A4) counter, refreshes the collision mask through 0x028C52 every 8th
 * frame, spends D1 hit points from $36(A4) (killing it at 0x064B5E when it
 * goes negative), picks the D3 animation frame, spawns the sprite through
 * 0x029BD8 + 0x02C0DE and finally tail-jumps to 0x03058A; the $62(A4)-flagged
 * path goes through the 0x047E0A script stepper (0x04B65C then 0x047E32). */
#include "gl_auto.h"

/* ROM 0x047E32: next row of the packed sprite/vertex script at A3 ($4 word
 * table, counter at (A3), scale mode $2(A3), draw entry $c(A3)). Replicated
 * here because this object's $c(A3) entry is 0x02A04E, which the shared
 * 0x047E32 translation dispatches only for 0x029BD8. */
static int a3_p47e32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t v, idx;
    uint32_t target;

    r->d[2] = r->d[2] + 0x00000100u;                    /* 0x047E32 addi.l #$100,d2 */
    r->a[0] = rd32(m, a3 + 0x04u);                      /* 0x047E38 movea.l $4(a3),a0 */
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));          /* 0x047E3C addq.w #$1,(a3) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a3);    /* 0x047E3E move.w (a3),d6 */
    v = rd16(m, r->a[0] + (uint32_t)((uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu) * 2u)); /* 0x047E40 move.w (a0,d6.w*2),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | v;
    if ((int16_t)v < 0) {                               /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                   /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                                /* 0x047E48 clr.w (a3) */
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);        /* 0x047E4A swap d3 */
    idx = rd16(m, a3 + 0x02u);                          /* 0x047E4C move.w $2(a3),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | idx;
    switch ((int16_t)idx) {                             /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    case 0:                                             /* 0x047E6A */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 5);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 4u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 3);
        break;
    case 1:                                             /* 0x047E76 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 4);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 8u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 4);
        break;
    case 2:                                             /* 0x047E82 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        break;
    case 3:                                             /* 0x047E8A */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 8);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00F0u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);    /* swap d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[3] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 3);
        r->d[5] = (r->d[5] & 0xFFFF0000u) |
                  (uint16_t)((r->d[5] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[5] & 0xFFFFu));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);    /* swap d5 */
        break;
    case 4:                                             /* 0x047EAA */
        { uint32_t t = r->d[5]; r->d[5] = r->d[6]; r->d[6] = t; } /* exg.l d5,d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) * 2u);
        break;
    default:
        return -1;                                      /* no capture reaches this index */
    }

    /* 0x047EAE common tail: D6 = byte offset in the $8(a3) buffer. */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x047EAE move.w d6,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 2); /* 0x047EB0 lsl.w #2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(((uint16_t)r->d[3] & 0xFFFFu) * 2u)); /* 0x047EB2 add.w d3,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[3] & 0xFFFFu)); /* 0x047EB4 add.w d3,d6 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);        /* 0x047EB6 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00C0u); /* 0x047EB8 andi.w #$c0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + 0x0012u); /* 0x047EBC */
    r->a[0] = rd32(m, a3 + 0x08u);                      /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu); /* 0x047EC4 adda.w d6,a0 */
    target = rd32(m, a3 + 0x0Cu);                       /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = target;
    if (target == 0x00029BD8u) return Gl_029BD8(m, r);  /* 0x047ECA jmp (a3) */
    if (target == 0x0002C0DEu) return Gl_02C0DE(m, r);
    if (target == 0x0002A04Eu) return Gl_02A04E(m, r);
    return -1;                                          /* target not decompiled */
}

int Gl_0649FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) + 1u);                        /* 0x0649FA addq.w #$1, $60(a4) */
    wr16(m, a4 + 0x60u, w);
    r->d[0] = set_word(r->d[0], w);                                  /* 0x0649FE move.w $60(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 7u)); /* 0x064A02 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] == 0u) {                                   /* 0x064A06 bne.b $64a0e */
        push_long(m, r, 0x00064A0Eu);                                /* 0x064A08 jsr $28c52.l */
        if (Gl_028C52(m, r) < 0) return -1;
    }
    push_long(m, r, 0x00064A14u);                                    /* 0x064A0E jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {                                   /* 0x064A14 beq.b $64a34 (tst.w d1) */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);     /* 0x064A16 sub.w d1, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                   /* 0x064A1A bmi.w $64b5e */
            r->d[0] = 0x00000300u;                                   /* 0x064B5E move.l #$300, d0 */
            push_long(m, r, 0x00064B6Au);                            /* 0x064B64 jsr $308b8.l */
            return -1;                                               /* 0x0308B8 not translated */
        }
        if (rd8(m, a4 + 0x3Au) == 0u) {                              /* 0x064A1E tst.b $3a(a4) ; 0x064A22 bne.b */
            wr8(m, a4 + 0x3Au, 0xFFu);                               /* 0x064A24 st.b $3a(a4) */
            r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x46u) & 0x00C0u)); /* 0x064A28 move.w $46(a4),d3 */
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 2u));        /* 0x064A2C andi.w #$c0,d3 ; addq.w #2 */
            goto L64A3C;
        }
    }
    wr8(m, a4 + 0x3Au, 0x00u);                                       /* 0x064A34 sf.b $3a(a4) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));                /* 0x064A38 move.w $46(a4), d3 */

L64A3C:
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x064A3C movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = 0x00000000u;                                           /* 0x064A42 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x064A44 move.b $38(a4), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5]) + 8u) & 0x00FFu)); /* 0x064A48 addq.b #8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[5] & 0x00FFu) >> 4);          /* 0x064A4A lsr.b #$4, d5 */
    r->a[0] = 0x000C2484u;                                           /* 0x064A4C lea.l $c2484.l, a0 */
    push_long(m, r, 0x00064A58u);                                    /* 0x064A52 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                          /* 0x064A58 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);                          /* 0x064A5E move.w d4, $44(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x064A62 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00064A6Eu);                                    /* 0x064A68 jsr $2c0de.l */
    if (Gl_02C0DE(m, r) < 0) return -1;
    if ((rd8(m, a4 + 0x62u) & 0x80u) == 0u) goto L64AA2;             /* 0x064A6E tst.b $62(a4) ; 0x064A72 bpl.b */

    r->d[0] = 0x0000E000u;                                           /* 0x064A74 move.l #$e000, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x11u));                /* 0x064A7A move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x100u)); /* 0x064A7E addi.w #$100, d1 */
    {   /* 0x064A82 divs.w d1, d0 */
        int16_t den = (int16_t)(uint16_t)r->d[1];
        if (den != 0) {
            int32_t q = (int32_t)r->d[0] / (int32_t)den;
            int32_t qs = (int16_t)q;
            if ((int32_t)qs == q) {
                r->d[0] = ((uint32_t)((int32_t)r->d[0] % (int32_t)den) << 16) |
                          ((uint32_t)q & 0xFFFFu);
            }
        }
    }
    r->d[4] = set_word(r->d[4], 0x0100u);                            /* 0x064A84 move.w #$100, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0x0100u - (uint16_t)r->d[0])); /* 0x064A88 sub.w d0, d4 */
    r->d[5] = 0x00000000u;                                           /* 0x064A8A moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);  /* 0x064A8C move.b $38(a4), d5 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                  /* 0x064A90 move.w d5, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[0] & 0x00FFu) + 0x80u);      /* 0x064A92 addi.b #$80, d0 */
    r->d[1] = 0x00000008u;                                           /* 0x064A96 moveq #$8, d1 */
    r->a[3] = a4 + 0xC0u;                                            /* 0x064A98 lea.l $c0(a4), a3 */
    push_long(m, r, 0x00064AA2u);                                    /* 0x064A9C jsr $47e0a.l */
    push_long(m, r, 0x00047E10u);                                    /* 0x047E0A jsr $4b65c.l */
    if (Gl_04B65C(m, r) < 0) return -1;
    r->d[0] += rd32(m, a4 + 0x08u);                                  /* 0x047E10 add.l $8(a4), d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                                  /* 0x047E14 add.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                   /* 0x047E18 move.l $10(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));                /* 0x047E1C move.w $46(a4), d3 */
    if (a3_p47e32(m, r) < 0) return -1;                              /* 0x047E20 bra.b $47e32 */

L64AA2:
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));                 /* 0x064AA2 move.w $44(a4), d4 */
    r->d[2] = set_word(r->d[2], 0x0004u);                            /* 0x064AA6 move.w #$4, d2 */
    if (Gl_03058A(m, r) < 0) return -1;                              /* 0x064AAA jmp $3058a.l */
    return 0;
}
