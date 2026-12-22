/* ROM 0x080C1C: task segment; builds the stage background/scroll handler list at A5+0x6DE6 from table 0x080BE4[A5+0x45AC], initializes each entry, then runs all entries once per frame. */
#include "kk_auto.h"

static uint32_t kk_080C1C_divu_w(uint32_t num, uint16_t den)
{
    uint32_t d = (uint32_t)den;
    uint32_t q, rem;

    if (d == 0u) {
        return num;
    }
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
        /* 0x047BC6..0x047BDA (no capture reaches it yet) */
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
        d3 = (d4 == 0u) ? d2 : (d2 / d4);                          /* 0x047BF8..0x047BFA move.l d2, d3 ; divu.l d4, d3 */
        d2 += (d3 >> 1);                                           /* 0x047BFE..0x047C02 move.l d3,d0 ; lsr.l #1,d0 ; add.l d0,d2 */
        for (;;) {
            uint32_t sw = (d2 >> 16) | (d2 << 16);                 /* 0x047C0A swap d2 */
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

static int kk_080C1C_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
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
    default:
        return -1;
    }
}

int Kk_080C1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint32_t d0, d7;
    uint16_t d0w, d7w;
    int rc;

    switch (r->pc) {
    case 0x080C1Cu:
        goto L_080C1C;
    case 0x080C7Cu:
        goto L_080C7C;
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
