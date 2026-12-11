/* ROM 0x059ADE: initialize enemy type 0x59ADE (compute velocity from angle, init anim slot A4+0xE0, arm Gl_059C18) and run first tick. */
#include "gl_auto.h"

/* ROM 0x009E4E: cosine-like lookup from ROM table 0x009EF6 indexed by (D0 & 0xFF). */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009EF6u;                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);          /* 0x009E52 andi.w #$ff, d0 */
    int16_t v = (int16_t)rd16(m, a0 + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0, d0.w * 2), d0 */

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)v;                        /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: sine-like lookup from ROM table 0x009F76 indexed by (D0 & 0xFF). */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009F76u;                             /* 0x009E5E lea.l $9f76(pc), a0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);          /* 0x009E62 andi.w #$ff, d0 */
    int16_t v = (int16_t)rd16(m, a0 + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0, d0.w * 2), d0 */

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)v;                        /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E6C rts */
    return 0;
}

/* ROM 0x047DEA: initialize secondary animation/script slot A3 from tables at 0x047ECC (D1) and 0x047EEC (D0). */
static int sGl_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                                  /* 0x047DEA move.w #$ffff, (a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)((int32_t)(int16_t)d1w * 4))); /* 0x047DEE */
    a0 = rd32(m, 0x00047EECu + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x047DF6 */
    wr32(m, a3 + 8u, rd32(m, a0));                         /* 0x047DFC move.l (a0)+, $8(a3) */
    a0 += 4u;
    wr16(m, a3 + 2u, rd16(m, a0));                         /* 0x047E00 move.w (a0)+, $2(a3) */
    a0 += 2u;
    wr32(m, a3 + 4u, a0);                                  /* 0x047E04 move.l a0, $4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                         /* 0x047E08 rts */
    return 0;
}

