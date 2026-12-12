/* ROM 0x020000: drafted by Strata (scripts/strata_game.py), bit-exact on its capture. */
/* ROM 0x02018C: Initialize and scroll a wrapping layer, updating its palette and projection. */
#include "gl_auto.h"

/* DATA 0x020000-0x02018B: continuation of the records at 0x01FF86. */

static int scroll_layer(const f3mem_t *m, f3regs_t *r)
{
    /* Resume at a saved task PC or object update callback. */
    if (r->pc == 0x0201D2u) goto L0201D2;
    if (r->pc == 0x0201D6u) goto L0201D6;

    /* 0x0201AA..0x0201AF jsr $13000.l */
    push_long(m, r, 0x0201B0u);
    if (Gl_013000(m, r) < 0) return -1;
    /* 0x0201B0 move.l #$2000000, $38(a4) */
    wr32(m, r->a[4] + 0x38u, 0x2000000u);
    /* 0x0201B8 clr.l $8(a4) */
    wr32(m, r->a[4] + 0x8u, 0u);
    /* 0x0201BC clr.l $c(a4) */
    wr32(m, r->a[4] + 0xCu, 0u);
    /* 0x0201C0 move.w #$c0, $4a(a4) */
    wr16(m, r->a[4] + 0x4Au, 0xC0u);
    /* 0x0201C6 move.w #$2804, $48(a4) */
    wr16(m, r->a[4] + 0x48u, 0x2804u);
    /* 0x0201CC move.l #$201d2, (a4) */
    wr32(m, r->a[4], 0x201D2u);
L0201D2:
    /* 0x0201D2 lea.l -$7f1e(a5), a2 */
    r->a[2] = r->a[5] - 0x7F1Eu;
L0201D6:
    /* 0x0201D6 move.l $10(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x0201DA sub.l -$2950(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2950u);
    /* 0x0201DE move.l d0, $10(a4) */
    wr32(m, r->a[4] + 0x10u, r->d[0]);
    /* 0x0201E2 asr.l #$8, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x8u;
    /* 0x0201E4 addi.w #$100, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x0201E8 move.w d0, $28(a4) */
    wr16(m, r->a[4] + 0x28u, r->d[0]);
    /* 0x0201EC move.l $10(a4), d7 */
    r->d[7] = rd32(m, r->a[4] + 0x10u);
    /* 0x0201F0 cmpi.l #$ffff4000, d7 */
    /* 0x0201F6 bgt.b $20248 */
    if ((int32_t)r->d[7] > (int32_t)0xFFFF4000u) goto L020248;
    /* 0x0201F8 tst.b -$5d1c(a5) */
    /* 0x0201FC bpl.b $20206 */
    if ((int8_t)rd8(m, r->a[5] - 0x5D1Cu) >= 0) goto L020206;
    /* 0x0201FE tst.w -$5ce4(a5) */
    /* 0x020202 bmi.w $202a6 */
    if ((int16_t)rd16(m, r->a[5] - 0x5CE4u) < 0) { r->pc = 0x202A6u; return 0; }
L020206:
    /* 0x020206 addi.l #$40000, $10(a4) */
    wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + 0x40000u);
    /* 0x02020E moveq #$1e, d1 */
    r->d[1] = 0x1Eu;
    /* 0x020210 lea.l $136ce.l, a0 */
    r->a[0] = 0x136CEu;
    /* 0x020216 move.w $48(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x48u));
    /* 0x02021A jsr $2c50.l */
    push_long(m, r, 0x020220u);
    if (Gl_002C50(m, r) < 0) return -1;
    /* 0x020220 move.w #$c0, $4a(a4) */
    wr16(m, r->a[4] + 0x4Au, 0xC0u);
    /* 0x020226 lea.l (a2), a0 */
    r->a[0] = r->a[2];
    /* 0x020228 moveq #$4, d0 */
    r->d[0] = 0x4u;
    /* 0x02022A moveq #$3, d1 */
    r->d[1] = 0x3u;
