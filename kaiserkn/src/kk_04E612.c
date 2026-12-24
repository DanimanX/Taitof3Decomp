/* ROM 0x04E612: initialize 7 depth-scaled sprite slots at A2+4, spawn slot 0 from A5+0x5E9A/0x5E9C, set timer and continuation 0x04E6E8, then run 0x04E6E8 update/draw. */
#include "kk_auto.h"

int Kk_04E612(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint16_t cnt, d0w, d1w, d7w;
    int16_t i;
    int8_t b;

    wr16(m, a2 - 4u, 0x0090u);                                     /* 0x04E612 move.w #$90, -$4(a2) */
    wr16(m, a2, 0u);                                               /* 0x04E618 clr.w (a2) */
    wr8(m, a2 + 2u, 0u);                                           /* 0x04E61A sf.b $2(a2) */
    wr8(m, a2 + 2u, 0u);                                           /* 0x04E61E sf.b $2(a2) */
    r->d[7] = 6u;                                                  /* 0x04E622 moveq #$6, d7 */
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x04E624 moveq #$ff, d0 */
    a4 = a2 + 4u;                                                  /* 0x04E626 lea.l $4(a2), a4 */
    for (i = 6; i >= 0; i--) {                                     /* 0x04E62A..0x04E636 */
        wr16(m, a4, 0xFFFFu);                                      /* 0x04E62A move.w d0, (a4) */
        wr16(m, a4 + 0x0Eu, 0x0F3Cu);                              /* 0x04E62C move.w #$f3c, $e(a4) */
        a4 += 0x14u;                                               /* 0x04E632 lea.l $14(a4), a4 */
    }
    r->d[7] = 0x0000FFFFu;                                         /* 0x04E636 dbra d7 */
    r->a[4] = a4;
    wr8(m, a2 + 2u, 0x0Bu);                                        /* 0x04E63A move.b #$b, $2(a2) */

L_04E640:
    a4 = a2 + 4u;                                                  /* 0x04E642 lea.l $4(a2), a4 */
    for (i = 6; i >= 0; i--) {                                     /* 0x04E640..0x04E64E */
        r->d[0] = set_word(r->d[0], (uint16_t)i);
        if ((int16_t)rd16(m, a4) < 0) {                            /* 0x04E646..0x04E648 tst.w (a4) ; bmi $4e656 */
            break;
        }
        a4 += 0x14u;                                               /* 0x04E64A lea.l $14(a4), a4 */
    }
    r->a[4] = a4;
    if (i < 0) {
        /* 0x04E652 (not run in this copy, not counted here: validated in another file) */
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    } else {
        uint16_t sh = (uint16_t)(r->d[7] & 15u);
        uint32_t d0l, d1l;
        int16_t d2s, q, rem;

        d0w = rd16(m, a5 + 0x5E9Au);                               /* 0x04E656 move.w $5e9a(a5), d0 */
        if (sh != 0u) {
            d0w = (uint16_t)((d0w >> sh) | (d0w << (16u - sh)));   /* 0x04E65A ror.w d7, d0 */
        }
        d0w &= 0x03FFu;                                            /* 0x04E65C andi.w #$3ff, d0 */
        wr16(m, a4, d0w);                                          /* 0x04E660 move.w d0, (a4) */

        d2s = (int16_t)((rd16(m, a5 + 0x5E9Cu) & 0xFFu) + 0x01C0u);/* 0x04E662..0x04E66A */
        wr16(m, a4 + 2u, (uint16_t)d2s);                           /* 0x04E66E move.w d2, $2(a4) */
        d0l = (uint32_t)((int32_t)d2s * 0xB0 + 0x00017000);        /* 0x04E672..0x04E676 */
        r->d[2] = d0l;
        wr32(m, a4 + 4u, d0l);                                     /* 0x04E67C move.l d2, $4(a4) */

        d0l = rd32(m, a5 + 0x5E9Au) & 0xFFFFu;                     /* 0x04E680..0x04E684 */
        d1l = d0l >> 2;                                            /* 0x04E68A..0x04E68C */
        d0l = d0l - d1l - 0x4000u;                                 /* 0x04E68E..0x04E690 */
        r->d[1] = d1l;
        wr32(m, a4 + 8u, d0l);                                     /* 0x04E696 move.l d0, $8(a4) */
        wr16(m, a4 + 0x10u, 0xFB40u);                              /* 0x04E69A move.w #$fb40, $10(a4) */
        wr16(m, a4 + 0x12u, (uint16_t)((rd16(m, a5 + 0x5E9Au) & 0xFFu) + 0x0080u)); /* 0x04E6A0..0x04E6AC */

        q = (int16_t)(0x0001C000 / (int32_t)d2s);                  /* 0x04E6B0..0x04E6B6 */
        rem = (int16_t)(0x0001C000 % (int32_t)d2s);
        q = (uint16_t)(-(int16_t)q + 0x0100);                      /* 0x04E6BA..0x04E6BC */
        r->d[0] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
        wr8(m, a4 + 0x0Cu, (uint8_t)q);                            /* 0x04E6C0 move.b d0, $c(a4) */
        wr8(m, a4 + 0x0Du, (uint8_t)q);                            /* 0x04E6C4 move.b d0, $d(a4) */
    }

    d0w = rd16(m, a5 + 0x5E9Bu) & 0xFFu;                           /* 0x04E6C8..0x04E6CC */
    if ((rd8(m, a2 + 2u) & 1u) != 0u) {                            /* 0x04E6D0..0x04E6D6 */
        d0w &= 0x1Fu;                                              /* 0x04E6D8 andi.w #$1f, d0 */
    }
    d0w = (uint16_t)(d0w + 8u);                                    /* 0x04E6DC addq.w #$8, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2, d0w);                                              /* 0x04E6DE move.w d0, (a2) */
    wr32(m, a2 - 0x0Cu, 0x0004E6E8u);                              /* 0x04E6E0 move.l #$4e6e8, -$c(a2) */

    /* ROM 0x04E6E8: decrement timer, update and draw active slots */
    cnt = (uint16_t)(rd16(m, a2) - 1u);                            /* 0x04E6E8 subq.w #1, (a2) */
    wr16(m, a2, cnt);
    if ((int16_t)cnt >= 0) {                                       /* 0x04E6EA bpl.w $4e7ae */
        goto L_04E7AE;
    }
    /* 0x04E6EE (not run in this copy, not counted here: validated in another file) */
    b = (int8_t)(rd8(m, a2 + 2u) - 1u);
    wr8(m, a2 + 2u, (uint8_t)b);
    if (b >= 0) {
        goto L_04E640;
    }
    wr32(m, a2 - 0x0Cu, 0x0004E6FEu);
    return -1; /* not counted: impossible, the counter was just set to 8 or more */

L_04E7AE:
    r->d[7] = 6u;                                                  /* 0x04E7AE moveq #6, d7 */
    a4 = a2 + 4u;                                                  /* 0x04E7B0 lea.l $4(a2), a4 */
    r->a[4] = a4;
    for (i = 6; i >= 0; i--) {
        if ((int16_t)rd16(m, a4) >= 0) {                           /* 0x04E7B4..0x04E7B6 tst.w (a4) ; bmi $4e7fc */
            if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {               /* 0x04E7BA..0x04E7C0 */
                d1w = rd16(m, a4 + 0x10u);                         /* 0x04E7C2 move.w $10(a4), d1 */
                wr32(m, a4 + 4u, (uint32_t)((int32_t)rd32(m, a4 + 4u) + (int32_t)(int16_t)d1w)); /* 0x04E7C6..0x04E7C8 */
                d1w = (uint16_t)(rd16(m, a4 + 0x12u) + 4u);        /* 0x04E7CC..0x04E7D0 */
                wr16(m, a4 + 0x12u, d1w);                          /* 0x04E7D2 move.w d1, $12(a4) */
                r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;         /* 0x04E7D6 ext.l d1 */
                wr32(m, a4 + 8u, (uint32_t)((int32_t)rd32(m, a4 + 8u) + (int32_t)(int16_t)d1w)); /* 0x04E7D8 add.l d1, $8(a4) */
                d0w = (uint16_t)((rd16(m, a4) + 0x0050u) & 0x03FFu); /* 0x04E7DC..0x04E7E2 */
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4, d0w);                                  /* 0x04E7E6 move.w d0, (a4) */
                d0w >>= 8;                                         /* 0x04E7E8 lsr.w #8, d0 */
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4 + 0x0Eu, rd16(m, 0x0004E806u + (uint32_t)d0w * 2u)); /* 0x04E7EA */
            }
            r->d[5] = set_word(r->d[5], 0x03F0u);                  /* 0x04E7F4 move.w #$3f0, d5 */
            push_long(m, r, 0x0004E7FCu);                          /* 0x04E7F8 jsr $4e9aa(pc) */
            if (Kk_04E9AA(m, r) < 0) {
                return -1;
            }
        }
        a4 += 0x14u;                                               /* 0x04E7FC lea.l $14(a4), a4 */
        r->a[4] = a4;
        d7w = (uint16_t)(i - 1);
        r->d[7] = set_word(r->d[7], d7w);
    }
    r->a[7] += 4u;                                                 /* 0x04E804 rts */
    return 0;
}
