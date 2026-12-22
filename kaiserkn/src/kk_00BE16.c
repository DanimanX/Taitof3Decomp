/* ROM 0x00BE16: task segment; animated banner/stage-clear text sprites (0x00BE16 entry, 0x00BEB2 resume after jsr $A86). */
#include "kk_auto.h"

static int kk_00BE16_draw(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w, d3w;

    d0w = (uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu);             /* 0x00BF4E ext.w d0 */
    d0w = (uint16_t)(d0w + 0x133Bu);                               /* 0x00BF50 addi.w #$133b,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + (r->d[3] & 0xFFFFu));   /* 0x00BF54 add.w d3,d2 */
    d2w = (uint16_t)((int16_t)d2w >> 4);                           /* 0x00BF56 asr.w #$4,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    d3w = rd16(m, r->a[6] + 0x62u);                                /* 0x00BF58 move.w $62(a6),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    r->d[4] = 0u;                                                  /* 0x00BF5C moveq #$0,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x1000u;                   /* 0x00BF5E move.w #$1000,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0300u;                   /* 0x00BF62 move.w #$300,d5 */
    push_long(m, r, r->a[1]);                                      /* 0x00BF66 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x0000BF6Eu);                                  /* 0x00BF6A jsr $3e3c.w */
    if (Kk_003E3C(m, r) != 0) {
        return -1;
    }
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x00BF6E movem.l (a7)+,a0-a1 */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x00BF72 rts */
    return 0;
}

/* ROM 0x00BEC6: state 0 (delay countdown before slide-in).
 * ROM 0x00BED0: state 1 (ease-in to 0).
 * 0x00BF0C (no capture reaches it yet, not counted): state 2.
 * 0x00BF1A (no capture reaches it yet, not counted): state 3.
 * 0x00BF2E (no capture reaches it yet, not counted): state 4.
 * 0x00BF4A (no capture reaches it yet, not counted): state 5. */
static int kk_00BE16_step(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    uint16_t d1w, d2w, d3w, d4w;
    uint8_t b;

    switch (target) {
    case 0x00BEC6u: goto L_00BEC6;
    case 0x00BED0u: goto L_00BED0;
    case 0x00BF0Cu: goto L_00BF0C;
    case 0x00BF1Au: goto L_00BF1A;
    case 0x00BF2Eu: goto L_00BF2E;
    case 0x00BF4Au: goto L_00BF4A;
    default: return -1;
    }

L_00BEC6:
    b = (uint8_t)(rd8(m, r->a[1]) - 1u);                           /* 0x00BEC6 subq.b #$1,(a1) */
    wr8(m, r->a[1], b);
    if ((b & 0x80u) == 0u) {                                       /* 0x00BEC8 bmi.b $becc */
        r->a[7] += 4u;                                             /* 0x00BECA rts */
        return 0;
    }
    wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + 1u));    /* 0x00BECC addq.b #$1,$2(a1) */

L_00BED0:
    d4w = 0u;                                                      /* 0x00BED0 moveq #$0,d4 */
    r->d[4] = 0u;
    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d1w = d2w;                                                     /* 0x00BED2 move.w d2,d1 */
    if ((d1w & 0x8000u) != 0u) {                                   /* 0x00BED4 bpl.b $beda */
        d4w = (uint16_t)(~d4w);                                    /* 0x00BED6 not.w d4 */
        d1w = (uint16_t)(0u - d1w);                                /* 0x00BED8 neg.w d1 */
    }
    d1w = (uint16_t)((int16_t)d1w >> 2);                           /* 0x00BEDA asr.w #$2,d1 */
    if ((int16_t)d1w < 0x10) {                                     /* 0x00BEDC..0x00BEE0 cmpi.w #$10,d1 ; bge.b $bee4 */
        d1w = 0x10u;                                               /* 0x00BEE2 moveq #$10,d1 */
        r->d[1] = 0x10u;
    }
    if ((int16_t)d1w > 0x100) {                                    /* 0x00BEE4..0x00BEE8 cmpi.w #$100,d1 ; ble.b $beee */
        d1w = 0x100u;                                              /* 0x00BEEA move.w #$100,d1 */
    }
    d1w = (uint16_t)(d1w ^ d4w);                                   /* 0x00BEEE eor.w d4,d1 */
    d1w = (uint16_t)(d1w - d4w);                                   /* 0x00BEF0 sub.w d4,d1 */
    d4w = d2w;                                                     /* 0x00BEF2 move.w d2,d4 */
    d2w = (uint16_t)(d2w - d1w);                                   /* 0x00BEF4 sub.w d1,d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    if (((d2w ^ d4w) & 0x8000u) == 0u) {                           /* 0x00BEF6..0x00BEF8 eor.w d2,d4 ; bmi.b $bf02 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(d2w ^ d4w);
        wr16(m, r->a[1] + 4u, d2w);                                /* 0x00BEFA move.w d2,$4(a1) */
        return kk_00BE16_draw(m, r);                               /* 0x00BEFE bra.w $bf4e */
    }
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(d2w ^ d4w);
    wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + 1u));    /* 0x00BF02 addq.b #$1,$2(a1) */
    d2w = 0u;                                                      /* 0x00BF06 clr.w d2 */
    r->d[2] = r->d[2] & 0xFFFF0000u;
    wr16(m, r->a[1] + 4u, d2w);                                    /* 0x00BF08 move.w d2,$4(a1) */