L02022C:
    /* 0x02022C andi.w #$fff0, (a0) */
    wr16(m, r->a[0], rd16(m, r->a[0]) & 0xFFF0u);
    /* 0x020230 or.w d0, (a0) */
    wr16(m, r->a[0], rd16(m, r->a[0]) | r->d[0]);
    /* 0x020232 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x2u);
    /* 0x020234 addq.l #$2, a0 */
    r->a[0] = r->a[0] + 0x2u;
    /* 0x020236 cmpa.l #$4000e8, a0 */
    /* 0x02023C bls.b $20242 */
    if ((uint32_t)r->a[0] <= (uint32_t)0x4000E8u) goto L020242;
    /* 0x02023E lea.l -$7f1e(a5), a0 */
    r->a[0] = r->a[5] - 0x7F1Eu;
L020242:
    /* 0x020242 dbra d1, $2022c */
    r->d[1] = set_word(r->d[1], r->d[1] - 1u);
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L02022C;
    /* 0x020246 bra.b $201d6 */
    goto L0201D6;
L020248:
    /* 0x020248 cmpi.l #$30000, d7 */
    /* 0x02024E ble.b $20258 */
    if ((int32_t)r->d[7] <= (int32_t)0x30000u) goto L020258;
    /* 0x020250 andi.w #$dfff, (a2) */
    wr16(m, r->a[2], rd16(m, r->a[2]) & 0xDFFFu);
    /* 0x020254 bra.w $2029e */
    goto L02029E;
L020258:
    /* 0x020258 ori.w #$2000, (a2) */
    wr16(m, r->a[2], rd16(m, r->a[2]) | 0x2000u);
    /* 0x02025C move.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    /* 0x020260 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1u);
    /* 0x020264 cmp.w -$7f62(a5), d0 */
    /* 0x020268 bne.b $2029e */
    if ((uint16_t)r->d[0] != (uint16_t)rd16(m, r->a[5] - 0x7F62u)) goto L02029E;
    /* 0x02026A move.w $11(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x11u));
    /* 0x02026E asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 0x2u);
    /* 0x020270 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    /* 0x020272 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (int16_t)r->d[1] >> 0x3u);
    /* 0x020274 sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[1]);
    /* 0x020276 bpl.b $2027a */
    if ((int16_t)r->d[0] >= 0) goto L02027A;
    /* 0x020278 moveq #$0, d0 */
    r->d[0] = 0x0u;
L02027A:
    /* 0x02027A move.w $4a(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x4Au));
    /* 0x02027E move.w #$10, d1 */
    r->d[1] = set_word(r->d[1], 0x10u);
    /* 0x020282 sub.w d1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - r->d[1]);
    /* 0x020284 cmp.w d0, d2 */
    /* 0x020286 bge.b $2028a */
    if ((int16_t)r->d[2] >= (int16_t)r->d[0]) goto L02028A;
    /* 0x020288 move.w d0, d2 */
    r->d[2] = set_word(r->d[2], r->d[0]);
L02028A:
    /* 0x02028A move.w d2, $4a(a4) */
    wr16(m, r->a[4] + 0x4Au, r->d[2]);
    /* 0x02028E moveq #$1e, d1 */
    r->d[1] = 0x1Eu;
    /* 0x020290 lea.l $1bfea(pc), a0 */
    r->a[0] = 0x1BFEAu;
    /* 0x020294 move.w $48(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x48u));
    /* 0x020298 jsr $2d74.l */
    push_long(m, r, 0x02029Eu);
    if (Gl_002D74(m, r) < 0) return -1;
L02029E:
    /* 0x02029E jsr $12b24.l */
    push_long(m, r, 0x0202A4u);
    if (Gl_012B24(m, r) < 0) return -1;
    /* 0x0202A4 rts */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;
    r->a[7] += 4u;
    return 0;
}

/* The span starts in data. Pointer 0x01CAF8 selects the initializer. */
int Gl_020000(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0201D2u || r->pc == 0x0201D6u)
        return scroll_layer(m, r);
    wr32(m, r->a[4] + 0x10u, 0x40100u); /* 0x02018C..0x020193 */
    wr16(m, r->a[4] + 0x28u, 0x501u);   /* 0x020194..0x020199 */
    wr16(m, r->a[4] + 0x16u, 0x104u);   /* 0x02019A..0x02019F */
    wr16(m, r->a[4] + 0x14u, 0xC000u);  /* 0x0201A0..0x0201A5 */
    wr8(m, r->a[4] + 0x30u, 0);         /* 0x0201A6..0x0201A9 */
    return scroll_layer(m, r);
}

/* Alternate injection point for testing wrap and palette updates. */
int Gl_0201AA(const f3mem_t *m, f3regs_t *r)
{
    return scroll_layer(m, r);
}
