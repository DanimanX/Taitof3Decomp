/* ROM 0x062800: advance motion slot 0 via 0x05DE70, clamp/branch on D2 against 0x200, store coords in $677E/$6782(A5), and update HUD sprite slot 1 via 0x05FB8A/0x05FB48 */
#include "kk_auto.h"

/* 0x05E04C (no capture reaches it yet, not counted) */
static int sKk_05E04C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 44u;

    /* 0x05E04C: movem.l d0-d5/a0-a4, -(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->a[0]);
    wr32(m, sp + 28u, r->a[1]);
    wr32(m, sp + 32u, r->a[2]);
    wr32(m, sp + 36u, r->a[3]);
    wr32(m, sp + 40u, r->a[4]);

    /* 0x05E050: andi.w #$ff, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    /* 0x05E054: move.w d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);
    /* 0x05E056: jsr $6fc8e.l */
    push_long(m, r, 0x05E05Cu);
    if (Kk_06FC8E(m, r) < 0) {
        return -1;
    }
    /* 0x05E05C: ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    /* 0x05E05E: lsl.l #$2, d0 */
    r->d[0] <<= 2;
    /* 0x05E060: move.l d0, $67b6(a5) */
    wr32(m, r->a[5] + 0x67B6u, r->d[0]);
    /* 0x05E064: move.l d1, d0 */
    r->d[0] = r->d[1];
    /* 0x05E066: jsr $6fc8a.l */
    push_long(m, r, 0x05E06Cu);
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    /* 0x05E06C: ext.l d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    /* 0x05E06E: lsl.l #$2, d0 */
    r->d[0] <<= 2;
    /* 0x05E070: move.l d0, $67b2(a5) */
    wr32(m, r->a[5] + 0x67B2u, r->d[0]);

    /* 0x05E074: movem.l (a7)+, d0-d5/a0-a4 */
    sp = r->a[7];
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->a[0] = rd32(m, sp + 24u);
    r->a[1] = rd32(m, sp + 28u);
    r->a[2] = rd32(m, sp + 32u);
    r->a[3] = rd32(m, sp + 36u);
    r->a[4] = rd32(m, sp + 40u);
    r->a[7] = sp + 44u;
    /* 0x05E078: rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x05DE70: step motion path slot D0&7 (non-negative D0 path; negative D0 init path not reached here) */
