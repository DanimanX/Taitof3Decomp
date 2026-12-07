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

/* 32-bit / 16-bit divide as divu.w: quotient in the low word, remainder in the
 * high word; on overflow the dividend register is left unchanged. */
static uint32_t divu_w(uint32_t d, uint16_t s)
{
    uint32_t q = d / s;
    if (q > 0xFFFFu)
        return d;
    return ((d % s) << 16) | q;
}

/* 0x006AA8: write `count` digits of `value` backwards from dst+2*count, each
 * word carrying attr&0x3F in its high byte and the digit in its low byte.
 * Frame is (8,A6)=value.l, (C,A6)=count.w, (E,A6)=dst.l, (12,A6)=attr.w;
 * D1-D5/A0 are saved, D0 comes back as the one-past-the-start pointer. */
static void S_6AA8(const f3mem_t *m, f3regs_t *r, uint32_t value, uint16_t count,
                   uint32_t dst, uint16_t attr)
{
    uint32_t sp = r->a[7];
    uint32_t d2, d3, d4, a0, d0;
    uint16_t d1;

    d1 = count;                                         /* 0x6AB4 move.w $c(a6),d1 */
    a0 = dst;                                           /* 0x6AB8 movea.l $e(a6),a0 */
    d2 = (uint32_t)(attr & 0x003Fu);                    /* 0x6ABC..0x6AC0 */
    d2 = (uint16_t)(d2 + d2);                           /* 0x6AC4 */
    d2 = (uint16_t)(d2 << 8);                           /* 0x6AC6 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)((uint16_t)d1 << 1); /* 0x6AC8..0x6ACC */
    d1 = (uint16_t)(d1 - 1u);                           /* 0x6ACE */
    d0 = a0;                                            /* 0x6AD0 move.l a0,d0 */

    d4 = value & 0x0000FFFFu;                           /* 0x6AD2..0x6AD4 */
    d3 = (value >> 16) & 0x0000FFFFu;                   /* 0x6AD6..0x6ADC */

    for (;;) {
        if ((uint16_t)d3 == 0u && (uint16_t)d4 == 0u) {
            /* 0x6AE0..0x6AF0: both halves zero */
            if (a0 != d0)
                d2 = (d2 & 0xFF00u) | 0x0030u;          /* 0x6AEC move.b #$30 */
            else
                d2 = (d2 & 0xFF00u) | ((d2 + 0x30u) & 0xFFu); /* 0x6B10 addi.b */
        } else {
            d3 = divu_w(d3, 0x000Au);                   /* 0x6AF4 divu.w #$a */
            d4 += d3 & 0xFFFF0000u;                     /* 0x6AF8..0x6AFC */
            d3 = (uint16_t)d3;                          /* 0x6AFE..0x6B02: quotient */
            d4 = divu_w(d4, 0x000Au);                   /* 0x6B04 divu.w #$a */
            d4 = (d4 << 16) | (d4 >> 16);               /* 0x6B08 swap */
            d2 = (d2 & 0xFF00u) | (d4 & 0x00FFu);       /* 0x6B0A move.b d4,d2 */
            d4 = (uint16_t)d4;                          /* 0x6B0C..0x6B0E: quotient */
            d2 = (d2 & 0xFF00u) | ((d2 + 0x30u) & 0xFFu); /* 0x6B10 addi.b #$30 */
        }
        a0 -= 2u;                                       /* 0x6B14 move.w d2,-(a0) */
        wr16(m, a0, (uint16_t)d2);
        if ((uint16_t)(d1 - 1u) == 0xFFFFu)             /* 0x6B16 dbra d1 */
            break;
        d1 = (uint16_t)(d1 - 1u);
    }

    r->d[0] = d0;                                       /* D0 is not restored */
    r->a[7] = sp + 4u;                                  /* 0x6B20 rts */
}

/* 0x0BEE3C: frame selector = rol4(swap(long at A4+0x52)) clamped to the
 * global 0..0x38 range and then to the $4E(A4)-th record at 0xBEE30. */
