/* ROM 0x080C1C: task segment; builds the stage background/scroll handler list at A5+0x6DE6 from table 0x080BE4[A5+0x45AC], initializes each entry, then runs all entries once per frame. */
#include "kk_auto.h"

/* divu.w: remainder in the high word, quotient in the low one; unchanged on overflow. The caller
 * refuses a divisor 0 (divide trap); the stage tables never give one: 0x047B3C only gets the data of 0x080F0C (first word 0x40)
 * and 0x0814FC (0xD0), so D4 starts at 0x40 / 0x50 and the word divisor stays >= 0x1019. */
static uint32_t kk_080C1C_divu_w(uint32_t num, uint16_t den)
{
    uint32_t d = (uint32_t)den;
    uint32_t q, rem;

    q = num / d;
    if (q > 0xFFFFu) {
        return num;
    }
    rem = num % d;
    return (rem << 16) | q;
}

/* ROM 0x080CA6: record active handler index, pointer, and callback address into A5+0x6DDC..0x6DE5. */
static void sKk_080CA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[7] >> 16) | (r->d[7] << 16);               /* 0x080CA6..0x080CA8 move.l d7, d0 ; swap d0 */
    uint16_t d0w = (uint16_t)((uint16_t)d0 - (uint16_t)r->d[7]);   /* 0x080CAA sub.w d7, d0 */

    d0 = set_word(d0, d0w);
    r->d[0] = d0;
    wr16(m, a5 + 0x6DDCu, d0w);                                    /* 0x080CAC move.w d0, $6ddc(a5) */
    wr32(m, a5 + 0x6DDEu, r->a[2]);                                /* 0x080CB0 move.l a2, $6dde(a5) */
    wr32(m, a5 + 0x6DE2u, rd32(m, r->a[2] - 0x0Cu));               /* 0x080CB4 move.l -$c(a2), $6de2(a5) */
    r->a[7] += 4u;                                                 /* 0x080CBA rts */
}