static int sKk_05DE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 40u;
    uint32_t a0, a1, a2;
    uint16_t d0_w;
    uint32_t d1, d2;
    int16_t ang_delta, new_ang;

    /* 0x05DE70: movem.l d2-d6/a0-a4, -(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->d[4]);
    wr32(m, sp + 12u, r->d[5]);
    wr32(m, sp + 16u, r->d[6]);
    wr32(m, sp + 20u, r->a[0]);
    wr32(m, sp + 24u, r->a[1]);
    wr32(m, sp + 28u, r->a[2]);
    wr32(m, sp + 32u, r->a[3]);
    wr32(m, sp + 36u, r->a[4]);

    /* 0x05DE74: tst.l d0 ; 0x05DE76: bmi.w $5de84 */
    if ((int32_t)r->d[0] < 0) {
        /* 0x05DE84 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05DE7A: bra.w $5df26 */
    /* 0x05DF26: andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x0007u);
    /* 0x05DF2A: add.w d0, d0 ; 0x05DF2C: add.w d0, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (((r->d[0] & 0xFFFFu) << 2) & 0xFFFFu);
    /* 0x05DF2E: lea.l $5e07a(pc), a0 ; 0x05DF32: movea.l (a0, d0.w), a0 */
    a0 = rd32(m, 0x05E07Au + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->a[0] = a0;
    /* 0x05DF36: movea.l (a0), a1 */
    a1 = rd32(m, a0);
    r->a[1] = a1;
    /* 0x05DF38: movea.l (a1), a2 */
    a2 = rd32(m, a1);
    r->a[2] = a2;
    /* 0x05DF3A: tst.l (a0) ; 0x05DF3C: bmi.w $5e03e */
    if ((int32_t)a1 < 0) {
        /* 0x05E03E (no capture reaches it yet, not counted) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
        wr32(m, a0, rd32(m, a0) + 4u);
        goto L_05DFCE;
    }

    /* 0x05DF40: moveq #$0, d0 ; 0x05DF42: move.b $4(a0), d0 */
    r->d[0] = rd8(m, a0 + 4u);
    /* 0x05DF46: cmp.b $6(a2), d0 ; 0x05DF4A: beq.w $5df62 */
    if ((uint8_t)r->d[0] != rd8(m, a2 + 6u)) {
        /* 0x05DF4E: addq.b #$1, $4(a0) */
        wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) + 1u));
        /* 0x05DF52..0x05DF5C */
        d1 = (rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 0x06u);
        r->d[1] = d1;
        r->d[0] = 0u;
        goto L_05DE7E;
    }

    /* 0x05DF62: tst.b (a2) ; 0x05DF64: beq.w $5df6c (no capture reaches it yet, not counted) */
    if (rd8(m, a2) == 0u) {
        /* 0x05DF6C (no capture reaches it yet, not counted) */
        wr8(m, a0 + 4u, 0u);
        /* 0x05DF72: move.w $e(a0), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x0Eu);
        /* 0x05DF76: jsr $5e04c.l */
        push_long(m, r, 0x05DF7Cu);
        if (sKk_05E04C(m, r) < 0) {
            return -1;
        }
        /* 0x05DF7C: move.l $6(a0), d1 ; 0x05DF80: move.l $a(a0), d2 */
        d1 = rd32(m, a0 + 6u);
        d2 = rd32(m, a0 + 0x0Au);
        /* 0x05DF84: move.w $8(a2), d0 */
        d0_w = rd16(m, a2 + 8u);
        /* 0x05DF88..0x05DF90 */
        for (;;) {
            d1 += rd32(m, r->a[5] + 0x67B2u);
            d2 += rd32(m, r->a[5] + 0x67B6u);
            if (d0_w == 0u) {
                break;
            }
            d0_w--;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
        r->d[1] = d1;
        r->d[2] = d2;
        /* 0x05DF94: move.l d1, $6(a0) ; 0x05DF98: move.l d2, $a(a0) */
        wr32(m, a0 + 6u, d1);
        wr32(m, a0 + 0x0Au, d2);
        /* 0x05DF9C: move.w $e(a0), d0 ; 0x05DFA0: add.w $a(a2), d0 */
        ang_delta = (int16_t)rd16(m, a2 + 0x0Au);
        new_ang = (int16_t)(rd16(m, a0 + 0x0Eu) + ang_delta);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)new_ang;
        /* 0x05DFA4..0x05DFC4 */
        if (ang_delta >= 0) {
            if (new_ang >= (int16_t)rd16(m, a2 + 4u)) {
                goto L_05E018;
            }
        } else {
            if (new_ang <= (int16_t)rd16(m, a2 + 4u)) {
                goto L_05E018;
            }
        }
        /* 0x05DFC8: move.w d0, $e(a0) */
        wr16(m, a0 + 0x0Eu, (uint16_t)new_ang);
        /* 0x05DFCC: moveq #$0, d0 */
        r->d[0] = 0u;
        goto L_05DFCE;
    }

    /* 0x05DFDC (no capture reaches it yet, not counted) */
    wr8(m, a0 + 4u, 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x0Eu);
    push_long(m, r, 0x05DFECu);
    if (sKk_05E04C(m, r) < 0) {
        return -1;
    }
    d1 = rd32(m, a0 + 6u) + rd32(m, r->a[5] + 0x67B2u);
    d2 = rd32(m, a0 + 0x0Au) + rd32(m, r->a[5] + 0x67B6u);
    d0_w = rd16(m, a2 + 8u);
    for (;;) {
        d1 += rd32(m, r->a[5] + 0x67B2u);
        d2 += rd32(m, r->a[5] + 0x67B6u);
        if (d0_w == 0u) {
            break;
        }
        d0_w--;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[1] = d1;
    r->d[2] = d2;
    wr32(m, a0 + 6u, d1);
    wr32(m, a0 + 0x0Au, d2);

L_05E018:
    /* 0x05E018 (no capture reaches it yet, not counted) */
    wr8(m, a0 + 5u, (uint8_t)(rd8(m, a0 + 5u) - 1u));
    if (rd8(m, a0 + 5u) != 0u) {
        wr16(m, a0 + 0x0Eu, rd16(m, a2 + 2u));
        r->d[0] = 0u;
        goto L_05DFCE;
    }
    a1 = rd32(m, a0) + 4u;
    wr32(m, a0, a1);
    r->a[1] = a1;
    if (rd32(m, a1) == 0u) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
        wr32(m, a0, rd32(m, a0) + 4u);
        goto L_05DFCE;
    }
    a1 = rd32(m, a1);
    r->a[1] = a1;
    wr8(m, a0 + 4u, rd8(m, a1 + 6u));
    wr8(m, a0 + 5u, rd8(m, a1 + 0x0Cu));
    wr16(m, a0 + 0x0Eu, rd16(m, a1 + 2u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a1 + 2u);
    push_long(m, r, 0x05DF04u);
    if (sKk_05E04C(m, r) < 0) {
        return -1;
    }
    d1 = rd32(m, a0 + 6u) + rd32(m, r->a[5] + 0x67B2u);
    d2 = rd32(m, a0 + 0x0Au) + rd32(m, r->a[5] + 0x67B6u);
    wr32(m, a0 + 6u, d1);
    wr32(m, a0 + 0x0Au, d2);
    r->d[1] = (d1 >> 16) | (d1 << 16);
    r->d[0] = 1u;
    goto L_05DE7E;

L_05DFCE:
    /* 0x05DFCE: move.w $a(a0), d1 ; 0x05DFD2: swap d1 ; 0x05DFD4: move.w $6(a0), d1 */
    r->d[1] = (rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 0x06u);

L_05DE7E:
    /* 0x05DE7E: movem.l (a7)+, d2-d6/a0-a4 */
    sp = r->a[7];
    r->d[2] = rd32(m, sp + 0u);
    r->d[3] = rd32(m, sp + 4u);
    r->d[4] = rd32(m, sp + 8u);
    r->d[5] = rd32(m, sp + 12u);
    r->d[6] = rd32(m, sp + 16u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[3] = rd32(m, sp + 32u);
    r->a[4] = rd32(m, sp + 36u);
    r->a[7] = sp + 40u;
    /* 0x05DE82: rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    int16_t w;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {
        /* 0x05FC46 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7] - 52u;
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->d[6]);
    wr32(m, sp + 28u, r->d[7]);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);
    wr32(m, sp + 44u, r->a[3]);
    wr32(m, sp + 48u, r->a[4]);

    d2w = (uint16_t)(((r->d[0] >> 16) & 0xFFu) * 4u);
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);
    d1w = rd16(m, a0 + 4u);
    a1 = rd32(m, a0);
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;
            if ((int16_t)rd16(m, a2) < 0) {
                if ((int32_t)r->d[0] < 0) {
                    /* 0x05FBEE..0x05FBF2 (no capture reaches it yet, not counted) */
                    wr32(m, a0 + 6u, cur - 2u);
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));
                    wr8(m, a0 + 0x0Fu, 0u);
                }
            }
            wr16(m, a0 + 4u, 0u);
        }
    }

    a2 = rd32(m, a0 + 6u);
    w = (int16_t)rd16(m, a2);
    if (w != 0) {
        r->d[0] = set_word(r->d[0], (uint16_t)w);
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu)));
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u)));
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x0005FC3Au);
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        a0 = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }

    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));

    sp = r->a[7];
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[7] = sp + 52u;
    r->a[7] += 4u;
    return 0;
}

