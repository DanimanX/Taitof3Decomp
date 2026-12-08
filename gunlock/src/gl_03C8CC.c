/* ROM 0x03C8CC: spawns one "wave" object: gates on 0x40231C / D1 / 0x404B11,
 * then scans the object pool (0x40E220 upwards or 0x40E8E0 downwards, 0x30
 * slots of 0x24 bytes) for a free entry whose first long is non-negative and
 * fills it from the 8-byte record table at 0x3CCAE (state pointer + distance)
 * and the 4-byte table at 0x3CC9E, plus the zoom table at 0x3C59C and the
 * 0x9F76/0x9EF6 angle tables. Returns A1 = 0 when no slot is free.
 * Capture coverage: the captured calls only take the 0x03C8F8 / 0x03C910
 * "no free slot" exits (A1 = 0, D2/D3 untouched); the 0x03C916..0x03C9B4 body
 * is translated but no capture reaches it yet (not counted). */
#include "gl_auto.h"

/* ROM 0x009E5E: A0 = 0x9F76, D0 = sign-extended word of that table [D0.b]. */
static void ang5e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                        /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = rd16(m, r->a[0] + (r->d[0] & 0xFFu) * 2u);   /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                /* 0x009E6C rts */
}

/* ROM 0x009E4E: A0 = 0x9EF6, D0 = sign-extended word of that table [D0.b]. */
static void ang4e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                        /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = rd16(m, r->a[0] + (r->d[0] & 0xFFu) * 2u);   /* 0x009E56 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                /* 0x009E5C rts */
}

/* D0.w * D4.w, << 6, swap, ext.l. */
static uint32_t scale(const f3regs_t *r)
{
    uint32_t v = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                            (int32_t)(int16_t)(r->d[4] & 0xFFFFu));
    v <<= 6;
    v = (v >> 16) | (v << 16);
    return (uint32_t)(int32_t)(int16_t)(v & 0xFFFFu);
}

int Gl_03C8CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1, d0, d1, d2, d3, d4;
    int32_t i2;
    uint8_t nb;

    /* 0x03C8CC tst.w -$5ce4(a5) ; bne */
    if (rd16(m, 0x40231Cu) != 0)
        goto fail;
    /* 0x03C8D2 cmpi.l #$ffff8000,d1 ; ble */
    if ((int32_t)r->d[1] <= (int32_t)0xFFFF8000)
        goto fail;
    /* 0x03C8DA tst.b -$34ef(a5) ; beq */
    if (rd8(m, 0x404B11u) == 0)
        goto fail;

    nb = (uint8_t)(rd8(m, 0x40E21Cu) ^ 0xFFu);    /* 0x03C8E0 not.b $621c(a5) */
    wr8(m, 0x40E21Cu, nb);
    if (nb & 0x80u) {                             /* 0x03C8E4 bmi */
        /* 0x03C8FE: scan downwards from 0x40E8E0 */
        a1 = 0x0040E8E0u;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x002Fu;
        for (;;) {                                /* 0x03C904 */
            a1 -= 0x24u;
            if ((int32_t)rd32(m, a1) < 0)         /* 0x03C908 tst.l ; bmi */
                goto found;
            r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) - 1u);
            if ((r->d[6] & 0xFFFFu) == 0xFFFFu)   /* 0x03C90C dbra */
                goto fail;                        /* 0x03C910 */
        }
    }

    /* 0x03C8E6: scan upwards from 0x40E220 */
    a1 = 0x0040E220u;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x002Fu;  /* 0x03C8EA moveq #$2f,d6 */
    for (;;) {
        if ((int32_t)rd32(m, a1) < 0)             /* 0x03C8EC tst.l ; bmi */
            goto found;
        a1 += 0x24u;                              /* 0x03C8F0 lea.l $24(a1),a1 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) - 1u);
        if ((r->d[6] & 0xFFFFu) == 0xFFFFu)       /* 0x03C8F4 dbra */
            goto fail;
    }

fail:
    r->a[1] = 0x00000000u;                        /* 0x03C8F8 / 0x03C910 suba.l a1,a1 */
    r->a[7] = sp + 4u;                            /* 0x03C8FC / 0x03C914 rts */
    return 0;