/* ROM 0x002C68: allocate free task slot in A5-0x28C (16 x 0x12 bytes) with handler 0x002DAA. */
static int sKk_080C1C_002C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint32_t a0 = a5 - 0x028Cu;
    uint16_t d1w = 0x000Fu;
    int found = 0;

    push_long(m, r, saved_a1);
    push_long(m, r, saved_a0);
    push_long(m, r, 0x00002C6Au);
    r->a[7] += 4u;

    for (;;) {
        if (rd32(m, a0) == 0u) {
            found = 1;
            break;
        }
        a0 += 0x12u;
        d1w = (uint16_t)(d1w - 1u);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    if (!found) {
        r->d[1] = d1w;
        r->a[0] = rd32(m, r->a[7]);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 12u;
        return 0;
    }

    wr32(m, a0 + 6u, r->d[0]);
    wr32(m, a0 + 0x0Au, rd32(m, r->a[7]));
    wr32(m, a0 + 0x0Eu, rd32(m, r->a[7] + 4u));

    push_long(m, r, 0x00002C80u);
    a0 += 4u;
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);
    if (d1w == 0u) {
        d1w = 1u;
    }
    wr16(m, a5 - 0x016Cu, d1w);
    wr16(m, a0, d1w);
    r->a[7] += 4u;

    wr32(m, a0 - 4u, 0x00002DAAu);
    r->d[1] = 0u;
    r->a[0] = a0;
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x047B3C: initialize perspective ground scroll tables and switch handler to 0x047CA0. */
static int sKk_047B3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a4;
    uint32_t d0, d1, d2, d3, d4, d6, d7;
    uint16_t d0w, d2w, d3w, d4w, d5w, d6w, d7w;
    int rc;

    r->a[6] = 0x00047D2Cu;                                         /* 0x047B3C movea.l #$47d2c, a6 */
    wr32(m, a2 + 0x10u, 0x00408134u);                              /* 0x047B42 move.l #$408134, $10(a2) */
    wr32(m, a2 + 0x00u, 0x00414E14u);                              /* 0x047B4A move.l #$414e14, (a2) */
    wr32(m, a2 + 0x04u, 0x00415254u);                              /* 0x047B50 move.l #$415254, $4(a2) */
    a0 = 0x00628400u;                                              /* 0x047B58 lea.l $628400.l, a0 */
    a1 = 0x0062A400u;                                              /* 0x047B5E lea.l $62a400.l, a1 */

    d0w = rd16(m, a5 - 0x7EF8u);                                   /* 0x047B8E move.w -$7ef8(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x047B92 adda.w d0, a0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x047B94 adda.w d0, a1 */
    wr32(m, a2 + 0x08u, a0);                                       /* 0x047B96 move.l a0, $8(a2) */
    wr32(m, a2 + 0x0Cu, a1);                                       /* 0x047B9A move.l a1, $c(a2) */
    wr16(m, a2 - 0x04u, 0x001Eu);                                  /* 0x047B9E move.w #$1e, -$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x00047CA0u);                              /* 0x047BA4 move.l #$47ca0, -$c(a2) */
    a4 = rd32(m, a2 - 0x08u);                                      /* 0x047BAC movea.l -$8(a2), a4 */
    d2 = 0x10000000u;                                              /* 0x047BB0 move.l #$10000000, d2 */
    d4w = rd16(m, a4); a4 += 2u;                                   /* 0x047BB6 move.w (a4)+, d4 */
    d5w = rd16(m, a4); a4 += 2u;                                   /* 0x047BB8 move.w (a4)+, d5 */
    d7 = ((uint32_t)d4w) << 16;                                    /* 0x047BBA..0x047BBE moveq #0,d7 ; move.w d4,d7 ; swap d7 */
    d4w = (uint16_t)(d4w - 0x0080u);                               /* 0x047BC0 subi.w #$80, d4 */
    if ((int16_t)d4w >= 0) {                                       /* 0x047BC4 bmi.b $47bdc */
        /* 0x047BC6..0x047BDA */
        a0 = rd32(m, a2 + 0x00u) + 0x0100u + (uint32_t)((int32_t)(int16_t)d4w * 2);
        a1 = rd32(m, a2 + 0x04u) + 0x0100u + (uint32_t)((int32_t)(int16_t)d4w * 2);
        d6 = 0x00000002u;
    } else {
        a0 = rd32(m, a2 + 0x00u) + 0x00FEu + (uint32_t)((int32_t)(int16_t)d4w * 2); /* 0x047BDC..0x047BE2 */
        a1 = rd32(m, a2 + 0x04u) + 0x00FEu + (uint32_t)((int32_t)(int16_t)d4w * 2); /* 0x047BDE..0x047BE8 */
        d6 = 0xFFFFFFFEu;                                          /* 0x047BEE moveq #$fe, d6 */
        d4w = (uint16_t)(0u - d4w);                                /* 0x047BF0 neg.w d4 */
    }
    d6w = (uint16_t)d6;
    d4 = (uint32_t)(int32_t)(int16_t)d4w;                          /* 0x047BF2 ext.l d4 */

    for (;;) {
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 + d5w);            /* 0x047BF4 add.w d5, d7 */
        d5w = (uint16_t)(d5w - 1u);                                /* 0x047BF6 subq.w #$1, d5 */
        if (d4 == 0u) return -1;                                   /* divide trap; no list of the ROM starts with 0x80 */ /* a zero divide is an endless trap of the game */
        d3 = d2 / d4;                                              /* 0x047BF8..0x047BFA move.l d2, d3 ; divu.l d4, d3 */
        d2 += (d3 >> 1);                                           /* 0x047BFE..0x047C02 move.l d3,d0 ; lsr.l #1,d0 ; add.l d0,d2 */
        for (;;) {
            uint32_t sw = (d2 >> 16) | (d2 << 16);                 /* 0x047C0A swap d2 */
            if ((uint16_t)sw == 0u) return -1;                     /* divide trap */ /* a zero divide is an endless trap of the game */
            d0 = kk_080C1C_divu_w(0x10000000u, (uint16_t)sw);      /* 0x047C04..0x047C0C */
            d0w = (uint16_t)(0u - (uint16_t)d0);                   /* 0x047C10 neg.w d0 */
            d0 = (d0 & 0xFFFFFF00u) | 0x80u;                       /* 0x047C12 move.b #$80, d0 */
            r->d[0] = (d0 & 0xFFFF0000u) | (uint16_t)((d0w & 0xFF00u) | 0x0080u);
            push_long(m, r, 0x00047C18u);                          /* 0x047C16 jsr (a6) -> 0x047D2C */
            rc = Kk_047D2C(m, r);
            if (rc < 0) {
                return rc;
            }
            d0w = (uint16_t)r->d[0];
            d1 = r->d[1] << 6;                                     /* 0x047C18 lsl.l #$6, d1 */
            d1 = (d1 >> 16) | (d1 << 16);                          /* 0x047C1A swap d1 */
            d1 = set_word(d1, (uint16_t)(d1 ^ 0x003Fu));           /* 0x047C1C eori.w #$3f, d1 */
            wr16(m, a0, d0w);                                      /* 0x047C20 move.w d0, (a0) */
            wr16(m, a1, (uint16_t)d1);                             /* 0x047C22 move.w d1, (a1) */
            a0 += (uint32_t)(int32_t)(int16_t)d6w;                 /* 0x047C24 adda.w d6, a0 */
            a1 += (uint32_t)(int32_t)(int16_t)d6w;                 /* 0x047C26 adda.w d6, a1 */
            d2 += d3;                                              /* 0x047C28 add.l d3, d2 */
            d4w = (uint16_t)(d4w + 1u);                            /* 0x047C2A addq.w #$1, d4 */
            d4 = set_word(d4, d4w);
            d5w = (uint16_t)(d5w - 1u);                            /* 0x047C2C dbra d5, $47c04 */
            if (d5w == 0xFFFFu) {
                break;
            }
        }
        d2 -= (d3 >> 1);                                           /* 0x047C30..0x047C34 move.l d3,d0 ; lsr.l #1,d0 ; sub.l d0,d2 */
        d0 = d3 >> 1;
        d5w = rd16(m, a4); a4 += 2u;                               /* 0x047C36 move.w (a4)+, d5 */
        if ((int16_t)d5w <= 0) {                                   /* 0x047C38 ble.b $47c6c */
            break;
        }
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 + d5w);            /* 0x047C3A add.w d5, d7 */
        d5w = (uint16_t)(d5w - 1u);                                /* 0x047C3C subq.w #$1, d5 */
        {
            uint32_t sw = (d2 >> 16) | (d2 << 16);                 /* 0x047C44 swap d2 */
            if ((uint16_t)sw == 0u) return -1;                     /* divide trap */ /* a zero divide is an endless trap of the game */
            d0 = kk_080C1C_divu_w(0x10000000u, (uint16_t)sw);      /* 0x047C3E..0x047C46 */
            d0w = (uint16_t)(0u - (uint16_t)d0);                   /* 0x047C4A neg.w d0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0w & 0xFF00u) | 0x0080u); /* 0x047C4C move.b #$80, d0 */
            r->d[0] = d0;
            push_long(m, r, 0x00047C52u);                          /* 0x047C50 jsr (a6) -> 0x047D2C */
            rc = Kk_047D2C(m, r);
            if (rc < 0) {
                return rc;
            }
            d0w = (uint16_t)r->d[0];
            d1 = r->d[1] << 6;                                     /* 0x047C52 lsl.l #$6, d1 */
            d1 = (d1 >> 16) | (d1 << 16);                          /* 0x047C54 swap d1 */
            d1 = set_word(d1, (uint16_t)(d1 ^ 0x003Fu));           /* 0x047C56 eori.w #$3f, d1 */
        }
        for (;;) {
            wr16(m, a0, d0w);                                      /* 0x047C5A move.w d0, (a0) */
            wr16(m, a1, (uint16_t)d1);                             /* 0x047C5C move.w d1, (a1) */
            a0 += (uint32_t)(int32_t)(int16_t)d6w;                 /* 0x047C5E adda.w d6, a0 */
            a1 += (uint32_t)(int32_t)(int16_t)d6w;                 /* 0x047C60 adda.w d6, a1 */
            d4w = (uint16_t)(d4w + 1u);                            /* 0x047C62 addq.w #$1, d4 */
            d4 = set_word(d4, d4w);
            d5w = (uint16_t)(d5w - 1u);                            /* 0x047C64 dbra d5, $47c5a */
            if (d5w == 0xFFFFu) {
                break;
            }
        }
        d5w = rd16(m, a4); a4 += 2u;                               /* 0x047C68 move.w (a4)+, d5 */
        if ((int16_t)d5w <= 0) {                                   /* 0x047C6A bgt.b $47bf2 */
            break;
        }
        d4 = (uint32_t)(int32_t)(int16_t)d4w;
    }

    d3w = (uint16_t)d7;                                            /* 0x047C6C move.w d7, d3 */
    d7 = (d7 >> 16) | (d7 << 16);                                  /* 0x047C6E swap d7 */
    d2w = (uint16_t)d7;                                            /* 0x047C70 move.w d7, d2 */
    if ((int16_t)d6w < 0) {                                        /* 0x047C72..0x047C74 tst.w d6 ; bpl.b $47c78 */
        d3w = (uint16_t)(0u - d3w);                                /* 0x047C76 neg.w d3 */
    }
    d3w = (uint16_t)(d3w + d2w);                                   /* 0x047C78 add.w d2, d3 */
    d2 = set_word(d2, d2w);
    d3 = set_word(d3, d3w);
    if (d3w < d2w) {                                               /* 0x047C7A..0x047C7C cmp.w d2, d3 ; bcc.b $47c80 */
        uint32_t t = d2; d2 = d3; d3 = t;                          /* 0x047C7E exg.l d2, d3 */
        d2w = (uint16_t)d2;
        d3w = (uint16_t)d3;
    }
    wr16(m, a2 + 0x16u, d2w);                                      /* 0x047C80 move.w d2, $16(a2) */
    wr16(m, a2 + 0x18u, d3w);                                      /* 0x047C84 move.w d3, $18(a2) */
    d0w = rd16(m, rd32(m, a2 + 0x10u));                            /* 0x047C88 move.w ([$10, a2]), d0 */
    wr16(m, a2 + 0x14u, d0w);                                      /* 0x047C8E move.w d0, $14(a2) */
    d6w = (uint16_t)(d2w - d0w);                                   /* 0x047C92..0x047C96 move.w d2, d6 ; sub.w d0, d6 */
    d7w = (uint16_t)(d3w - d0w);                                   /* 0x047C94..0x047C98 move.w d3, d7 ; sub.w d0, d7 */
    d4w = d6w;                                                     /* 0x047C9A move.w d6, d4 */
    d5w = d7w;                                                     /* 0x047C9C move.w d7, d5 */

    d4w = (uint16_t)(d4w - d6w);                                   /* 0x047CC0 sub.w d6, d4 */
    if ((int16_t)(d4w + d6w) < (int16_t)d6w) {                                        /* 0x047CC2 bge.b $47cc8 */
        d2w = (uint16_t)(d2w + d4w);
        d6w = (uint16_t)(d6w + d4w);
    }
    d5w = (uint16_t)(d5w - d7w);                                   /* 0x047CC8 sub.w d7, d5 */
    if ((int16_t)(d5w + d7w) > (int16_t)d7w) {                                        /* 0x047CCA ble.b $47cd0 */
        d3w = (uint16_t)(d3w + d5w);
        d7w = (uint16_t)(d7w + d5w);
    }
    d4w = (uint16_t)(d6w - 0x0010u);                               /* 0x047CD0..0x047CD2 */
    if ((int16_t)d6w < 0x0010) {                                        /* 0x047CD6 bge.b $47cdc */
        d2w = (uint16_t)(d2w - d4w);
        d6w = (uint16_t)(d6w - d4w);
    }
    d5w = (uint16_t)(d7w - 0x00F0u);                               /* 0x047CDC..0x047CDE */
    if ((int16_t)d7w > 0x00F0) {                                        /* 0x047CE2 ble.b $47ce8 */
        d3w = (uint16_t)(d3w - d5w);
        d7w = (uint16_t)(d7w - d5w);
    }
    d3w = (uint16_t)(d3w - d2w);                                   /* 0x047CE8 sub.w d2, d3 */

    r->d[0] = set_word(d0, d0w);
    r->d[1] = d1;
    r->d[2] = set_word(d2, d2w);
    r->d[3] = set_word(d3, d3w);
    r->d[4] = set_word(d4, d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(d6, d6w);
    r->d[7] = set_word(d7, d7w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;

    if ((int16_t)(d3w + d2w) <= (int16_t)d2w) {                                       /* 0x047CEA ble.b $47d2a */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a2 + 0x1Au, d6w);                                      /* 0x047CEC move.w d6, $1a(a2) */
    wr16(m, a2 + 0x1Cu, d7w);                                      /* 0x047CF0 move.w d7, $1c(a2) */
    d3w = (uint16_t)(d3w - 1u);                                    /* 0x047CF4 subq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], d3w);

    r->d[0] = 0x00010000u | d3w;                                   /* 0x047CF6..0x047CFA */
    r->a[0] = rd32(m, a2) + (uint32_t)((int32_t)(int16_t)d2w * 2);
    r->a[1] = rd32(m, a2 + 8u) - 0x20u + (uint32_t)((int32_t)(int16_t)d6w * 2);
    push_long(m, r, 0x00047D0Eu);
    sKk_080C1C_002C68(m, r);

    r->d[0] = 0x00010000u | d3w;                                   /* 0x047D0E..0x047D12 */
    r->a[0] = rd32(m, a2 + 4u) + (uint32_t)((int32_t)(int16_t)d2w * 2);
    r->a[1] = rd32(m, a2 + 0x0Cu) - 0x20u + (uint32_t)((int32_t)(int16_t)d6w * 2);
    push_long(m, r, 0x00047D28u);
    sKk_080C1C_002C68(m, r);

    r->a[7] += 4u;                                                 /* 0x047D28 rts */
    return 0;
}

/* ROM 0x04837E: add the barrier A2 to the list A5+0x6178 and bring the stage limits A5+0x6156 / 0x6158 near to it */
static int sKk_04837E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x6188u, (uint16_t)(rd16(m, a5 + 0x6188u) + 0x0001u)); /* 0x04837E addq.w #$1, $6188(a5) */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6188u));                /* 0x048382 move.w $6188(a5), d2 */
    wr32(m, a5 + 0x6178u + (uint32_t)(int32_t)(int16_t)r->d[2] * 4u, r->a[2]); /* 0x048386 move.l a2, $6178(a5, d2.w * 4) */
    r->a[4] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04838C movea.l -$8(a2), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x048390 move.w (a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x2u));              /* 0x048392 move.w $2(a4), d1 */
    if ((uint16_t)r->d[0] > rd16(m, a5 + 0x615Eu)) goto L_0483AC;      /* 0x048396..0x04839A cmp.w $615e(a5), d0 ; bhi.b $483ac */
    wr16(m, a5 + 0x618Au, (uint16_t)r->d[2]);                          /* 0x04839C move.w d2, $618a(a5) */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x0483A0 addq.w #$1, d2 */
    wr16(m, a5 + 0x618Cu, (uint16_t)r->d[2]);                          /* 0x0483A2 move.w d2, $618c(a5) */
    wr16(m, a5 + 0x6156u, (uint16_t)r->d[0]);                          /* 0x0483A6 move.w d0, $6156(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483AA rts  */
    return 0;