int Gl_059ADE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d0b;
    uint16_t d0w, d7w;
    int32_t v;

    d0b = rd8(m, a4 + 0x41u);                              /* 0x059ADE move.b $41(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if ((d0b & 0x80u) != 0u) {                             /* 0x059AE2 bpl.b $59af4 */
        d0b = (uint8_t)(0u - d0b);                         /* 0x059AE4 neg.b d0 */
        d0w = (uint16_t)(d0b & 7u);                        /* 0x059AE6 andi.w #$7, d0 */
        d0w = rd16(m, 0x00059ABEu + (uint32_t)d0w * 2u);   /* 0x059AEA */
    } else {
        d0w = (uint16_t)(d0b & 7u);                        /* 0x059AF4 andi.w #$7, d0 */
        d0w = rd16(m, 0x00059ACEu + (uint32_t)d0w * 2u);   /* 0x059AF8 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x60u, d0w);                              /* 0x059AEE / 0x059AFC move.w d0, $60(a4) */

    d0w = (uint16_t)(rd16(m, a4 + 0x42u) & 0xFF00u);       /* 0x059B00..0x059B04 */
    wr16(m, a4 + 0x38u, d0w);                              /* 0x059B08 move.w d0, $38(a4) */
    d0w = (uint16_t)((int16_t)d0w >> 8);                   /* 0x059B0C asr.w #$8, d0 */
    d7w = d0w;                                             /* 0x059B0E move.w d0, d7 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = set_word(r->d[7], d7w);

    push_long(m, r, 0x00059B16u);                          /* 0x059B10 jsr $9e5e.l */
    sGl_009E5E(m, r);
    v = (int32_t)r->d[0] >> 8;                             /* 0x059B16 asr.l #$8, d0 */
    v = (int32_t)(int16_t)v * 0x0580;                      /* 0x059B18 muls.w #$580, d0 */
    v >>= 6;                                               /* 0x059B1C asr.l #$6, d0 */
    wr32(m, a4 + 0x18u, (uint32_t)v);                      /* 0x059B1E move.l d0, $18(a4) */
    wr8(m, a4 + 0x70u, (v < 0) ? 0xFFu : 0x00u);           /* 0x059B22 smi.b $70(a4) */

    r->d[0] = set_word((uint32_t)v, d7w);                  /* 0x059B26 move.w d7, d0 */
    push_long(m, r, 0x00059B2Eu);                          /* 0x059B28 jsr $9e4e.l */
    sGl_009E4E(m, r);
    v = (int32_t)r->d[0] >> 8;                             /* 0x059B2E asr.l #$8, d0 */
    v = (int32_t)(int16_t)v * 0x0580;                      /* 0x059B30 muls.w #$580, d0 */
    v >>= 6;                                               /* 0x059B34 asr.l #$6, d0 */
    wr32(m, a4 + 0x1Cu, (uint32_t)v);                      /* 0x059B36 move.l d0, $1c(a4) */

    r->a[3] = a4 + 0xE0u;                                  /* 0x059B3A lea.l $e0(a4), a3 */
    r->d[0] = 3u;                                          /* 0x059B3E moveq #$3, d0 */
    r->d[1] = 6u;                                          /* 0x059B40 moveq #$6, d1 */
    push_long(m, r, 0x00059B48u);                          /* 0x059B42 jsr $47dea.l */
    sGl_047DEA(m, r);

    wr16(m, a4 + 0xD6u, 0u);                               /* 0x059B48 */
    wr16(m, a4 + 0xD0u, 0u);                               /* 0x059B4C */
    wr16(m, a4 + 0xD2u, 0u);                               /* 0x059B50 */
    wr16(m, a4 + 0x8Au, 0u);                               /* 0x059B54 */
    wr16(m, a4 + 0x6Eu, 0u);                               /* 0x059B58 */
    wr16(m, a4 + 0x76u, 0u);                               /* 0x059B5C */
    wr16(m, a4 + 0x68u, 0u);                               /* 0x059B60 */
    wr16(m, a4 + 0x46u, 0x0022u);                          /* 0x059B64 */
    wr32(m, a4 + 0x64u, 0x00000340u);                      /* 0x059B6A..0x059B70 */
    wr32(m, a4 + 0x80u, 0x00000340u);                      /* 0x059B74 */

    d0w = (uint16_t)(((int16_t)rd16(m, a5 - 0x5CF0u) >> 1) + 8); /* 0x059B78..0x059B7E */
    wr16(m, a4 + 0x36u, d0w);                              /* 0x059B80 move.w d0, $36(a4) */
    wr32(m, a4 + 0x28u, 0x00001000u);                      /* 0x059B84..0x059B90 */
    wr32(m, a4 + 0x2Cu, 0x00001000u);                      /* 0x059B8A..0x059B94 */
    wr16(m, a4 + 0x3Au, 0xFFFFu);                          /* 0x059B9A */
    wr32(m, a4 + 0x3Cu, 0u);                               /* 0x059BA0 */
    wr8(m, a4 + 0x6Cu, 0xFFu);                             /* 0x059BA4 st.b $6c(a4) */
    wr8(m, a4 + 0x6Du, 0u);                                /* 0x059BA8 sf.b $6d(a4) */
    wr16(m, a4 + 0x100u, 0u);                              /* 0x059BAC */
    wr32(m, a4 + 0x20u, 0u);                               /* 0x059BB0 */

    v = (int32_t)rd32(m, a4 + 0x80u) >> 1;                 /* 0x059BB4..0x059BB8 */
    r->d[0] = (uint32_t)v;
    r->d[1] = 0x00001000u;
    wr32(m, a4 + 0x64u, (uint32_t)v);                      /* 0x059BBA move.l d0, $64(a4) */
    wr16(m, a4 + 0x88u, 8u);                               /* 0x059BBE move.w #$8, $88(a4) */
    wr32(m, a4 + 4u, 0x00059C18u);                         /* 0x059BC4 move.l #$59c18, $4(a4) */

    return Gl_059C18(m, r);                                /* 0x059BCC bra.b $59c18 */
}
