/* ROM 0x09ECE6: queue continue/player select cursor sprites via Pb_08A5E2. */
#include "pb_auto.h"

static inline void set_w(uint32_t *reg, uint16_t v)
{
    *reg = (*reg & 0xFFFF0000u) | v;
}

static int queue_sprite(const f3mem_t *m, f3regs_t *r,
                        uint16_t w6, uint16_t w5, uint16_t w4, uint16_t w3,
                        uint16_t w2, uint16_t w1, uint32_t l0, uint32_t ret)
{
    int rc;

    push_word(m, r, w6);
    push_word(m, r, w5);
    push_word(m, r, w4);
    push_word(m, r, w3);
    push_word(m, r, w2);
    push_word(m, r, w1);
    push_long(m, r, l0);
    push_long(m, r, ret);
    rc = Pb_08A5E2(m, r);
    r->a[7] += 16u;
    return rc;
}

int Pb_09ECE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x310Eu) != 0u)                 /* 0x09ECE6..0x09ECEA tst.b $310e(a5) ; bne.w $9ee76 */
        goto L_09EE76;
    if (rd8(m, a5 + 0x30FEu) != 0u)                 /* 0x09ECEE..0x09ECF2 tst.b $30fe(a5) ; bne.w $9ee76 */
        goto L_09EE76;

    r->a[0] = a5 + 0x310Au;                         /* 0x09ECF6 lea.l $310a(a5), a0 */
    r->a[1] = 0x0009F03Au;                          /* 0x09ECFA lea.l $9f03a.l, a1 */
    set_w(&r->d[6], rd16(m, a5 - 0x0622u));         /* 0x09ED00 move.w -$622(a5), d6 */
    set_w(&r->d[6], (uint16_t)(r->d[6] & 0x0002u)); /* 0x09ED04 andi.w #$2, d6 */
    set_w(&r->d[6], (uint16_t)((uint16_t)r->d[6] >> 1)); /* 0x09ED08 lsr.w #$1, d6 */
    set_w(&r->d[0], rd16(m, r->a[0] + 2u));         /* 0x09ED0A move.w $2(a0), d0 */
    if ((uint16_t)r->d[0] != rd16(m, r->a[0]))      /* 0x09ED0E..0x09ED10 cmp.w (a0), d0 ; bne.w $9ee26 */
        goto L_09EE26;

    {
        int32_t idx = (int32_t)(int16_t)r->d[0] * 4;
        set_w(&r->d[1], rd16(m, r->a[1] + (uint32_t)idx));      /* 0x09ED14 move.w (a1, d0.w * 4), d1 */
        set_w(&r->d[2], rd16(m, r->a[1] + 2u + (uint32_t)idx)); /* 0x09ED18 move.w $2(a1, d0.w * 4), d2 */
    }
    set_w(&r->d[1], (uint16_t)(r->d[1] - 8u));      /* 0x09ED1C subq.w #$8, d1 */
    set_w(&r->d[2], (uint16_t)(r->d[2] - 8u));      /* 0x09ED1E subq.w #$8, d2 */

    if (rd8(m, r->a[4] + 0x28u) != 3u)              /* 0x09ED20..0x09ED26 cmpi.b #$3, $28(a4) ; bne.b $9eda0 */
        goto L_09EDA0;

    if ((uint16_t)r->d[6] == 0u)                    /* 0x09ED28..0x09ED2A tst.w d6 ; beq.b $9ed78 */
        goto L_09ED78;

    if (queue_sprite(m, r, 9u, 0x01A2u, 0u, 0u, (uint16_t)r->d[2], (uint16_t)r->d[1], 0x0001F0DCu, 0x0009ED4Cu) < 0) /* 0x09ED2C..0x09ED4C */
        return -1;
    if (queue_sprite(m, r, 0x0Au, 0x01A2u, 0u, 0u, (uint16_t)r->d[2], (uint16_t)r->d[1], 0x0001F14Eu, 0x0009ED70u) < 0) /* 0x09ED50..0x09ED70 */
        return -1;
    goto L_09EE76;                                  /* 0x09ED74 bra.w $9ee76 */

L_09ED78:
    if (queue_sprite(m, r, 9u, 0x01A2u, 0u, 0u, (uint16_t)r->d[2], (uint16_t)r->d[1], 0x0001F174u, 0x0009ED98u) < 0) /* 0x09ED78..0x09ED98 */
        return -1;
    goto L_09EE76;                                  /* 0x09ED9C bra.w $9ee76 */