L_0483AC:
    if ((uint16_t)r->d[1] > rd16(m, a5 + 0x6158u)) goto L_0483B6;      /* 0x0483AC..0x0483B0 cmp.w $6158(a5), d1 ; bhi.b $483b6 */
    wr16(m, a5 + 0x6158u, (uint16_t)r->d[1]);                          /* 0x0483B2 move.w d1, $6158(a5) */
L_0483B6:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483B6 rts  */
    return 0;
}

/* ROM 0x002CC2: allocate a free 18-byte DMA/task slot in A5-0x28C..+0x12*15 and queue callback 0x002DB2 with (D0, A0, A1). */
static int sKk_002CC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x028Cu;                                    /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t d1w = 15u;                                            /* 0x002C9E moveq #$f,d1 */
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint8_t found = 0u;

    /* 0x002CC2 bsr.b $2c92 ; 0x002C92..0x002C98 save a0-a1 on stack */
    push_long(m, r, saved_a1);
    push_long(m, r, saved_a0);
    /* Write transient return address 0x0002C80 below stack if slot is found, or 0x0002CC4 during 002C92. */
    wr32(m, r->a[7] - 4u, 0x0002CC4u);

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1u;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    if (found == 0u) {
        /* 0x002C8C..0x002C90 (not run in this copy, not counted here: validated in another file) */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a0 + 6u, r->d[0]);                                     /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, a0 + 0x0Au, rd32(m, r->a[7] + 0u));                    /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, a0 + 0x0Eu, rd32(m, r->a[7] + 4u));                    /* 0x002C78 move.l $4(a7),$e(a0) */

    /* 0x002C7E bsr.b $2cae */
    wr32(m, r->a[7] - 4u, 0x0002C80u);
    a0 += 4u;                                                      /* 0x002CAE addq.l #$4,a0 */
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 move.w -$16c(a5),d1 ; addq.w #1,d1 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        /* 0x002CB8 (not run in this copy, not counted here: validated in another file) */
        d1w = 1u;
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, a0, d1w);                                              /* 0x002CBE move.w d1,(a0) */

    wr32(m, a0 - 4u, 0x0002DB2u);                                  /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}

/* ROM 0x04F0A0: draw object A2 sprite using frame table at 0x04ECB6 and tail-call Kk_003E3C. */
static int sKk_04F0A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F0A0 movea.l -$8(a2),a3 */
    uint16_t d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u)); /* 0x04F0A4..0x04F0A8 */
    uint16_t d0w = (uint16_t)(d2w + 0x0030u);                      /* 0x04F0AC..0x04F0AE */
    uint16_t d3w, d5w;

    r->a[3] = a3;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04F0B2..0x04F0B6 cmpi.w #$1a0,d0 ; bhi.b $4f0f6 */
        r->a[7] += 4u;                                             /* 0x04F0F6 rts */
        return 0;
    }

    d3w = rd16(m, a2 + 8u);                                        /* 0x04F0B8 move.w $8(a2),d3 */
    if ((int16_t)d3w < 0x0060) {                                   /* 0x04F0BC..0x04F0C2 cmpi.w #$60,d3 ; bge.b $4f0c6 ; move.w #$60,d3 */
        d3w = 0x0060u;
    }
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04F0C6 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0CA..0x04F0CC moveq #$0,d4 ; move.w $2(a3),d4 */
    d5w = rd16(m, a3 + 4u);                                        /* 0x04F0D0 move.w $4(a3),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if (rd8(m, a2 + 0x1Du) != 0u) {                                /* 0x04F0D4..0x04F0D8 tst.b $1d(a2) ; beq.b $4f0de */
        r->d[5] ^= 0x0100u;                                        /* 0x04F0DA bchg #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04F0DE..0x04F0E4 */
    d0w = (uint16_t)(rd16(m, 0x0004ECB6u + (uint32_t)d0w * 2u) + rd16(m, a3)); /* 0x04F0E8..0x04F0EE */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F0F0 jmp $3e3c.l */
}

/* ROM 0x04ED46: frame handler of the bird after 0x04ED3E */
static int sKk_04ED46(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (rd8(m, r->a[5] + 0x5EA2u) != 0u) {                         /* 0x04ED46..0x04ED4A tst.b $5ea2(a5) ; bne.w $4ee4a */
        wr16(m, a2, 0u);                                           /* 0x04EE4A clr.w (a2) */
        wr16(m, a2 + 2u, 3u);                                      /* 0x04EE4C move.w #$3, $2(a2) */
        wr32(m, a2 + 8u, 0x00660000u);                             /* 0x04EE52 move.l #$660000, $8(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EE62u);                          /* 0x04EE5A move.l #$4ee62, -$c(a2) */
        r->pc = 0x04EE62u;
        return Kk_04EE62(m, r);
    }
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) != 0u) return sKk_04F0A0(m, r); /* 0x04ED4E..0x04ED54 btst.b #$0, $13a9(a5) ; bne.w $4f0a0 */
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));                     /* 0x04ED58 subq.w #$1, (a2) */
    if ((int16_t)rd16(m, a2) < 0) { r->pc = 0x04ED9Au; return Kk_04ED9A(m, r); } /* 0x04ED5A bmi.w $4ed9a */
    r->d[0] = (uint32_t)((int32_t)(rd32(m, a2 + 0xCu) - rd32(m, a2 + 4u)) >> 5); /* 0x04ED5E..0x04ED66 */
    r->d[1] = rd32(m, a2 + 0x10u);                                 /* 0x04ED68 move.l $10(a2), d1 */
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - r->d[1]) >> 4);       /* 0x04ED6C..0x04ED6E sub.l d1, d0 ; asr.l #$4, d0 */
    r->d[1] += r->d[0];                                            /* 0x04ED70 add.l d0, d1 */
    wr32(m, a2 + 0x10u, r->d[1]);                                  /* 0x04ED72 move.l d1, $10(a2) */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);                  /* 0x04ED76 add.l d1, $4(a2) */
    r->d[0] = (uint32_t)((int32_t)(rd32(m, a2 + 0x14u) - rd32(m, a2 + 8u)) >> 4); /* 0x04ED7A..0x04ED82 */
    r->d[1] = rd32(m, a2 + 0x18u);                                 /* 0x04ED84 move.l $18(a2), d1 */
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - r->d[1]) >> 4);       /* 0x04ED88..0x04ED8A sub.l d1, d0 ; asr.l #$4, d0 */
    r->d[1] += r->d[0];                                            /* 0x04ED8C add.l d0, d1 */
    wr32(m, a2 + 0x18u, r->d[1]);                                  /* 0x04ED8E move.l d1, $18(a2) */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + r->d[1]);                  /* 0x04ED92 add.l d1, $8(a2) */
    return sKk_04F0A0(m, r);                                       /* 0x04ED96 bra.w $4f0a0 */
}