int Kk_062800(const f3mem_t *m, f3regs_t *r)
{
    int16_t d2_s;

    /* 0x062800: movem.l d0, -(a7) */
    push_long(m, r, r->d[0]);
    /* 0x062804: moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x062806: jsr $5de70.l */
    push_long(m, r, 0x06280Cu);
    if (sKk_05DE70(m, r) < 0) {
        return -1;
    }
    /* 0x06280C: addq.w #$1, d2 */
    d2_s = (int16_t)((uint16_t)(r->d[2] & 0xFFFFu) + 1u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2_s;

    /* 0x06280E: cmpi.w #$200, d2 ; 0x062812 beq.w $6283a ; 0x062816 bgt.w $62856 */
    if (d2_s == 0x0200) {
        /* 0x06283A: move.w d1, $677e(a5) */
        wr16(m, r->a[5] + 0x677Eu, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x06283E: swap d1 */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
        /* 0x062840: move.w d1, $6782(a5) */
        wr16(m, r->a[5] + 0x6782u, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x062844: move.l #$10019, d0 */
        r->d[0] = 0x00010019u;
        /* 0x06284A: jsr $5fb48.l */
        push_long(m, r, 0x062850u);
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
    } else if (d2_s > 0x0200) {
        /* 0x062856: move.w #$201, d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0201u;
        /* 0x06285A: moveq #$0, d0 */
        r->d[0] = 0u;
        /* 0x06285C: jsr $5de70.l */
        push_long(m, r, 0x062862u);
        if (sKk_05DE70(m, r) < 0) {
            return -1;
        }
        /* 0x062862: move.w d1, $677e(a5) */
        wr16(m, r->a[5] + 0x677Eu, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x062866: swap d1 */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
        /* 0x062868: move.w d1, $6782(a5) */
        wr16(m, r->a[5] + 0x6782u, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x06286C: move.l #$10019, d0 */
        r->d[0] = 0x00010019u;
        /* 0x062872: move.b #$ff, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
        /* 0x062876: jsr $5fb8a.l */
        push_long(m, r, 0x06287Cu);
        if (sKk_05FB8A(m, r) < 0) {
            return -1;
        }
    } else {
        /* 0x06281A: move.w d1, $677e(a5) */
        wr16(m, r->a[5] + 0x677Eu, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x06281E: swap d1 */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
        /* 0x062820: move.w d1, $6782(a5) */
        wr16(m, r->a[5] + 0x6782u, (uint16_t)(r->d[1] & 0xFFFFu));
        /* 0x062824: move.l #$10015, d0 */
        r->d[0] = 0x00010015u;
        /* 0x06282A: move.b #$ff, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
        /* 0x06282E: jsr $5fb8a.l */
        push_long(m, r, 0x062834u);
        if (sKk_05FB8A(m, r) < 0) {
            return -1;
        }
    }

    /* 0x062834/0x062850/0x06287C: movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x062838/0x062854/0x062880: rts */
    r->a[7] += 4u;
    return 0;
}
