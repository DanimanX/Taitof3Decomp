/* ROM 0x0BEE60: HUD/sprite-slot refresh for one object:
 *   - 0xBEE3C clamps the frame selector (rol4(swap(long at A4+0x52))) into the
 *     fixed 0..0x38 range and, when out of range, against the per-variant
 *     record at 0xBEE30 + $4E(A4)*4;
 *   - if it changed since last frame (A4+0x850), copy the 8-word sprite block
 *     selected through the pointer tables at 0xD1114/0xD1120 (P1/P2 HUD) to
 *     0x61C084 / 0x61C0BC;
 *   - 0xBEF1A and 0xBF03A render the two number/timer fields (palette RAM);
 *   - the long at A4+0x5E is clamped to 0..0xF423F and, when it changed,
 *     drawn as 6 digits at 0x61C004 / 0x61C040 by 0x6AA8.
 *
 * Ghidra's 32-byte size only covers up to 0xBEE7A; the routine really ends at
 * its rts at 0xBEEFC / 0xBEF18. */
#include "ea_auto.h"

/* 0x0BF03A: HUD line 2 — the $B2(A4) state picks the 0x44C/0x44D tile and the
 * $B4(A4)&0x3FF counter is drawn as up to three digits. */
static void S_BF03A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d0, d1, d2;

    d0 = rd16(m, a4 + 0xB2u);                           /* 0xBF03A */
    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0u)                                       /* 0xBF03E beq 0xBF002 */
        goto clear;
    d1 = (uint16_t)r->d[1];
    if ((uint16_t)rd16(m, a4 + 0x856u) != d0) {         /* 0xBF040 bne 0xBF056 */
        wr16(m, a4 + 0x856u, d0);                        /* 0xBF056 */
        d2 = 0x044Du;                                    /* 0xBF05A */
        if (d0 != 1u)                                    /* 0xBF05E cmpi.w #$1 */
            d2 = 0x044Cu;                                /* 0xBF064 */
        if ((uint16_t)rd16(m, a4 + 0x04u) != 0u)         /* 0xBF068 bne 0xBF076 */
            wr16(m, 0x61C140u, d2);                      /* 0xBF076 */
        else
            wr16(m, 0x61C108u, d2);                      /* 0xBF06E */
        r->d[2] = set_word(r->d[2], d2);
        d1 = rd16(m, a4 + 0xB4u);                        /* 0xBF07C */
        r->d[1] = set_word(r->d[1], d1);
    } else {
        if (d0 == 0u)                                    /* 0xBF046 tst.w/0xBF048 */
            goto clear;
        d1 = rd16(m, a4 + 0xB4u);                        /* 0xBF04A move.w $b4(a4),d1 */
        r->d[1] = set_word(r->d[1], d1);
        if ((uint16_t)rd16(m, a4 + 0x854u) == d1) {      /* 0xBF04E beq 0xBF038 */
            r->a[7] = sp + 4u;
            return;
        }
    }

    wr16(m, a4 + 0x854u, d1);                           /* 0xBF080 */
    d1 &= 0x03FFu;                                       /* 0xBF084 andi.l #$3ff */
    r->d[1] = d1;                                        /* a long and: the high word goes too */

    if ((uint16_t)rd16(m, a4 + 0x04u) != 0u) {          /* 0xBF08E bne 0xBF0F6 */
        if ((int16_t)d1 < 0x0064) {                      /* 0xBF0F6 blt 0xBF118 */
            if ((int16_t)d1 < 0x000A) {                  /* 0xBF118 blt 0xBF140 */
                wr16(m, 0x61C142u, 0u);                  /* 0xBF140 */
                wr16(m, 0x61C144u, 0u);
                d1 = (uint16_t)(((uint16_t)d1 & 0x000Fu) + 0x1030u); /* 0xBF14C..0xBF150 */
                r->d[1] = set_word(r->d[1], d1);
                wr16(m, 0x61C146u, d1);                  /* 0xBF154 */
            } else {
                wr16(m, 0x61C142u, 0u);                  /* 0xBF11E */
                push_word(m, r, 0x0008u);                /* 0xBF124..0xBF132 */
                push_long(m, r, 0x61C144u);
                push_word(m, r, 0x0002u);
                push_long(m, r, (uint32_t)d1);
                push_long(m, r, 0xBF13Au);
                (void)Ea_006AA8(m, r);
                r->a[7] += 0x0Cu;
                r->d[1] = set_word(r->d[1], (uint16_t)d1);
            }
        } else {
            push_word(m, r, 0x0008u);                    /* 0xBF0FC..0xBF10A */
            push_long(m, r, 0x61C142u);
            push_word(m, r, 0x0003u);
            push_long(m, r, (uint32_t)d1);
            push_long(m, r, 0xBF112u);
            (void)Ea_006AA8(m, r);
            r->a[7] += 0x0Cu;
            r->d[1] = set_word(r->d[1], (uint16_t)d1);
        }
        r->a[7] = sp + 4u;
        return;
    }

    if ((int16_t)d1 < 0x0064) {                          /* 0xBF090 blt 0xBF0B2 */
        if ((int16_t)d1 < 0x000A) {                      /* 0xBF0B2 blt 0xBF0DA */
            wr16(m, 0x61C10Au, 0u);                      /* 0xBF0DA */
            wr16(m, 0x61C10Cu, 0u);
            d1 = (uint16_t)(((uint16_t)d1 & 0x000Fu) + 0x1030u); /* 0xBF0E6..0xBF0EA */
            r->d[1] = set_word(r->d[1], d1);
            wr16(m, 0x61C10Eu, d1);                      /* 0xBF0EE */
        } else {
            wr16(m, 0x61C10Au, 0u);                      /* 0xBF0B8 */
            push_word(m, r, 0x0008u);                    /* 0xBF0BE..0xBF0CC */
            push_long(m, r, 0x61C10Cu);
            push_word(m, r, 0x0002u);
            push_long(m, r, (uint32_t)d1);
            push_long(m, r, 0xBF0D4u);
            (void)Ea_006AA8(m, r);
            r->a[7] += 0x0Cu;
            r->d[1] = set_word(r->d[1], (uint16_t)d1);
        }
    } else {
        push_word(m, r, 0x0008u);                        /* 0xBF096..0xBF0A4 */
        push_long(m, r, 0x61C10Au);
        push_word(m, r, 0x0003u);
        push_long(m, r, (uint32_t)d1);
        push_long(m, r, 0xBF0ACu);
        (void)Ea_006AA8(m, r);
        r->a[7] += 0x0Cu;
        r->d[1] = set_word(r->d[1], (uint16_t)d1);
    }
    r->a[7] = sp + 4u;                                   /* 0xBF0F4 rts */
    return;