found:
    /* 0x03C916 move.b d5,d2 ; addq.b #$4,d2 ; andi.w #$f8,d2 ; lsr.w #$2,d2 */
    d2 = (r->d[2] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);
    d2 = (d2 & 0xFFFFFF00u) | (((d2 & 0xFFu) + 4u) & 0xFFu);
    d2 = (d2 & 0xFFFF0000u) | ((d2 & 0xFFFFu) & 0x00F8u);
    d2 = (d2 & 0xFFFF0000u) | ((d2 & 0xFFFFu) >> 2);
    i2 = (int32_t)(int16_t)(d2 & 0xFFFFu);

    /* 0x03C920 move.l $390(a16,d2.w*4),(a1) — records at 0x3ccae/0x3ccb2 */
    wr32(m, a1, rd32(m, 0x0003CCB2u + (uint32_t)(i2 * 4)));
    /* 0x03C926 move.l $386(a16,d2.w*4),d2 */
    d2 = rd32(m, 0x0003CCAEu + (uint32_t)(i2 * 4));
    /* 0x03C92C move.l d4,d3 ; 0x03C92E swap d3 */
    d3 = (r->d[4] >> 16) | (r->d[4] << 16);
    /* 0x03C930 move.w $36c(a16,d3.w*4),$8(a1) */
    wr16(m, a1 + 8u,
         rd16(m, 0x0003CC9Eu + (uint32_t)((int32_t)(int16_t)(d3 & 0xFFFFu) * 4)));
    /* 0x03C938 add.w $366(a16,d3.w*4),d2 */
    d2 = (d2 & 0xFFFF0000u) |
         (uint16_t)((d2 & 0xFFFFu) +
                    rd16(m, 0x0003CCA0u + (uint32_t)((int32_t)(int16_t)(d3 & 0xFFFFu) * 4)));
    /* 0x03C93E add.w $c7bbc.l,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + rd16(m, 0x000C7BBCu));
    /* 0x03C944 move.w d2,$4(a1) */
    wr16(m, a1 + 4u, (uint16_t)d2);

    /* 0x03C948 move.b $3(a0),d0 ; 0x03C94C move.b $7(a0),d1 */
    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 3u);
    d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0 + 7u);
    /* 0x03C950 movem.l d0-d1,$c(a1) */
    wr32(m, a1 + 0x0Cu, d0);
    wr32(m, a1 + 0x10u, d1);

    /* 0x03C956..0x03C966 */
    d2 = d0 - rd32(m, a0);                        /* move.l d0,d2 ; sub.l (a0),d2 */
    d3 = d1 - rd32(m, a0 + 4u);                   /* move.l d1,d3 ; sub.l $4(a0),d3 */
    d2 = (uint32_t)((int32_t)d2 >> 8);            /* asr.l #$8,d2 */
    d3 = (uint32_t)((int32_t)d3 >> 8);            /* asr.l #$8,d3 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) - 8u); /* subq.w #$8,d2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) - 8u); /* subq.w #$8,d3 */
    wr16(m, a1 + 0x1Cu, (uint16_t)d2);            /* 0x03C968 */
    wr16(m, a1 + 0x1Eu, (uint16_t)d3);            /* 0x03C96C */
    wr32(m, a1 + 0x20u, a0);                      /* 0x03C970 move.l a0,$20(a1) */
    wr16(m, a1 + 6u, 0x0006u);                    /* 0x03C974 move.w #$6,$6(a1) */
    wr16(m, a1 + 0x0Au, 0x0000u);                 /* 0x03C97A clr.w $a(a1) */

    /* 0x03C97E andi.w #$3,d4 ; 0x03C982 lsl.w #$4,d4 ; 0x03C984 add.w -$5cf0(a5),d4 */
    d4 = (r->d[4] & 0xFFFF0000u) | ((r->d[4] & 0xFFFFu) & 0x0003u);
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) << 4);
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + rd16(m, 0x402310u));
    /* 0x03C988 move.w $fc12(a16,d4.w*2),d4 — zoom table at 0x3c59c */
    d4 = (d4 & 0xFFFF0000u) |
         rd16(m, 0x0003C59Cu + (uint32_t)((int32_t)(int16_t)(d4 & 0xFFFFu) * 2));

    /* 0x03C98E move.b d5,d0 ; 0x03C990 jsr $9e5e.l */
    r->d[0] = (d0 & 0xFFFFFF00u) | (r->d[5] & 0xFFu);
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    push_long(m, r, 0x0003C996u);
    ang5e(m, r);
    /* 0x03C996..0x03C99E */
    r->d[0] = scale(r);
    wr32(m, a1 + 0x14u, r->d[0]);

    /* 0x03C9A2 move.b d5,d0 ; 0x03C9A4 jsr $9e4e.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);
    push_long(m, r, 0x0003C9AAu);
    ang4e(m, r);
    /* 0x03C9AA..0x03C9B2 */
    r->d[0] = scale(r);
    wr32(m, a1 + 0x18u, r->d[0]);

    r->a[1] = a1;
    r->a[7] = sp + 4u;                            /* 0x03C9B8 tst.l a1 ; rts */
    return 0;
}