L_00BF0C:
    if (rd8(m, r->a[4]) != 0u || rd16(m, r->a[6] + 0x60u) != 0u) { /* 0x00BF0C..0x00BF14 */
        return kk_00BE16_draw(m, r);
    }
    wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + 1u));    /* 0x00BF16 addq.b #$1,$2(a1) */

L_00BF1A:
    b = (uint8_t)(rd8(m, r->a[1] + 1u) - 1u);                      /* 0x00BF1A subq.b #$1,$1(a1) */
    wr8(m, r->a[1] + 1u, b);
    if ((b & 0x80u) == 0u) {                                       /* 0x00BF1E bpl.b $bf4e */
        return kk_00BE16_draw(m, r);
    }
    wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + 1u));    /* 0x00BF20 addq.b #$1,$2(a1) */
    d2w = 0x10u;                                                   /* 0x00BF24 moveq #$10,d2 */
    r->d[2] = 0x10u;
    d3w = (uint16_t)(r->d[3] & 0xFFFFu);
    if (((uint16_t)(d3w - 0x0A80u) & 0x8000u) != 0u) {             /* 0x00BF26..0x00BF2A cmpi.w #$a80,d3 ; bpl.b $bf2e */
        d2w = (uint16_t)(0u - d2w);                                /* 0x00BF2C neg.w d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    }

L_00BF2E:
    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d1w = (uint16_t)(d2w + 0x0B00u);                               /* 0x00BF2E..0x00BF30 move.w d2,d1 ; addi.w #$b00,d1 */
    if (d1w >= 0x1600u) {                                          /* 0x00BF34..0x00BF38 subi.w #$1600,d1 ; bcc.b $bf46 */
        d1w = (uint16_t)(d1w - 0x1600u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + 1u)); /* 0x00BF46 addq.b #$1,$2(a1) */
        goto L_00BF4A;
    }
    d1w = (uint16_t)((int16_t)d2w >> 2);                           /* 0x00BF3A..0x00BF3C move.w d2,d1 ; asr.w #$2,d1 */
    d2w = (uint16_t)(d2w + d1w);                                   /* 0x00BF3E add.w d1,d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    wr16(m, r->a[1] + 4u, d2w);                                    /* 0x00BF40 move.w d2,$4(a1) */
    return kk_00BE16_draw(m, r);                                   /* 0x00BF44 bra.w $bf4e */

L_00BF4A:
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) - 1u); /* 0x00BF4A subq.w #$1,d6 */
    r->a[7] += 4u;                                                 /* 0x00BF4C rts */
    return 0;
}

int Kk_00BE16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, a0, a1;
    uint16_t d0w, d1w, d2w, d3w, d6w, d7w;

    switch (r->pc) {
    case 0x00BE16u:
        goto L_00BE16;
    case 0x00BEB2u:
        goto L_00BEB2;
    case 0x00BE34u:                                                /* a letter list in RAM: the ROM lists never hold 0 (stage number) nor 0x63 */
        a0 = r->a[0];
        a1 = r->a[1];
        d1w = (uint16_t)r->d[1];
        goto L_00BE34;
    default:
        return -1;
    }