/* ROM 0x096D0A: sound command (word in the stack), only when the sound is on: 0x096D1A */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x096D18 rts  */
    return 0;
}

/* ROM 0x0027FA with its result in Z: when the queue is full it gives A0 back, else A0 is the slot (0x002804 / 0x00280C) */
static int sKk_0027FA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];

    if (Kk_0027FA(m, r) < 0) return -1;
    r->sr = (uint16_t)(r->a[0] != a0 ? r->sr | 4u : r->sr & ~4u);
    return 0;
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and its line scroll (0x62A000) */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    r->pc = 0x00001FC6u;                                           /* 0x0024F8 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* The handler of a list entry, -$c(A2): the first one comes from the stage table, later ones from the handler itself (move.l #x, -$c(a2)). */
static int handler(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    r->pc = target;
    switch (target) {
    case 0x047AE0u: r->a[7] += 4u; return 0;                       /* ROM 0x047AE0: rts */
    case 0x047B3Cu: return sKk_047B3C(m, r);
    case 0x047CA0u: return Kk_047CA0(m, r);
    case 0x047D60u: return Kk_047D60(m, r);
    case 0x047DDAu: return Kk_047DDA(m, r);
    case 0x047DE0u: return Kk_047DE0(m, r);
    case 0x047DE6u: return Kk_047DE6(m, r);
    case 0x047E42u: return Kk_047E42(m, r);
    case 0x0485BCu: return Kk_0485BC(m, r);
    case 0x0485CEu: return Kk_0485CE(m, r);
    case 0x0485F0u: return Kk_0485F0(m, r);
    case 0x04DCAAu: return Kk_04DCAA(m, r);
    case 0x04DD5Eu: return Kk_04DD5E(m, r);
    case 0x04DED8u: return Kk_04DED8(m, r);
    case 0x04DF3Eu: return Kk_04DF3E(m, r);
    case 0x04E332u: return Kk_04E332(m, r);
    case 0x04E3EEu: return Kk_04E3EE(m, r);
    case 0x04EA4Eu: return Kk_04EA4E(m, r);
    case 0x04EAA2u: return Kk_04EAA2(m, r);
    case 0x04EAE6u: return Kk_04EAE6(m, r);
    /* handlers with a file of their own */
    case 0x047AE2u: return Kk_047AE2(m, r);
    case 0x047B66u: return Kk_047B66(m, r);
    case 0x047E66u: return Kk_047E66(m, r);
    case 0x0486D8u: return Kk_0486D8(m, r);
    case 0x04870Au: return Kk_04870A(m, r);
    case 0x048728u: return Kk_048728(m, r);
    case 0x0487B6u: return Kk_0487B6(m, r);
    case 0x04880Au: return Kk_04880A(m, r);
    case 0x04882Cu: return Kk_04882C(m, r);
    case 0x04D8C4u: return Kk_04D8C4(m, r);
    case 0x04D8ECu: return Kk_04D8EC(m, r);
    case 0x04D906u: return Kk_04D906(m, r);
    case 0x04D966u: return Kk_04D966(m, r);
    case 0x04DA0Cu: return Kk_04DA0C(m, r);
    case 0x04DA2Cu: return Kk_04DA2C(m, r);
    case 0x04DA76u: return Kk_04DA76(m, r);
    case 0x04DCE2u: return Kk_04DCE2(m, r);
    case 0x04DCFEu: return Kk_04DCFE(m, r);
    case 0x04DD16u: return Kk_04DD16(m, r);
    case 0x04DD3Au: return Kk_04DD3A(m, r);
    case 0x04DD8Au: return Kk_04DD8A(m, r);
    case 0x04DDE0u: return Kk_04DDE0(m, r);
    case 0x04DE96u: return Kk_04DE96(m, r);
    case 0x04DF16u: return Kk_04DF16(m, r);
    case 0x04E33Eu: return Kk_04E33E(m, r);
    case 0x04E34Au: return Kk_04E34A(m, r);
    case 0x04E3AAu: return Kk_04E3AA(m, r);
    case 0x04E44Au: return Kk_04E44A(m, r);
    case 0x04E456u: return Kk_04E456(m, r);
    case 0x04E476u: return Kk_04E476(m, r);
    case 0x04E4A0u: return Kk_04E4A0(m, r);
    case 0x04E4D2u: return Kk_04E4D2(m, r);
    case 0x04E612u: return Kk_04E612(m, r);
    case 0x04E6E8u: return Kk_04E6E8(m, r);
    case 0x04E6FEu: return Kk_04E6FE(m, r);
    case 0x04E80Eu: return Kk_04E80E(m, r);
    case 0x04E8EEu: return Kk_04E8EE(m, r);
    case 0x04EB26u: return Kk_04EB26(m, r);
    case 0x04EB4Cu: return Kk_04EB4C(m, r);
    case 0x04EB6Eu: return Kk_04EB6E(m, r);
    case 0x04EB98u: return Kk_04EB98(m, r);
    case 0x04EBD0u: return Kk_04EBD0(m, r);
    case 0x04ECBEu: return Kk_04ECBE(m, r);
    case 0x04EDCEu: return Kk_04EDCE(m, r);
    case 0x04EE2Eu: return Kk_04EE2E(m, r);
    case 0x04EE62u: return Kk_04EE62(m, r);
    case 0x04EEDAu: return Kk_04EEDA(m, r);
    case 0x04EF4Cu: return Kk_04EF4C(m, r);
    case 0x04EFC2u: return Kk_04EFC2(m, r);
    case 0x04F040u: return Kk_04F040(m, r);
    case 0x04F13Eu: return Kk_04F13E(m, r);
    case 0x04F162u: return Kk_04F162(m, r);
    case 0x04F262u: return Kk_04F262(m, r);
    case 0x04F2A4u: return Kk_04F2A4(m, r);
    case 0x04F2D4u: return Kk_04F2D4(m, r);
    case 0x084704u: return Kk_084704(m, r);
    case 0x084912u: return Kk_084912(m, r);
    case 0x085BBCu: return Kk_085BBC(m, r);
    case 0x085F4Cu: return Kk_085F4C(m, r);
    case 0x086180u: return Kk_086180(m, r);
    case 0x086460u: return Kk_086460(m, r);
    /* second and later handlers: other entries of the same files */
    case 0x0488A2u: return Kk_04882C(m, r);
    case 0x0488C4u: return Kk_04882C(m, r);
    case 0x048A32u: return Kk_04882C(m, r);
    case 0x04D926u: return Kk_04D906(m, r);
    case 0x04D9A0u: return Kk_04D966(m, r);
    case 0x04DFA6u: return Kk_04DF6A(m, r);
    case 0x04E026u: return Kk_04DF6A(m, r);
    case 0x04E07Eu: return Kk_04DF6A(m, r);
    case 0x04E118u: return Kk_04E0C8(m, r);
    case 0x04E180u: return Kk_04E0C8(m, r);
    case 0x04E27Cu: return Kk_04E0C8(m, r);
    case 0x04E428u: return Kk_04E3EE(m, r);
    case 0x085014u: return Kk_084704(m, r);
    case 0x085030u: return Kk_084704(m, r);
    case 0x085168u: return Kk_084704(m, r);
    case 0x08518Au: return Kk_084704(m, r);
    case 0x0851FAu: return Kk_084704(m, r);
    case 0x085216u: return Kk_084704(m, r);
    case 0x0852B4u: return Kk_08521E(m, r);
    case 0x08530Cu: return Kk_08521E(m, r);
    case 0x08534Eu: return Kk_084704(m, r);
    case 0x085380u: return Kk_084704(m, r);
    case 0x0853A2u: return Kk_084704(m, r);
    case 0x085A7Eu: return Kk_084704(m, r);
    case 0x085AD8u: return Kk_085AA4(m, r);
    case 0x085F9Au: return Kk_085F4C(m, r);
    case 0x0861E4u: return Kk_086180(m, r);
    case 0x0862C8u: return Kk_086180(m, r);
    case 0x086342u: return Kk_086180(m, r);
    case 0x08639Au: return Kk_086180(m, r);
    case 0x0863F0u: return Kk_086180(m, r);
    case 0x08640Au: return Kk_086180(m, r);
    case 0x086436u: return Kk_086180(m, r);
    case 0x0864ACu: return Kk_086460(m, r);
    case 0x0864E4u: return Kk_086460(m, r);
    case 0x086524u: return Kk_086460(m, r);
    case 0x0865D2u: return Kk_086460(m, r);
    case 0x0865F6u: return Kk_086460(m, r);
    case 0x047ECEu: return Kk_047E42(m, r);
    case 0x04ED46u: return sKk_04ED46(m, r);
    case 0x085BE0u: return Kk_085BCA(m, r);
    case 0x084794u: return Kk_084732(m, r);
    case 0x0847FEu: return Kk_084732(m, r);
    case 0x084868u: return Kk_084732(m, r);
    case 0x08489Cu: return Kk_084732(m, r);
    case 0x08490Eu: return Kk_084732(m, r);
    case 0x085246u: return Kk_08521E(m, r);
    case 0x085B3Au: return Kk_085AA4(m, r);
    case 0x08661Eu: return Kk_086604(m, r);
    default:
        return -1;                  /* none left: every handler of the 28 stage tables and all 89 values that a move.l #x, -$c(a2) of the ROM stores are above */
    }
}