clear:
    wr16(m, a4 + 0x854u, 0u);                            /* 0xBF002 */
    wr16(m, a4 + 0x856u, 0u);
    if ((uint16_t)rd16(m, a4 + 0x04u) != 0u) {           /* 0xBF00A bne 0xBF024 */
        wr16(m, 0x61C140u, 0u);                          /* 0xBF024 */
        wr32(m, 0x61C142u, 0u);                          /* 0xBF02A */
        wr32(m, 0x61C146u, 0u);                          /* 0xBF030 */
    } else {
        wr32(m, 0x61C106u, 0u);                          /* 0xBF010 */
        wr32(m, 0x61C10Au, 0u);                          /* 0xBF016 */
        wr16(m, 0x61C10Eu, 0u);                          /* 0xBF01C */
    }
    r->a[7] = sp + 4u;                                   /* 0xBF022 / 0xBF036 rts */
}

int Ea_0BEE60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    push_long(m, r, 0xBEE62u);                          /* 0xBEE60 bsr 0xBEE3C */
    (void)Ea_0BEE3C(m, r);

    if ((uint16_t)rd16(m, a4 + 0x850u) != (uint16_t)r->d[0]) {  /* 0xBEE62/0xBEE66 */
        uint16_t d0w = (uint16_t)r->d[0];
        uint32_t d1 = rd16(m, a4 + 0x4Eu);              /* 0xBEE6C */
        uint32_t d2;
        uint32_t a0, a1;

        wr16(m, a4 + 0x850u, d0w);                      /* 0xBEE68 */
        if ((uint16_t)rd16(m, a4 + 0x04u) != 0u) {      /* 0xBEE72 bne 0xBEE92 */
            a0 = rd32(m, 0x0D1120u + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0xBEE92..0xBEE98 */
            r->d[0] = set_word(r->d[0],
                               rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
            a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0xBEEA0 adda.w */
            a1 = 0x61C0BCu;                             /* 0xBEEA2 */
        } else {
            a0 = rd32(m, 0x0D1114u + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0xBEE7A..0xBEE80 */
            r->d[0] = set_word(r->d[0],
                               rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
            a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0xBEE88 adda.w */
            a1 = 0x61C084u;                             /* 0xBEE8A */
        }
        for (d2 = 7u; ; d2 = (d2 - 1u) & 0xFFFFu) {     /* 0xBEEA8/0xBEEAA dbra d2 */
            wr16(m, a1, rd16(m, a0));
            a0 += 2u;
            a1 += 2u;
            if (d2 == 0u)
                break;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)d1);
        r->d[2] = 0x0000FFFFu;
        r->a[0] = a0;
        r->a[1] = a1;
    }

    push_long(m, r, 0xBEEB2u);                          /* 0xBEEAE bsr 0xBEF1A */
    (void)Ea_0BEF1A(m, r);
    push_long(m, r, 0xBEEB6u);                          /* 0xBEEB2 bsr 0xBF03A */
    S_BF03A(m, r);

    r->d[0] = rd32(m, a4 + 0x5Eu);                      /* 0xBEEB6 */
    if ((int32_t)r->d[0] < 0)                           /* 0xBEEBA bpl */
        r->d[0] = 0u;                                   /* 0xBEEBC moveq #0 */
    else if ((int32_t)r->d[0] > 0x000F423F) {           /* 0xBEEC0 cmpi.l / ble */
        r->d[0] = 0x000F423Fu;                          /* 0xBEEC8 */
        wr32(m, a4 + 0x5Eu, r->d[0]);                   /* 0xBEEce */
    }

    if (rd32(m, a4 + 0x84Cu) != r->d[0]) {              /* 0xBEED2/0xBEED6 beq */
        wr32(m, a4 + 0x84Cu, r->d[0]);                  /* 0xBEED8 */
        if ((uint16_t)rd16(m, a4 + 0x04u) == 0u) {      /* 0xBEEDC bne 0xBEEFE */
            push_word(m, r, 0x0008u);                   /* 0xBEEE2..0xBEEF0 */
            push_long(m, r, 0x61C004u);
            push_word(m, r, 0x0006u);
            push_long(m, r, r->d[0]);
            push_long(m, r, 0xBEEF8u);
            (void)Ea_006AA8(m, r);                   /* the verified number printer */
            r->a[7] += 0x0Cu;                           /* 0xBEEF8 lea 0xc(a7),a7 */
        } else {
            push_word(m, r, 0x0008u);                   /* 0xBEEFE..0xBEF0C */
            push_long(m, r, 0x61C040u);
            push_word(m, r, 0x0006u);
            push_long(m, r, r->d[0]);
            push_long(m, r, 0xBEF14u);
            (void)Ea_006AA8(m, r);                   /* the verified number printer */
            r->a[7] += 0x0Cu;                           /* 0xBEF14 lea 0xc(a7),a7 */
        }
    }

    r->a[7] = sp + 4u;                                  /* 0xBEEFC / 0xBEF18 rts */
    return 0;
}
