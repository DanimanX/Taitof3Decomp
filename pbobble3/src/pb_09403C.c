/* ROM 0x09403C: animate object A4, check script 0x0945A0 and timer <= 1, spawn projectile 0x093F0C, switch script to 0x094508, negate X velocity, and advance state to 940B4. */
#include "pb_auto.h"

/* ROM 0x093DB0: draw sprite list *(A4+4)->+4 relative to object A4 position/flip/palette via Pb_002A70. */
static int sub_093DB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 4u);                /* 0x093DB0 movea.l $4(a4), a0 */
    uint16_t d4w = rd16(m, a4 + 0x22u);             /* 0x093DB8 move.w $22(a4), d4 */
    uint16_t d5w = rd16(m, a4 + 8u);                /* 0x093DBC move.w $8(a4), d5 */
    uint16_t d6w = rd16(m, a4 + 0x0Cu);             /* 0x093DC0 move.w $c(a4), d6 */
    uint16_t d7w = rd16(m, a4 + 0x20u);             /* 0x093DC4 move.w $20(a4), d7 */

    a0 = rd32(m, a0 + 4u);                          /* 0x093DB4 movea.l $4(a0), a0 */
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);

    for (;;) {
        uint32_t d0 = rd32(m, a0);                  /* 0x093DC8 move.l (a0)+, d0 */
        uint32_t a1;
        uint16_t d1w, d2w, d3w, d0w;
        int rc;

        a0 += 4u;
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x093DCA beq.b $93e14 */
            break;
        }
        a1 = d0;                                    /* 0x093DCC movea.l d0, a1 */
        d1w = rd16(m, a0);                          /* 0x093DCE move.w (a0)+, d1 */
        a0 += 2u;
        d2w = rd16(m, a0);                          /* 0x093DD0 move.w (a0)+, d2 */
        a0 += 2u;
        if (d7w != 0u) {                            /* 0x093DD2..0x093DD4 tst.w d7 ; beq.b $93dd8 */
            d1w = (uint16_t)(-(int16_t)d1w);        /* 0x093DD6 neg.w d1 */
        }
        d1w = (uint16_t)(d1w + d5w);                /* 0x093DD8 add.w d5, d1 */
        d2w = (uint16_t)(d2w + d6w);                /* 0x093DDA add.w d6, d2 */

        d0w = (uint16_t)rd8(m, a1 + 1u);            /* 0x093DDC..0x093DDE moveq #$0, d0 ; move.b $1(a1), d0 */
        d0w = (uint16_t)((d0w + 1u) << 3);          /* 0x093DE2..0x093DE4 addq.w #$1, d0 ; lsl.w #$3, d0 */
        d1w = (uint16_t)(d1w - d0w);                /* 0x093DE6 sub.w d0, d1 */

        d0 = (uint32_t)rd8(m, a1);                  /* 0x093DE8..0x093DEA moveq #$0, d0 ; move.b (a1), d0 */
        d0w = (uint16_t)((d0 + 1u) << 4);           /* 0x093DEC..0x093DEE addq.w #$1, d0 ; lsl.w #$4, d0 */
        d2w = (uint16_t)(d2w - d0w);                /* 0x093DF0 sub.w d0, d2 */

        d3w = rd16(m, a0);                          /* 0x093DF2 move.w (a0)+, d3 */
        a0 += 2u;
        d3w ^= d7w;                                 /* 0x093DF4 eor.w d7, d3 */
        d0w = (uint16_t)(rd16(m, a0) + d4w);        /* 0x093DF6..0x093DF8 move.w (a0)+, d0 ; add.w d4, d0 */
        a0 += 2u;

        r->d[0] = (uint32_t)d0w;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[0] = a0;
        r->a[1] = a1;

        push_word(m, r, d3w);                       /* 0x093DFA move.w d3, -(a7) */
        push_word(m, r, d0w);                       /* 0x093DFC move.w d0, -(a7) */
        push_word(m, r, d2w);                       /* 0x093DFE move.w d2, -(a7) */
        push_word(m, r, d1w);                       /* 0x093E00 move.w d1, -(a7) */
        push_word(m, r, 0u);                        /* 0x093E02 move.w #$0, -(a7) */
        push_long(m, r, a1);                        /* 0x093E06 move.l a1, -(a7) */
        push_long(m, r, 0x00093E0Eu);               /* 0x093E08 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 0x0Eu;                           /* 0x093E0E lea.l $e(a7), a7 */
        /* 0x093E12 bra.b $93dc8 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x093E14 rts */
    return 0;
}