/* Where a handler that is split into segments goes on (a branch, or a jsr whose return address is already pushed). */
static int segment(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000B56u: return Kk_000B56(m, r);
    case 0x000B98u: return Kk_000B98(m, r);
    case 0x000BEAu: return Kk_000BEA(m, r);
    case 0x000C4Cu: return Kk_000C4C(m, r);
    case 0x000CD2u: return Kk_000CD2(m, r);
    case 0x0024D6u: return sKk_0024D6(m, r);
    case 0x0027FAu: return sKk_0027FA(m, r);
    case 0x0028AAu: return Kk_0028AA(m, r);
    case 0x002CC2u: return sKk_002CC2(m, r);
    case 0x003E3Cu: return Kk_003E3C(m, r);
    case 0x02A060u: return Kk_02A060(m, r);
    case 0x02A182u: return Kk_02A182(m, r);
    case 0x047A06u: return Kk_047A06(m, r);
    case 0x047A26u: return Kk_047A26(m, r);
    case 0x047A3Eu: return Kk_047A3E(m, r);
    case 0x047A56u: return Kk_047A56(m, r);
    case 0x047A7Cu: return Kk_047A7C(m, r);
    case 0x047AC8u: return Kk_047AC8(m, r);
    case 0x047AE2u: return Kk_047AE2(m, r);
    case 0x047B08u: return Kk_047B08(m, r);
    case 0x047B50u: return Kk_047B50(m, r);
    case 0x047B66u: return Kk_047B66(m, r);
    case 0x047BA4u: return Kk_047BA4(m, r);
    case 0x047CA0u: return Kk_047CA0(m, r);
    case 0x047D2Cu: return Kk_047D2C(m, r);
    case 0x047D46u: return Kk_047D46(m, r);
    case 0x047D60u: return Kk_047D60(m, r);
    case 0x047DDAu: return Kk_047DDA(m, r);
    case 0x047DE0u: return Kk_047DE0(m, r);
    case 0x047DE6u: return Kk_047DE6(m, r);
    case 0x047E42u: return Kk_047E42(m, r);
    case 0x047E66u: return Kk_047E66(m, r);
    case 0x047EF2u: return Kk_047EF2(m, r);
    case 0x047F2Au: return Kk_047F2A(m, r);
    case 0x047FDEu: return Kk_047FDE(m, r);
    case 0x04811Cu: return Kk_04811C(m, r);
    case 0x048146u: return Kk_048146(m, r);
    case 0x04817Cu: return Kk_04817C(m, r);
    case 0x048246u: return Kk_048246(m, r);
    case 0x048318u: return Kk_048334(m, r);
    case 0x04831Au: return Kk_048334(m, r);
    case 0x048320u: return Kk_048334(m, r);
    case 0x048322u: return Kk_048334(m, r);
    case 0x048328u: return Kk_048334(m, r);
    case 0x04832Au: return Kk_048334(m, r);
    case 0x048330u: return Kk_048334(m, r);
    case 0x048332u: return Kk_048334(m, r);
    case 0x048334u: return Kk_048334(m, r);
    case 0x04837Eu: return sKk_04837E(m, r);
    case 0x0483B8u: return Kk_0483B8(m, r);
    case 0x04855Eu: return Kk_04855E(m, r);
    case 0x0485BCu: return Kk_0485BC(m, r);
    case 0x0485CEu: return Kk_0485CE(m, r);
    case 0x0485F0u: return Kk_0485F0(m, r);
    case 0x048626u: return Kk_048626(m, r);
    case 0x048690u: return Kk_048690(m, r);
    case 0x0486CCu: return Kk_0486CC(m, r);
    case 0x0486D8u: return Kk_0486D8(m, r);
    case 0x04870Au: return Kk_04870A(m, r);
    case 0x048728u: return Kk_048728(m, r);
    case 0x048798u: return Kk_048798(m, r);
    case 0x0487B6u: return Kk_0487B6(m, r);
    case 0x04880Au: return Kk_04880A(m, r);
    case 0x04882Cu: return Kk_04882C(m, r);
    case 0x048872u: return Kk_048872(m, r);
    case 0x04887Cu: return Kk_04882C(m, r);
    case 0x0488A2u: return Kk_04882C(m, r);
    case 0x0488C4u: return Kk_04882C(m, r);
    case 0x0488FAu: return Kk_04882C(m, r);
    case 0x048A32u: return Kk_04882C(m, r);
    case 0x048A3Au: return Kk_04882C(m, r);
    case 0x048A8Au: return Kk_048A8A(m, r);
    case 0x048A9Cu: return Kk_048A9C(m, r);
    case 0x04D1CEu: return Kk_04D1CE(m, r);
    case 0x04DAB2u: return Kk_04DAB2(m, r);
    case 0x04DAC6u: return Kk_04DAC6(m, r);
    case 0x04DB2Cu: return Kk_04DB2C(m, r);
    case 0x04DB6Cu: return Kk_04DB6C(m, r);
    case 0x04DBA4u: return Kk_04DCAA(m, r);
    case 0x04DBB6u: return Kk_04DBB6(m, r);
    case 0x04DC28u: return Kk_04DC28(m, r);
    case 0x04DC38u: return Kk_04DC38(m, r);
    case 0x04DC48u: return Kk_04DC48(m, r);
    case 0x04DC7Cu: return Kk_04DC7C(m, r);
    case 0x04DCAAu: return Kk_04DCAA(m, r);
    case 0x04DCCEu: return Kk_04DCCE(m, r);
    case 0x04DCD8u: return Kk_04DCD8(m, r);
    case 0x04DCE2u: return Kk_04DCE2(m, r);
    case 0x04DCF0u: return Kk_04DCF0(m, r);
    case 0x04DCFEu: return Kk_04DCFE(m, r);
    case 0x04DD08u: return Kk_04DD08(m, r);
    case 0x04DD16u: return Kk_04DD16(m, r);
    case 0x04DD2Cu: return Kk_04DD2C(m, r);
    case 0x04DD3Au: return Kk_04DD3A(m, r);
    case 0x04DD50u: return Kk_04DD5E(m, r);
    case 0x04DD5Eu: return Kk_04DD5E(m, r);
    case 0x04DD7Cu: return Kk_04DD7C(m, r);
    case 0x04DD8Au: return Kk_04DD8A(m, r);
    case 0x04DDB0u: return Kk_04DDB0(m, r);
    case 0x04DDC8u: return Kk_04DDC8(m, r);
    case 0x04DDD2u: return Kk_04DDD2(m, r);
    case 0x04DDE0u: return Kk_04DDE0(m, r);
    case 0x04DE6Au: return Kk_04DE6A(m, r);
    case 0x04DE88u: return Kk_04DE88(m, r);
    case 0x04DE96u: return Kk_04DE96(m, r);
    case 0x04DEACu: return Kk_04DEAC(m, r);
    case 0x04DECAu: return Kk_04DCAA(m, r);
    case 0x04DED8u: return Kk_04DED8(m, r);
    case 0x04DF04u: return Kk_04DF04(m, r);
    case 0x04DF16u: return Kk_04DF16(m, r);
    case 0x04DF2Cu: return Kk_04DF2C(m, r);
    case 0x04DF3Eu: return Kk_04DF3E(m, r);
    case 0x04DF6Au: return Kk_04DF6A(m, r);
    case 0x04DFA6u: return Kk_04DF6A(m, r);
    case 0x04DFFAu: return Kk_04DF6A(m, r);
    case 0x04E018u: return Kk_04DF6A(m, r);
    case 0x04E026u: return Kk_04DF6A(m, r);
    case 0x04E042u: return Kk_04DF6A(m, r);
    case 0x04E07Eu: return Kk_04DF6A(m, r);
    case 0x04E0C8u: return Kk_04E0C8(m, r);
    case 0x04E0DCu: return Kk_04E0C8(m, r);
    case 0x04E0E6u: return Kk_04E0C8(m, r);
    case 0x04E118u: return Kk_04E0C8(m, r);
    case 0x04E180u: return Kk_04E0C8(m, r);
    case 0x04E208u: return Kk_04E208(m, r);
    case 0x04E25Eu: return Kk_04E0C8(m, r);
    case 0x04E27Cu: return Kk_04E0C8(m, r);
    case 0x04E332u: return Kk_04E332(m, r);
    case 0x04E33Eu: return Kk_04E33E(m, r);
    case 0x04E34Au: return Kk_04E34A(m, r);
    case 0x04E39Au: return Kk_04E3EE(m, r);
    case 0x04E3AAu: return Kk_04E3AA(m, r);
    case 0x04E3BAu: return Kk_04E3BA(m, r);
    case 0x04E3DEu: return Kk_04E3EE(m, r);
    case 0x04E3EEu: return Kk_04E3EE(m, r);
    case 0x04E410u: return Kk_04E3EE(m, r);
    case 0x04E428u: return Kk_04E3EE(m, r);
    case 0x04E44Au: return Kk_04E44A(m, r);
    case 0x04E456u: return Kk_04E456(m, r);
    case 0x04E476u: return Kk_04E476(m, r);
    case 0x04E4A0u: return Kk_04E4A0(m, r);
    case 0x04E4D2u: return Kk_04E4D2(m, r);
    case 0x04E4E0u: return Kk_04E4E0(m, r);
    case 0x04E612u: return Kk_04E612(m, r);
    case 0x04E63Au: return Kk_04E6FE(m, r);
    case 0x04E6E8u: return Kk_04E6E8(m, r);
    case 0x04E6FEu: return Kk_04E6FE(m, r);
    case 0x04E80Eu: return Kk_04E80E(m, r);
    case 0x04E8EEu: return Kk_04E8EE(m, r);
    case 0x04E9A4u: return Kk_04E9A4(m, r);
    case 0x04E9AAu: return Kk_04E9AA(m, r);
    case 0x04EA4Eu: return Kk_04EA4E(m, r);
    case 0x04EAA2u: return Kk_04EAA2(m, r);
    case 0x04EAE6u: return Kk_04EAE6(m, r);
    case 0x04EB26u: return Kk_04EB26(m, r);
    case 0x04EB4Cu: return Kk_04EB4C(m, r);
    case 0x04EB6Eu: return Kk_04EB6E(m, r);
    case 0x04EB8Au: return Kk_04EB8A(m, r);
    case 0x04EB98u: return Kk_04EB98(m, r);
    case 0x04EBD0u: return Kk_04EBD0(m, r);
    case 0x04EC00u: return Kk_04EC00(m, r);
    case 0x04ECBEu: return Kk_04ECBE(m, r);
    case 0x04ECDAu: return Kk_04ECDA(m, r);
    case 0x04ED00u: return Kk_04ED00(m, r);
    case 0x04ED84u: return Kk_04ED84(m, r);
    case 0x04ED9Au: return Kk_04ED9A(m, r);
    case 0x04EDA8u: return Kk_04EDA8(m, r);
    case 0x04EDCEu: return Kk_04EDCE(m, r);
    case 0x04EE16u: return Kk_04EE16(m, r);
    case 0x04EE2Eu: return Kk_04EE2E(m, r);
    case 0x04EE62u: return Kk_04EE62(m, r);
    case 0x04EEDAu: return Kk_04EEDA(m, r);
    case 0x04EF40u: return Kk_04EF40(m, r);
    case 0x04EF4Cu: return Kk_04EF4C(m, r);
    case 0x04EFC2u: return Kk_04EFC2(m, r);
    case 0x04EFF8u: return Kk_04EFF8(m, r);
    case 0x04F00Au: return Kk_04F00A(m, r);
    case 0x04F040u: return Kk_04F040(m, r);
    case 0x04F104u: return Kk_04F104(m, r);
    case 0x04F13Eu: return Kk_04F13E(m, r);
    case 0x04F162u: return Kk_04F162(m, r);
    case 0x04F262u: return Kk_04F262(m, r);
    case 0x04F268u: return Kk_04F268(m, r);
    case 0x04F2A4u: return Kk_04F2A4(m, r);
    case 0x04F2D4u: return Kk_04F2D4(m, r);
    case 0x04F388u: return Kk_04F388(m, r);
    case 0x04F3D4u: return Kk_04F3D4(m, r);
    case 0x04F3E6u: return Kk_04F3D4(m, r);
    case 0x056CE4u: return Kk_056CE4(m, r);
    case 0x05C570u: return Kk_05C570(m, r);
    case 0x05C6D8u: return Kk_05C6D8(m, r);
    case 0x05FD28u: return Kk_05FD28(m, r);
    case 0x084704u: return Kk_084704(m, r);
    case 0x084728u: return Kk_084704(m, r);
    case 0x084732u: return Kk_084732(m, r);
    case 0x08473Au: return Kk_084732(m, r);
    case 0x084794u: return Kk_084732(m, r);
    case 0x0847A4u: return Kk_084732(m, r);
    case 0x0847AEu: return Kk_084732(m, r);
    case 0x0847C2u: return Kk_084732(m, r);
    case 0x0847E2u: return Kk_084732(m, r);
    case 0x0847ECu: return Kk_084732(m, r);
    case 0x0847EEu: return Kk_084732(m, r);
    case 0x0847FEu: return Kk_084732(m, r);
    case 0x084802u: return Kk_084732(m, r);
    case 0x084816u: return Kk_084732(m, r);
    case 0x084818u: return Kk_084732(m, r);
    case 0x084826u: return Kk_084732(m, r);
    case 0x084834u: return Kk_084732(m, r);
    case 0x084846u: return Kk_084732(m, r);
    case 0x08484Au: return Kk_084732(m, r);
    case 0x084854u: return Kk_084732(m, r);
    case 0x084856u: return Kk_084732(m, r);
    case 0x08485Au: return Kk_084732(m, r);
    case 0x084868u: return Kk_084732(m, r);
    case 0x084884u: return Kk_084732(m, r);
    case 0x08488Cu: return Kk_084732(m, r);
    case 0x08488Eu: return Kk_084732(m, r);
    case 0x08489Cu: return Kk_084732(m, r);
    case 0x0848A2u: return Kk_084732(m, r);
    case 0x0848A4u: return Kk_084732(m, r);
    case 0x0848ACu: return Kk_084732(m, r);
    case 0x0848BCu: return Kk_084732(m, r);
    case 0x0848ECu: return Kk_084732(m, r);
    case 0x08490Eu: return Kk_084732(m, r);
    case 0x084912u: return Kk_084912(m, r);
    case 0x084916u: return Kk_084912(m, r);
    case 0x08491Au: return Kk_084912(m, r);
    case 0x084920u: return Kk_084920(m, r);
    case 0x084948u: return Kk_084920(m, r);
    case 0x08494Au: return Kk_084920(m, r);
    case 0x084950u: return Kk_084920(m, r);
    case 0x08496Au: return Kk_084920(m, r);
    case 0x084976u: return Kk_084920(m, r);
    case 0x084978u: return Kk_084920(m, r);
    case 0x084992u: return Kk_084920(m, r);
    case 0x0849ACu: return Kk_084920(m, r);
    case 0x0849C6u: return Kk_084920(m, r);
    case 0x0849E0u: return Kk_084920(m, r);
    case 0x0849FAu: return Kk_084920(m, r);
    case 0x084A00u: return Kk_084704(m, r);
    case 0x084A0Cu: return Kk_084A0A(m, r);
    case 0x084A12u: return Kk_084A0A(m, r);
    case 0x084A24u: return Kk_084A0A(m, r);
    case 0x084A36u: return Kk_084A0A(m, r);
    case 0x084A48u: return Kk_084A0A(m, r);
    case 0x084A5Au: return Kk_084A0A(m, r);
    case 0x084A6Cu: return Kk_084A0A(m, r);
    case 0x084A7Eu: return Kk_084A0A(m, r);
    case 0x084A90u: return Kk_084A0A(m, r);
    case 0x084AA2u: return Kk_084A0A(m, r);
    case 0x084BA4u: return Kk_084BA4(m, r);
    case 0x084BBEu: return Kk_084BA4(m, r);
    case 0x084BC6u: return Kk_084BA4(m, r);
    case 0x084BD6u: return Kk_084BA4(m, r);
    case 0x084BE4u: return Kk_084BA4(m, r);
    case 0x084BECu: return Kk_084BEC(m, r);
    case 0x084BF2u: return Kk_084BEC(m, r);
    case 0x084C24u: return Kk_084BEC(m, r);
    case 0x084C70u: return Kk_084BEC(m, r);
    case 0x084C78u: return Kk_084BEC(m, r);
    case 0x084C86u: return Kk_084BEC(m, r);
    case 0x084C98u: return Kk_084C98(m, r);
    case 0x084CA0u: return Kk_084C98(m, r);
    case 0x084CBCu: return Kk_084C98(m, r);
    case 0x084CE6u: return Kk_084C98(m, r);
    case 0x084D3Eu: return Kk_084BEC(m, r);
    case 0x084D6Au: return Kk_084BEC(m, r);
    case 0x084D8Cu: return Kk_084BEC(m, r);
    case 0x084DBEu: return Kk_084BEC(m, r);
    case 0x084E1Au: return Kk_084E1A(m, r);
    case 0x084E26u: return Kk_084E1A(m, r);
    case 0x084E2Au: return Kk_084E2A(m, r);
    case 0x085014u: return Kk_084704(m, r);
    case 0x085030u: return Kk_084704(m, r);
    case 0x08505Eu: return Kk_08505E(m, r);
    case 0x08506Eu: return Kk_08505E(m, r);
    case 0x085092u: return Kk_08505E(m, r);
    case 0x0850BCu: return Kk_08505E(m, r);
    case 0x0850C6u: return Kk_08505E(m, r);
    case 0x0850CCu: return Kk_08505E(m, r);
    case 0x085168u: return Kk_084704(m, r);
    case 0x08518Au: return Kk_084704(m, r);
    case 0x0851E8u: return Kk_0851E8(m, r);
    case 0x0851F8u: return Kk_0851E8(m, r);
    case 0x0851FAu: return Kk_084704(m, r);
    case 0x085216u: return Kk_084704(m, r);
    case 0x08521Eu: return Kk_08521E(m, r);
    case 0x085244u: return Kk_08521E(m, r);
    case 0x085246u: return Kk_08521E(m, r);
    case 0x08524Cu: return Kk_08521E(m, r);
    case 0x085264u: return Kk_08521E(m, r);
    case 0x08526Au: return Kk_08521E(m, r);
    case 0x085282u: return Kk_08521E(m, r);
    case 0x085286u: return Kk_08521E(m, r);
    case 0x085290u: return Kk_08521E(m, r);
    case 0x0852ACu: return Kk_08521E(m, r);
    case 0x0852B4u: return Kk_08521E(m, r);
    case 0x0852BAu: return Kk_08521E(m, r);
    case 0x0852CAu: return Kk_08521E(m, r);
    case 0x0852E2u: return Kk_08521E(m, r);
    case 0x08530Cu: return Kk_08521E(m, r);
    case 0x08534Eu: return Kk_084704(m, r);
    case 0x085380u: return Kk_084704(m, r);
    case 0x085386u: return Kk_084704(m, r);
    case 0x0853A2u: return Kk_084704(m, r);
    case 0x0853FAu: return Kk_0853FA(m, r);
    case 0x08540Eu: return Kk_0853FA(m, r);
    case 0x085418u: return Kk_0853FA(m, r);
    case 0x08541Au: return Kk_084704(m, r);
    case 0x08542Au: return Kk_084704(m, r);
    case 0x08544Eu: return Kk_08544E(m, r);
    case 0x085470u: return Kk_08544E(m, r);
    case 0x0854D8u: return Kk_08544E(m, r);
    case 0x085518u: return Kk_08544E(m, r);
    case 0x085538u: return Kk_08544E(m, r);
    case 0x085558u: return Kk_08544E(m, r);
    case 0x085578u: return Kk_085578(m, r);
    case 0x08557Eu: return Kk_085578(m, r);
    case 0x085580u: return Kk_085578(m, r);
    case 0x085590u: return Kk_085578(m, r);
    case 0x085596u: return Kk_085578(m, r);
    case 0x0855B2u: return Kk_085578(m, r);
    case 0x085A7Eu: return Kk_084704(m, r);
    case 0x085AA4u: return Kk_085AA4(m, r);
    case 0x085AA6u: return Kk_085AA4(m, r);
    case 0x085ABCu: return Kk_085AA4(m, r);
    case 0x085AD6u: return Kk_085AA4(m, r);
    case 0x085AD8u: return Kk_085AA4(m, r);
    case 0x085AF2u: return Kk_085AA4(m, r);
    case 0x085AF8u: return Kk_085AA4(m, r);
    case 0x085AFAu: return Kk_085AA4(m, r);
    case 0x085B14u: return Kk_085AA4(m, r);
    case 0x085B2Eu: return Kk_085AA4(m, r);
    case 0x085B32u: return Kk_085AA4(m, r);
    case 0x085B3Au: return Kk_085AA4(m, r);
    case 0x085BBCu: return Kk_085BBC(m, r);
    case 0x085BCAu: return Kk_085BCA(m, r);
    case 0x085BE0u: return Kk_085BCA(m, r);
    case 0x085BE6u: return Kk_085BE6(m, r);
    case 0x085C18u: return Kk_085BE6(m, r);
    case 0x085C22u: return Kk_085BE6(m, r);
    case 0x085C2Au: return Kk_085BE6(m, r);
    case 0x085C30u: return Kk_085BE6(m, r);
    case 0x085C3Eu: return Kk_085BE6(m, r);
    case 0x085F4Cu: return Kk_085F4C(m, r);
    case 0x085F9Au: return Kk_085F4C(m, r);
    case 0x086180u: return Kk_086180(m, r);
    case 0x0861B8u: return Kk_0861B8(m, r);
    case 0x0861CAu: return Kk_0861B8(m, r);
    case 0x0861E4u: return Kk_086180(m, r);
    case 0x0862C8u: return Kk_086180(m, r);
    case 0x086326u: return Kk_086180(m, r);
    case 0x086342u: return Kk_086180(m, r);
    case 0x086354u: return Kk_086354(m, r);
    case 0x086356u: return Kk_086354(m, r);
    case 0x086364u: return Kk_086354(m, r);
    case 0x086396u: return Kk_086354(m, r);
    case 0x08639Au: return Kk_086180(m, r);
    case 0x0863ACu: return Kk_0863AC(m, r);
    case 0x0863AEu: return Kk_0863AC(m, r);
    case 0x0863BCu: return Kk_0863AC(m, r);
    case 0x0863ECu: return Kk_0863AC(m, r);
    case 0x0863F0u: return Kk_086180(m, r);
    case 0x08640Au: return Kk_086180(m, r);
    case 0x086436u: return Kk_086180(m, r);
    case 0x086460u: return Kk_086460(m, r);
    case 0x086466u: return Kk_086460(m, r);
    case 0x086468u: return Kk_086460(m, r);
    case 0x086470u: return Kk_086460(m, r);
    case 0x086472u: return Kk_086460(m, r);
    case 0x08647Eu: return Kk_086460(m, r);
    case 0x086480u: return Kk_086460(m, r);
    case 0x086494u: return Kk_086460(m, r);
    case 0x0864ACu: return Kk_086460(m, r);
    case 0x0864B4u: return Kk_086460(m, r);
    case 0x0864B6u: return Kk_086460(m, r);
    case 0x0864DAu: return Kk_086460(m, r);
    case 0x0864E2u: return Kk_086460(m, r);
    case 0x0864E4u: return Kk_086460(m, r);
    case 0x0864ECu: return Kk_086460(m, r);
    case 0x0864F4u: return Kk_086460(m, r);
    case 0x086506u: return Kk_086460(m, r);
    case 0x086508u: return Kk_086460(m, r);
    case 0x086512u: return Kk_086460(m, r);
    case 0x086522u: return Kk_086460(m, r);
    case 0x086524u: return Kk_086460(m, r);
    case 0x08652Cu: return Kk_086460(m, r);
    case 0x08652Eu: return Kk_086460(m, r);
    case 0x086534u: return Kk_086460(m, r);
    case 0x08653Au: return Kk_086460(m, r);
    case 0x08653Eu: return Kk_086460(m, r);
    case 0x086546u: return Kk_086460(m, r);
    case 0x08654Eu: return Kk_086460(m, r);
    case 0x086572u: return Kk_086460(m, r);
    case 0x08657Cu: return Kk_086460(m, r);
    case 0x086584u: return Kk_086460(m, r);
    case 0x08658Eu: return Kk_086460(m, r);
    case 0x0865ACu: return Kk_086460(m, r);
    case 0x0865C2u: return Kk_086460(m, r);
    case 0x0865C8u: return Kk_086460(m, r);
    case 0x0865D2u: return Kk_086460(m, r);
    case 0x0865F6u: return Kk_086460(m, r);
    case 0x086604u: return Kk_086604(m, r);
    case 0x086620u: return Kk_086620(m, r);
    case 0x086638u: return Kk_086620(m, r);
    case 0x08663Au: return Kk_086620(m, r);
    case 0x08664Cu: return Kk_086620(m, r);
    case 0x086748u: return Kk_086180(m, r);
    case 0x086762u: return Kk_086762(m, r);
    case 0x08681Au: return Kk_086762(m, r);
    case 0x086874u: return Kk_086762(m, r);
    case 0x096D0Au: return sKk_096D0A(m, r);
    case 0x096D1Au: return Kk_096D1A(m, r);
    default: return -1;             /* not reached: 1200 frames of every stage table, 3000 of the ending scene (table 11), against an emulator */
    }
}

