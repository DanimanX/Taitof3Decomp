/* ROM 0x04E6FE: initialize 7 depth-scaled sprite slots (at A2+4) if all inactive, respawn via 0x04E63A, and update/draw them via 0x04E7AE/0x04E9AA. */
#include "kk_auto.h"

/* ROM 0x04E9AA: project depth-scaled sprite slot A4 to screen space, cull off-screen/expired entries, and draw via Kk_003E3C. */
static int helper_04E9AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int32_t num, quot;
    int16_t div;
    uint16_t d0w, d2w, d3w;

    r->d[4] = set_word(r->d[4], 0xFFF0u);                          /* 0x04E9AA move.w #$fff0, d4 */

    num = (int32_t)rd32(m, a5 - 0x7EC4u);                          /* 0x04E9AE move.l -$7ec4(a5), d2 */
    num -= 0x01700000;                                             /* 0x04E9B2 subi.l #$1700000, d2 */
    num >>= 8;                                                     /* 0x04E9B8 asr.l #8, d2 */
    num = (int32_t)(0u - (uint32_t)num);                           /* 0x04E9BA neg.l d2 */
    num = (int32_t)((uint32_t)num - rd32(m, a4 + 4u));             /* 0x04E9BC sub.l $4(a4), d2 */
    div = (int16_t)rd16(m, a4 + 2u);                               /* 0x04E9C0 divs.w $2(a4), d2 */
    if (div == 0) {
        return -1;
    }
    quot = num / (int32_t)div;
    if (quot >= -32768 && quot <= 32767) {
        int32_t rem = num % (int32_t)div;
        r->d[2] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
    } else {
        r->d[2] = (uint32_t)num;
    }
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x00A0u);               /* 0x04E9C4 addi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], d2w);

    d0w = (uint16_t)(d2w + rd16(m, a5 - 0x7EC4u) + 0x0080u);       /* 0x04E9C8..0x04E9CE */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0520u) {
        /* 0x04E9D6 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    num = (int32_t)rd32(m, a5 - 0x7ECCu);                          /* 0x04E9D8 move.l -$7ecc(a5), d3 */
    num -= 0x00080000;                                             /* 0x04E9DC subi.l #$80000, d3 */
    num >>= 8;                                                     /* 0x04E9E2 asr.l #8, d3 */
    num = (int32_t)(0u - (uint32_t)num);                           /* 0x04E9E4 neg.l d3 */
    num = (int32_t)((uint32_t)num + rd32(m, a4 + 8u));             /* 0x04E9E6 add.l $8(a4), d3 */
    div = (int16_t)rd16(m, a4 + 2u);                               /* 0x04E9EA divs.w $2(a4), d3 */
    if (div == 0) {
        return -1;
    }
    quot = num / (int32_t)div;
    if (quot >= -32768 && quot <= 32767) {
        int32_t rem = num % (int32_t)div;
        r->d[3] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
    } else {
        r->d[3] = (uint32_t)num;
    }
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + 0x0080u);               /* 0x04E9EE addi.w #$80, d3 */
    r->d[3] = set_word(r->d[3], d3w);

    d0w = (uint16_t)(d3w + rd16(m, a5 - 0x7ECCu) + 0x0040u);       /* 0x04E9F2..0x04E9F8 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0190u) {
        /* 0x04EA00 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(d2w + 0x0020u);                               /* 0x04EA02..0x04EA04 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0180u) {
        /* 0x04EA0C (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(d3w + 0x0030u);                               /* 0x04EA0E..0x04EA10 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0160u) {
        /* 0x04EA18 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                   /* 0x04EA1A swap d4 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0Cu));              /* 0x04EA1C move.w $c(a4), d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                   /* 0x04EA20 swap d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) - rd16(m, a4 + 2u))); /* 0x04EA22 sub.w $2(a4), d4 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Eu));              /* 0x04EA26 move.w $e(a4), d0 */
    return Kk_003E3C(m, r);                                        /* 0x04EA2A jmp $3e3c.l */
}