L_09EDA0:
    if (queue_sprite(m, r, 9u, 0x01A2u, 0u, 0u, (uint16_t)r->d[2], (uint16_t)r->d[1], 0x0001F174u, 0x0009EDC0u) < 0) /* 0x09EDA0..0x09EDC0 */
        return -1;
    if ((uint16_t)r->d[6] == 0u)                    /* 0x09EDC4..0x09EDC6 tst.w d6 ; beq.w $9ee76 */
        goto L_09EE76;
    if ((rd8(m, r->a[4] + 0x28u) & 0x01u) != 0u) {  /* 0x09EDCA..0x09EDD0 btst.b #$0, $28(a4) ; beq.b $9edf6 */
        if (queue_sprite(m, r, 0x0Au, 0x01A2u, 0u, 0u, (uint16_t)r->d[2], (uint16_t)r->d[1], 0x0001F0DCu, 0x0009EDF2u) < 0) /* 0x09EDD2..0x09EDF2 */
            return -1;
    }
    if ((rd8(m, r->a[4] + 0x28u) & 0x02u) != 0u) {  /* 0x09EDF6..0x09EDFC btst.b #$1, $28(a4) ; beq.b $9ee76 */
        if (queue_sprite(m, r, 0x0Au, 0x01A2u, 0u, 0u, (uint16_t)r->d[2], (uint16_t)r->d[1], 0x0001F14Eu, 0x0009EE1Eu) < 0) /* 0x09EDFE..0x09EE1E */
            return -1;
        goto L_09EE76;                              /* 0x09EE22 bra.w $9ee76 */
    }
    goto L_09EE76;

L_09EE26:
    r->a[2] = 0x0009EE78u;                          /* 0x09EE26 lea.l $9ee78.l, a2 */
    r->d[7] = 0u;                                   /* 0x09EE2C moveq #$0, d7 */
    do {
        int32_t idx;
        set_w(&r->d[0], rd16(m, r->a[0]));          /* 0x09EE2E move.w (a0)+, d0 */
        r->a[0] += 2u;
        idx = (int32_t)(int16_t)r->d[0] * 4;
        set_w(&r->d[1], rd16(m, r->a[1] + (uint32_t)idx));      /* 0x09EE30 move.w (a1, d0.w * 4), d1 */
        set_w(&r->d[2], rd16(m, r->a[1] + 2u + (uint32_t)idx)); /* 0x09EE34 move.w $2(a1, d0.w * 4), d2 */
        set_w(&r->d[1], (uint16_t)(r->d[1] - 8u));  /* 0x09EE38 subq.w #$8, d1 */
        set_w(&r->d[2], (uint16_t)(r->d[2] - 8u));  /* 0x09EE3A subq.w #$8, d2 */
        r->d[0] = rd32(m, r->a[2]);                 /* 0x09EE3C move.l (a2), d0 */
        if ((rd8(m, r->a[4] + 0x28u) & (1u << (r->d[7] & 7u))) != 0u) { /* 0x09EE3E..0x09EE42 btst.b d7, $28(a4) ; beq.b $9ee48 */
            r->d[0] = rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)r->d[6] * 4)); /* 0x09EE44 move.l (a2, d6.w * 4), d0 */
        }
        set_w(&r->d[3], 9u);                        /* 0x09EE48 move.w #$9, d3 */
        set_w(&r->d[3], (uint16_t)(r->d[3] + r->d[7])); /* 0x09EE4C add.w d7, d3 */
        if (queue_sprite(m, r, (uint16_t)r->d[3], 0x01A2u, 0u, 0u, (uint16_t)r->d[2], (uint16_t)r->d[1], r->d[0], 0x0009EE68u) < 0) /* 0x09EE4E..0x09EE68 */
            return -1;
        r->a[2] += 8u;                              /* 0x09EE6C addq.w #$8, a2 */
        set_w(&r->d[7], (uint16_t)(r->d[7] + 1u));  /* 0x09EE6E addq.w #$1, d7 */
    } while ((int16_t)(uint16_t)r->d[7] < 2);       /* 0x09EE70..0x09EE74 cmpi.w #$2, d7 ; blt.b $9ee2e */

L_09EE76:
    r->a[7] += 4u;                                  /* 0x09EE76 rts */
    return 0;
}