/* jsr ([$fff4, a2]): its return address is already pushed. Runs the handler up to its rts, across segments. */
static int kk_080C1C_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    const uint32_t end = r->a[7] + 4u;
    uint32_t sp = r->a[7], top = rd32(m, sp);

    if (handler(m, r, target) < 0) return -1;
    while (r->a[7] != end) {
        if (r->pc == 0x000A86u) return 0;      /* a handler yields (0x084C98 through 0x05C6D8); its rts comes back to 0x080C60 or 0x080C9A */
        if (r->a[7] == sp + 4u) r->pc = top;   /* an rts of a routine that does not set the pc itself */
        sp = r->a[7];
        top = rd32(m, sp);
        if (segment(m, r) < 0) return -1;
    }
    return 0;
}

int Kk_080C1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint32_t d0, d7;
    uint16_t d0w, d7w;
    int rc;

    switch (r->pc) {
    case 0x0024D6u: return sKk_0024D6(m, r);                       /* pieces of other routines that are translated in this file only */
    case 0x002CC2u: return sKk_002CC2(m, r);
    case 0x04837Eu: return sKk_04837E(m, r);
    case 0x080C1Cu:
        goto L_080C1C;
    case 0x080C60u:
        goto L_080C60;                                             /* rts of a handler that yielded */
    case 0x080C7Cu:
        goto L_080C7C;
    case 0x080C9Au:
        goto L_080C9A;                                             /* rts of a handler that yielded */
    default:
        return -1;
    }