static void S_BEE3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t t;
    int16_t idx, lo, hi, v;

    r->d[0] = rd32(m, a4 + 0x52u);                      /* 0xBEE3C */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Eu));   /* 0xBEE40 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);        /* 0xBEE44 swap */
    r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);         /* 0xBEE46 rol.l #4 */
    t = r->d[0];

    idx = (int16_t)(uint16_t)r->d[1];
    lo = (int16_t)rd16(m, 0xBEE30u);                    /* 0xBEE48 cmp2.w (0x14E4,PC) */
    hi = (int16_t)rd16(m, 0xBEE32u);
    v = (int16_t)(uint16_t)t;
    if (v < lo || v > hi) {                             /* 0xBEE4E bcc not taken */
        int16_t rec = (int16_t)rd16(m, 0xBEE30u + (uint32_t)(int32_t)idx * 4u);
        if (v > rec)                                    /* 0xBEE50 cmp.w / 0xBEE54 bgt */
            r->d[0] = set_word(t, (uint16_t)rec);        /* 0xBEE5A move.w rec,d0 */
        else
            r->d[0] = 0u;                               /* 0xBEE56 moveq #0,d0 */
    }
    r->a[7] = sp + 4u;                                  /* 0xBEE5E rts */
}

/* 0x0BEF1A: HUD line 1 — vitals/palette pair plus the (0..0xF, +0x1030)
 * digit, redrawn into the P1 (0x61C0xx) or P2 (0x61C1xx) palette block. */
static void S_BEF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d0, d1;

    d0 = rd16(m, a4 + 0x106u);                          /* 0xBEF1A */
    if ((int16_t)d0 < 0)                                /* 0xBEF1E bpl */
        d0 = 0u;                                        /* 0xBEF20 moveq #0 */
    d1 = rd16(m, a4 + 0x50u);                           /* 0xBEF22 */
    if ((int16_t)d1 <= 0)                               /* 0xBEF26 bgt */
        d1 = 0u;                                        /* 0xBEF28 moveq #0 */
    d1 &= 0x000Fu;                                      /* 0xBEF2A andi.l #$f */

    if ((uint16_t)rd16(m, a4 + 0x04u) != 0u) {          /* 0xBEF30 bne 0xBEF9C */
        wr32(m, 0x61C04Cu, 0x06320650u);                /* 0xBEF9C */
        r->d[1] = (uint32_t)d1 + 0x102A1030u;           /* 0xBEFA6 addi.l #$102a1030 */
        wr32(m, 0x61C0CCu, r->d[1]);                    /* 0xBEFAC */
        if ((uint16_t)rd16(m, a4 + 0x852u) == d0) {     /* 0xBEFB2 beq 0xBEFEA */
            r->a[7] = sp + 4u;
            return;
        }
        wr16(m, a4 + 0x852u, d0);                       /* 0xBEFB8 */
        wr16(m, 0x61C14Au, 0x0442u);                    /* 0xBEFBC */
        if ((int16_t)d0 < 0x000A) {                     /* 0xBEFC4 blt 0xBEFEC */
            wr16(m, 0x61C14Cu, 0u);                     /* 0xBEFEC */
            d0 = (uint16_t)(((uint16_t)d0 & 0x000Fu) + 0x1030u); /* 0xBEFF2..0xBEFF6 */
            r->d[0] = set_word(r->d[0], d0);
            wr16(m, 0x61C14Eu, d0);                     /* 0xBEFFA */
        } else {
            r->d[0] = set_word(r->d[0], (uint16_t)(d0 & 0x007Fu)); /* 0xBEFCA */
            push_word(m, r, 0x0008u);                   /* 0xBEFD0..0xBEFDE */
            push_long(m, r, 0x61C14Cu);
            push_word(m, r, 0x0002u);
            push_long(m, r, r->d[0]);
            push_long(m, r, 0xBEFE6u);
            (void)Ea_006AA8(m, r);                   /* the verified number printer */
            r->a[7] += 0x0Cu;                           /* 0xBEFE6 lea 0xc(a7),a7 */
        }
        r->a[7] = sp + 4u;                              /* 0xBEFEA rts */
        return;
    }

    wr32(m, 0x61C000u, 0x08310850u);                    /* 0xBEF36 */
    r->d[1] = (uint32_t)d1 + 0x102A1030u;               /* 0xBEF40 addi.l */
    wr32(m, 0x61C080u, r->d[1]);                        /* 0xBEF46 */
    if ((uint16_t)rd16(m, a4 + 0x852u) == d0) {         /* 0xBEF4C beq 0xBEF84 */
        r->a[7] = sp + 4u;
        return;
    }
    wr16(m, a4 + 0x852u, d0);                           /* 0xBEF52 */
    wr16(m, 0x61C100u, 0x0442u);                        /* 0xBEF56 */
    if ((int16_t)d0 < 0x000A) {                         /* 0xBEF5E blt 0xBEF86 */
        wr16(m, 0x61C102u, 0u);                         /* 0xBEF86 */
        d0 = (uint16_t)(((uint16_t)d0 & 0x000Fu) + 0x1030u); /* 0xBEF8C..0xBEF90 */
        r->d[0] = set_word(r->d[0], d0);
        wr16(m, 0x61C104u, d0);                         /* 0xBEF94 */
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)(d0 & 0x007Fu)); /* 0xBEF64 */
        push_word(m, r, 0x0008u);                       /* 0xBEF6A..0xBEF78 */
        push_long(m, r, 0x61C102u);
        push_word(m, r, 0x0002u);
        push_long(m, r, r->d[0]);
        push_long(m, r, 0xBEF80u);
        (void)Ea_006AA8(m, r);                   /* the verified number printer */
        r->a[7] += 0x0Cu;                               /* 0xBEF80 lea 0xc(a7),a7 */
    }
    r->a[7] = sp + 4u;                                  /* 0xBEF84 rts */
}