L_00BE16:
    d0 = rd32(m, r->a[7]);                                         /* 0x00BE16 move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->d[0] = d0;
    a0 = (uint32_t)(0x00BDBC + (int32_t)(int16_t)(d0 & 0xFFFFu) * 2); /* 0x00BE18 lea.l $bdbc(pc,d0.w*2),a0 */
    a0 = (uint32_t)(a0 + (int32_t)(int16_t)rd16(m, a0));           /* 0x00BE1C adda.w (a0),a0 */
    r->a[0] = a0;
    r->a[7] += 0x64u;                                              /* 0x00BE1E lea.l $64(a7),a7 */
    r->a[6] = r->a[7];                                             /* 0x00BE22 movea.l a7,a6 */
    wr16(m, r->a[6] + 0x62u, rd16(m, a0)); a0 += 2u;               /* 0x00BE24 move.w (a0)+,$62(a6) */
    wr16(m, r->a[6] + 0x60u, rd16(m, a0)); a0 += 2u;               /* 0x00BE28 move.w (a0)+,$60(a6) */
    r->a[4] = rd32(m, a0); a0 += 4u;                               /* 0x00BE2C movea.l (a0)+,a4 */
    r->d[7] = 0xFFFFFFFFu;                                         /* 0x00BE2E moveq #$ff,d7 */
    a1 = r->a[6];                                                  /* 0x00BE30 movea.l a6,a1 */
    d1w = rd16(m, a0); a0 += 2u;                                   /* 0x00BE32 move.w (a0)+,d1 */
    for (;;) {
L_00BE34:
        d0w = rd16(m, a0); a0 += 2u;                               /* 0x00BE34 move.w (a0)+,d0 */
        if (d0w == 0u) {                                           /* 0x00BE36 bne.b $be3e */
            d0w = rd16(m, r->a[5] + 0x13A6u);                      /* 0x00BE38 move.w $13a6(a5),d0 ; 0x00BE3C bra.b $be5e */
        } else if (d0w <= 0x39u) {                                 /* 0x00BE3E..0x00BE42 cmpi.w #$39,d0 ; bhi.b $be4a */
            d0w = (uint16_t)(d0w - 0x30u);                         /* 0x00BE44 subi.w #$30,d0 ; 0x00BE48 bra.b $be5e */
        } else {
            if (d0w <= 0x5Au) {                                    /* 0x00BE4A..0x00BE4E cmpi.w #$5a,d0 ; bhi.b $be54 */
                d0w = (uint16_t)(d0w - 0x37u);                     /* 0x00BE50 subi.w #$37,d0 */
            }
            if (d0w == 0x63u) {                                    /* 0x00BE54..0x00BE58 cmpi.w #$63,d0 ; bne.b $be5e */
                d0w = 0x27u;                                       /* 0x00BE5A move.w #$27,d0 */
            }
        }
        d2w = rd16(m, a0); a0 += 2u;                               /* 0x00BE5E move.w (a0)+,d2 */
        d3w = rd16(m, a0); a0 += 2u;                               /* 0x00BE60 move.w (a0)+,d3 */
        wr16(m, a1, d1w);                                          /* 0x00BE62 move.w d1,(a1) */
        wr8(m, a1 + 2u, 0u);                                       /* 0x00BE64 clr.b $2(a1) */
        wr8(m, a1 + 3u, (uint8_t)(d0w & 0xFFu));                   /* 0x00BE68 move.b d0,$3(a1) */
        wr16(m, a1 + 4u, d2w);                                     /* 0x00BE6C move.w d2,$4(a1) */
        wr16(m, a1 + 6u, d3w);                                     /* 0x00BE70 move.w d3,$6(a1) */
        d7w = (uint16_t)((r->d[7] & 0xFFFFu) + 1u);                /* 0x00BE74 addq.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        a1 += 8u;                                                  /* 0x00BE76 lea.l $8(a1),a1 */
        d1w = rd16(m, a0); a0 += 2u;                               /* 0x00BE7A move.w (a0)+,d1 */
        if ((d1w & 0x8000u) != 0u) {                               /* 0x00BE7C bpl.b $be34 */
            break;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                   /* 0x00BE7E swap d7 */

L_00BE80:
    r->a[1] = r->a[6];                                             /* 0x00BE80 movea.l a6,a1 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                   /* 0x00BE82 swap d7 */
    d6w = (uint16_t)(r->d[7] & 0xFFFFu);                           /* 0x00BE84 move.w d7,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                   /* 0x00BE86 swap d7 */
    d7w = d6w;                                                     /* 0x00BE88 move.w d6,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;

    for (;;) {
        uint32_t target;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1] + 3u);  /* 0x00BE8A move.b $3(a1),d0 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[1] + 4u); /* 0x00BE8E move.w $4(a1),d2 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[1] + 6u); /* 0x00BE92 move.w $6(a1),d3 */
        d1w = (uint16_t)(int16_t)(int8_t)rd8(m, r->a[1] + 2u);     /* 0x00BE96..0x00BE9A move.b $2(a1),d1 ; ext.w d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        target = rd32(m, (uint32_t)(0x00BDFE + (int32_t)(int16_t)d1w * 4)); /* 0x00BE9C jsr ([$bdfe,pc,d1.w*4]) */
        push_long(m, r, 0x0000BEA2u);
        if (kk_00BE16_step(m, r, target) != 0) {
            return -1;
        }
        r->a[1] += 8u;                                             /* 0x00BEA2 lea.l $8(a1),a1 */
        d7w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u);                /* 0x00BEA6 dbra d7,$be8a */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    push_word(m, r, 1u);                                           /* 0x00BEAA move.w #$1,-(a7) */
    push_long(m, r, 0x0000BEB2u);                                  /* 0x00BEAE jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00BEB2:
    r->a[7] += 2u;                                                 /* 0x00BEB2 addq.l #$2,a7 */
    {
        uint16_t w = (uint16_t)(rd16(m, r->a[6] + 0x60u) - 1u);    /* 0x00BEB4 subq.w #$1,$60(a6) */
        wr16(m, r->a[6] + 0x60u, w);
        if ((w & 0x8000u) != 0u) {                                 /* 0x00BEB8 bpl.b $bebe */
            wr16(m, r->a[6] + 0x60u, 0u);                          /* 0x00BEBA clr.w $60(a6) */
        }
    }
    if (((r->d[6] & 0xFFFFu) & 0x8000u) == 0u) {                   /* 0x00BEBE..0x00BEC0 tst.w d6 ; bpl.b $be80 */
        goto L_00BE80;
    }
    push_long(m, r, 0x0000BEC6u);                                  /* 0x00BEC2 jsr $cfe.w: the task ends */
    r->pc = 0x000CFEu;
    return 0;
}