int Kk_04E6FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3, a4;
    uint16_t cnt, d0w, d1w, d7w;
    int16_t i;
    int8_t b;

    /* 0x04E6FE: scan 7 slots for any active entry (word >= 0) */
    a4 = a2 + 4u;                                                  /* 0x04E700 lea.l $4(a2), a4 */
    r->a[4] = a4;
    for (i = 6; i >= 0; i--) {                                     /* 0x04E6FE..0x04E70E */
        r->d[7] = set_word(r->d[7], (uint16_t)i);
        if ((int16_t)rd16(m, a4) >= 0) {                           /* 0x04E704..0x04E706 tst.w (a4) ; bpl.w $4e7ae */
            goto L_04E7AE;
        }
        a4 += 0x14u;                                               /* 0x04E70A lea.l $14(a4), a4 */
        r->a[4] = a4;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);

    /* 0x04E712..0x04E6E8 (no capture reaches it yet, not counted) */
    a4 = a2 + 4u;                                                  /* 0x04E714 lea.l $4(a2), a4 */
    a3 = 0x0004E768u;                                              /* 0x04E718 lea.l $4e768(pc), a3 */
    for (i = 6; i >= 0; i--) {                                     /* 0x04E712..0x04E760 */
        uint16_t sh = (uint16_t)i & 15u;
        int32_t d0l;
        int16_t div;
        uint16_t q;

        r->d[7] = set_word(r->d[7], (uint16_t)i);
        d0w = rd16(m, a5 + 0x5E9Au);                               /* 0x04E71C move.w $5e9a(a5), d0 */
        if (sh != 0u) {
            d0w = (uint16_t)((d0w >> sh) | (d0w << (16u - sh)));   /* 0x04E720 ror.w d7, d0 */
        }
        d0w &= 0x03FFu;                                            /* 0x04E722 andi.w #$3ff, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4, d0w);                                          /* 0x04E726 move.w d0, (a4) */

        d0l = (int32_t)(int16_t)rd16(m, a3) << 8; a3 += 2u;        /* 0x04E728..0x04E72C */
        wr32(m, a4 + 4u, (uint32_t)d0l);                           /* 0x04E72E move.l d0, $4(a4) */
        d0l = (int32_t)(int16_t)rd16(m, a3) << 8; a3 += 2u;        /* 0x04E732..0x04E736 */
        wr32(m, a4 + 8u, (uint32_t)d0l);                           /* 0x04E738 move.l d0, $8(a4) */
        div = (int16_t)rd16(m, a3); a3 += 2u;
        wr16(m, a4 + 2u, (uint16_t)div);                           /* 0x04E73C move.w (a3)+, $2(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a3)); a3 += 4u;                /* 0x04E740 move.l (a3)+, $10(a4) */

        q = (uint16_t)((int16_t)(0x0001C000 / (int32_t)div));      /* 0x04E744..0x04E74A */
        q = (uint16_t)(-(int16_t)q + 0x0100);                      /* 0x04E74E..0x04E750 */
        r->d[0] = set_word(r->d[0], q);
        wr8(m, a4 + 0x0Cu, (uint8_t)q);                            /* 0x04E754 move.b d0, $c(a4) */
        wr8(m, a4 + 0x0Du, (uint8_t)q);                            /* 0x04E758 move.b d0, $d(a4) */
        a4 += 0x14u;                                               /* 0x04E75C lea.l $14(a4), a4 */
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[3] = a3;
    r->a[4] = a4;
    wr8(m, a2 + 2u, 0x0Bu);                                        /* 0x04E63A..0x04E764 bra.w $4e63a */

L_04E640:
    a4 = a2 + 4u;                                                  /* 0x04E642 lea.l $4(a2), a4 */
    for (i = 6; i >= 0; i--) {                                     /* 0x04E640..0x04E64E */
        r->d[0] = set_word(r->d[0], (uint16_t)i);
        if ((int16_t)rd16(m, a4) < 0) {                            /* 0x04E646..0x04E648 */
            break;
        }
        a4 += 0x14u;                                               /* 0x04E64A lea.l $14(a4), a4 */
    }
    r->a[4] = a4;
    if (i < 0) {
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    } else {
        uint16_t sh = (uint16_t)(r->d[7] & 15u);
        uint32_t d0l, d1l;
        int16_t d2s, q;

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
        q = (uint16_t)(-(int16_t)q + 0x0100);                      /* 0x04E6BA..0x04E6BC */
        r->d[0] = set_word(r->d[0], (uint16_t)q);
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

    /* 0x04E6E8: decrement timer */
    cnt = (uint16_t)(rd16(m, a2) - 1u);                            /* 0x04E6E8 subq.w #1, (a2) */
    wr16(m, a2, cnt);
    if ((int16_t)cnt >= 0) {                                       /* 0x04E6EA bpl.w $4e7ae */
        goto L_04E7AE;
    }
    /* 0x04E6EE (no capture reaches it yet, not counted) */
    b = (int8_t)(rd8(m, a2 + 2u) - 1u);
    wr8(m, a2 + 2u, (uint8_t)b);
    if (b >= 0) {
        goto L_04E640;
    }
    wr32(m, a2 - 0x0Cu, 0x0004E6FEu);
    /* fall through to restart */
    a4 = a2 + 4u;
    r->a[4] = a4;
    for (i = 6; i >= 0; i--) {
        r->d[7] = set_word(r->d[7], (uint16_t)i);
        if ((int16_t)rd16(m, a4) >= 0) {
            goto L_04E7AE;
        }
        a4 += 0x14u;
        r->a[4] = a4;
    }
    return -1;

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
            if (helper_04E9AA(m, r) < 0) {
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