L_080C1C:
    a0 = a5 + 0x6DE6u;                                             /* 0x080C1C lea.l $6de6(a5), a0 */
    d0w = 0x03FFu;                                                 /* 0x080C20 move.w #$3ff, d0 */
    r->d[1] = set_word(r->d[1], 0xAAAAu);                          /* 0x080C24 move.w #$aaaa, d1 */
    for (;;) {
        wr16(m, a0, 0xAAAAu);                                      /* 0x080C28 move.w d1, (a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x080C2A dbra d0, $80c28 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[0] = a0;
    a2 = a5 + 0x6DE6u;                                             /* 0x080C2E lea.l $6de6(a5), a2 */
    d0w = rd16(m, a5 + 0x45ACu);                                   /* 0x080C32..0x080C34 moveq #$0, d0 ; move.w $45ac(a5), d0 */
    r->d[0] = (uint32_t)d0w;
    a1 = 0x00080BE4u + (uint32_t)((int32_t)(int16_t)d0w * 2);      /* 0x080C38 lea.l $80be4(pc, d0.w*2), a1 */
    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, a1);                 /* 0x080C3C adda.w (a1), a1 */
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[7] = 0xFFFFFFFFu;                                         /* 0x080C3E moveq #$ff, d7 */

    for (;;) {
        a2 = r->a[2] + 0x0Cu;                                      /* 0x080C40 lea.l $c(a2), a2 */
        r->a[2] = a2;
        wr32(m, a2 - 0x0Cu, rd32(m, r->a[1]));                     /* 0x080C44 move.l (a1), -$c(a2) */
        wr32(m, a2 - 0x08u, rd32(m, r->a[1] + 4u));                /* 0x080C48 move.l $4(a1), -$8(a2) */
        wr16(m, a2 - 0x04u, 0u);                                   /* 0x080C4E clr.w -$4(a2) */
        wr16(m, a2 - 0x02u, 0u);                                   /* 0x080C52 clr.w -$2(a2) */
        r->a[7] -= 8u;                                             /* 0x080C56 movem.l d7/a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[7]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        push_long(m, r, 0x00080C60u);                              /* 0x080C5A jsr ([$fff4, a2]) */
        rc = kk_080C1C_dispatch(m, r, rd32(m, a2 - 0x0Cu));
        if (rc < 0) {
            return rc;
        }
        if (r->pc == 0x000A86u) return 0;
L_080C60:
        r->d[7] = rd32(m, r->a[7] + 0u);                           /* 0x080C60 movem.l (a7)+, d7/a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));     /* 0x080C64 addq.w #$1, d7 */
        a2 = r->a[2];
        r->a[2] = a2 + (uint32_t)(int32_t)(int16_t)rd16(m, a2 - 0x04u); /* 0x080C66 adda.w -$4(a2), a2 */
        r->a[1] += 8u;                                             /* 0x080C6A lea.l $8(a1), a1 */
        if ((int16_t)rd16(m, r->a[1]) < 0) {                       /* 0x080C6E..0x080C70 tst.w (a1) ; bpl.b $80c40 */
            break;
        }
    }
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                   /* 0x080C72 swap d7 */

