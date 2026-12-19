/* ROM 0x030306: loop calling scheduler 0x000A86 while object flag and
 * global-schedule-enable are set, clearing a word field each iteration */
#include "kk_auto.h"

/* ROM 0x000A86: task/event scheduler — saves all registers, manages a
 * task queue at 0x40E162, handles task rotation and busy-wait delays */
static void kk_000A86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6, a7, d0, d1;
    uint32_t sp_save;
    int32_t  shift;
    int32_t  q;

    /* 0x000A86: movem.l d0-d7/a0-a6,-(a7) */
    sp_save = r->a[7] - 52u;
    r->a[7] = sp_save;
    { int i; for (i = 0; i < 8; i++) wr32(m, sp_save + (uint32_t)(i * 4), r->d[i]);
      for (i = 0; i < 8; i++) wr32(m, sp_save + (uint32_t)((i + 8) * 4), r->a[i]); }

    /* 0x000A8A: movea.l $40E162.l,a6 */
    a6 = rd32(m, 0x40E162u);

    /* 0x000A90: move.l a7,(a6) */
    wr32(m, a6, r->a[7]);

    /* 0x000A92: tst.b -$1E92(a5) */
    if (rd8(m, a5 - 0x1E92u) != 0)
        goto l_afe;                            /* 0x000A96 bne.w $0AFE */

    /* 0x000A9A: lea.l $1FE(a6),a6 */
    a6 += 0x1FEu;

    /* 0x000A9E: cmpa.l #$40E162,a6 */
    if (a6 < 0x40E162u)
        goto l_ac4;                            /* 0x000AA4 bcs.b $0AC4 */

    /* 0x000AA6: cmpi.b #$1,-$1E94(a5) */
    if (rd8(m, a5 - 0x1E94u) != 1)
        goto l_b10;                            /* 0x000AAC bne.w $0B10 */

    /* 0x000AB0: move.b -$1E95(a5),-$1E93(a5) */
    wr8(m, a5 - 0x1E93u, rd8(m, a5 - 0x1E95u));

    /* 0x000AB6: addq.b #$1,-$1E93(a5) */
    wr8(m, a5 - 0x1E93u, (uint8_t)(rd8(m, a5 - 0x1E93u) + 1u));

l_abe:
    /* 0x000ABA: st.b -$1E92(a5) */
    wr8(m, a5 - 0x1E92u, 1u);

    /* 0x000ABE: lea.l $408162.l,a6 */
    a6 = 0x408162u;

l_ac4:
    /* 0x000AC4: move.w (a6)+,d1 */
    d1 = rd16(m, a6);
    a6 += 2u;

    /* 0x000AC6: bpl.w $0AFE */
    if ((int16_t)d1 >= 0)
        goto l_afe;

    /* 0x000ACA: movea.l (a6),a7 */
    a7 = rd32(m, a6);

    /* 0x000ACC: move.w $C(a6),d0 */
    d0 = rd16(m, a6 + 0xCu);

    /* 0x000AD0: beq.b $0AFE */
    if ((uint16_t)d0 == 0)
        goto l_afe;

    /* 0x000AD2: addq.w #$1,d1 */
    d1 += 1u;

    /* 0x000AD4: bcc.b $0AEA */
    if ((d1 & 0x8000u) == 0)
        goto l_aea;

    /* 0x000AD6: subq.w #$1,$40(a7) */
    wr16(m, a7 + 0x40u, (uint16_t)(rd16(m, a7 + 0x40u) - 1u));

    /* 0x000ADA: bne.w $0AFE */
    if (rd16(m, a7 + 0x40u) != 0)
        goto l_afe;

    /* 0x000ADE: move.l a6,$40E162.l */
    wr32(m, 0x40E162u, a6);

    /* 0x000AE4: movem.l (a7)+,d0-d7/a0-a6 */
    { int i; for (i = 0; i < 8; i++) r->d[i] = rd32(m, a7 + (uint32_t)(i * 4));
      for (i = 0; i < 8; i++) r->a[i] = rd32(m, a7 + (uint32_t)((i + 8) * 4)); }
    a7 += 52u;

    /* 0x000AE8: rts */
    r->a[7] = a7;
    return;

l_aea:
    /* 0x000AEA: move.l a6,$40E162.l */
    wr32(m, 0x40E162u, a6);

    /* 0x000AF0: clr.w $6(a6) */
    wr16(m, a6 + 6u, 0u);

    /* 0x000AF4: ori.w #$FF00,-(a6) */
    a6 -= 2u;
    wr16(m, a6, (uint16_t)(rd16(m, a6) | 0xFF00u));

    /* 0x000AF8: movem.l (a7)+,d0-d7/a0-a6 */
    { int i; for (i = 0; i < 8; i++) r->d[i] = rd32(m, a7 + (uint32_t)(i * 4));
      for (i = 0; i < 8; i++) r->a[i] = rd32(m, a7 + (uint32_t)((i + 8) * 4)); }
    a7 += 52u;

    /* 0x000AFC: rts */
    r->a[7] = a7;
    return;