/* 0x0BF03A: HUD line 2 — the $B2(A4) state picks the 0x44C/0x44D tile and the
 * $B4(A4)&0x3FF counter is drawn as up to three digits. */
static void S_BF03A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint16_t d0, d1, d2;

    d0 = rd16(m, a4 + 0xB2u);                           /* 0xBF03A */
    if (d0 == 0u)                                       /* 0xBF03E beq 0xBF002 */
        goto clear;
    d1 = rd16(m, a4 + 0xB4u);
    if ((uint16_t)rd16(m, a4 + 0x856u) != d0) {         /* 0xBF040 bne 0xBF056 */
        wr16(m, a4 + 0x856u, d0);                        /* 0xBF056 */
        d2 = 0x044Du;                                    /* 0xBF05A */
        if (d0 != 1u)                                    /* 0xBF05E cmpi.w #$1 */
            d2 = 0x044Cu;                                /* 0xBF064 */
        if ((uint16_t)rd16(m, a4 + 0x04u) != 0u)         /* 0xBF068 bne 0xBF076 */
            wr16(m, 0x61C140u, d2);                      /* 0xBF076 */
        else
            wr16(m, 0x61C108u, d2);                      /* 0xBF06E */
        d1 = rd16(m, a4 + 0xB4u);                        /* 0xBF07C */
    } else {
        if (d0 == 0u)                                    /* 0xBF046 tst.w/0xBF048 */
            goto clear;
        if ((uint16_t)rd16(m, a4 + 0x854u) == d1) {      /* 0xBF04E beq 0xBF038 */
            r->a[7] = sp + 4u;
            return;
        }
    }

    wr16(m, a4 + 0x854u, d1);                           /* 0xBF080 */
    d1 &= 0x03FFu;                                       /* 0xBF084 andi.l #$3ff */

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
                S_6AA8(m, r, (uint32_t)d1, 2u, 0x61C144u, 0x0008u);
                r->a[7] += 0x0Cu;
                r->d[1] = set_word(r->d[1], (uint16_t)d1);
            }
        } else {
            push_word(m, r, 0x0008u);                    /* 0xBF0FC..0xBF10A */
            push_long(m, r, 0x61C142u);
            push_word(m, r, 0x0003u);
            push_long(m, r, (uint32_t)d1);
            push_long(m, r, 0xBF112u);
            S_6AA8(m, r, (uint32_t)d1, 3u, 0x61C142u, 0x0008u);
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
            S_6AA8(m, r, (uint32_t)d1, 2u, 0x61C10Cu, 0x0008u);
            r->a[7] += 0x0Cu;
            r->d[1] = set_word(r->d[1], (uint16_t)d1);
        }
    } else {
        push_word(m, r, 0x0008u);                        /* 0xBF096..0xBF0A4 */
        push_long(m, r, 0x61C10Au);
        push_word(m, r, 0x0003u);
        push_long(m, r, (uint32_t)d1);
        push_long(m, r, 0xBF0ACu);
        S_6AA8(m, r, (uint32_t)d1, 3u, 0x61C10Au, 0x0008u);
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
    S_BEE3C(m, r);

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
    S_BEF1A(m, r);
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