L_080C74:
    push_word(m, r, 1u);                                           /* 0x080C74 move.w #$1, -(a7) */
    push_long(m, r, 0x00080C7Cu);                                  /* 0x080C78 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_080C7C:
    r->a[7] += 2u;                                                 /* 0x080C7C addq.l #$2, a7 */
    r->a[2] = a5 + 0x6DE6u;                                        /* 0x080C7E lea.l $6de6(a5), a2 */
    d7 = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x080C82 swap d7 */
    d0 = set_word(r->d[0], (uint16_t)d7);                          /* 0x080C84 move.w d7, d0 */
    d7 = (d7 >> 16) | (d7 << 16);                                  /* 0x080C86 swap d7 */
    d7 = set_word(d7, (uint16_t)d0);                               /* 0x080C88 move.w d0, d7 */
    r->d[0] = d0;
    r->d[7] = d7;

    for (;;) {
        a2 = r->a[2] + 0x0Cu;                                      /* 0x080C8A lea.l $c(a2), a2 */
        r->a[2] = a2;
        push_long(m, r, 0x00080C92u);                              /* 0x080C8E jsr $80ca6(pc) */
        sKk_080CA6(m, r);
        push_long(m, r, r->d[7]);                                  /* 0x080C92 move.l d7, -(a7) */
        push_long(m, r, 0x00080C9Au);                              /* 0x080C94 jsr ([$fff4, a2]) */
        rc = kk_080C1C_dispatch(m, r, rd32(m, a2 - 0x0Cu));
        if (rc < 0) {
            return rc;
        }
        if (r->pc == 0x000A86u) return 0;
L_080C9A:
        r->d[7] = rd32(m, r->a[7]);                                /* 0x080C9A move.l (a7)+, d7 */
        r->a[7] += 4u;
        a2 = r->a[2];
        r->a[2] = a2 + (uint32_t)(int32_t)(int16_t)rd16(m, a2 - 0x04u); /* 0x080C9C adda.w -$4(a2), a2 */
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x080CA0 dbra d7, $80c8a */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    goto L_080C74;                                                 /* 0x080CA4 bra.b $80c74 */
}