l_afe:
    /* 0x000AFE: lea.l $1FE(a6),a6 */
    a6 += 0x1FEu;

    /* 0x000B02: cmpa.l #$40E162,a6 */
    if (a6 < 0x40E162u)
        goto l_ac4;                            /* 0x000B08 bcs.b $0AC4 */

    /* 0x000B0A: subq.b #$1,-$1E93(a5) */
    wr8(m, a5 - 0x1E93u, (uint8_t)(rd8(m, a5 - 0x1E93u) - 1u));

    /* 0x000B0E: bne.b $0ABE */
    if (rd8(m, a5 - 0x1E93u) != 0)
        goto l_abe;

l_b10:
    /* 0x000B10: sf.b -$1E92(a5) */
    wr8(m, a5 - 0x1E92u, 0u);

    /* 0x000B14: subq.b #$1,-$1E94(a5) */
    wr8(m, a5 - 0x1E94u, (uint8_t)(rd8(m, a5 - 0x1E94u) - 1u));

    /* 0x000B18: bpl.b $0B20 */
    if ((rd8(m, a5 - 0x1E94u) & 0x80u) == 0)
        goto l_b20;

    /* 0x000B1A: move.b -$1E96(a5),-$1E94(a5) */
    wr8(m, a5 - 0x1E94u, rd8(m, a5 - 0x1E96u));

l_b20:
    /* 0x000B20: tst.b -$1E8E(a5) */
    if (rd8(m, a5 - 0x1E8Eu) == 0)
        goto l_b42;                            /* 0x000B24 beq.b $0B42 */

    /* 0x000B26: move.l #$1622,d0 */
    d0 = 0x1622u;

    /* 0x000B2C: moveq #$0,d1 */
    d1 = 0u;

    /* 0x000B2E: move.b -$1E8F(a5),d1 */
    d1 = (uint32_t)rd8(m, a5 - 0x1E8Fu);

    /* 0x000B32: beq.b $0B3A */
    if (d1 != 0) {
        /* 0x000B34: lsr.l d1,d0 */
        shift = (int32_t)(d1 & 0x1Fu);
        if (shift == 0) shift = 32;
        d0 = d0 >> shift;

        /* 0x000B36: divs.l d1,d0 */
        q = (int32_t)d0;
        if (q < 0) q = -q;
        q = q / (int32_t)d1;
        if ((int32_t)d0 < 0) q = -q;
        d0 = (uint32_t)q;
    }

    /* 0x000B3A: subq.l #$1,d0 */
    d0 -= 1u;

    /* 0x000B3C: bne.b $0B3A */
    while (d0 != 0)
        d0 -= 1u;

    /* 0x000B3E: sf.b -$7EEF(a5) */
    wr8(m, a5 - 0x7EEFu, 0u);

l_b42:
    /* 0x000B42: subq.b #$1,-$1E8E(a5) */
    wr8(m, a5 - 0x1E8Eu, (uint8_t)(rd8(m, a5 - 0x1E8Eu) - 1u));

    /* 0x000B46: bgt.b $0B20 */
    if ((int8_t)rd8(m, a5 - 0x1E8Eu) > 0)
        goto l_b20;

    /* 0x000B48: move.b -$1E90(a5),-$1E8E(a5) */
    wr8(m, a5 - 0x1E8Eu, rd8(m, a5 - 0x1E90u));

    /* 0x000B4E: movea.l $40E166.l,a7 */
    a7 = rd32(m, 0x40E166u);

    /* 0x000B54: rts */
    r->a[7] = a7;
}

int Kk_030306(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    /* 0x030306: btst.l d0,(a6)+ */
    {
        uint32_t bit = r->d[0] & 7u;
        uint8_t  byte = rd8(m, a6);
        r->a[6] = a6 + 1u;
        if ((byte >> bit) & 1u)
            goto l_rts;                        /* 0x030308 branch taken */
    }

    /* 0x030308: tst.b $0(a2) */
    if ((int8_t)rd8(m, a2) < 0)
        goto l_rts;                            /* 0x03030C bmi.b $30324 */

    /* 0x03030E: tst.b $139A(a5) */
    if (rd8(m, a5 + 0x139Au) == 0)
        goto l_rts;                            /* 0x030312 beq.b $30324 */

    /* 0x030314: clr.w $58(a2) */
    wr16(m, a2 + 0x58u, 0u);

l_push:
    /* 0x030318: move.w #$1,-(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 1u);

    /* 0x03031C: jsr $A86.w */
    kk_000A86(m, r);

    /* 0x030320: addq.l #$2,a7 */
    r->a[7] += 2u;

    /* 0x030322: bra.b $30318 */
    goto l_push;

l_rts:
    /* 0x030324: rts */
    r->a[7] += 4u;
    return 0;
}