/* ROM 0x093F0C: initialize spawned projectile object A4 with pos (D0,D1), vel (D2,D3), flip D4, pal D5, flag D6, script A0, and state 93F44. */
static int sub_093F0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x093F0C move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);         /* 0x093F10 move.w d1, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x093F14 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x093F18 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, r->d[2]);                   /* 0x093F1C move.l d2, $10(a4) */
    wr32(m, a4 + 0x14u, r->d[3]);                   /* 0x093F20 move.l d3, $14(a4) */
    wr16(m, a4 + 0x20u, (uint16_t)r->d[4]);         /* 0x093F24 move.w d4, $20(a4) */
    wr16(m, a4 + 0x22u, (uint16_t)r->d[5]);         /* 0x093F28 move.w d5, $22(a4) */
    wr8(m, a4 + 0x28u, (uint8_t)r->d[6]);           /* 0x093F2C move.b d6, $28(a4) */
    push_long(m, r, a4);                            /* 0x093F30 move.l a4, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x093F32 move.l a0, -(a7) */
    push_long(m, r, 0x00093F3Au);                   /* 0x093F34 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x093F3A addq.w #$8, a7 */
    wr32(m, r->a[6], 0x00093F44u);                  /* 0x093F3C move.l #$93f44, (a6) */
    r->a[7] += 4u;                                  /* 0x093F42 rts */
    return 0;
}

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke sub_093F0C. */
static int sub_08A49C_093F0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (target == 0x00093F0Cu) {
                if (sub_093F0C(m, r) < 0) return -1;
            } else {
                return -1;
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

int Pb_09403C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d5w;
    int rc;

    push_long(m, r, a4);                            /* 0x09403C move.l a4, -(a7) */
    push_long(m, r, 0x00094044u);                   /* 0x09403E jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x094044 addq.w #$4, a7 */

    push_long(m, r, 0x0009404Au);                   /* 0x094046 bsr.w $93db0 */
    if ((rc = sub_093DB0(m, r)) < 0) return rc;

    a0 = rd32(m, a4 + 4u);                          /* 0x09404A movea.l $4(a4), a0 */
    r->a[0] = a0;
    if (rd32(m, a0 + 4u) != 0x000945A0u ||          /* 0x09404E..0x094056 cmpi.l #$945a0, $4(a0) ; bne.b $94034 */
        (int16_t)rd16(m, a4) > 1) {                 /* 0x094058..0x09405C cmpi.w #$1, (a4) ; bgt.b $94034 */
        wr32(m, r->a[6], 0x0009403Cu);              /* tail $94034: move.l #$9403c, (a6) */
        r->a[7] += 4u;                              /* tail $9403a: rts */
        return 0;
    }

    r->a[0] = 0x000943F8u;                          /* 0x09405E lea.l $943f8(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 8u));  /* 0x094062 move.w $8(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0Cu)); /* 0x094066 move.w $c(a4), d1 */
    r->d[2] = 0xFFFE0000u;                          /* 0x09406A move.l #$fffe0000, d2 */
    r->d[4] = 0u;                                   /* 0x094070 moveq #$0, d4 */
    if (rd8(m, a4 + 0x28u) == 0u) {                 /* 0x094072..0x094076 tst.b $28(a4) ; bne.b $9407c */
        r->d[2] = (uint32_t)(-(int32_t)r->d[2]);    /* 0x094078 neg.l d2 */
        r->d[4] = 1u;                               /* 0x09407A moveq #$1, d4 */
    }
    r->d[3] = 0xFFFE8000u;                          /* 0x09407C move.l #$fffe8000, d3 */
    d5w = (uint16_t)(rd16(m, a4 + 0x22u) + 3u);     /* 0x094082..0x094086 move.w $22(a4), d5 ; addq.w #$3, d5 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = 0x0000000Fu;                          /* 0x094088 moveq #$f, d6 */

    push_long(m, r, 0x00093F0Cu);                   /* 0x09408A move.l #$93f0c, -(a7) */
    push_long(m, r, 0x00094096u);                   /* 0x094090 jsr $8a49c.l */
    if ((rc = sub_08A49C_093F0C(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x094096 addq.w #$4, a7 */

    push_long(m, r, a4);                            /* 0x094098 move.l a4, -(a7) */
    push_long(m, r, 0x00094508u);                   /* 0x09409A move.l #$94508, -(a7) */
    push_long(m, r, 0x000940A6u);                   /* 0x0940A0 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0940A6 addq.w #$8, a7 */

    wr32(m, a4 + 0x10u, (uint32_t)(-(int32_t)rd32(m, a4 + 0x10u))); /* 0x0940A8 neg.l $10(a4) */
    wr32(m, r->a[6], 0x000940B4u);                  /* 0x0940AC move.l #$940b4, (a6) */
    r->a[7] += 4u;                                  /* 0x0940B2 rts */
    return 0;
}
