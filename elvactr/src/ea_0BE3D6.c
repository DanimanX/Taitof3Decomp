/* ROM 0x0BE234: one frame of the two continue-screen actors. The actor at A4
 * (and its partner at A3) is ticked by 0x0BE28A: an inactive actor is
 * initialised and armed through the flag long A5-0x6108, an active one runs
 * the handler at A4+8 (0x0BE400/0x0BE43C/0x0BE3BC/0x0BE3A8), the two list
 * ticks 0x0C3932 and the mode hook 0x0BF416. 0x0BE400 itself runs the
 * script-VM tick 0x0C2892, follows the script record at A4+0x72 into its
 * per-frame body (0x0C34BC/0x0C30FE), the display-list rebuild 0x0BE53A, the
 * box copy 0x0BE4A8 and the contact probes 0x0BF4B6/0x0BF622.  The helpers
 * below 0x0BE400 are the routines of that tree that no accepted file holds
 * yet; the verified translations of the surrounding region live in
 * ea_0C2AD8.c and ea_0BE43C.c and are reused here as static helpers. */
#include "ea_auto.h"

#include "ea_auto.h"

/* cmp2: C set when the value is outside [lo,hi]. */
static int s_cmp2_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* ROM 0x006AA8: write D1 decimal digits of the long value into the word
 * buffer, each word carrying the attribute byte (0x3F & group) << 9 in its high
 * byte. The buffer fills backwards from dest + count*2 and leading zeros past
 * the start blank out. */
static void s_6AA8(const f3mem_t *m, f3regs_t *r, uint32_t value, uint16_t count,
                   uint32_t dest, uint16_t group)
{
    uint32_t d0, d2, d3 = value, d4;
    uint16_t d1 = count;
    uint32_t a0 = dest;

    d0 = (uint32_t)(uint16_t)(count << 1);              /* 0x006ACA lsl.w #1,d0 */
    a0 += d0;                                           /* 0x006ACC adda.w d0,a0 */
    d1 = (uint16_t)(count - 1u);                        /* 0x006ACE subq.w #1,d1 */
    d0 = a0;                                            /* 0x006AD0 move.l a0,d0 */
    d4 = d3 & 0xFFFFu;                                  /* 0x006AD2/0x006AD4 */
    d3 = (uint32_t)(uint16_t)(d3 >> 16);                /* 0x006AD6/0x006AD8 swap */
    d2 = (uint32_t)(uint16_t)((group & 0x003Fu) << 9);  /* 0x006ABC..0x006AC6 */

    for (;;) {                                          /* 0x006ADA ; dbra d1 */
        uint16_t hw = (uint16_t)(d3 & 0xFFFFu);
        uint16_t lw = (uint16_t)(d4 & 0xFFFFu);

        if (hw == 0u && lw == 0u) {
            d2 = (d2 & 0xFFFFFF00u) | 0x30u;            /* 0x006AE6/0x006AEC */
        } else {
            uint16_t q3 = (uint16_t)(hw / 10u);         /* 0x006AF4 divu.w #10,d3 */
            uint16_t r3 = (uint16_t)(hw % 10u);
            uint32_t t = (uint32_t)lw + ((uint32_t)r3 << 16); /* 0x006AFC add.l */
            uint16_t q4 = (uint16_t)(t / 10u);          /* 0x006B04 divu.w #10,d4 */
            uint16_t r4 = (uint16_t)(t % 10u);

            d3 = q3;                                    /* 0x006AFE..0x006B02 */
            d4 = q4;                                    /* 0x006B0C/0x006B0E */
            d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((r4 + 0x30u) & 0xFFu); /* 0x006B0A/0x006B10 */
        }
        a0 -= 2u;                                       /* 0x006B14 move.w d2,-(a0) */
        wr16(m, a0, (uint16_t)d2);
        if (d1 == 0u)                                   /* dbra d1 */
            break;
        d1--;
    }

    r->d[0] = d0;                                       /* d0 is outside the movem list */
}

/* ROM 0x0C2892: one step of the object's game-VM. With A5+0x1C2E above 0x14 it
 * samples the pad byte, appends its word to the ring at A4+0xE and shifts the
 * six bit-modifier words at A4+0x30 by one bit; otherwise it clears the ring
 * and reseeds the modifiers. A non-zero A4+0x84A forces the reset. */
static void s_C2892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, d0, d1, d2;
    unsigned i;
    uint16_t b1, b2, v, w;

    if (rd16(m, a4 + 0x084Au) != 0u) {                     /* 0x0C2892 bne.w $c27e0 */
        a0 = a4 + 0x000Eu;                                 /* 0x0C27E0 lea $e(a4),a0 */
        for (i = 0; i < 8u; i++) {
            wr32(m, a0, 0u);
            a0 += 4u;
        }
        r->a[0] = a0;                                      /* A0 = A4+0x2E */
        wr32(m, a4 + 0x0030u, 0xFFFFFFFFu);                /* 0x0C27F4 */
        wr32(m, a4 + 0x0034u, 0xFFFFFFFFu);                /* 0x0C27FC */
        wr32(m, a4 + 0x0038u, 0xFFFFFFFFu);                /* 0x0C2804 */
        return;                                            /* 0x0C280C rts */
    }
    if ((int16_t)rd16(m, a5 + 0x1C2Eu) <= 0x14) {          /* 0x0C289A cmpi/ble */
        a0 = a4 + 0x000Eu;                                 /* 0x0C280E/0x0C2844 lea */
        for (i = 0; i < 8u; i++) {                         /* 0x0C281A.. / 0x0C2848.. */
            wr32(m, a0, 0u);
            a0 += 4u;
        }
        r->a[0] = a0;
        wr32(m, a4 + 0x0030u, 0xFFFFFFFFu);
        wr32(m, a4 + 0x0034u, 0xFFFFFFFFu);
        if (rd16(m, a4 + 0x00B2u) == 1u)                   /* 0x0C280E cmpi.w #1 */
            wr32(m, a4 + 0x0038u, 0xFFFF0020u);            /* 0x0C283A */
        else
            wr32(m, a4 + 0x0038u, 0x00200020u);            /* 0x0C2868 */
        return;                                            /* 0x0C2842/0x0C2870 rts */
    }

    /* 0x0C28A4 bsr 0x0C2872: pad word, word ops only (D0's high word stays). */
    if (rd16(m, a4 + 0x0004u) == 0u) {                     /* 0x0C2872 tst.w ; bne */
        b1 = rd8(m, a5 - 0x7F47u);                         /* 0x0C2878 move.b */
        b2 = rd8(m, a5 - 0x7F48u);                         /* 0x0C287E move.b */
    } else {
        b1 = rd8(m, a5 - 0x7F43u);                         /* 0x0C2884 move.b */
        b2 = rd8(m, a5 - 0x7F44u);                         /* 0x0C288A move.b */
    }
    /* 0x0C287C lsl.w #8 ; 0x0C288E not.b: low word = b1<<8 | ~b2 */
    d0 = set_word(r->d[0], (uint16_t)(((uint16_t)b1 << 8) | (uint16_t)(uint8_t)~b2));

    d1 = set_word(r->d[1], rd16(m, a4 + 0x000Cu));         /* 0x0C28A6 addq/andi */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 0x001Eu));
    wr16(m, a4 + 0x000Cu, (uint16_t)d1);                   /* 0x0C28AA andi.w */
    wr16(m, a4 + 0x000Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d1,
         (uint16_t)d0);                                    /* 0x0C28B4 move.w d0,(a4,d1) */
    d2 = set_word(r->d[2], (uint16_t)d0);                  /* 0x0C28B8 move.w d0,d2 */
    a0 = a4 + 0x0030u;                                     /* 0x0C28BA lea */
    d1 = 5u;                                               /* 0x0C28BE moveq #5,d1 */
    for (;;) {
        w = (uint16_t)d2;
        /* 0x0C28C0 ror.w #1,d2 */
        d2 = set_word(d2, (uint16_t)((uint16_t)(w >> 1) | (uint16_t)(w << 15)));
        if ((d2 & 0x8000u) == 0u) {                        /* 0x0C28C2 bpl */
            wr16(m, a0, 0xFFFFu);                          /* 0x0C28CE */
            a0 += 2u;
        } else {
            v = (uint16_t)(rd16(m, a0) + 1u);              /* 0x0C28C4 addq.w */
            wr16(m, a0, v);
            a0 += 2u;
            if ((int16_t)v < 0)                            /* 0x0C28C6 bmi */
                wr16(m, a0 - 2u, 0x7FFFu);                 /* 0x0C28D8 */
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));  /* dbra d1 */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
}

/* ROM 0x0BEE3C: the counter value at A4+0x52, nibble-rotated, clamped into the
 * [lo,hi] word pair selected by (A4+0x4E).w in the table at 0x0BEE30. */
static void s_BEE3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x0052u);
    uint32_t d1 = rd16(m, a4 + 0x004Eu);
    uint16_t v;

    d0 = (d0 << 16) | (d0 >> 16);                       /* 0x0BEE44 swap */
    d0 = (d0 << 4) | (d0 >> 28);                        /* 0x0BEE46 rol.l #4 */
    v = (uint16_t)d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (!s_cmp2_out((int16_t)v, (int16_t)rd16(m, 0x0BEE30u + d1),
                    (int16_t)rd16(m, 0x0BEE32u + d1)))  /* 0x0BEE48 bcc */
        goto out;
    if ((int16_t)v > (int16_t)rd16(m, 0x0BEE30u + d1))
        v = rd16(m, 0x0BEE30u + d1);                    /* 0x0BEE5A move.w (pc,d1) */
    else
        v = 0u;                                         /* 0x0BEE56 moveq #0,d0 */
out:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
}

/* ROM 0x0BEF1A: paint the frame counter at the right of the panel (side 0) or
 * in the mirrored block (side 1). */
static void s_BEF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd16(m, a4 + 0x0106u);
    uint32_t d1 = rd16(m, a4 + 0x0050u);
    int side1 = rd16(m, a4 + 0x0004u) != 0u;

    if ((int16_t)d0 < 0)                                /* 0x0BEF1E bpl */
        d0 = 0u;
    if ((int16_t)d1 <= 0)                               /* 0x0BEF26 bgt */
        d1 = 0u;
    d1 &= 0x0Fu;                                        /* 0x0BEF2A andi.l #$f */

    if (side1) {                                        /* 0x0BEF30 bne 0x0BEF9C */
        wr32(m, 0x0061C04Cu, 0x06320650u);
        d1 += 0x102A1030u;
        wr32(m, 0x0061C0CCu, d1);
        if (rd16(m, a4 + 0x0852u) != (uint16_t)d0) {    /* 0x0BEFB2 */
            wr16(m, a4 + 0x0852u, (uint16_t)d0);
            wr16(m, 0x0061C14Au, 0x0442u);
            if ((int16_t)(uint16_t)d0 < 0x0A) {         /* 0x0BEFC8 blt */
                wr16(m, 0x0061C14Cu, 0u);               /* 0x0BEFEC */
                d0 = (uint16_t)((d0 & 0xFu) + 0x1030u);
                wr16(m, 0x0061C14Eu, (uint16_t)d0);
            } else {
                d0 &= 0x7Fu;
                s_6AA8(m, r, d0, 2u, 0x0061C14Cu, 8u);  /* 0x0BEFD0 */
            }
        }
    } else {
        wr32(m, 0x0061C000u, 0x08310850u);              /* 0x0BEF36 */
        d1 += 0x102A1030u;
        wr32(m, 0x0061C080u, d1);
        if (rd16(m, a4 + 0x0852u) != (uint16_t)d0) {    /* 0x0BEF4C */
            wr16(m, a4 + 0x0852u, (uint16_t)d0);
            wr16(m, 0x0061C100u, 0x0442u);
            if ((int16_t)(uint16_t)d0 < 0x0A) {         /* 0x0BEF62 blt */
                wr16(m, 0x0061C102u, 0u);               /* 0x0BEF86 */
                d0 = (uint16_t)((d0 & 0xFu) + 0x1030u);
                wr16(m, 0x0061C104u, (uint16_t)d0);
            } else {
                d0 &= 0x7Fu;
                s_6AA8(m, r, d0, 2u, 0x0061C102u, 8u);  /* 0x0BEF6A */
            }
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
    r->d[1] = d1;
}

/* ROM 0x0BF03A: paint the counter at A4+0xB4 (two digits, or three from 100). */
static void s_BF03A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd16(m, a4 + 0x00B2u);
    uint32_t d1;
    int side1 = rd16(m, a4 + 0x0004u) != 0u;

    if (d0 == 0u) {                                     /* 0x0BF03E beq */
        wr16(m, a4 + 0x0854u, 0u);                      /* 0x0BF002 */
        wr16(m, a4 + 0x0856u, 0u);
        if (side1) {
            wr16(m, 0x0061C140u, 0u);                   /* 0x0BF024 */
            wr32(m, 0x0061C142u, 0u);
            wr32(m, 0x0061C146u, 0u);
        } else {
            wr32(m, 0x0061C106u, 0u);                   /* 0x0BF010 */
            wr32(m, 0x0061C10Au, 0u);
            wr16(m, 0x0061C10Eu, 0u);
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        return;
    }

    d1 = rd16(m, a4 + 0x00B4u);                         /* 0x0BF04A / 0x0BF07C */
    if (rd16(m, a4 + 0x0856u) != (uint16_t)d0) {        /* 0x0BF040 bne */
        uint32_t d2 = (d0 == 1u) ? 0x044Du : 0x044Cu;   /* 0x0BF05A..0x0BF064 */
        wr16(m, a4 + 0x0856u, (uint16_t)d0);            /* 0x0BF056 */
        wr16(m, side1 ? 0x0061C140u : 0x0061C108u, (uint16_t)d2);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    } else if (d0 == 0u) {                              /* 0x0BF046 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        return;
    } else if (rd16(m, a4 + 0x0854u) == (uint16_t)d1) { /* 0x0BF04E beq 0x0BF038 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        return;
    }

    wr16(m, a4 + 0x0854u, (uint16_t)d1);                /* 0x0BF080 */
    d1 &= 0x03FFu;                                      /* 0x0BF084 andi.l #$3ff,d1 */
    r->d[1] = d1;                                       /* andi.l clears the high word */
    if (side1) {
        if ((int16_t)(uint16_t)d1 >= 0x64) {            /* 0x0BF0F6 */
            s_6AA8(m, r, d1, 3u, 0x0061C142u, 8u);
        } else if ((int16_t)(uint16_t)d1 >= 0x0A) {     /* 0x0BF118 */
            wr16(m, 0x0061C142u, 0u);
            s_6AA8(m, r, d1, 2u, 0x0061C144u, 8u);
        } else {
            wr16(m, 0x0061C142u, 0u);                   /* 0x0BF140 */
            wr16(m, 0x0061C144u, 0u);
            wr16(m, 0x0061C146u, (uint16_t)((d1 & 0xFu) + 0x1030u));
        }
    } else if ((int16_t)(uint16_t)d1 >= 0x64) {         /* 0x0BF090 */
        s_6AA8(m, r, d1, 3u, 0x0061C10Au, 8u);
    } else if ((int16_t)(uint16_t)d1 >= 0x0A) {         /* 0x0BF0B2 */
        wr16(m, 0x0061C10Au, 0u);
        s_6AA8(m, r, d1, 2u, 0x0061C10Cu, 8u);
    } else {
        wr16(m, 0x0061C10Au, 0u);                       /* 0x0BF0DA */
        wr16(m, 0x0061C10Cu, 0u);
        wr16(m, 0x0061C10Eu, (uint16_t)((d1 & 0xFu) + 0x1030u));
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
}

/* ROM 0x0BEE60: refresh the panel text block for the object at A4. The
 * A4+0x4E value selects an 8-word glyph row; the rotated counter from 0x0BEE3C
 * is copied into it when it changes, then the two digit groups and the 6-digit
 * frame counter are repainted. */
static void s_BEE60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0, a1;
    int side1 = rd16(m, a4 + 0x0004u) != 0u;
    unsigned i;

    s_BEE3C(m, r);                                      /* 0x0BEE60 bsr */
    d0 = r->d[0] & 0xFFFFu;
    if (rd16(m, a4 + 0x0850u) != (uint16_t)d0) {        /* 0x0BEE62 beq */
        wr16(m, a4 + 0x0850u, (uint16_t)d0);
        d1 = rd16(m, a4 + 0x004Eu);                     /* 0x0BEE6C */
        a0 = rd32(m, (side1 ? 0x000D1120u : 0x000D1114u) + d1 * 4u);  /* 0x0BEE80 */
        d0 = rd16(m, a0 + d0 * 2u);                     /* 0x0BEE84 */
        a0 += (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);   /* 0x0BEE88 adda.w */
        a1 = side1 ? 0x0061C0BCu : 0x0061C084u;         /* 0x0BEE8A / 0x0BEEA2 */
        for (i = 0; i < 8u; i++) {                      /* 0x0BEEA8 dbra d2 */
            wr16(m, a1, rd16(m, a0));
            a0 += 2u;
            a1 += 2u;
        }
        r->a[0] = a0;
        r->a[1] = a1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
    }

    s_BEF1A(m, r);                                      /* 0x0BEEAE bsr */
    s_BF03A(m, r);                                      /* 0x0BEEB2 bsr */

    d0 = rd32(m, a4 + 0x005Eu);                         /* 0x0BEEB6 */
    if ((int32_t)d0 < 0)
        d0 = 0u;                                        /* 0x0BEEBC moveq #0 */
    if ((int32_t)d0 > 0x000F423F)
        d0 = 0x000F423Fu;                               /* 0x0BEEC8 */
    r->d[0] = d0;
    if (rd32(m, a4 + 0x084Cu) == d0)                    /* 0x0BEED2 beq */
        return;
    wr32(m, a4 + 0x084Cu, d0);
    s_6AA8(m, r, d0, 6u, side1 ? 0x0061C040u : 0x0061C004u, 8u);  /* 0x0BEEFE/0x0BEEE2 */
}

#include "ea_auto.h"

/* The drafts pass the condition codes between translated ROM helpers. */
enum {
    CARRY = 1u, OVERFLOW = 2u, ZERO = 4u, NEGATIVE = 8u, EXTEND = 16u
};

static uint32_t width_mask(unsigned bits)
{
    return UINT32_MAX >> (32u - bits);
}

static uint32_t sign_extend(uint32_t value, unsigned bits)
{
    const uint32_t sign = 1u << (bits - 1u);
    return (value ^ sign) - sign;
}

static int signed_less(unsigned cc)
{
    return ((cc & NEGATIVE) != 0u) != ((cc & OVERFLOW) != 0u);
}

static unsigned logic_cc(unsigned cc, uint32_t result, unsigned bits)
{
    const uint32_t sign = 1u << (bits - 1u);
    result &= width_mask(bits);
    return (cc & EXTEND) | (result == 0u ? ZERO : 0u)
           | (result & sign ? NEGATIVE : 0u);
}

static uint32_t alu(unsigned *cc, uint32_t lhs, uint32_t rhs,
                    unsigned bits, int subtract, int set_extend)
{
    const uint32_t mask = width_mask(bits);
    const uint32_t sign = 1u << (bits - 1u);
    lhs &= mask;
    rhs &= mask;
    const uint32_t result = (subtract ? lhs - rhs : lhs + rhs) & mask;
    const int carry = subtract ? lhs < rhs : rhs > mask - lhs;
    const uint32_t overflow = (lhs ^ result) & (subtract ? lhs ^ rhs : ~(lhs ^ rhs));
    *cc = logic_cc(*cc, result, bits) | (carry ? CARRY : 0u)
          | (overflow & sign ? OVERFLOW : 0u);
    if (set_extend)
        *cc = (*cc & ~EXTEND) | (carry ? EXTEND : 0u);
    return result;
}

static uint32_t rotate_left(uint32_t value, unsigned count, unsigned bits)
{
    const uint32_t mask = width_mask(bits);
    count %= bits;
    value &= mask;
    return count ? ((value << count) | (value >> (bits - count))) & mask : value;
}

enum shift_op { SHIFT_ASR, SHIFT_ASL, SHIFT_LSR, SHIFT_LSL, SHIFT_ROL, SHIFT_ROR };

static uint32_t shift(unsigned *cc, uint32_t value, unsigned count,
                      unsigned bits, enum shift_op op)
{
    const uint32_t mask = width_mask(bits);
    const uint32_t sign = 1u << (bits - 1u);
    const int rotate = op == SHIFT_ROL || op == SHIFT_ROR;
    unsigned carry = 0u;
    unsigned overflow = 0u;

    count &= 63u;
    value &= mask;
    for (unsigned i = 0; i < count; ++i) {
        if (op == SHIFT_ASR || op == SHIFT_LSR || op == SHIFT_ROR) {
            carry = value & 1u;
            const uint32_t top = op == SHIFT_ASR ? value & sign
                                 : op == SHIFT_ROR && carry ? sign : 0u;
            value = (value >> 1) | top;
        } else {
            carry = (value & sign) != 0u;
            value = ((value << 1) | (op == SHIFT_ROL ? carry : 0u)) & mask;
            if (op == SHIFT_ASL && carry != ((value & sign) != 0u))
                overflow = OVERFLOW;
        }
    }
    *cc = logic_cc(*cc, value, bits) | (carry ? CARRY : 0u) | overflow;
    if (count && !rotate)
        *cc = (*cc & ~EXTEND) | (carry ? EXTEND : 0u);
    return value;
}

static uint32_t memory_field(const f3mem_t *m, uint32_t address,
                             int32_t offset, unsigned width)
{
    unsigned bit = (uint32_t)offset & 7u;
    address += (uint32_t)((offset - (int32_t)bit) / 8);
    uint64_t bytes = 0u;
    const unsigned count = (bit + width + 7u) / 8u;
    for (unsigned i = 0; i < count; ++i)
        bytes = (bytes << 8) | rd8(m, address + i);
    return (uint32_t)(bytes >> (count * 8u - bit - width)) & width_mask(width);
}

static unsigned range_cc(const f3mem_t *m, unsigned cc, uint32_t address,
                         int32_t value, unsigned bits)
{
    int32_t low, high;
    if (bits == 16u) {
        low = (int16_t)rd16(m, address);
        high = (int16_t)rd16(m, address + 2u);
    } else if (bits == 8u) {
        low = (int8_t)rd8(m, address);
        high = (int8_t)rd8(m, address + 1u);
    } else {
        low = (int32_t)rd32(m, address);
        high = (int32_t)rd32(m, address + 4u);
    }
    const int outside = low <= high ? value < low || value > high
                                    : value > high && value < low;
    return (cc & ~(ZERO | CARRY)) | (outside ? CARRY : 0u)
           | (value == low || value == high ? ZERO : 0u);
}

static int rom_002F3A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_002F8E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003024(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_00307A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003134(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0034A0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_003706(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD516(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BD546(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BDE8C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFA38(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFA46(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFA96(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFB20(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFED0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFEE0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFEF8(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF10(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF1A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF30(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF4E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF6C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF74(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF7E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFF86(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0BFFEE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0012(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0036(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C005A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0068(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0074(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0080(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C008E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0196(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C03CC(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C03F0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C03F6(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0426(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C0488(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C04A2(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1A1E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1A8C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1BDC(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1D48(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C1E20(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C205A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2062(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C20D6(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C216E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2204(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2216(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C231E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2390(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2416(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2706(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2734(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C273C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2776(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2904(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C290E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2922(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C292C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2948(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C29AE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C29D2(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C29D8(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2A0C(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C2A16(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C382A(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C3880(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C38D4(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C38F0(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C3A0E(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C3A90(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C3B60(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_0C76EA(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_14FD52(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_150172(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int rom_150266(const f3mem_t *m, f3regs_t *r, unsigned *cc);

static int rom_002F3A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 002F3A movem.l d0-d2/a0-a2, -(a7) */
    push_movem(m, r, 0x0707u);
    /* 002F3E tst.b -$7eb0(a5) */
    *cc = logic_cc(*cc, rd8(m, r->a[5] - 0x7EB0u), 8u);
    /* 002F42 bne.b $2f7e */
    if (!(*cc & ZERO))
        goto L_002F7E;
    /* 002F44 move.w $1c(a7), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x1Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 002F48 bmi.b $2f7e */
    if ((*cc & NEGATIVE))
        goto L_002F7E;
    /* 002F4A move.w $8334.l, d2 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x8334u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 002F50 cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 002F52 bgt.b $2f7e */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_002F7E;
    /* 002F54 lea.l $c00000.l, a1 */
    r->a[1] = 0xC00000u;
    /* 002F5A move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 002F5E lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x1u, 16u, SHIFT_LSR));
    /* 002F60 movea.l -$7eb4(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x7EB4u);
    /* 002F64 movea.l (a0, d0.w * 4), a0 */
    r->a[0] = rd32(m, r->a[0] + ((int16_t)r->d[0] * 4));
    /* 002F68 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 002F6A move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 002F6C move.w $2f84(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x2F6Eu + ((int16_t)r->d[0] * 2) + 0x16u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 002F74 jsr $2f84(pc, d0.w) */
    address = 0x2F76u + (int16_t)r->d[0] + 0xEu;
    push_long(m, r, 0x2F78u);
    switch (address) {
    case 0x002F8Eu:
        if (rom_002F8E(m, r, cc) < 0)
            return -1;
        break;
    case 0x003024u:
        if (rom_003024(m, r, cc) < 0)
            return -1;
        break;
    case 0x00307Au:
        if (rom_00307A(m, r, cc) < 0)
            return -1;
        break;
    case 0x00311Eu:
        if (Ea_00311E(m, r) < 0)
            return -1;
        break;
    case 0x003134u:
        if (rom_003134(m, r, cc) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 002F78 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[1], 16u, 0, 1));
    /* 002F7A move.w d1, $480(a1) */
    value = r->d[1];
    wr16(m, r->a[1] + 0x480u, value);
    *cc = logic_cc(*cc, value, 16u);
L_002F7E:
    /* 002F7E movem.l (a7)+, d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    /* 002F82 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_002F8E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 002F8E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 002F90 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 002F92 bmi.b $2fd0 */
    if ((*cc & NEGATIVE))
        goto L_002FD0;
    /* 002F94 lea.l -$7eac(a5), a2 */
    r->a[2] = r->a[5] - 0x7EACu;
    /* 002F98 move.b (a0), (a2, d0.w) */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2] + (int16_t)r->d[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002F9C lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 002FA0 move.w #$381, (a2)+ */
    value = 0x381u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 002FA4 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FA6 bsr.w $2e8c */
    push_long(m, r, 0x2FAAu);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 002FAA clr.w -$7e1c(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FAE clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FB2 move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002FB8 bsr.w $3706 */
    push_long(m, r, 0x2FBCu);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 002FBC lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 002FC0 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 002FC4 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FC6 move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FCA bsr.w $2e8c */
    push_long(m, r, 0x2FCEu);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 002FCE rts */
    r->a[7] += 4u;
    return 0;
L_002FD0:
    /* 002FD0 andi.b #$7f, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 002FD4 lea.l -$7eac(a5), a2 */
    r->a[2] = r->a[5] - 0x7EACu;
    /* 002FD8 move.b (a0), (a2, d0.w) */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2] + (int16_t)r->d[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002FDC move.b d0, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[2], 8u);
    /* 002FDE lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 002FE2 move.w #$381, (a2)+ */
    value = 0x381u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 002FE6 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 002FE8 bsr.w $2e8c */
    push_long(m, r, 0x2FECu);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 002FEC clr.w -$7e1c(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FF0 clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 002FF4 move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 002FFA bsr.w $3706 */
    push_long(m, r, 0x2FFEu);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 002FFE lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003002 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 003006 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003008 move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00300C bsr.w $2e8c */
    push_long(m, r, 0x3010u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003010 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003014 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 003018 move.b d2, (a2)+ */
    value = r->d[2];
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00301A move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00301E bsr.w $2e8c */
    push_long(m, r, 0x3022u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003022 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_003024(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 003024 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003026 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 003028 andi.w #$7f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 00302C lea.l -$7eac(a5), a2 */
    r->a[2] = r->a[5] - 0x7EACu;
    /* 003030 move.b (a0), (a2, d0.w) */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2] + (int16_t)r->d[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003034 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003038 move.w #$381, (a2)+ */
    value = 0x381u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 00303C move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00303E bsr.w $2e8c */
    push_long(m, r, 0x3042u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003042 clr.w -$7e1c(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 003046 clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 00304A move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003050 bsr.w $3706 */
    push_long(m, r, 0x3054u);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 003054 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 003058 move.w #$486, (a2)+ */
    value = 0x486u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 00305C move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 00305E move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003062 bsr.w $2e8c */
    push_long(m, r, 0x3066u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003066 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 00306A move.w #$488, (a2)+ */
    value = 0x488u;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 00306E move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003070 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 003074 bsr.w $2e8c */
    push_long(m, r, 0x3078u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003078 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_00307A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 00307A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 00307C move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 00307E subi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 003082 asl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_ASL));
    /* 003084 add.b $2(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(alu(cc, r->d[0], rd8(m, r->a[0] + 0x2u), 8u, 0, 1));
    /* 003088 pea.l $9eae(a5, d0.w * 2) */
    push_long(m, r, r->a[5] - 0x6152u + ((int16_t)r->d[0] * 2));
    /* 00308E pea.l $9e8f(a5, d0.w) */
    push_long(m, r, r->a[5] - 0x6171u + (int16_t)r->d[0]);
    /* 003094 tst.w $9eae(a5, d0.w * 2) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] - 0x6152u + ((int16_t)r->d[0] * 2)), 16u);
    /* 00309A beq.b $30b8 */
    if ((*cc & ZERO))
        goto L_0030B8;
    /* 00309C move.b $9e8f(a5, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x6171u + (int16_t)r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0030A2 beq.b $30b8 */
    if ((*cc & ZERO))
        goto L_0030B8;
    /* 0030A4 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0030A8 move.w #$58f, (a2)+ */
    value = 0x58Fu;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0030AC move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030AE move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030B2 move.b d0, (a2)+ */
    value = r->d[0];
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030B4 bsr.w $2e8c */
    push_long(m, r, 0x30B8u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
L_0030B8:
    /* 0030B8 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0030BC move.w #$68d, (a2)+ */
    value = 0x68Du;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0030C0 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030C2 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030C6 move.b $3(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x3u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030CA move.b $4(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x4u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030CE bsr.w $2e8c */
    push_long(m, r, 0x30D2u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 0030D2 move.w #$ffff, -$7e1c(a5) */
    value = 0xFFFFu;
    wr16(m, r->a[5] - 0x7E1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0030D8 clr.w -$7e1a(a5) */
    value = 0u;
    wr16(m, r->a[5] - 0x7E1Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0030DC move.b $1(a0), -$7e19(a5) */
    value = rd8(m, r->a[0] + 0x1u);
    wr8(m, r->a[5] - 0x7E19u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0030E2 bsr.w $3706 */
    push_long(m, r, 0x30E6u);
    if (rom_003706(m, r, cc) < 0)
        return -1;
    /* 0030E6 lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0030EA move.w #$68e, (a2)+ */
    value = 0x68Eu;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0030EE move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030F0 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030F4 move.b $5(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x5u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030F8 move.b -$7e18(a5), (a2)+ */
    value = rd8(m, r->a[5] - 0x7E18u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0030FC bsr.w $2e8c */
    push_long(m, r, 0x3100u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 003100 movea.l (a7)+, a2 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = value;
    /* 003102 move.b $5(a0), (a2) */
    value = rd8(m, r->a[0] + 0x5u);
    wr8(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003106 movea.l (a7)+, a2 */
    value = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = value;
    /* 003108 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 00310A move.b $6(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0] + 0x6u));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 00310E ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 003110 bmi.b $311a */
    if ((*cc & NEGATIVE))
        goto L_00311A;
    /* 003112 bne.b $3116 */
    if (!(*cc & ZERO))
        goto L_003116;
    /* 003114 moveq #$1, d0 */
    r->d[0] = 0x1u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_003116:
    /* 003116 muls.w #$3c, d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(0x3Cu);
    *cc = logic_cc(*cc, r->d[0], 32u);
L_00311A:
    /* 00311A move.w d0, (a2) */
    value = r->d[0];
    wr16(m, r->a[2], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 00311C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_003134(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    (void)m;
    (void)cc;

    /* 003134 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0034A0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0034A0 movem.l d0-d1/a0-a2, -(a7) */
    push_movem(m, r, 0x0703u);
    /* 0034A4 move.w $18(a7), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x18u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0034A8 movea.l -$7eb4(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x7EB4u);
    /* 0034AC movea.l (a0, d0.w * 4), a0 */
    r->a[0] = rd32(m, r->a[0] + ((int16_t)r->d[0] * 4));
    /* 0034B0 adda.w #$1, a0 */
    r->a[0] += 0x1u;
    /* 0034B4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0034B6 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0034B8 subi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0034BC asl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_ASL));
    /* 0034BE add.b $2(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(alu(cc, r->d[0], rd8(m, r->a[0] + 0x2u), 8u, 0, 1));
    /* 0034C2 move.b $9e8f(a5, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x6171u + (int16_t)r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0034C8 beq.b $34f8 */
    if ((*cc & ZERO))
        goto L_0034F8;
    /* 0034CA cmp.b $5(a0), d0 */
    (void)alu(cc, r->d[0], rd8(m, r->a[0] + 0x5u), 8u, 1, 0);
    /* 0034CE bne.b $34f8 */
    if (!(*cc & ZERO))
        goto L_0034F8;
    /* 0034D0 lea.l $c00000.l, a1 */
    r->a[1] = 0xC00000u;
    /* 0034D6 move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0034DA lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x1u, 16u, SHIFT_LSR));
    /* 0034DC lea.l -$7e2c(a5), a2 */
    r->a[2] = r->a[5] - 0x7E2Cu;
    /* 0034E0 move.w #$58b, (a2)+ */
    value = 0x58Bu;
    wr16(m, r->a[2], value);
    r->a[2] += 2u;
    *cc = logic_cc(*cc, value, 16u);
    /* 0034E4 move.b (a0), (a2)+ */
    value = rd8(m, r->a[0]);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0034E6 move.b $2(a0), (a2)+ */
    value = rd8(m, r->a[0] + 0x2u);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0034EA move.b $1b(a7), (a2)+ */
    value = rd8(m, r->a[7] + 0x1Bu);
    wr8(m, r->a[2], value);
    r->a[2] += 1u;
    *cc = logic_cc(*cc, value, 8u);
    /* 0034EE bsr.w $2e8c */
    push_long(m, r, 0x34F2u);
    if (Ea_002E8C(m, r) < 0)
        return -1;
    /* 0034F2 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[1], 16u, 0, 1));
    /* 0034F4 move.w d1, $480(a1) */
    value = r->d[1];
    wr16(m, r->a[1] + 0x480u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0034F8:
    /* 0034F8 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    /* 0034FC rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_003706(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 003706 movem.l d0, -(a7) */
    push_movem(m, r, 0x0001u);
    /* 00370A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 00370C move.w -$7f2a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F2Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 003710 tst.w -$7e1c(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] - 0x7E1Cu), 16u);
    /* 003714 beq.b $3728 */
    if ((*cc & ZERO))
        goto L_003728;
    /* 003716 subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x20u, 16u, 1, 1));
    /* 00371A bge.b $373c */
    if (!signed_less(*cc))
        goto L_00373C;
    /* 00371C muls.w -$7e1a(a5), d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(rd16(m, r->a[5] - 0x7E1Au));
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003720 asr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x8u, 16u, SHIFT_ASR));
    /* 003722 add.w -$7e1a(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] - 0x7E1Au), 16u, 0, 1));
    /* 003726 bra.b $3740 */
    goto L_003740;
L_003728:
    /* 003728 subi.w #$20, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x20u, 16u, 1, 1));
    /* 00372C ble.b $373c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_00373C;
    /* 00372E muls.w -$7e1a(a5), d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(rd16(m, r->a[5] - 0x7E1Au));
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 003732 asr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x8u, 16u, SHIFT_ASR));
    /* 003734 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 003736 add.w -$7e1a(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] - 0x7E1Au), 16u, 0, 1));
    /* 00373A bra.b $3740 */
    goto L_003740;
L_00373C:
    /* 00373C move.w -$7e1a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7E1Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
L_003740:
    /* 003740 andi.b #$7f, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x7Fu);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 003744 move.b d0, -$7e18(a5) */
    value = r->d[0];
    wr8(m, r->a[5] - 0x7E18u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 003748 movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[7] += 4u;
    /* 00374C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BD516(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0BD516 sub.w $998(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x998u), 16u, 1, 1));
    /* 0BD51A asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x2u, 16u, SHIFT_ASR));
    /* 0BD51C cmp.w $99c(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x99Cu), 16u, 1, 0);
    /* 0BD520 bcc.b $bd542 */
    if (!(*cc & CARRY))
        goto L_0BD542;
    /* 0BD522 sub.w $99a(a5), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[5] + 0x99Au), 16u, 1, 1));
    /* 0BD526 asr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x1u, 16u, SHIFT_ASR));
    /* 0BD528 cmp.w $99e(a5), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[5] + 0x99Eu), 16u, 1, 0);
    /* 0BD52C bcc.b $bd542 */
    if (!(*cc & CARRY))
        goto L_0BD542;
    /* 0BD52E ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD530 movea.l $994(a5), a0 */
    r->a[0] = rd32(m, r->a[5] + 0x994u);
    /* 0BD534 adda.w (a0, d1.w * 2), a0 */
    r->a[0] += rd16(m, r->a[0] + ((int16_t)r->d[1] * 2));
    /* 0BD538 bftst (a0){0:1} */
    address = r->a[0];
    value = memory_field(m, address, (int32_t)r->d[0], 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BD53C sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BD53E ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BD540 rts */
    r->a[7] += 4u;
    return 0;
L_0BD542:
    /* 0BD542 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD544 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BD546(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BD546 movem.w d0-d1, -(a7) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], r->d[1]);
    r->a[7] -= 2u;
    wr16(m, r->a[7], r->d[0]);
    /* 0BD54A bsr.b $bd516 */
    push_long(m, r, 0xBD54Cu);
    if (rom_0BD516(m, r, cc) < 0)
        return -1;
    /* 0BD54C movem.w (a7)+, d0-d1 */
    r->d[0] = (int32_t)(int16_t)(rd16(m, r->a[7]));
    r->d[1] = (int32_t)(int16_t)(rd16(m, r->a[7] + 0x2u));
    r->a[7] += 4u;
    /* 0BD550 bne.b $bd59c */
    if (!(*cc & ZERO))
        goto L_0BD59C;
    /* 0BD552 tst.w $41b818.l */
    *cc = logic_cc(*cc, rd16(m, 0x41B818u), 16u);
    /* 0BD558 bmi.b $bd59a */
    if ((*cc & NEGATIVE))
        goto L_0BD59A;
    /* 0BD55A movem.l d2/a1, -(a7) */
    push_movem(m, r, 0x0204u);
    /* 0BD55E move.w $41b818.l, d2 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x41B818u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BD564 lea.l $41b81c.l, a1 */
    r->a[1] = 0x41B81Cu;
L_0BD56A:
    /* 0BD56A movea.l (a1)+, a0 */
    value = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->a[0] = value;
    /* 0BD56C cmp2.w $34(a0), d0 */
    *cc = range_cc(m, *cc, r->a[0] + 0x34u, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0BD572 bcs.b $bd57c */
    if ((*cc & CARRY))
        goto L_0BD57C;
    /* 0BD574 cmp2.w $3c(a0), d1 */
    *cc = range_cc(m, *cc, r->a[0] + 0x3Cu, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 0BD57A bcc.b $bd5a6 */
    if (!(*cc & CARRY))
        goto L_0BD5A6;
L_0BD57C:
    /* 0BD57C tst.l $24(a0) */
    *cc = logic_cc(*cc, rd32(m, r->a[0] + 0x24u), 32u);
    /* 0BD580 beq.b $bd592 */
    if ((*cc & ZERO))
        goto L_0BD592;
    /* 0BD582 cmp2.w $24(a0), d0 */
    *cc = range_cc(m, *cc, r->a[0] + 0x24u, (int32_t)(int16_t)(r->d[0]), 16u);
    /* 0BD588 bcs.b $bd592 */
    if ((*cc & CARRY))
        goto L_0BD592;
    /* 0BD58A cmp2.w $2c(a0), d1 */
    *cc = range_cc(m, *cc, r->a[0] + 0x2Cu, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 0BD590 bcc.b $bd59e */
    if (!(*cc & CARRY))
        goto L_0BD59E;
L_0BD592:
    /* 0BD592 dbra d2, $bd56a */
    if (!(0)) {
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
        if ((uint16_t)r->d[2] != 0xFFFFu)
            goto L_0BD56A;
    }
    /* 0BD596 movem.l (a7)+, d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
L_0BD59A:
    /* 0BD59A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_0BD59C:
    /* 0BD59C rts */
    r->a[7] += 4u;
    return 0;
L_0BD59E:
    /* 0BD59E movem.l (a7)+, d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0BD5A2 moveq #$2, d0 */
    r->d[0] = 0x2u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD5A4 rts */
    r->a[7] += 4u;
    return 0;
L_0BD5A6:
    /* 0BD5A6 movem.l (a7)+, d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0BD5AA moveq #$1, d0 */
    r->d[0] = 0x1u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BD5AC rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BDE8C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0BDE8C sub.w $9a6(a5), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[5] + 0x9A6u), 16u, 1, 1));
    /* 0BDE90 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x3u, 16u, SHIFT_ASR));
    /* 0BDE92 cmp.w $9aa(a5), d1 */
    (void)alu(cc, r->d[1], rd16(m, r->a[5] + 0x9AAu), 16u, 1, 0);
    /* 0BDE96 bcc.b $bdeb4 */
    if (!(*cc & CARRY))
        goto L_0BDEB4;
    /* 0BDE98 sub.w $9a4(a5), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[5] + 0x9A4u), 16u, 1, 1));
    /* 0BDE9C asr.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_ASR));
    /* 0BDE9E cmp.w $9a8(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x9A8u), 16u, 1, 0);
    /* 0BDEA2 bcc.b $bdeb4 */
    if (!(*cc & CARRY))
        goto L_0BDEB4;
    /* 0BDEA4 ext.l d0 */
    r->d[0] = (int32_t)(int16_t)(r->d[0]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BDEA6 lsl.l #$2, d0 */
    r->d[0] = shift(cc, r->d[0], 0x2u, 32u, SHIFT_LSL);
    /* 0BDEA8 movea.l ([$9a0, a5], d1.w * 4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[5] + 0x9A0u) + ((int16_t)r->d[1] * 4));
    /* 0BDEAE bfextu (a0){0:4}, d0 */
    address = r->a[0];
    value = memory_field(m, address, (int32_t)r->d[0], 4u);
    *cc = logic_cc(*cc, value << (32u - (4u)), 32u);
    r->d[0] = value;
    /* 0BDEB2 rts */
    r->a[7] += 4u;
    return 0;
L_0BDEB4:
    /* 0BDEB4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BDEB6 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFA38(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BFA38 move.w $a0(a4), $ca(a4) */
    value = rd16(m, r->a[4] + 0xA0u);
    wr16(m, r->a[4] + 0xCAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA3E move.w $a4(a4), $cc(a4) */
    value = rd16(m, r->a[4] + 0xA4u);
    wr16(m, r->a[4] + 0xCCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA44 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFA46(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BFA46 movem.l d0-d2/a0, -(a7) */
    push_movem(m, r, 0x0107u);
    /* 0BFA4A movea.l $14(a7), a0 */
    r->a[0] = rd32(m, r->a[7] + 0x14u);
    /* 0BFA4E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFA50 moveq #$0, d1 */
    r->d[1] = 0x0u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0BFA52 move.w $18(a7), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7] + 0x18u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BFA56 bmi.b $bfa72 */
    if ((*cc & NEGATIVE))
        goto L_0BFA72;
    /* 0BFA58 cmpi.w #$3, d2 */
    (void)alu(cc, r->d[2], 0x3u, 16u, 1, 0);
    /* 0BFA5C bhi.b $bfa68 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0BFA68;
    /* 0BFA5E tst.w $1a(a7) */
    *cc = logic_cc(*cc, rd16(m, r->a[7] + 0x1Au), 16u);
    /* 0BFA62 beq.b $bfa68 */
    if ((*cc & ZERO))
        goto L_0BFA68;
    /* 0BFA64 eori.w #$1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0BFA68:
    /* 0BFA68 move.w $a(a0, d2.w), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + ((int16_t)r->d[2] * 2) + 0xAu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BFA6C bfexts d1{16:8}, d0 */
    value = rotate_left(r->d[1], 16u, 32u) >> (32u - (8u));
    *cc = logic_cc(*cc, value << (32u - (8u)), 32u);
    r->d[0] = sign_extend(value, 8u);
    /* 0BFA70 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
L_0BFA72:
    /* 0BFA72 tst.w $1a(a7) */
    *cc = logic_cc(*cc, rd16(m, r->a[7] + 0x1Au), 16u);
    /* 0BFA76 beq.b $bfa88 */
    if ((*cc & ZERO))
        goto L_0BFA88;
    /* 0BFA78 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0BFA7A move.w ([a0], $2), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, rd32(m, r->a[0]) + 0x2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BFA80 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 0, 1));
    /* 0BFA82 lsl.w #$4, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x4u, 16u, SHIFT_LSL));
    /* 0BFA84 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x1u, 16u, 1, 1));
    /* 0BFA86 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
L_0BFA88:
    /* 0BFA88 move.w d0, $14(a7) */
    value = r->d[0];
    wr16(m, r->a[7] + 0x14u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA8C move.w d1, $16(a7) */
    value = r->d[1];
    wr16(m, r->a[7] + 0x16u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFA90 movem.l (a7)+, d0-d2/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0BFA94 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFA96(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0BFA96 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0BFA9A beq.w $bfb1e */
    if ((*cc & ZERO))
        goto L_0BFB1E;
    /* 0BFA9E move.l $9c(a4), d3 */
    r->d[3] = rd32(m, r->a[4] + 0x9Cu);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0BFAA2 move.w $6a(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BFAA6 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAA8 move.w #$0, -(a7) */
    value = 0x0u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAAC move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFAAE jsr $bfa46.l */
    push_long(m, r, 0xBFAB4u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFAB4 move.w (a7)+, $d2(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAB8 move.w (a7)+, $d4(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFABC addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFABE move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAC0 move.w #$1, -(a7) */
    value = 0x1u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAC4 move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFAC6 jsr $bfa46.l */
    push_long(m, r, 0xBFACCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFACC move.w (a7)+, $d6(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD6u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAD0 move.w (a7)+, $d8(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xD8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAD4 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFAD6 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAD8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFADC move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFADE jsr $bfa46.l */
    push_long(m, r, 0xBFAE4u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFAE4 move.w (a7)+, $da(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xDAu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAE8 move.w (a7)+, $dc(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xDCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAEC addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFAEE move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAF0 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFAF4 move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFAF6 jsr $bfa46.l */
    push_long(m, r, 0xBFAFCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFAFC move.w (a7)+, $de(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xDEu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB00 move.w (a7)+, $e0(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xE0u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB04 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFB06 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB08 move.w #$4, -(a7) */
    value = 0x4u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB0C move.l d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFB0E jsr $bfa46.l */
    push_long(m, r, 0xBFB14u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFB14 move.w (a7)+, $e2(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xE2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB18 move.w (a7)+, $e4(a4) */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    wr16(m, r->a[4] + 0xE4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB1C addq.w #$4, a7 */
    r->a[7] += 0x4u;
L_0BFB1E:
    /* 0BFB1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFB20(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0BFB20 movem.l d0/a0/a3, -(a7) */
    push_movem(m, r, 0x0901u);
    /* 0BFB24 tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0BFB28 ble.w $bfc4e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0BFC4E;
    /* 0BFB2C lea.l ([$72, a4], $4), a3 */
    r->a[3] = rd32(m, r->a[4] + 0x72u) + 0x4u;
    /* 0BFB34 tst.w $7a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x7Au), 16u);
    /* 0BFB38 beq.b $bfb46 */
    if ((*cc & ZERO))
        goto L_0BFB46;
    /* 0BFB3A bftst ([$9c, a4], $20){11:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)11u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BFB44 bne.b $bfb7a */
    if (!(*cc & ZERO))
        goto L_0BFB7A;
L_0BFB46:
    /* 0BFB46 lea.l $a(a3), a3 */
    r->a[3] = r->a[3] + 0xAu;
    /* 0BFB4A tst.w (a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3]), 16u);
    /* 0BFB4C bmi.w $bfc4e */
    if ((*cc & NEGATIVE))
        goto L_0BFC4E;
    /* 0BFB50 jsr ([a3]) */
    address = rd32(m, r->a[3]);
    push_long(m, r, 0xBFB54u);
    switch (address) {
    case 0x0BFED0u:
        if (rom_0BFED0(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFEE0u:
        if (rom_0BFEE0(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFEF8u:
        if (rom_0BFEF8(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF10u:
        if (rom_0BFF10(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF1Au:
        if (rom_0BFF1A(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF30u:
        if (rom_0BFF30(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF4Eu:
        if (rom_0BFF4E(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF6Cu:
        if (rom_0BFF6C(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF74u:
        if (rom_0BFF74(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF7Eu:
        if (rom_0BFF7E(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFF86u:
        if (rom_0BFF86(m, r, cc) < 0)
            return -1;
        break;
    case 0x0BFFEEu:
        if (rom_0BFFEE(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0012u:
        if (rom_0C0012(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0036u:
        if (rom_0C0036(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C005Au:
        if (rom_0C005A(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0068u:
        if (rom_0C0068(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0074u:
        if (rom_0C0074(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C0080u:
        if (rom_0C0080(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C008Eu:
        if (rom_0C008E(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C1BDCu:
        if (rom_0C1BDC(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2734u:
        if (rom_0C2734(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C273Cu:
        if (rom_0C273C(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2922u:
        if (rom_0C2922(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C292Cu:
        if (rom_0C292C(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C2948u:
        if (rom_0C2948(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C29D2u:
        if (rom_0C29D2(m, r, cc) < 0)
            return -1;
        break;
    case 0x0C29D8u:
        if (rom_0C29D8(m, r, cc) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    /* 0BFB54 beq.b $bfb46 */
    if ((*cc & ZERO))
        goto L_0BFB46;
    /* 0BFB56 move.l $4(a3), $76(a4) */
    value = rd32(m, r->a[3] + 0x4u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFB5C move.w #$ffff, $7a(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB62 move.w $8(a3), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x8u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFB66 andi.w #$2, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x2u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFB6A bne.b $bfb7a */
    if (!(*cc & ZERO))
        goto L_0BFB7A;
    /* 0BFB6C bftst ([$9c, a4], $20){11:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)11u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BFB76 beq.w $bfc4e */
    if ((*cc & ZERO))
        goto L_0BFC4E;
L_0BFB7A:
    /* 0BFB7A move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB80 move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFB86 tst.w $7c(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x7Cu), 16u);
    /* 0BFB8A beq.b $bfb92 */
    if ((*cc & ZERO))
        goto L_0BFB92;
    /* 0BFB8C eori.w #$1, $6a(a4) */
    value = rd16(m, r->a[4] + 0x6Au) ^ 0x1u;
    wr16(m, r->a[4] + 0x6Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0BFB92:
    /* 0BFB92 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB96 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFB9C movea.l $76(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x76u);
    /* 0BFBA0 move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBA4 move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBAA clr.w $82(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBAE movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0BFBB4 move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBBA clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBBE clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBC2 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBC6 move.w $b2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xB2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BFBCA lsl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x2u, 16u, SHIFT_LSL));
    /* 0BFBCC movea.l (a0, d1.w), a0 */
    r->a[0] = rd32(m, r->a[0] + (int16_t)r->d[1]);
    /* 0BFBD0 move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFBD4 bftst $20(a0){10:1} */
    address = r->a[0] + 0x20u;
    value = memory_field(m, address, (int32_t)10u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0BFBDA sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BFBDC andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFBE0 or.w d0, $7c(a4) */
    value = rd16(m, r->a[4] + 0x7Cu) | r->d[0];
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBE4 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFBEA move.w ([$9c, a4], $8), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x8u));
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0BFBF2 cmpi.w #$3, d4 */
    (void)alu(cc, r->d[4], 0x3u, 16u, 1, 0);
    /* 0BFBF6 bhi.b $bfc02 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0BFC02;
    /* 0BFBF8 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0BFBFC beq.b $bfc02 */
    if ((*cc & ZERO))
        goto L_0BFC02;
    /* 0BFBFE eori.w #$1, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[4], 16u);
L_0BFC02:
    /* 0BFC02 move.w $a8(a4), -(a7) */
    value = rd16(m, r->a[4] + 0xA8u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC06 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC08 move.l $aa(a4), -(a7) */
    value = rd32(m, r->a[4] + 0xAAu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFC0C jsr $bfa46.l */
    push_long(m, r, 0xBFC12u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFC12 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFC14 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0BFC16 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFC18 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC1C move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0BFC1E move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0BFC22 jsr $bfa46.l */
    push_long(m, r, 0xBFC28u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0BFC28 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0BFC2A move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0BFC2C addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0BFC2E sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 1, 1));
    /* 0BFC30 sub.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 1, 1));
    /* 0BFC32 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0BFC36 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0BFC3A bsr.w $bfa96 */
    push_long(m, r, 0xBFC3Eu);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0BFC3E bsr.w $c019e */
    push_long(m, r, 0xBFC42u);
    if (Ea_0C019E(m, r) < 0)
        return -1;
    /* 0BFC42 bsr.w $c04a2 */
    push_long(m, r, 0xBFC46u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0BFC46 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFC48 movem.l (a7)+, d0/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0BFC4C rts */
    r->a[7] += 4u;
    return 0;
L_0BFC4E:
    /* 0BFC4E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFC50 movem.l (a7)+, d0/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0BFC54 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFED0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFED0 tst.w $846(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x846u), 16u);
    /* 0BFED4 beq.b $bfedc */
    if ((*cc & ZERO))
        goto L_0BFEDC;
    /* 0BFED6 jmp $c2a0c.l */
    goto L_0C2A0C;
L_0BFEDC:
    /* 0BFEDC moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFEDE rts */
    r->a[7] += 4u;
    return 0;
L_0C2A0C:
    /* 0C2A0C tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A10 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C2A12 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A14 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFEE0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFEE0 cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFEE6 bne.w $bff46 */
    if (!(*cc & ZERO))
        goto L_0BFF46;
    /* 0BFEEA move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFEEE cmp.l $18(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x18u), 32u, 1, 0);
    /* 0BFEF2 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BFEF4 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFEF6 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF46:
    /* 0BFF46 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF48 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFEF8(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFEF8 cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFEFE bne.w $bff46 */
    if (!(*cc & ZERO))
        goto L_0BFF46;
    /* 0BFF02 move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF06 cmp.l $e(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0xEu), 32u, 1, 0);
    /* 0BFF0A seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0BFF0C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0BFF0E rts */
    r->a[7] += 4u;
    return 0;
L_0BFF46:
    /* 0BFF46 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF48 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF10(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF10 jsr $c2904.l */
    push_long(m, r, 0xBFF16u);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0BFF16 beq.w $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF1A cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0BFF20 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF22 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF28 bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF2A jmp $c2a16.l */
    goto L_0C2A16;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF1A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF1A cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0BFF20 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF22 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF28 bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF2A jmp $c2a16.l */
    goto L_0C2A16;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF30(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF30 tst.w $b2(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB2u), 16u);
    /* 0BFF34 bne.b $bff46 */
    if (!(*cc & ZERO))
        goto L_0BFF46;
    /* 0BFF36 move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF3A cmp.l $18(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x18u), 32u, 1, 0);
    /* 0BFF3E beq.b $bff4a */
    if ((*cc & ZERO))
        goto L_0BFF4A;
    /* 0BFF40 cmp.l $2c(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x2Cu), 32u, 1, 0);
    /* 0BFF44 beq.b $bff4a */
    if ((*cc & ZERO))
        goto L_0BFF4A;
L_0BFF46:
    /* 0BFF46 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF48 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF4A:
    /* 0BFF4A moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF4C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF4E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF4E tst.w $b2(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB2u), 16u);
    /* 0BFF52 bne.b $bff64 */
    if (!(*cc & ZERO))
        goto L_0BFF64;
    /* 0BFF54 move.l $76(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x76u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF58 cmp.l $e(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0xEu), 32u, 1, 0);
    /* 0BFF5C beq.b $bff68 */
    if ((*cc & ZERO))
        goto L_0BFF68;
    /* 0BFF5E cmp.l $18(a3), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[3] + 0x18u), 32u, 1, 0);
    /* 0BFF62 beq.b $bff68 */
    if ((*cc & ZERO))
        goto L_0BFF68;
L_0BFF64:
    /* 0BFF64 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF66 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF68:
    /* 0BFF68 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF6A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF6C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF6C cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFF72 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF74 jsr $c2904.l */
    push_long(m, r, 0xBFF7Au);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0BFF7A beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF7C bra.b $bff86 */
    goto L_0BFF86;
L_0BFF86:
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF74(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF74 jsr $c2904.l */
    push_long(m, r, 0xBFF7Au);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0BFF7A beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF7C bra.b $bff86 */
    goto L_0BFF86;
L_0BFF86:
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF7E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF7E cmpi.w #$2, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x2u, 16u, 1, 0);
    /* 0BFF84 bne.b $bff9a */
    if (!(*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFF86(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFF86 cmpi.w #$b, $108(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x108u), 0xBu, 16u, 1, 0);
    /* 0BFF8C bge.b $bff9a */
    if (!signed_less(*cc))
        goto L_0BFF9A;
    /* 0BFF8E jsr $c2a0c.l */
    push_long(m, r, 0xBFF94u);
    if (rom_0C2A0C(m, r, cc) < 0)
        return -1;
    /* 0BFF94 beq.b $bff9a */
    if ((*cc & ZERO))
        goto L_0BFF9A;
    /* 0BFF96 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF98 rts */
    r->a[7] += 4u;
    return 0;
L_0BFF9A:
    /* 0BFF9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0BFF9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0BFFEE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0BFFEE cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0BFFF4 bne.b $c000e */
    if (!(*cc & ZERO))
        goto L_0C000E;
    /* 0BFFF6 tst.w $b4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB4u), 16u);
    /* 0BFFFA ble.b $c000e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C000E;
    /* 0BFFFC jsr $c2904.l */
    push_long(m, r, 0xC0002u);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0C0002 beq.b $c000e */
    if ((*cc & ZERO))
        goto L_0C000E;
    /* 0C0004 jmp $c2a16.l */
    goto L_0C2A16;
L_0C000E:
    /* 0C000E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0010 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0012(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0012 cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0C0018 bne.b $c0032 */
    if (!(*cc & ZERO))
        goto L_0C0032;
    /* 0C001A tst.w $b4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB4u), 16u);
    /* 0C001E ble.b $c0032 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0032;
    /* 0C0020 jsr $c290e.l */
    push_long(m, r, 0xC0026u);
    if (rom_0C290E(m, r, cc) < 0)
        return -1;
    /* 0C0026 beq.b $c0032 */
    if ((*cc & ZERO))
        goto L_0C0032;
    /* 0C0028 jmp $c2a16.l */
    goto L_0C2A16;
L_0C0032:
    /* 0C0032 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0034 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0036(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0036 cmpi.w #$1, $b2(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0xB2u), 0x1u, 16u, 1, 0);
    /* 0C003C bne.b $c0056 */
    if (!(*cc & ZERO))
        goto L_0C0056;
    /* 0C003E tst.w $b4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB4u), 16u);
    /* 0C0042 ble.b $c0056 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0056;
    /* 0C0044 jsr $c2922.l */
    push_long(m, r, 0xC004Au);
    if (rom_0C2922(m, r, cc) < 0)
        return -1;
    /* 0C004A beq.b $c0056 */
    if ((*cc & ZERO))
        goto L_0C0056;
    /* 0C004C jmp $c2a16.l */
    goto L_0C2A16;
L_0C0056:
    /* 0C0056 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0058 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A16:
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C005A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C005A jmp $c2a20.l */
    goto L_0C2A20;
L_0C2A20:
    /* 0C2A20 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A24 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A26 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A28 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0068(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C0068 tst.w $106(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x106u), 16u);
    /* 0C006C bgt.w $c2a68 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C2A68;
    /* 0C0070 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0072 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C2A68:
    /* 0C2A68 move.l $38(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x38u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A6C beq.w $c28e8 */
    if ((*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A70 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A72 beq.w $c2a9e */
    if ((*cc & ZERO))
        goto L_0C2A9E;
    /* 0C2A76 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A78 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A7A bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C2A7E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2A80 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A84 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2A86:
    /* 0C2A86 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A8A btst.b #$5, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x5u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2A90 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A94 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A96 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A98 ble.b $c2a86 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2A86;
    /* 0C2A9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A9E:
    /* 0C2A9E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2AA0 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AA4 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2AA6:
    /* 0C2AA6 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AAA btst.b #$4, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x4u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2AB0 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2AB4 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2AB6 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2AB8 ble.b $c2aa6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2AA6;
    /* 0C2ABA moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2ABC rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0074(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C0074 tst.w $106(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x106u), 16u);
    /* 0C0078 bgt.w $c2a48 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C2A48;
    /* 0C007C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C007E rts */
    r->a[7] += 4u;
    return 0;
L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C2A48:
    /* 0C2A48 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C2A4C beq.b $c2a68 */
    if ((*cc & ZERO))
        goto L_0C2A68;
    /* 0C2A4E bftst ([$9c, a4], $20){9:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)9u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C2A58 beq.b $c2a68 */
    if ((*cc & ZERO))
        goto L_0C2A68;
    /* 0C2A5A bftst ([$9c, a4], $20){12:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)12u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C2A64 bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
L_0C2A68:
    /* 0C2A68 move.l $38(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x38u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A6C beq.w $c28e8 */
    if ((*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A70 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A72 beq.w $c2a9e */
    if ((*cc & ZERO))
        goto L_0C2A9E;
    /* 0C2A76 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A78 tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A7A bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C2A7E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2A80 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A84 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2A86:
    /* 0C2A86 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A8A btst.b #$5, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x5u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2A90 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A94 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A96 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A98 ble.b $c2a86 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2A86;
    /* 0C2A9A moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A9C rts */
    r->a[7] += 4u;
    return 0;
L_0C2A9E:
    /* 0C2A9E moveq #$fc, d1 */
    r->d[1] = 0xFFFFFFFCu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2AA0 move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AA4 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C2AA6:
    /* 0C2AA6 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2AAA btst.b #$4, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((0x4u) & 7u))) == 0u ? ZERO : 0u);
    /* 0C2AB0 bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2AB4 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2AB6 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2AB8 ble.b $c2aa6 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2AA6;
    /* 0C2ABA moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2ABC rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0080(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0080 tst.w $3a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x3Au), 16u);
    /* 0C0084 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C0086 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0088 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C008E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C008E tst.w $32(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x32u), 16u);
    /* 0C0092 bpl.b $c009e */
    if (!(*cc & NEGATIVE))
        goto L_0C009E;
    /* 0C0094 tst.w $3a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x3Au), 16u);
    /* 0C0098 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C009A ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C009C rts */
    r->a[7] += 4u;
    return 0;
L_0C009E:
    /* 0C009E moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C00A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0196(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0196 tst.w $7e(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x7Eu), 16u);
    /* 0C019A bne.w $c03ca */
    if (!(*cc & ZERO))
        goto L_0C03CA;
    return Ea_0C019E(m, r);
L_0C03CA:
    /* 0C03CA rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C03CC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C03CC bfextu ([$9c, a4], $20){14:2}, d0 */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)14u, 2u);
    *cc = logic_cc(*cc, value << (32u - (2u)), 32u);
    r->d[0] = value;
    /* 0C03D6 jmp ([$c03e0, pc, d0.w * 4]) */
    address = rd32(m, 0xC03E0u + ((int16_t)r->d[0] * 4));
    switch (address) {
    case 0x0C03F0u:
        return rom_0C03F0(m, r, cc);
    case 0x0C03F6u:
        return rom_0C03F6(m, r, cc);
    case 0x0C0426u:
        return rom_0C0426(m, r, cc);
    case 0x0C0488u:
        return rom_0C0488(m, r, cc);
    default:
        return -1;
    }
}

static int rom_0C03F0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C03F0 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C03F4 beq.b $c0416 */
    if ((*cc & ZERO))
        goto L_0C0416;
    /* 0C03F6 move.w ([$9c, a4], $22), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x22u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C03FE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0402 beq.b $c0406 */
    if ((*cc & ZERO))
        goto L_0C0406;
    /* 0C0404 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
L_0C0406:
    /* 0C0406 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C040A move.w ([$9c, a4], $26), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x26u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0412 add.w d0, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[0], 16u, 0, 1));
L_0C0416:
    /* 0C0416 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C041A bmi.b $c0424 */
    if ((*cc & NEGATIVE))
        goto L_0C0424;
    /* 0C041C clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0420 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C0424:
    /* 0C0424 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C03F6(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C03F6 move.w ([$9c, a4], $22), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x22u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C03FE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0402 beq.b $c0406 */
    if ((*cc & ZERO))
        goto L_0C0406;
    /* 0C0404 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
L_0C0406:
    /* 0C0406 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C040A move.w ([$9c, a4], $26), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x26u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0412 add.w d0, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[0], 16u, 0, 1));
    /* 0C0416 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C041A bmi.b $c0424 */
    if ((*cc & NEGATIVE))
        goto L_0C0424;
    /* 0C041C clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0420 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C0424:
    /* 0C0424 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0426(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C0426 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C042A beq.b $c0488 */
    if ((*cc & ZERO))
        goto L_0C0488;
    /* 0C042C tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C0430 bmi.b $c0488 */
    if ((*cc & NEGATIVE))
        goto L_0C0488;
    /* 0C0432 clr.w $a2(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0xA2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0436 clr.w $a6(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0xA6u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C043A move.l ([$9c, a4], $22), $c2(a4) */
    value = rd32(m, rd32(m, r->a[4] + 0x9Cu) + 0x22u);
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0444 move.l ([$9c, a4], $26), $c6(a4) */
    value = rd32(m, rd32(m, r->a[4] + 0x9Cu) + 0x26u);
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C044E tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0452 beq.b $c0458 */
    if ((*cc & ZERO))
        goto L_0C0458;
    /* 0C0454 neg.l $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, 0u, rd32(m, r->a[4] + 0xC2u), 32u, 1, 1));
L_0C0458:
    /* 0C0458 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0460 andi.l #$400, d0 */
    r->d[0] = r->d[0] & 0x400u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0466 beq.b $c0488 */
    if ((*cc & ZERO))
        goto L_0C0488;
    /* 0C0468 move.l $48(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x48u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C046C move.l $4a(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x4Au);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C0470 clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C0472 clr.w d1 */
    r->d[1] = set_word(r->d[1], 0u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C0474 add.l d0, $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, rd32(m, r->a[4] + 0xC2u), r->d[0], 32u, 0, 1));
    /* 0C0478 add.l d1, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), r->d[1], 32u, 0, 1));
    /* 0C047C clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0480 clr.w $48(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0484 clr.w $4a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C0488:
    /* 0C0488 addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0490 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0494 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C0498 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C049C add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
    /* 0C04A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C0488(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C0488 addi.l #$2000, $c6(a4) */
    wr32(m, r->a[4] + 0xC6u, alu(cc, rd32(m, r->a[4] + 0xC6u), 0x2000u, 32u, 0, 1));
    /* 0C0490 move.l $c2(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC2u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C0494 add.l d0, $a0(a4) */
    wr32(m, r->a[4] + 0xA0u, alu(cc, rd32(m, r->a[4] + 0xA0u), r->d[0], 32u, 0, 1));
    /* 0C0498 move.l $c6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xC6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C049C add.l d0, $a4(a4) */
    wr32(m, r->a[4] + 0xA4u, alu(cc, rd32(m, r->a[4] + 0xA4u), r->d[0], 32u, 0, 1));
    /* 0C04A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C04A2(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C04A2 tst.w ([$72, a4], $c) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x72u) + 0xCu), 16u);
    /* 0C04AA beq.b $c04f0 */
    if ((*cc & ZERO))
        goto L_0C04F0;
    /* 0C04AC lea.l ([$9c, a4], $1c), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x9Cu) + 0x1Cu;
    /* 0C04B4 move.b (a0)+, d0 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[0], 8u);
    /* 0C04B6 move.b (a0)+, d1 */
    value = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(value);
    *cc = logic_cc(*cc, r->d[1], 8u);
    /* 0C04B8 move.w (a0)+, d2 */
    value = rd16(m, r->a[0]);
    r->a[0] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C04BA ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C04BC ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C04BE ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C04C0 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
    /* 0C04C2 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x1u, 16u, SHIFT_ASR));
    /* 0C04C4 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C04C8 beq.b $c04de */
    if ((*cc & ZERO))
        goto L_0C04DE;
    /* 0C04CA movea.l ([$9c, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x9Cu));
    /* 0C04D0 move.w $2(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C04D4 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 0C04D6 lsl.w #$4, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x4u, 16u, SHIFT_LSL));
    /* 0C04D8 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C04DA neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C04DC add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C04DE:
    /* 0C04DE move.w d0, $8e(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x8Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04E2 move.w d2, $90(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x90u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04E6 move.w d0, $92(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x92u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04EA move.w d2, $94(a4) */
    value = r->d[2];
    wr16(m, r->a[4] + 0x94u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C04EE rts */
    r->a[7] += 4u;
    return 0;
L_0C04F0:
    /* 0C04F0 move.w ([$9c, a4], $8), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x8u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C04F8 cmpi.w #$3, d3 */
    (void)alu(cc, r->d[3], 0x3u, 16u, 1, 0);
    /* 0C04FC bhi.b $c0508 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0C0508;
    /* 0C04FE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C0502 beq.b $c0508 */
    if ((*cc & ZERO))
        goto L_0C0508;
    /* 0C0504 eori.w #$1, d3 */
    r->d[3] = set_word(r->d[3], r->d[3] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C0508:
    /* 0C0508 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C050C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C050E move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0512 jsr $bfa46.l */
    push_long(m, r, 0xC0518u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C0518 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C051A move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C051C addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C051E move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0522 cmp.w $ee(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C0526 ble.b $c052c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C052C;
    /* 0C0528 move.w $ee(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C052C:
    /* 0C052C cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C052E bge.b $c0532 */
    if (!signed_less(*cc))
        goto L_0C0532;
    /* 0C0530 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0532:
    /* 0C0532 move.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0536 cmp.w $f0(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C053A bge.b $c0540 */
    if (!signed_less(*cc))
        goto L_0C0540;
    /* 0C053C move.w $f0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C0540:
    /* 0C0540 cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C0542 ble.b $c0546 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0546;
    /* 0C0544 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0546:
    /* 0C0546 move.w d0, $8e(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x8Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C054A move.w d1, $90(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0x90u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C054E cmpi.w #$3, d4 */
    (void)alu(cc, r->d[4], 0x3u, 16u, 1, 0);
    /* 0C0552 bhi.w $c0598 */
    if (!(*cc & (CARRY | ZERO)))
        goto L_0C0598;
    /* 0C0556 eori.w #$1, d4 */
    r->d[4] = set_word(r->d[4], r->d[4] ^ 0x1u);
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C055A move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C055E move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C0560 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C0564 jsr $bfa46.l */
    push_long(m, r, 0xC056Au);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C056A move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C056C move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C056E addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C0570 move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0574 cmp.w $ee(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xEEu), 16u, 1, 0);
    /* 0C0578 ble.b $c057e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C057E;
    /* 0C057A move.w $ee(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xEEu));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C057E:
    /* 0C057E cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C0580 bge.b $c0584 */
    if (!signed_less(*cc))
        goto L_0C0584;
    /* 0C0582 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0584:
    /* 0C0584 move.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE8u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C0588 cmp.w $f0(a4), d2 */
    (void)alu(cc, r->d[2], rd16(m, r->a[4] + 0xF0u), 16u, 1, 0);
    /* 0C058C bge.b $c0592 */
    if (!signed_less(*cc))
        goto L_0C0592;
    /* 0C058E move.w $f0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xF0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C0592:
    /* 0C0592 cmp.w d2, d0 */
    (void)alu(cc, r->d[0], r->d[2], 16u, 1, 0);
    /* 0C0594 ble.b $c0598 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C0598;
    /* 0C0596 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
L_0C0598:
    /* 0C0598 move.w d0, $92(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x92u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C059C move.w d1, $94(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0x94u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C05A0 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1A1E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C1A1E move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1A22 ble.b $c1a4c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C1A4C;
    /* 0C1A24 movea.l d0, a0 */
    r->a[0] = r->d[0];
    /* 0C1A26 tst.w $4(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x4u), 16u);
    /* 0C1A2A beq.b $c1a48 */
    if ((*cc & ZERO))
        goto L_0C1A48;
    /* 0C1A2C move.w $18(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x18u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A30 or.w $1a(a0), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | rd16(m, r->a[0] + 0x1Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A34 beq.b $c1a48 */
    if ((*cc & ZERO))
        goto L_0C1A48;
    /* 0C1A36 move.w $18(a0), $48(a4) */
    value = rd16(m, r->a[0] + 0x18u);
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A3C move.w $1a(a0), $4a(a4) */
    value = rd16(m, r->a[0] + 0x1Au);
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A42 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1A46 bpl.b $c1a54 */
    if (!(*cc & NEGATIVE))
        goto L_0C1A54;
L_0C1A48:
    /* 0C1A48 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C1A4C:
    /* 0C1A4C clr.w $48(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1A50 clr.w $4a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1A54:
    /* 0C1A54 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1A8C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C1A8C move.w $48(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x48u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1A90 move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1A94 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C1A98 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0C1A9C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1BDC(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C1BDC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C1BE0 bmi.b $c1c4c */
    if ((*cc & NEGATIVE))
        goto L_0C1C4C;
    /* 0C1BE2 move.w $f4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1BE6 add.w $a4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C1BEA subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C1BEC cmp.w $66(a4), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[4] + 0x66u), 16u, 1, 0);
    /* 0C1BF0 bne.w $c1c4c */
    if (!(*cc & ZERO))
        goto L_0C1C4C;
    /* 0C1BF4 jsr $c2904.l */
    push_long(m, r, 0xC1BFAu);
    if (rom_0C2904(m, r, cc) < 0)
        return -1;
    /* 0C1BFA beq.b $c1c4c */
    if ((*cc & ZERO))
        goto L_0C1C4C;
    /* 0C1BFC move.w $41d920.l, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x41D920u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1C02 bmi.b $c1c4c */
    if ((*cc & NEGATIVE))
        goto L_0C1C4C;
    /* 0C1C04 lea.l $41d924.l, a1 */
    r->a[1] = 0x41D924u;
    /* 0C1C0A move.w $a4(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1C0E add.w $dc(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xDCu), 16u, 0, 1));
L_0C1C12:
    /* 0C1C12 movea.l (a1)+, a0 */
    value = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->a[0] = value;
    /* 0C1C14 tst.b (a0) */
    *cc = logic_cc(*cc, rd8(m, r->a[0]), 8u);
    /* 0C1C16 bpl.b $c1c48 */
    if (!(*cc & NEGATIVE))
        goto L_0C1C48;
    /* 0C1C18 move.w ([$12, a0], $fffa), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, rd32(m, r->a[0] + 0x12u) - 0x6u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1C20 add.w $c(a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0] + 0xCu), 16u, 0, 1));
    /* 0C1C24 sub.w d2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[2], 16u, 1, 1));
    /* 0C1C26 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C1C28 bne.w $c1c48 */
    if (!(*cc & ZERO))
        goto L_0C1C48;
    /* 0C1C2C move.w $a0(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1C30 add.w $e2(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xE2u), 16u, 0, 1));
    /* 0C1C34 sub.w ([$12, a0], $fff4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, rd32(m, r->a[0] + 0x12u) - 0xCu), 16u, 1, 1));
    /* 0C1C3C sub.w $a(a0), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[0] + 0xAu), 16u, 1, 1));
    /* 0C1C40 cmp2.w $c1bd6(pc), d1 */
    *cc = range_cc(m, *cc, 0xC1BD8u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 0C1C46 bcc.b $c1c50 */
    if (!(*cc & CARRY))
        goto L_0C1C50;
L_0C1C48:
    /* 0C1C48 dbra d0, $c1c12 */
    if (!(0)) {
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] != 0xFFFFu)
            goto L_0C1C12;
    }
L_0C1C4C:
    /* 0C1C4C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1C4E rts */
    r->a[7] += 4u;
    return 0;
L_0C1C50:
    /* 0C1C50 andi.b #$3, (a0) */
    value = rd8(m, r->a[0]) & 0x3u;
    wr8(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C1C54 cmpi.w #$2, $8(a0) */
    (void)alu(cc, rd16(m, r->a[0] + 0x8u), 0x2u, 16u, 1, 0);
    /* 0C1C5A blt.b $c1c9c */
    if (signed_less(*cc))
        goto L_0C1C9C;
    /* 0C1C5C clr.w $1c22(a5) */
    value = 0u;
    wr16(m, r->a[5] + 0x1C22u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1C60 clr.w $1c14(a5) */
    value = 0u;
    wr16(m, r->a[5] + 0x1C14u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1C64 cmpi.w #$3, $8(a0) */
    (void)alu(cc, rd16(m, r->a[0] + 0x8u), 0x3u, 16u, 1, 0);
    /* 0C1C6A bne.b $c1c70 */
    if (!(*cc & ZERO))
        goto L_0C1C70;
    /* 0C1C6C st.b $1bc2(a5) */
    wr8(m, r->a[5] + 0x1BC2u, (0xFFu));
L_0C1C70:
    /* 0C1C70 move.w -$6104(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x6104u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1C74 lea.l $c1cf0(pc), a1 */
    r->a[1] = 0xC1CF0u;
    /* 0C1C78 tst.l (a1, d0.w * 4) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + ((int16_t)r->d[0] * 4)), 32u);
    /* 0C1C7C beq.b $c1c9c */
    if ((*cc & ZERO))
        goto L_0C1C9C;
    /* 0C1C7E movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C1C82 bra.b $c1c98 */
    goto L_0C1C98;
L_0C1C84:
    /* 0C1C84 cmp.w $1c02(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x1C02u), 16u, 1, 0);
    /* 0C1C88 bne.b $c1c98 */
    if (!(*cc & ZERO))
        goto L_0C1C98;
    /* 0C1C8A clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1C8C cmp.l $1bac(a5), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[5] + 0x1BACu), 32u, 1, 0);
    /* 0C1C90 blt.b $c1c98 */
    if (signed_less(*cc))
        goto L_0C1C98;
    /* 0C1C92 bsr.w $c1d48 */
    push_long(m, r, 0xC1C96u);
    if (rom_0C1D48(m, r, cc) < 0)
        return -1;
    /* 0C1C96 bra.b $c1c9c */
    goto L_0C1C9C;
L_0C1C98:
    /* 0C1C98 move.l (a1)+, d0 */
    value = rd32(m, r->a[1]);
    r->a[1] += 4u;
    r->d[0] = value;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1C9A bge.b $c1c84 */
    if (!signed_less(*cc))
        goto L_0C1C84;
L_0C1C9C:
    /* 0C1C9C cmpi.w #$3, $8(a0) */
    (void)alu(cc, rd16(m, r->a[0] + 0x8u), 0x3u, 16u, 1, 0);
    /* 0C1CA2 beq.b $c1c4c */
    if ((*cc & ZERO))
        goto L_0C1C4C;
    /* 0C1CA4 move.l a0, $3e(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x3Eu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CA8 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CAC clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CB0 clr.w $48(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x48u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CB4 clr.w $4a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CB8 clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CBC clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1CC0 tst.w $4(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x4u), 16u);
    /* 0C1CC4 bne.b $c1cda */
    if (!(*cc & ZERO))
        goto L_0C1CDA;
    /* 0C1CC6 jsr $c76ea.l */
    push_long(m, r, 0xC1CCCu);
    if (rom_0C76EA(m, r, cc) < 0)
        return -1;
    /* 0C1CCC beq.b $c1cd8 */
    if ((*cc & ZERO))
        goto L_0C1CD8;
    /* 0C1CCE move.w #$72, $2(a0) */
    value = 0x72u;
    wr16(m, r->a[0] + 0x2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CD4 move.w #$1, (a0) */
    value = 0x1u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1CD8:
    /* 0C1CD8 bra.b $c1cec */
    goto L_0C1CEC;
L_0C1CDA:
    /* 0C1CDA jsr $c76ea.l */
    push_long(m, r, 0xC1CE0u);
    if (rom_0C76EA(m, r, cc) < 0)
        return -1;
    /* 0C1CE0 beq.b $c1cec */
    if ((*cc & ZERO))
        goto L_0C1CEC;
    /* 0C1CE2 move.w #$c8, $2(a0) */
    value = 0xC8u;
    wr16(m, r->a[0] + 0x2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1CE8 move.w #$1, (a0) */
    value = 0x1u;
    wr16(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 16u);
L_0C1CEC:
    /* 0C1CEC moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1CEE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1D48(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C1D48 sub.l $1bac(a5), d0 */
    r->d[0] = alu(cc, r->d[0], rd32(m, r->a[5] + 0x1BACu), 32u, 1, 1);
    /* 0C1D4C move.l d0, d1 */
    r->d[1] = r->d[0];
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1D4E andi.l #$1ffff, d1 */
    r->d[1] = r->d[1] & 0x1FFFFu;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C1D54 move.l d1, $1bb0(a5) */
    value = r->d[1];
    wr32(m, r->a[5] + 0x1BB0u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1D58 andi.l #$fffe0000, d0 */
    r->d[0] = r->d[0] & 0xFFFE0000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1D5E move.l d0, $1bdc(a5) */
    value = r->d[0];
    wr32(m, r->a[5] + 0x1BDCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1D62 move.l #$20000, $1be0(a5) */
    value = 0x20000u;
    wr32(m, r->a[5] + 0x1BE0u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1D6A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C1E20(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C1E20 move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1E26 move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1E2C move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E30 movea.l $c1e14(pc, d0.w), a1 */
    r->a[1] = rd32(m, 0xC1E32u + ((int16_t)r->d[0] * 4) - 0x1Eu);
    /* 0C1E34 tst.w $828(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x828u), 16u);
    /* 0C1E38 beq.b $c1e62 */
    if ((*cc & ZERO))
        goto L_0C1E62;
    /* 0C1E3A subq.w #$1, $c6(a4) */
    wr16(m, r->a[4] + 0xC6u, alu(cc, rd16(m, r->a[4] + 0xC6u), 0x1u, 16u, 1, 1));
    /* 0C1E3E subq.w #$1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), 0x1u, 16u, 1, 1));
    /* 0C1E42 move.w #$ffff, $86(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x86u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1E48 lea.l $20(a1), a1 */
    r->a[1] = r->a[1] + 0x20u;
    /* 0C1E4C tst.b $827(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x827u), 8u);
    /* 0C1E50 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1E52 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E54 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C1E56 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 0, 1));
    /* 0C1E58 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E5A clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E5C add.l d0, $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, rd32(m, r->a[4] + 0xC2u), r->d[0], 32u, 0, 1));
    /* 0C1E60 bra.b $c1e8e */
    goto L_0C1E8E;
L_0C1E62:
    /* 0C1E62 move.w $82(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1E66 muls.w #$10, d0 */
    r->d[0] = (int16_t)r->d[0] * (int32_t)(int16_t)(0x10u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E6A movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C1E70 adda.w d0, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[0]);
    /* 0C1E72 move.l $c(a0), d0 */
    r->d[0] = rd32(m, r->a[0] + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E76 andi.l #$180, d0 */
    r->d[0] = r->d[0] & 0x180u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E7C beq.b $c1e8e */
    if ((*cc & ZERO))
        goto L_0C1E8E;
    /* 0C1E7E lea.l $10(a1), a1 */
    r->a[1] = r->a[1] + 0x10u;
    /* 0C1E82 andi.l #$100, d0 */
    r->d[0] = r->d[0] & 0x100u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C1E88 beq.b $c1e8e */
    if ((*cc & ZERO))
        goto L_0C1E8E;
    /* 0C1E8A lea.l $10(a1), a1 */
    r->a[1] = r->a[1] + 0x10u;
L_0C1E8E:
    /* 0C1E8E tst.b $827(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x827u), 8u);
    /* 0C1E92 spl.b d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1E94 smi.b d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1E96 ext.w d3 */
    r->d[3] = set_word(r->d[3], (int32_t)(int8_t)(r->d[3]));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C1E98 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], r->d[3], 16u, 0, 1));
    /* 0C1E9A addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], 0x1u, 16u, 0, 1));
    /* 0C1E9C swap d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C1E9E clr.w d3 */
    r->d[3] = set_word(r->d[3], 0u);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C1EA0 add.l d3, $c2(a4) */
    wr32(m, r->a[4] + 0xC2u, alu(cc, rd32(m, r->a[4] + 0xC2u), r->d[3], 32u, 0, 1));
    /* 0C1EA4 ext.w d2 */
    r->d[2] = set_word(r->d[2], (int32_t)(int8_t)(r->d[2]));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1EA6 move.w $6a(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1EAA move.w $7c(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x7Cu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EAE eor.w d1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] ^ r->d[1]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1EB0 move.w d0, $6a(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x6Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EB4 beq.b $c1eb8 */
    if ((*cc & ZERO))
        goto L_0C1EB8;
    /* 0C1EB6 not.w d2 */
    r->d[2] = set_word(r->d[2], ~r->d[2]);
    *cc = logic_cc(*cc, r->d[2], 16u);
L_0C1EB8:
    /* 0C1EB8 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EBC tst.b $826(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x826u), 8u);
    /* 0C1EC0 smi.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C1EC2 ext.w d1 */
    r->d[1] = set_word(r->d[1], (int32_t)(int8_t)(r->d[1]));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EC4 andi.w #$8, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x8u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EC8 andi.w #$4, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x4u);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C1ECC add.w d1, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[1], 16u, 0, 1));
    /* 0C1ECE tst.l $52(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x52u), 32u);
    /* 0C1ED2 bgt.b $c1ed8 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C1ED8;
    /* 0C1ED4 lea.l $30(a1), a1 */
    r->a[1] = r->a[1] + 0x30u;
L_0C1ED8:
    /* 0C1ED8 lea.l ([a1, d2.w]), a0 */
    r->a[0] = rd32(m, r->a[1] + (int16_t)r->d[2]);
    /* 0C1EDC move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1EE0 move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1EE6 clr.w $82(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EEA clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1EEE movea.l (a0), a0 */
    r->a[0] = rd32(m, r->a[0]);
    /* 0C1EF0 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1EF4 move.w $b2(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xB2u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C1EF8 lsl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x2u, 16u, SHIFT_LSL));
    /* 0C1EFA movea.l (a0, d1.w), a0 */
    r->a[0] = rd32(m, r->a[0] + (int16_t)r->d[1]);
    /* 0C1EFE move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C1F02 bftst $20(a0){10:1} */
    address = r->a[0] + 0x20u;
    value = memory_field(m, address, (int32_t)10u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C1F08 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C1F0A andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C1F0E or.w d0, $7c(a4) */
    value = rd16(m, r->a[4] + 0x7Cu) | r->d[0];
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F12 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F18 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F1E move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F24 clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F28 bsr.w $bfa96 */
    push_long(m, r, 0xC1F2Cu);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0C1F2C bsr.w $c019e */
    push_long(m, r, 0xC1F30u);
    if (Ea_0C019E(m, r) < 0)
        return -1;
    /* 0C1F30 bsr.w $c04a2 */
    push_long(m, r, 0xC1F34u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0C1F34 clr.w $828(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x828u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C1F38 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C205A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C205A clr.w $814(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x814u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C205E bra.w $c2080 */
    goto L_0C2080;
L_0C2080:
    /* 0C2080 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2084 move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2088 move.l $e6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xE6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C208C move.l $ea(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xEAu);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2090 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C2092 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C2094 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2096 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2098 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C209A add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C209C swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C209E swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20A0 move.l d0, $816(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x816u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A4 move.l d1, $81a(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x81Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A8 move.l $ee(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xEEu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20AC move.l $f2(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xF2u);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B0 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20B2 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20B4 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20B6 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B8 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20BA add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20BC swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20BE swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20C0 move.l d0, $81e(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x81Eu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C4 move.l d1, $822(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x822u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C8 clr.w $826(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x826u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C20CC clr.l $5a(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x5Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20D0 clr.b $828(a4) */
    value = 0u;
    wr8(m, r->a[4] + 0x828u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C20D4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2062(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C2062;

L_0C205A:
    /* 0C205A clr.w $814(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x814u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C205E bra.w $c2080 */
    goto L_0C2080;
L_0C2062:
    /* 0C2062 tst.w $82a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x82Au), 16u);
    /* 0C2066 bpl.b $c205a */
    if (!(*cc & NEGATIVE))
        goto L_0C205A;
    /* 0C2068 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C206C beq.b $c2080 */
    if ((*cc & ZERO))
        goto L_0C2080;
    /* 0C206E bftst ([$9c, a4], $20){13:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)13u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C2078 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C207A ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C207C move.w d0, $814(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x814u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2080:
    /* 0C2080 move.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xA0u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2084 move.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2088 move.l $e6(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xE6u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C208C move.l $ea(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xEAu);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2090 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C2092 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C2094 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2096 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C2098 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C209A add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C209C swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C209E swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20A0 move.l d0, $816(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x816u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A4 move.l d1, $81a(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x81Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20A8 move.l $ee(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xEEu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20AC move.l $f2(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0xF2u);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B0 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20B2 add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20B4 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20B6 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20B8 add.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 0, 1));
    /* 0C20BA add.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 0, 1));
    /* 0C20BC swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C20BE swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C20C0 move.l d0, $81e(a4) */
    value = r->d[0];
    wr32(m, r->a[4] + 0x81Eu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C4 move.l d1, $822(a4) */
    value = r->d[1];
    wr32(m, r->a[4] + 0x822u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20C8 clr.w $826(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x826u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C20CC clr.l $5a(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x5Au, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C20D0 clr.b $828(a4) */
    value = 0u;
    wr8(m, r->a[4] + 0x828u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C20D4 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C20D6(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C20D6 tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0C20DA beq.w $c216a */
    if ((*cc & ZERO))
        goto L_0C216A;
    /* 0C20DE tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C20E2 bmi.w $c216a */
    if ((*cc & NEGATIVE))
        goto L_0C216A;
    /* 0C20E6 tst.l $42(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x42u), 32u);
    /* 0C20EA ble.b $c216a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C216A;
    /* 0C20EC tst.w $46(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x46u), 16u);
    /* 0C20F0 bne.b $c216a */
    if (!(*cc & ZERO))
        goto L_0C216A;
    /* 0C20F2 move.w $e2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C20F6 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C20FA move.w $66(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x66u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C20FE move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2106 andi.l #$2000, d0 */
    r->d[0] = r->d[0] & 0x2000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C210C beq.b $c211a */
    if ((*cc & ZERO))
        goto L_0C211A;
    /* 0C210E tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C2112 bne.b $c2118 */
    if (!(*cc & ZERO))
        goto L_0C2118;
    /* 0C2114 subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 1, 1));
    /* 0C2116 bra.b $c211a */
    goto L_0C211A;
L_0C2118:
    /* 0C2118 addq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 0, 1));
L_0C211A:
    /* 0C211A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C211C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C211E addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 0, 1));
    /* 0C2120 jsr $bd8ce.l */
    push_long(m, r, 0xC2126u);
    if (Ea_0BD8CE(m, r) < 0)
        return -1;
    /* 0C2126 move.w $ea(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C212A add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C212E subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2130 cmp.w d0, d1 */
    (void)alu(cc, r->d[1], r->d[0], 16u, 1, 0);
    /* 0C2132 bgt.b $c216a */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C216A;
    /* 0C2134 sub.w d0, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], r->d[0], 16u, 1, 1));
    /* 0C2136 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2138 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C213A jsr $bd546.l */
    push_long(m, r, 0xC2140u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2140 bpl.b $c216a */
    if (!(*cc & NEGATIVE))
        goto L_0C216A;
    /* 0C2142 move.w $f4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2146 add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C214A move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C214C jsr $bd546.l */
    push_long(m, r, 0xC2152u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2152 ble.b $c216a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C216A;
    /* 0C2154 subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C2156 bne.b $c216a */
    if (!(*cc & ZERO))
        goto L_0C216A;
    /* 0C2158 tst.w $4(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x4u), 16u);
    /* 0C215C beq.b $c216a */
    if ((*cc & ZERO))
        goto L_0C216A;
    /* 0C215E tst.w $1e(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x1Eu), 16u);
    /* 0C2162 bge.b $c216a */
    if (!signed_less(*cc))
        goto L_0C216A;
    /* 0C2164 neg.w d3 */
    r->d[3] = set_word(r->d[3], alu(cc, 0u, r->d[3], 16u, 1, 1));
    /* 0C2166 moveq #$ff, d2 */
    r->d[2] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C2168 rts */
    r->a[7] += 4u;
    return 0;
L_0C216A:
    /* 0C216A moveq #$0, d2 */
    r->d[2] = 0x0u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C216C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C216E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C216E tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0C2172 beq.w $c21e8 */
    if ((*cc & ZERO))
        goto L_0C21E8;
    /* 0C2176 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C217A bmi.w $c21e8 */
    if ((*cc & NEGATIVE))
        goto L_0C21E8;
    /* 0C217E tst.l $42(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x42u), 32u);
    /* 0C2182 bgt.w $c21e8 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C21E8;
    /* 0C2186 move.w $e2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C218A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C218E move.w $66(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x66u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2192 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C219A andi.l #$2000, d0 */
    r->d[0] = r->d[0] & 0x2000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C21A0 beq.b $c21ae */
    if ((*cc & ZERO))
        goto L_0C21AE;
    /* 0C21A2 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C21A6 bne.b $c21ac */
    if (!(*cc & ZERO))
        goto L_0C21AC;
    /* 0C21A8 subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 1, 1));
    /* 0C21AA bra.b $c21ae */
    goto L_0C21AE;
L_0C21AC:
    /* 0C21AC addq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0x6u, 16u, 0, 1));
L_0C21AE:
    /* 0C21AE move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C21B0 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C21B2 jsr $bd8ce.l */
    push_long(m, r, 0xC21B8u);
    if (Ea_0BD8CE(m, r) < 0)
        return -1;
    /* 0C21B8 move.w $ea(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C21BC add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C21C0 cmp.w d0, d1 */
    (void)alu(cc, r->d[1], r->d[0], 16u, 1, 0);
    /* 0C21C2 bgt.b $c21e8 */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C21E8;
    /* 0C21C4 sub.w d0, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], r->d[0], 16u, 1, 1));
    /* 0C21C6 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C21C8 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C21CA jsr $bd546.l */
    push_long(m, r, 0xC21D0u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C21D0 ble.b $c21e8 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C21E8;
    /* 0C21D2 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C21D4 bne.b $c21e8 */
    if (!(*cc & ZERO))
        goto L_0C21E8;
    /* 0C21D6 tst.w $4(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x4u), 16u);
    /* 0C21DA beq.b $c21e8 */
    if ((*cc & ZERO))
        goto L_0C21E8;
    /* 0C21DC tst.w $1e(a0) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + 0x1Eu), 16u);
    /* 0C21E0 ble.b $c21e8 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C21E8;
    /* 0C21E2 neg.w d3 */
    r->d[3] = set_word(r->d[3], alu(cc, 0u, r->d[3], 16u, 1, 1));
    /* 0C21E4 moveq #$ff, d2 */
    r->d[2] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C21E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C21E8:
    /* 0C21E8 moveq #$0, d2 */
    r->d[2] = 0x0u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C21EA rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2204(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2204 movem.l d0-d5/a0/a3, -(a7) */
    push_movem(m, r, 0x093Fu);
    /* 0C2208 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C220C movea.l $c21f8(pc, d0.w), a0 */
    r->a[0] = rd32(m, 0xC220Eu + ((int16_t)r->d[0] * 4) - 0x16u);
    /* 0C2210 move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2214 bra.b $c2226 */
    goto L_0C2226;
L_0C2226:
    /* 0C2226 move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C222C move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2232 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2236 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C223C move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2242 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C2248 move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C224E clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2252 clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2256 moveq #$0, d4 */
    r->d[4] = 0x0u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C2258 tst.w $2(a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3] + 0x2u), 16u);
    /* 0C225C bpl.b $c227e */
    if (!(*cc & NEGATIVE))
        goto L_0C227E;
    /* 0C225E move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2262 cmp.l $42(a4), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[4] + 0x42u), 32u, 1, 0);
    /* 0C2266 bne.b $c227e */
    if (!(*cc & ZERO))
        goto L_0C227E;
    /* 0C2268 move.l ([$ae, a3], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[3] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2270 andi.l #$4000, d0 */
    r->d[0] = r->d[0] & 0x4000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2276 beq.b $c227e */
    if ((*cc & ZERO))
        goto L_0C227E;
    /* 0C2278 moveq #$ff, d4 */
    r->d[4] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C227A move.w $82(a3), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0x82u));
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C227E:
    /* 0C227E move.w d3, $82(a4) */
    value = r->d[3];
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2282 muls.w #$10, d3 */
    r->d[3] = (int16_t)r->d[3] * (int32_t)(int16_t)(0x10u);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C2286 adda.w d3, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[3]);
    /* 0C2288 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C228C movea.l (a0), a0 */
    r->a[0] = rd32(m, r->a[0]);
    /* 0C228E move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2292 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2298 tst.w d4 */
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C229A beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C229C move.w $84(a3), $84(a4) */
    value = rd16(m, r->a[3] + 0x84u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22A2 move.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22A6 cmp.w $97e(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x97Eu), 16u, 1, 0);
    /* 0C22AA beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C22AC addq.w #$1, $84(a4) */
    wr16(m, r->a[4] + 0x84u, alu(cc, rd16(m, r->a[4] + 0x84u), 0x1u, 16u, 0, 1));
L_0C22B0:
    /* 0C22B0 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22B4 moveq #$4, d4 */
    r->d[4] = 0x4u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22B6 move.w $a8(a4), -(a7) */
    value = rd16(m, r->a[4] + 0xA8u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BA move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BC move.l $aa(a4), -(a7) */
    value = rd32(m, r->a[4] + 0xAAu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22C0 jsr $bfa46.l */
    push_long(m, r, 0xC22C6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22C6 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22C8 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22CA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22CC move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D0 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D2 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22D6 jsr $bfa46.l */
    push_long(m, r, 0xC22DCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22DC move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C22DE move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C22E0 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22E2 sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 1, 1));
    /* 0C22E4 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C22E8 moveq #$2, d4 */
    r->d[4] = 0x2u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22EA move.w $f4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22EE move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F2 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F4 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22F8 jsr $bfa46.l */
    push_long(m, r, 0xC22FEu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22FE move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2300 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2302 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2304 sub.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 1, 1));
    /* 0C2306 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0C230A bsr.w $bfa96 */
    push_long(m, r, 0xC230Eu);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0C230E bsr.w $c019e */
    push_long(m, r, 0xC2312u);
    if (Ea_0C019E(m, r) < 0)
        return -1;
    /* 0C2312 bsr.w $c04a2 */
    push_long(m, r, 0xC2316u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0C2316 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2318 movem.l (a7)+, d0-d5/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    /* 0C231C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2216(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2216 movem.l d0-d5/a0/a3, -(a7) */
    push_movem(m, r, 0x093Fu);
    /* 0C221A move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C221E movea.l $c21ec(pc, d0.w), a0 */
    r->a[0] = rd32(m, 0xC2220u + ((int16_t)r->d[0] * 4) - 0x34u);
    /* 0C2222 move.l a0, $72(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x72u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2226 move.w $6a(a4), $a8(a4) */
    value = rd16(m, r->a[4] + 0x6Au);
    wr16(m, r->a[4] + 0xA8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C222C move.l $9c(a4), $aa(a4) */
    value = rd32(m, r->a[4] + 0x9Cu);
    wr32(m, r->a[4] + 0xAAu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2232 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2236 move.w #$ffff, $80(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x80u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C223C move.l $8(a0), $76(a4) */
    value = rd32(m, r->a[0] + 0x8u);
    wr32(m, r->a[4] + 0x76u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2242 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C2248 move.w #$ffff, $7e(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x7Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C224E clr.w $834(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x834u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2252 clr.w $7a(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2256 moveq #$0, d4 */
    r->d[4] = 0x0u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C2258 tst.w $2(a3) */
    *cc = logic_cc(*cc, rd16(m, r->a[3] + 0x2u), 16u);
    /* 0C225C bpl.b $c227e */
    if (!(*cc & NEGATIVE))
        goto L_0C227E;
    /* 0C225E move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2262 cmp.l $42(a4), d0 */
    (void)alu(cc, r->d[0], rd32(m, r->a[4] + 0x42u), 32u, 1, 0);
    /* 0C2266 bne.b $c227e */
    if (!(*cc & ZERO))
        goto L_0C227E;
    /* 0C2268 move.l ([$ae, a3], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[3] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2270 andi.l #$4000, d0 */
    r->d[0] = r->d[0] & 0x4000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2276 beq.b $c227e */
    if ((*cc & ZERO))
        goto L_0C227E;
    /* 0C2278 moveq #$ff, d4 */
    r->d[4] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C227A move.w $82(a3), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0x82u));
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C227E:
    /* 0C227E move.w d3, $82(a4) */
    value = r->d[3];
    wr16(m, r->a[4] + 0x82u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2282 muls.w #$10, d3 */
    r->d[3] = (int16_t)r->d[3] * (int32_t)(int16_t)(0x10u);
    *cc = logic_cc(*cc, r->d[3], 32u);
    /* 0C2286 adda.w d3, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[3]);
    /* 0C2288 move.l a0, $ae(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xAEu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C228C movea.l (a0), a0 */
    r->a[0] = rd32(m, r->a[0]);
    /* 0C228E move.l a0, $9c(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x9Cu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2292 move.w $4(a0), $84(a4) */
    value = rd16(m, r->a[0] + 0x4u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2298 tst.w d4 */
    *cc = logic_cc(*cc, r->d[4], 16u);
    /* 0C229A beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C229C move.w $84(a3), $84(a4) */
    value = rd16(m, r->a[3] + 0x84u);
    wr16(m, r->a[4] + 0x84u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22A2 move.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22A6 cmp.w $97e(a5), d0 */
    (void)alu(cc, r->d[0], rd16(m, r->a[5] + 0x97Eu), 16u, 1, 0);
    /* 0C22AA beq.b $c22b0 */
    if ((*cc & ZERO))
        goto L_0C22B0;
    /* 0C22AC addq.w #$1, $84(a4) */
    wr16(m, r->a[4] + 0x84u, alu(cc, rd16(m, r->a[4] + 0x84u), 0x1u, 16u, 0, 1));
L_0C22B0:
    /* 0C22B0 clr.w $7c(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x7Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22B4 moveq #$4, d4 */
    r->d[4] = 0x4u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22B6 move.w $a8(a4), -(a7) */
    value = rd16(m, r->a[4] + 0xA8u);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BA move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22BC move.l $aa(a4), -(a7) */
    value = rd32(m, r->a[4] + 0xAAu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22C0 jsr $bfa46.l */
    push_long(m, r, 0xC22C6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22C6 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C22C8 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22CA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22CC move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D0 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22D2 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22D6 jsr $bfa46.l */
    push_long(m, r, 0xC22DCu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22DC move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C22DE move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C22E0 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C22E2 sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[2], 16u, 1, 1));
    /* 0C22E4 add.w d0, $a0(a4) */
    wr16(m, r->a[4] + 0xA0u, alu(cc, rd16(m, r->a[4] + 0xA0u), r->d[0], 16u, 0, 1));
    /* 0C22E8 moveq #$2, d4 */
    r->d[4] = 0x2u;
    *cc = logic_cc(*cc, r->d[4], 32u);
    /* 0C22EA move.w $f4(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C22EE move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F2 move.w d4, -(a7) */
    value = r->d[4];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C22F4 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C22F8 jsr $bfa46.l */
    push_long(m, r, 0xC22FEu);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C22FE move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2300 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2302 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2304 sub.w d3, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], r->d[3], 16u, 1, 1));
    /* 0C2306 add.w d1, $a4(a4) */
    wr16(m, r->a[4] + 0xA4u, alu(cc, rd16(m, r->a[4] + 0xA4u), r->d[1], 16u, 0, 1));
    /* 0C230A bsr.w $bfa96 */
    push_long(m, r, 0xC230Eu);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0C230E bsr.w $c019e */
    push_long(m, r, 0xC2312u);
    if (Ea_0C019E(m, r) < 0)
        return -1;
    /* 0C2312 bsr.w $c04a2 */
    push_long(m, r, 0xC2316u);
    if (rom_0C04A2(m, r, cc) < 0)
        return -1;
    /* 0C2316 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2318 movem.l (a7)+, d0-d5/a0/a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    /* 0C231C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C231E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C231E tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C2322 beq.b $c238e */
    if ((*cc & ZERO))
        goto L_0C238E;
    /* 0C2324 move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2328 add.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xE8u), 16u, 0, 1));
    /* 0C232C asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C232E move.w $ea(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xEAu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2332 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2336 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C233A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C233C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C233E jsr $bd546.l */
    push_long(m, r, 0xC2344u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2344 ble.b $c234a */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C234A;
    /* 0C2346 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C2348 beq.b $c2382 */
    if ((*cc & ZERO))
        goto L_0C2382;
L_0C234A:
    /* 0C234A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C234C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C234E addq.w #$6, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x6u, 16u, 0, 1));
    /* 0C2350 jsr $bd546.l */
    push_long(m, r, 0xC2356u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2356 ble.b $c235c */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C235C;
    /* 0C2358 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C235A beq.b $c2382 */
    if ((*cc & ZERO))
        goto L_0C2382;
L_0C235C:
    /* 0C235C move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C235E move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2360 subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C2362 jsr $bd546.l */
    push_long(m, r, 0xC2368u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2368 ble.b $c236e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C236E;
    /* 0C236A subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C236C beq.b $c2382 */
    if ((*cc & ZERO))
        goto L_0C2382;
L_0C236E:
    /* 0C236E move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2370 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2372 addi.w #$c, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0xCu, 16u, 0, 1));
    /* 0C2376 jsr $bd546.l */
    push_long(m, r, 0xC237Cu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C237C ble.b $c238e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C238E;
    /* 0C237E subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 1, 1));
    /* 0C2380 bne.b $c238e */
    if (!(*cc & ZERO))
        goto L_0C238E;
L_0C2382:
    /* 0C2382 move.w $1e(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x1Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2386 neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C2388 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C238A move.w d0, $22(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0x22u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C238E:
    /* 0C238E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2390(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2390 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C2394 beq.b $c2404 */
    if ((*cc & ZERO))
        goto L_0C2404;
    /* 0C2396 move.w $e6(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE6u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C239A add.w $e8(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xE8u), 16u, 0, 1));
    /* 0C239E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C23A0 move.w $f4(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xF4u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C23A4 add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C23A8 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C23AC move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23AE move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23B0 jsr $bd546.l */
    push_long(m, r, 0xC23B6u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23B6 ble.b $c23bc */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C23BC;
    /* 0C23B8 subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23BA beq.b $c23f4 */
    if ((*cc & ZERO))
        goto L_0C23F4;
L_0C23BC:
    /* 0C23BC move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23BE move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23C0 addq.w #$6, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x6u, 16u, 0, 1));
    /* 0C23C2 jsr $bd546.l */
    push_long(m, r, 0xC23C8u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23C8 ble.b $c23ce */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C23CE;
    /* 0C23CA subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23CC beq.b $c23f4 */
    if ((*cc & ZERO))
        goto L_0C23F4;
L_0C23CE:
    /* 0C23CE move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23D0 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23D2 subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C23D4 jsr $bd546.l */
    push_long(m, r, 0xC23DAu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23DA ble.b $c23e0 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C23E0;
    /* 0C23DC subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23DE beq.b $c23f4 */
    if ((*cc & ZERO))
        goto L_0C23F4;
L_0C23E0:
    /* 0C23E0 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C23E2 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23E4 addi.w #$c, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0xCu, 16u, 0, 1));
    /* 0C23E8 jsr $bd546.l */
    push_long(m, r, 0xC23EEu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C23EE ble.b $c2404 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2404;
    /* 0C23F0 subq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 1, 1));
    /* 0C23F2 bne.b $c2404 */
    if (!(*cc & ZERO))
        goto L_0C2404;
L_0C23F4:
    /* 0C23F4 move.l a0, $42(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C23F8 move.w $1e(a0), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x1Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C23FC neg.w d0 */
    r->d[0] = set_word(r->d[0], alu(cc, 0u, r->d[0], 16u, 1, 1));
    /* 0C23FE add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C2400 move.w d0, $22(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0x22u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2404:
    /* 0C2404 move.l $42(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x42u);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2408 ble.b $c2414 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2414;
    /* 0C240A move.w $1a(d0.l), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x1Au + r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2410 move.w d0, $4a(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x4Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2414:
    /* 0C2414 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2416(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C2416 bsr.w $c25a6 */
    push_long(m, r, 0xC241Au);
    if (Ea_0C25A6(m, r) < 0)
        return -1;
    /* 0C241A clr.w $846(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x846u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C241E tst.w $70(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x70u), 16u);
    /* 0C2422 bmi.b $c2428 */
    if ((*cc & NEGATIVE))
        goto L_0C2428;
    /* 0C2424 subq.w #$1, $70(a4) */
    wr16(m, r->a[4] + 0x70u, alu(cc, rd16(m, r->a[4] + 0x70u), 0x1u, 16u, 1, 1));
L_0C2428:
    /* 0C2428 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C242C beq.w $c24cc */
    if ((*cc & ZERO))
        goto L_0C24CC;
    /* 0C2430 bftst ([$9c, a4], $20){9:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)9u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C243A beq.w $c24cc */
    if ((*cc & ZERO))
        goto L_0C24CC;
    /* 0C243E tst.w ([$9c, a4], $2e) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x2Eu), 16u);
    /* 0C2446 bpl.b $c2462 */
    if (!(*cc & NEGATIVE))
        goto L_0C2462;
    /* 0C2448 tst.w $70(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x70u), 16u);
    /* 0C244C bmi.w $c24cc */
    if ((*cc & NEGATIVE))
        goto L_0C24CC;
    /* 0C2450 move.w $ba(a4), $82c(a4) */
    value = rd16(m, r->a[4] + 0xBAu);
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2456 move.w $be(a4), $82e(a4) */
    value = rd16(m, r->a[4] + 0xBEu);
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C245C move.w #$ffff, $70(a4) */
    value = 0xFFFFu;
    wr16(m, r->a[4] + 0x70u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2462:
    /* 0C2462 movea.l ([$9c, a4], $2a), a1 */
    r->a[1] = rd32(m, rd32(m, r->a[4] + 0x9Cu) + 0x2Au);
    /* 0C246A move.w (a1)+, d1 */
    value = rd16(m, r->a[1]);
    r->a[1] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C246C beq.b $c2484 */
    if ((*cc & ZERO))
        goto L_0C2484;
    /* 0C246E move.w -$785e(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x785Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2472 rol.w #$8, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x8u, 16u, SHIFT_ROL));
    /* 0C2474 mulu.w d1, d0 */
    r->d[0] = (uint16_t)r->d[0] * (uint32_t)(uint16_t)(r->d[1]);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2476 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2478 lsl.w #$3, d0 */
    r->d[0] = set_word(r->d[0], shift(cc, r->d[0], 0x3u, 16u, SHIFT_LSL));
    /* 0C247A tst.l (a1, d0.w) */
    *cc = logic_cc(*cc, rd32(m, r->a[1] + (int16_t)r->d[0]), 32u);
    /* 0C247E ble.w $c24cc */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C24CC;
    /* 0C2482 adda.w d0, a1 */
    r->a[1] += (int32_t)(int16_t)(r->d[0]);
L_0C2484:
    /* 0C2484 move.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2488 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C248C move.w $82e(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x82Eu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2490 move.w $82c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x82Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2494 jsr $bde8c.l */
    push_long(m, r, 0xC249Au);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C249A move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C249E move.w $82c(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x82Cu));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24A2 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C24A6 subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C24AA asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C24AC move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24AE jsr $2f3a.l */
    push_long(m, r, 0xC24B4u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C24B4 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C24B6 tst.w ([$9c, a4], $30) */
    *cc = logic_cc(*cc, rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x30u), 16u);
    /* 0C24BE bpl.b $c24cc */
    if (!(*cc & NEGATIVE))
        goto L_0C24CC;
    /* 0C24C0 move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24C2 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24C4 jsr $34a0.l */
    push_long(m, r, 0xC24CAu);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C24CA addq.l #$4, a7 */
    r->a[7] += 0x4u;
L_0C24CC:
    /* 0C24CC move.w $80(a4), $830(a4) */
    value = rd16(m, r->a[4] + 0x80u);
    wr16(m, r->a[4] + 0x830u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24D2 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2706(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C2706 movea.l ([$72, a4]), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    /* 0C270C move.l $c(a0), d0 */
    r->d[0] = rd32(m, r->a[0] + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2710 andi.l #$1000, d0 */
    r->d[0] = r->d[0] & 0x1000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2716 beq.b $c272a */
    if ((*cc & ZERO))
        goto L_0C272A;
    /* 0C2718 movem.l d1-d3/a0-a1/a4, -(a7) */
    push_movem(m, r, 0x130Eu);
    /* 0C271C move.l a4, -(a7) */
    value = r->a[4];
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C271E jsr $14fd52.l */
    push_long(m, r, 0xC2724u);
    if (rom_14FD52(m, r, cc) < 0)
        return -1;
    /* 0C2724 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2726 movem.l (a7)+, d1-d3/a0-a1/a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
L_0C272A:
    /* 0C272A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2734(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2734 jsr $c2a16.l */
    push_long(m, r, 0xC273Au);
    if (rom_0C2A16(m, r, cc) < 0)
        return -1;
    /* 0C273A bne.b $c274c */
    if (!(*cc & ZERO))
        goto L_0C274C;
    /* 0C273C jsr $c29ae.l */
    push_long(m, r, 0xC2742u);
    if (rom_0C29AE(m, r, cc) < 0)
        return -1;
    /* 0C2742 beq.b $c274c */
    if ((*cc & ZERO))
        goto L_0C274C;
    /* 0C2744 jsr $c2776.l */
    push_long(m, r, 0xC274Au);
    if (rom_0C2776(m, r, cc) < 0)
        return -1;
    /* 0C274A rts */
    r->a[7] += 4u;
    return 0;
L_0C274C:
    /* 0C274C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C274E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C273C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C273C jsr $c29ae.l */
    push_long(m, r, 0xC2742u);
    if (rom_0C29AE(m, r, cc) < 0)
        return -1;
    /* 0C2742 beq.b $c274c */
    if ((*cc & ZERO))
        goto L_0C274C;
    /* 0C2744 jsr $c2776.l */
    push_long(m, r, 0xC274Au);
    if (rom_0C2776(m, r, cc) < 0)
        return -1;
    /* 0C274A rts */
    r->a[7] += 4u;
    return 0;
L_0C274C:
    /* 0C274C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C274E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2776(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2776 move.w $e2(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0xE2u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C277A move.w $4e(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C277E move.w $c2770(pc, d3.w), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0xC2780u + ((int16_t)r->d[3] * 2) - 0x10u));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2782 add.w d3, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[3], 16u, 0, 1));
    /* 0C2784 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C2788 beq.b $c278e */
    if ((*cc & ZERO))
        goto L_0C278E;
    /* 0C278A sub.w d3, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[3], 16u, 1, 1));
    /* 0C278C sub.w d3, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[3], 16u, 1, 1));
L_0C278E:
    /* 0C278E move.w $dc(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xDCu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2792 cmp.w $e0(a4), d3 */
    (void)alu(cc, r->d[3], rd16(m, r->a[4] + 0xE0u), 16u, 1, 0);
    /* 0C2796 bge.b $c279c */
    if (!signed_less(*cc))
        goto L_0C279C;
    /* 0C2798 move.w $e0(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xE0u));
    *cc = logic_cc(*cc, r->d[3], 16u);
L_0C279C:
    /* 0C279C add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C27A0 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C27A4 subq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], 0x1u, 16u, 1, 1));
    /* 0C27A6 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C27A8 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C27AA subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C27AC jsr $bd546.l */
    push_long(m, r, 0xC27B2u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C27B2 bne.b $c27c4 */
    if (!(*cc & ZERO))
        goto L_0C27C4;
    /* 0C27B4 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C27B6 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C27B8 jsr $bd546.l */
    push_long(m, r, 0xC27BEu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C27BE beq.b $c27c8 */
    if ((*cc & ZERO))
        goto L_0C27C8;
    /* 0C27C0 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27C2 rts */
    r->a[7] += 4u;
    return 0;
L_0C27C4:
    /* 0C27C4 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27C6 rts */
    r->a[7] += 4u;
    return 0;
L_0C27C8:
    /* 0C27C8 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C27CA move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C27CC addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C27CE jsr $bd546.l */
    push_long(m, r, 0xC27D4u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C27D4 beq.w $c27dc */
    if ((*cc & ZERO))
        goto L_0C27DC;
    /* 0C27D8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27DA rts */
    r->a[7] += 4u;
    return 0;
L_0C27DC:
    /* 0C27DC moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C27DE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2904(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2904 tst.w $30(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x30u), 16u);
    /* 0C2908 spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C290A ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C290C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C290E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C290E tst.w $30(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x30u), 16u);
    /* 0C2912 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2914 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2916 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2922(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2922 tst.w $32(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x32u), 16u);
    /* 0C2926 spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2928 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C292A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C292C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C292C tst.w $32(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x32u), 16u);
    /* 0C2930 smi.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2932 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2934 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2948(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2948 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C294C seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C294E ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2950 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C2954 spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2956 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2958 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C29AE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C29AE tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C29B2 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C29B4 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29B6 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C29BA spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C29BC ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29BE rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C29D2(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C29D2;

L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C29D2:
    /* 0C29D2 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C29D6 bpl.b $c2a08 */
    if (!(*cc & NEGATIVE))
        goto L_0C2A08;
    /* 0C29D8 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C29DC sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C29DE ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29E0 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C29E4 bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C29E8 moveq #$3, d2 */
    r->d[2] = 0x3u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C29EA add.w d0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[0], 16u, 0, 1));
    /* 0C29EC moveq #$e8, d1 */
    r->d[1] = 0xFFFFFFE8u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C29EE move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F2 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C29F4:
    /* 0C29F4 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F8 btst.l d2, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((r->d[2]) & 7u))) == 0u ? ZERO : 0u);
    /* 0C29FC bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A00 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A02 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A04 bmi.b $c29f4 */
    if ((*cc & NEGATIVE))
        goto L_0C29F4;
    /* 0C2A06 rts */
    r->a[7] += 4u;
    return 0;
L_0C2A08:
    /* 0C2A08 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2A0A rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C29D8(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C29D8;

L_0C28E4:
    /* 0C28E4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28E6 rts */
    r->a[7] += 4u;
    return 0;
L_0C28E8:
    /* 0C28E8 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C28EA rts */
    r->a[7] += 4u;
    return 0;
L_0C29D8:
    /* 0C29D8 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C29DC sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C29DE ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29E0 tst.w $36(a4, d0.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + ((int16_t)r->d[0] * 2) + 0x36u), 16u);
    /* 0C29E4 bne.w $c28e4 */
    if (!(*cc & ZERO))
        goto L_0C28E4;
    /* 0C29E8 moveq #$3, d2 */
    r->d[2] = 0x3u;
    *cc = logic_cc(*cc, r->d[2], 32u);
    /* 0C29EA add.w d0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], r->d[0], 16u, 0, 1));
    /* 0C29EC moveq #$e8, d1 */
    r->d[1] = 0xFFFFFFE8u;
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C29EE move.w $c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xCu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F2 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[1], 16u, 0, 1));
L_0C29F4:
    /* 0C29F4 andi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0x1Eu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C29F8 btst.l d2, $e(a4, d0.w) */
    value = rd8(m, r->a[4] + (int16_t)r->d[0] + 0xEu);
    *cc = (*cc & ~ZERO) | ((value & (1u << ((r->d[2]) & 7u))) == 0u ? ZERO : 0u);
    /* 0C29FC bne.w $c28e8 */
    if (!(*cc & ZERO))
        goto L_0C28E8;
    /* 0C2A00 addq.w #$2, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x2u, 16u, 0, 1));
    /* 0C2A02 addq.w #$2, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x2u, 16u, 0, 1));
    /* 0C2A04 bmi.b $c29f4 */
    if ((*cc & NEGATIVE))
        goto L_0C29F4;
    /* 0C2A06 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2A0C(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2A0C tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A10 seq.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((((*cc & ZERO)) ? 0xFFu : 0u));
    /* 0C2A12 ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A14 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2A16(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 0C2A16 tst.w $38(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x38u), 16u);
    /* 0C2A1A spl.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((!(*cc & NEGATIVE)) ? 0xFFu : 0u));
    /* 0C2A1C ext.w d0 */
    r->d[0] = set_word(r->d[0], (int32_t)(int8_t)(r->d[0]));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2A1E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C2F22(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C2AD8;

L_0C24D4:
    /* 0C24D4 tst.b $832(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x832u), 8u);
    /* 0C24D8 bne.w $c2598 */
    if (!(*cc & ZERO))
        goto L_0C2598;
    /* 0C24DC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C24E0 bmi.w $c25a2 */
    if ((*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C24E4 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24E8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24EC move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C24F0 jsr $bfa46.l */
    push_long(m, r, 0xC24F6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C24F6 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24F8 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C24FA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C24FC add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2500 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2504 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2506 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2508 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C250A jsr $bd546.l */
    push_long(m, r, 0xC2510u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2510 bne.b $c2542 */
    if (!(*cc & ZERO))
        goto L_0C2542;
    /* 0C2512 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2516 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C251A move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C251E jsr $bfa46.l */
    push_long(m, r, 0xC2524u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C2524 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2526 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2528 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C252A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C252E add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2532 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2534 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2536 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2538 jsr $bd546.l */
    push_long(m, r, 0xC253Eu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C253E beq.w $c25a2 */
    if ((*cc & ZERO))
        goto L_0C25A2;
L_0C2542:
    /* 0C2542 lea.l $c4e9e.l, a1 */
    r->a[1] = 0xC4E9Eu;
    /* 0C2548 st.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0xFFu));
    /* 0C254C not.b $833(a4) */
    value = ~rd8(m, r->a[4] + 0x833u);
    wr8(m, r->a[4] + 0x833u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C2550 bne.b $c2558 */
    if (!(*cc & ZERO))
        goto L_0C2558;
    /* 0C2552 lea.l $c4ede.l, a1 */
    r->a[1] = 0xC4EDEu;
L_0C2558:
    /* 0C2558 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C255C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C255E add.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x4u), 16u, 0, 1));
    /* 0C2562 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C2566 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2568 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C256A subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C256C jsr $bde8c.l */
    push_long(m, r, 0xC2572u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C2572 move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2576 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C257A subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C257E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C2580 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2582 jsr $2f3a.l */
    push_long(m, r, 0xC2588u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C2588 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C258A move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258E jsr $34a0.l */
    push_long(m, r, 0xC2594u);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C2594 addq.l #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2596 bra.b $c25a2 */
    goto L_0C25A2;
L_0C2598:
    /* 0C2598 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C259C bpl.b $c25a2 */
    if (!(*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C259E sf.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0u));
L_0C25A2:
    /* 0C25A2 rts */
    r->a[7] += 4u;
    return 0;
L_0C2AD8:
    /* 0C2AD8 move.w #$258, $70(a4) */
    value = 0x258u;
    wr16(m, r->a[4] + 0x70u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2ADE move.w $ba(a4), $82c(a4) */
    value = rd16(m, r->a[4] + 0xBAu);
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2AE4 move.w $be(a4), $82e(a4) */
    value = rd16(m, r->a[4] + 0xBEu);
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2AEA subq.w #$4, $82e(a4) */
    wr16(m, r->a[4] + 0x82Eu, alu(cc, rd16(m, r->a[4] + 0x82Eu), 0x4u, 16u, 1, 1));
    /* 0C2AEE jsr $bfa38.l */
    push_long(m, r, 0xC2AF4u);
    if (Ea_0BFA38(m, r) < 0)
        return -1;
    /* 0C2AF4 jsr $c1a1e.l */
    push_long(m, r, 0xC2AFAu);
    if (rom_0C1A1E(m, r, cc) < 0)
        return -1;
    /* 0C2AFA jsr $c18f2.l */
    push_long(m, r, 0xC2B00u);
    if (Ea_0C18F2(m, r) < 0)
        return -1;
    /* 0C2B00 jsr $c1e20.l */
    push_long(m, r, 0xC2B06u);
    if (Ea_0C1E20(m, r) < 0)
        return -1;
    /* 0C2B06 bra.w $c2b48 */
    goto L_0C2B48;
L_0C2B48:
    /* 0C2B48 jsr $c1a8c.l */
    push_long(m, r, 0xC2B4Eu);
    if (Ea_0C1A8C(m, r) < 0)
        return -1;
    /* 0C2B4E jsr $c05a2.l */
    push_long(m, r, 0xC2B54u);
    if (Ea_0C05A2(m, r) < 0)
        return -1;
    /* 0C2B54 jsr $c03cc.l */
    push_long(m, r, 0xC2B5Au);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C2B5A jsr $bfa96.l */
    push_long(m, r, 0xC2B60u);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0C2B60 jsr $c0196.l */
    push_long(m, r, 0xC2B66u);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C2B66 tst.w $848(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x848u), 16u);
    /* 0C2B6A bne.b $c2b7e */
    if (!(*cc & ZERO))
        goto L_0C2B7E;
    /* 0C2B6C jsr $c07d6.l */
    push_long(m, r, 0xC2B72u);
    if (Ea_0C07D6(m, r) < 0)
        return -1;
    /* 0C2B72 jsr $c177a.l */
    push_long(m, r, 0xC2B78u);
    if (Ea_0C177A(m, r) < 0)
        return -1;
    /* 0C2B78 jsr $c0e92.l */
    push_long(m, r, 0xC2B7Eu);
    if (Ea_0C0E92(m, r) < 0)
        return -1;
L_0C2B7E:
    /* 0C2B7E jsr $c205a.l */
    push_long(m, r, 0xC2B84u);
    if (rom_0C205A(m, r, cc) < 0)
        return -1;
    /* 0C2B84 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2B8C andi.l #$800, d0 */
    r->d[0] = r->d[0] & 0x800u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2B92 beq.b $c2ba0 */
    if ((*cc & ZERO))
        goto L_0C2BA0;
    /* 0C2B94 move.l $52(a4), $56(a4) */
    value = rd32(m, r->a[4] + 0x52u);
    wr32(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2B9A move.w #$b4, $82a(a4) */
    value = 0xB4u;
    wr16(m, r->a[4] + 0x82Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2BA0:
    /* 0C2BA0 tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C2BA4 bne.b $c2be8 */
    if (!(*cc & ZERO))
        goto L_0C2BE8;
    /* 0C2BA6 jsr $c216e.l */
    push_long(m, r, 0xC2BACu);
    if (rom_0C216E(m, r, cc) < 0)
        return -1;
    /* 0C2BAC beq.b $c2bc8 */
    if ((*cc & ZERO))
        goto L_0C2BC8;
    /* 0C2BAE jsr $c2216.l */
    push_long(m, r, 0xC2BB4u);
    if (rom_0C2216(m, r, cc) < 0)
        return -1;
    /* 0C2BB4 clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2BB8 bsr.w $c38f0 */
    push_long(m, r, 0xC2BBCu);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2BBC movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2BC4 jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2BC8:
    /* 0C2BC8 jsr $c20d6.l */
    push_long(m, r, 0xC2BCEu);
    if (rom_0C20D6(m, r, cc) < 0)
        return -1;
    /* 0C2BCE beq.b $c2be8 */
    if ((*cc & ZERO))
        goto L_0C2BE8;
    /* 0C2BD0 jsr $c2204.l */
    push_long(m, r, 0xC2BD6u);
    if (rom_0C2204(m, r, cc) < 0)
        return -1;
    /* 0C2BD6 clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2BDA bsr.w $c38f0 */
    push_long(m, r, 0xC2BDEu);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2BDE movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2BE6 jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2BE8:
    /* 0C2BE8 jsr $c2416.l */
    push_long(m, r, 0xC2BEEu);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C2BEE jsr $c2706.l */
    push_long(m, r, 0xC2BF4u);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C2BF4 jmp $c24d4.l */
    goto L_0C24D4;
    /* 0C2F22 tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C2F26 bne.b $c2f50 */
    if (!(*cc & ZERO))
        goto L_0C2F50;
    /* 0C2F28 tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0C2F2C ble.b $c2f56 */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2F56;
    /* 0C2F2E tst.w $828(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x828u), 16u);
    /* 0C2F32 bne.w $c2ad8 */
    if (!(*cc & ZERO))
        goto L_0C2AD8;
    /* 0C2F36 tst.w $82a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x82Au), 16u);
    /* 0C2F3A bpl.b $c2f56 */
    if (!(*cc & NEGATIVE))
        goto L_0C2F56;
    /* 0C2F3C tst.w $826(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x826u), 16u);
    /* 0C2F40 beq.w $c2f56 */
    if ((*cc & ZERO))
        goto L_0C2F56;
    /* 0C2F44 move.l $5a(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x5Au);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2F48 sub.l d0, $52(a4) */
    wr32(m, r->a[4] + 0x52u, alu(cc, rd32(m, r->a[4] + 0x52u), r->d[0], 32u, 1, 1));
    /* 0C2F4C bra.w $c2ad8 */
    goto L_0C2AD8;
L_0C2F50:
    /* 0C2F50 move.w #$b4, $82a(a4) */
    value = 0xB4u;
    wr16(m, r->a[4] + 0x82Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2F56:
    /* 0C2F56 jsr $bfa38.l */
    push_long(m, r, 0xC2F5Cu);
    if (Ea_0BFA38(m, r) < 0)
        return -1;
    /* 0C2F5C jsr $c1a1e.l */
    push_long(m, r, 0xC2F62u);
    if (rom_0C1A1E(m, r, cc) < 0)
        return -1;
    /* 0C2F62 jsr $c18f2.l */
    push_long(m, r, 0xC2F68u);
    if (Ea_0C18F2(m, r) < 0)
        return -1;
    /* 0C2F68 jsr $c00a2.l */
    push_long(m, r, 0xC2F6Eu);
    if (Ea_0C00A2(m, r) < 0)
        return -1;
    /* 0C2F6E jsr $c1a8c.l */
    push_long(m, r, 0xC2F74u);
    if (Ea_0C1A8C(m, r) < 0)
        return -1;
    /* 0C2F74 jsr $c05a2.l */
    push_long(m, r, 0xC2F7Au);
    if (Ea_0C05A2(m, r) < 0)
        return -1;
    /* 0C2F7A jsr $c03cc.l */
    push_long(m, r, 0xC2F80u);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C2F80 jsr $bfb20.l */
    push_long(m, r, 0xC2F86u);
    if (rom_0BFB20(m, r, cc) < 0)
        return -1;
    /* 0C2F86 jsr $bfa96.l */
    push_long(m, r, 0xC2F8Cu);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0C2F8C jsr $c0196.l */
    push_long(m, r, 0xC2F92u);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C2F92 tst.w $848(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x848u), 16u);
    /* 0C2F96 bne.b $c2faa */
    if (!(*cc & ZERO))
        goto L_0C2FAA;
    /* 0C2F98 jsr $c07d6.l */
    push_long(m, r, 0xC2F9Eu);
    if (Ea_0C07D6(m, r) < 0)
        return -1;
    /* 0C2F9E jsr $c177a.l */
    push_long(m, r, 0xC2FA4u);
    if (Ea_0C177A(m, r) < 0)
        return -1;
    /* 0C2FA4 jsr $c0e92.l */
    push_long(m, r, 0xC2FAAu);
    if (Ea_0C0E92(m, r) < 0)
        return -1;
L_0C2FAA:
    /* 0C2FAA jsr $c3b60.l */
    push_long(m, r, 0xC2FB0u);
    if (rom_0C3B60(m, r, cc) < 0)
        return -1;
    /* 0C2FB0 jsr $c2062.l */
    push_long(m, r, 0xC2FB6u);
    if (rom_0C2062(m, r, cc) < 0)
        return -1;
    /* 0C2FB6 tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C2FBA bne.b $c2ffe */
    if (!(*cc & ZERO))
        goto L_0C2FFE;
    /* 0C2FBC jsr $c216e.l */
    push_long(m, r, 0xC2FC2u);
    if (rom_0C216E(m, r, cc) < 0)
        return -1;
    /* 0C2FC2 beq.b $c2fde */
    if ((*cc & ZERO))
        goto L_0C2FDE;
    /* 0C2FC4 jsr $c2216.l */
    push_long(m, r, 0xC2FCAu);
    if (rom_0C2216(m, r, cc) < 0)
        return -1;
    /* 0C2FCA clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2FCE bsr.w $c38f0 */
    push_long(m, r, 0xC2FD2u);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2FD2 movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2FDA jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2FDE:
    /* 0C2FDE jsr $c20d6.l */
    push_long(m, r, 0xC2FE4u);
    if (rom_0C20D6(m, r, cc) < 0)
        return -1;
    /* 0C2FE4 beq.b $c2ffe */
    if ((*cc & ZERO))
        goto L_0C2FFE;
    /* 0C2FE6 jsr $c2204.l */
    push_long(m, r, 0xC2FECu);
    if (rom_0C2204(m, r, cc) < 0)
        return -1;
    /* 0C2FEC clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2FF0 bsr.w $c38f0 */
    push_long(m, r, 0xC2FF4u);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2FF4 movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2FFC jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2FFE:
    /* 0C2FFE jsr $c2416.l */
    push_long(m, r, 0xC3004u);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C3004 jsr $c2706.l */
    push_long(m, r, 0xC300Au);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C300A jmp $c24d4.l */
    goto L_0C24D4;
}

static int rom_0C382A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C382A;

L_0C24D4:
    /* 0C24D4 tst.b $832(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x832u), 8u);
    /* 0C24D8 bne.w $c2598 */
    if (!(*cc & ZERO))
        goto L_0C2598;
    /* 0C24DC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C24E0 bmi.w $c25a2 */
    if ((*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C24E4 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24E8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24EC move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C24F0 jsr $bfa46.l */
    push_long(m, r, 0xC24F6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C24F6 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24F8 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C24FA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C24FC add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2500 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2504 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2506 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2508 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C250A jsr $bd546.l */
    push_long(m, r, 0xC2510u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2510 bne.b $c2542 */
    if (!(*cc & ZERO))
        goto L_0C2542;
    /* 0C2512 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2516 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C251A move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C251E jsr $bfa46.l */
    push_long(m, r, 0xC2524u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C2524 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2526 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2528 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C252A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C252E add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2532 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2534 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2536 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2538 jsr $bd546.l */
    push_long(m, r, 0xC253Eu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C253E beq.w $c25a2 */
    if ((*cc & ZERO))
        goto L_0C25A2;
L_0C2542:
    /* 0C2542 lea.l $c4e9e.l, a1 */
    r->a[1] = 0xC4E9Eu;
    /* 0C2548 st.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0xFFu));
    /* 0C254C not.b $833(a4) */
    value = ~rd8(m, r->a[4] + 0x833u);
    wr8(m, r->a[4] + 0x833u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C2550 bne.b $c2558 */
    if (!(*cc & ZERO))
        goto L_0C2558;
    /* 0C2552 lea.l $c4ede.l, a1 */
    r->a[1] = 0xC4EDEu;
L_0C2558:
    /* 0C2558 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C255C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C255E add.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x4u), 16u, 0, 1));
    /* 0C2562 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C2566 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2568 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C256A subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C256C jsr $bde8c.l */
    push_long(m, r, 0xC2572u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C2572 move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2576 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C257A subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C257E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C2580 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2582 jsr $2f3a.l */
    push_long(m, r, 0xC2588u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C2588 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C258A move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258E jsr $34a0.l */
    push_long(m, r, 0xC2594u);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C2594 addq.l #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2596 bra.b $c25a2 */
    goto L_0C25A2;
L_0C2598:
    /* 0C2598 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C259C bpl.b $c25a2 */
    if (!(*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C259E sf.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0u));
L_0C25A2:
    /* 0C25A2 rts */
    r->a[7] += 4u;
    return 0;
L_0C382A:
    /* 0C382A jsr $bfa38.l */
    push_long(m, r, 0xC3830u);
    if (Ea_0BFA38(m, r) < 0)
        return -1;
    /* 0C3830 jsr $c00a2.l */
    push_long(m, r, 0xC3836u);
    if (Ea_0C00A2(m, r) < 0)
        return -1;
    /* 0C3836 jsr $c05a2.l */
    push_long(m, r, 0xC383Cu);
    if (Ea_0C05A2(m, r) < 0)
        return -1;
    /* 0C383C jsr $c03cc.l */
    push_long(m, r, 0xC3842u);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C3842 jsr $bfa96.l */
    push_long(m, r, 0xC3848u);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0C3848 jsr $c0196.l */
    push_long(m, r, 0xC384Eu);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C384E clr.w $46(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0x46u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3852 clr.l $42(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x42u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3856 clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C385A clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C385E jsr $c231e.l */
    push_long(m, r, 0xC3864u);
    if (rom_0C231E(m, r, cc) < 0)
        return -1;
    /* 0C3864 jsr $c205a.l */
    push_long(m, r, 0xC386Au);
    if (rom_0C205A(m, r, cc) < 0)
        return -1;
    /* 0C386A bsr.w $c38d4 */
    push_long(m, r, 0xC386Eu);
    if (rom_0C38D4(m, r, cc) < 0)
        return -1;
    /* 0C386E jsr $c2416.l */
    push_long(m, r, 0xC3874u);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C3874 jsr $c2706.l */
    push_long(m, r, 0xC387Au);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C387A jmp $c24d4.l */
    goto L_0C24D4;
}

static int rom_0C3880(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;
    goto L_0C3880;

L_0C24D4:
    /* 0C24D4 tst.b $832(a4) */
    *cc = logic_cc(*cc, rd8(m, r->a[4] + 0x832u), 8u);
    /* 0C24D8 bne.w $c2598 */
    if (!(*cc & ZERO))
        goto L_0C2598;
    /* 0C24DC tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C24E0 bmi.w $c25a2 */
    if ((*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C24E4 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24E8 move.w #$2, -(a7) */
    value = 0x2u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C24EC move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C24F0 jsr $bfa46.l */
    push_long(m, r, 0xC24F6u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C24F6 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C24F8 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C24FA addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C24FC add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C2500 add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2504 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2506 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2508 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C250A jsr $bd546.l */
    push_long(m, r, 0xC2510u);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C2510 bne.b $c2542 */
    if (!(*cc & ZERO))
        goto L_0C2542;
    /* 0C2512 move.w $6a(a4), -(a7) */
    value = rd16(m, r->a[4] + 0x6Au);
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2516 move.w #$3, -(a7) */
    value = 0x3u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C251A move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C251E jsr $bfa46.l */
    push_long(m, r, 0xC2524u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C2524 move.w (a7)+, d2 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], value);
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C2526 move.w (a7)+, d3 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[3] = set_word(r->d[3], value);
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2528 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C252A add.w $a0(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C252E add.w $a4(a4), d3 */
    r->d[3] = set_word(r->d[3], alu(cc, r->d[3], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C2532 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2534 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C2536 subq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x1u, 16u, 1, 1));
    /* 0C2538 jsr $bd546.l */
    push_long(m, r, 0xC253Eu);
    if (rom_0BD546(m, r, cc) < 0)
        return -1;
    /* 0C253E beq.w $c25a2 */
    if ((*cc & ZERO))
        goto L_0C25A2;
L_0C2542:
    /* 0C2542 lea.l $c4e9e.l, a1 */
    r->a[1] = 0xC4E9Eu;
    /* 0C2548 st.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0xFFu));
    /* 0C254C not.b $833(a4) */
    value = ~rd8(m, r->a[4] + 0x833u);
    wr8(m, r->a[4] + 0x833u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C2550 bne.b $c2558 */
    if (!(*cc & ZERO))
        goto L_0C2558;
    /* 0C2552 lea.l $c4ede.l, a1 */
    r->a[1] = 0xC4EDEu;
L_0C2558:
    /* 0C2558 move.w $4e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C255C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], r->d[0], 16u, 0, 1));
    /* 0C255E add.w $4(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0x4u), 16u, 0, 1));
    /* 0C2562 movea.l (a1, d0.w * 4), a1 */
    r->a[1] = rd32(m, r->a[1] + ((int16_t)r->d[0] * 4));
    /* 0C2566 move.w d3, d1 */
    r->d[1] = set_word(r->d[1], r->d[3]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C2568 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], r->d[2]);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C256A subq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 1, 1));
    /* 0C256C jsr $bde8c.l */
    push_long(m, r, 0xC2572u);
    if (rom_0BDE8C(m, r, cc) < 0)
        return -1;
    /* 0C2572 move.w (a1, d0.w * 2), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + ((int16_t)r->d[0] * 2)));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C2576 sub.w $1bc8(a5), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[5] + 0x1BC8u), 16u, 1, 1));
    /* 0C257A subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], 0xA0u, 16u, 1, 1));
    /* 0C257E asr.w #$1, d2 */
    r->d[2] = set_word(r->d[2], shift(cc, r->d[2], 0x1u, 16u, SHIFT_ASR));
    /* 0C2580 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2582 jsr $2f3a.l */
    push_long(m, r, 0xC2588u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C2588 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C258A move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258C move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C258E jsr $34a0.l */
    push_long(m, r, 0xC2594u);
    if (rom_0034A0(m, r, cc) < 0)
        return -1;
    /* 0C2594 addq.l #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C2596 bra.b $c25a2 */
    goto L_0C25A2;
L_0C2598:
    /* 0C2598 tst.w $86(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x86u), 16u);
    /* 0C259C bpl.b $c25a2 */
    if (!(*cc & NEGATIVE))
        goto L_0C25A2;
    /* 0C259E sf.b $832(a4) */
    wr8(m, r->a[4] + 0x832u, (0u));
L_0C25A2:
    /* 0C25A2 rts */
    r->a[7] += 4u;
    return 0;
L_0C3880:
    /* 0C3880 jsr $bfa38.l */
    push_long(m, r, 0xC3886u);
    if (Ea_0BFA38(m, r) < 0)
        return -1;
    /* 0C3886 jsr $c00a2.l */
    push_long(m, r, 0xC388Cu);
    if (Ea_0C00A2(m, r) < 0)
        return -1;
    /* 0C388C jsr $c05a2.l */
    push_long(m, r, 0xC3892u);
    if (Ea_0C05A2(m, r) < 0)
        return -1;
    /* 0C3892 jsr $c03cc.l */
    push_long(m, r, 0xC3898u);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C3898 jsr $bfa96.l */
    push_long(m, r, 0xC389Eu);
    if (Ea_0BFA96(m, r) < 0)
        return -1;
    /* 0C389E jsr $c0196.l */
    push_long(m, r, 0xC38A4u);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C38A4 clr.l $c2(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC2u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C38A8 clr.l $c6(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0xC6u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C38AC jsr $c2390.l */
    push_long(m, r, 0xC38B2u);
    if (rom_0C2390(m, r, cc) < 0)
        return -1;
    /* 0C38B2 jsr $c1a8c.l */
    push_long(m, r, 0xC38B8u);
    if (Ea_0C1A8C(m, r) < 0)
        return -1;
    /* 0C38B8 jsr $c205a.l */
    push_long(m, r, 0xC38BEu);
    if (rom_0C205A(m, r, cc) < 0)
        return -1;
    /* 0C38BE bsr.w $c38d4 */
    push_long(m, r, 0xC38C2u);
    if (rom_0C38D4(m, r, cc) < 0)
        return -1;
    /* 0C38C2 jsr $c2416.l */
    push_long(m, r, 0xC38C8u);
    if (rom_0C2416(m, r, cc) < 0)
        return -1;
    /* 0C38C8 jsr $c2706.l */
    push_long(m, r, 0xC38CEu);
    if (rom_0C2706(m, r, cc) < 0)
        return -1;
    /* 0C38CE jmp $c24d4.l */
    goto L_0C24D4;
}

static int rom_0C38D4(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C38D4 move.l ([$ae, a4], $c), d0 */
    r->d[0] = rd32(m, rd32(m, r->a[4] + 0xAEu) + 0xCu);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C38DC andi.l #$800, d0 */
    r->d[0] = r->d[0] & 0x800u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C38E2 beq.b $c38e8 */
    if ((*cc & ZERO))
        goto L_0C38E8;
    /* 0C38E4 clr.l $56(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 32u);
L_0C38E8:
    /* 0C38E8 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C38F0(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C38F0 move.w $4e(a4), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x4Eu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C38F4 move.w $c38ea(pc, d3.w), d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0xC38F6u + ((int16_t)r->d[3] * 2) - 0xCu));
    *cc = logic_cc(*cc, r->d[3], 16u);
    /* 0C38F8 move.w d3, -(a7) */
    value = r->d[3];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C38FA jsr $2f3a.l */
    push_long(m, r, 0xC3900u);
    if (rom_002F3A(m, r, cc) < 0)
        return -1;
    /* 0C3900 addq.l #$2, a7 */
    r->a[7] += 0x2u;
    /* 0C3902 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C3A0E(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C3A0E movem.l d0-d1/a1, -(a7) */
    push_movem(m, r, 0x0203u);
    /* 0C3A12 cmpi.w #$b, $10a(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x10Au), 0xBu, 16u, 1, 0);
    /* 0C3A18 bge.b $c3a88 */
    if (!signed_less(*cc))
        goto L_0C3A88;
    /* 0C3A1A cmpi.w #$f, $14c(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x14Cu), 0xFu, 16u, 1, 0);
    /* 0C3A20 bge.b $c3a88 */
    if (!signed_less(*cc))
        goto L_0C3A88;
    /* 0C3A22 move.w $210(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x210u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A26 lea.l $214(a4), a0 */
    r->a[0] = r->a[4] + 0x214u;
L_0C3A2A:
    /* 0C3A2A addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 0, 1));
    /* 0C3A2C andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A30 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3A32 lsl.w #$5, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x5u, 16u, SHIFT_LSL));
    /* 0C3A34 tst.b (a0, d1.w) */
    *cc = logic_cc(*cc, rd8(m, r->a[0] + (int16_t)r->d[1]), 8u);
    /* 0C3A38 bmi.b $c3a2a */
    if ((*cc & NEGATIVE))
        goto L_0C3A2A;
    /* 0C3A3A move.w d0, $210(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x210u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3A3E adda.w d1, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[1]);
    /* 0C3A40 addq.w #$1, $14c(a4) */
    wr16(m, r->a[4] + 0x14Cu, alu(cc, rd16(m, r->a[4] + 0x14Cu), 0x1u, 16u, 0, 1));
    /* 0C3A44 addq.w #$1, $108(a4) */
    wr16(m, r->a[4] + 0x108u, alu(cc, rd16(m, r->a[4] + 0x108u), 0x1u, 16u, 0, 1));
    /* 0C3A48 addq.w #$1, $10a(a4) */
    wr16(m, r->a[4] + 0x10Au, alu(cc, rd16(m, r->a[4] + 0x10Au), 0x1u, 16u, 0, 1));
    /* 0C3A4C move.w $14c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x14Cu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A50 lea.l $150(a4), a1 */
    r->a[1] = r->a[4] + 0x150u;
    /* 0C3A54 move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A58 move.w $108(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x108u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3A5C lea.l $10c(a4), a1 */
    r->a[1] = r->a[4] + 0x10Cu;
    /* 0C3A60 move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A64 st.b $1e(a0) */
    wr8(m, r->a[0] + 0x1Eu, (0xFFu));
    /* 0C3A68 st.b (a0) */
    wr8(m, r->a[0], (0xFFu));
    /* 0C3A6A sf.b $1f(a0) */
    wr8(m, r->a[0] + 0x1Fu, (0u));
    /* 0C3A6E clr.w $1c(a0) */
    value = 0u;
    wr16(m, r->a[0] + 0x1Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3A72 move.l #$8000, d0 */
    r->d[0] = 0x8000u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3A78 move.l d0, $8(a0) */
    value = r->d[0];
    wr32(m, r->a[0] + 0x8u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A7C move.l d0, $c(a0) */
    value = r->d[0];
    wr32(m, r->a[0] + 0xCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3A80 moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3A82 movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C3A86 rts */
    r->a[7] += 4u;
    return 0;
L_0C3A88:
    /* 0C3A88 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3A8A movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C3A8E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C3A90(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C3A90 movem.l d0-d1/a1, -(a7) */
    push_movem(m, r, 0x0203u);
    /* 0C3A94 cmpi.w #$f, $14e(a4) */
    (void)alu(cc, rd16(m, r->a[4] + 0x14Eu), 0xFu, 16u, 1, 0);
    /* 0C3A9A bge.b $c3ad4 */
    if (!signed_less(*cc))
        goto L_0C3AD4;
    /* 0C3A9C move.w $212(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x212u));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3AA0 lea.l $414(a4), a0 */
    r->a[0] = r->a[4] + 0x414u;
L_0C3AA4:
    /* 0C3AA4 addq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x1u, 16u, 0, 1));
    /* 0C3AA6 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFu);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3AAA move.w d0, d1 */
    r->d[1] = set_word(r->d[1], r->d[0]);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3AAC lsl.w #$5, d1 */
    r->d[1] = set_word(r->d[1], shift(cc, r->d[1], 0x5u, 16u, SHIFT_LSL));
    /* 0C3AAE tst.b (a0, d1.w) */
    *cc = logic_cc(*cc, rd8(m, r->a[0] + (int16_t)r->d[1]), 8u);
    /* 0C3AB2 bmi.b $c3aa4 */
    if ((*cc & NEGATIVE))
        goto L_0C3AA4;
    /* 0C3AB4 move.w d0, $212(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x212u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3AB8 adda.w d1, a0 */
    r->a[0] += (int32_t)(int16_t)(r->d[1]);
    /* 0C3ABA st.b (a0) */
    wr8(m, r->a[0], (0xFFu));
    /* 0C3ABC addq.w #$1, $14e(a4) */
    wr16(m, r->a[4] + 0x14Eu, alu(cc, rd16(m, r->a[4] + 0x14Eu), 0x1u, 16u, 0, 1));
    /* 0C3AC0 move.w $14e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x14Eu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3AC4 lea.l $190(a4), a1 */
    r->a[1] = r->a[4] + 0x190u;
    /* 0C3AC8 move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3ACC moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3ACE movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C3AD2 rts */
    r->a[7] += 4u;
    return 0;
L_0C3AD4:
    /* 0C3AD4 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3AD6 movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C3ADA rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C3B60(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;

    /* 0C3B60 tst.w $80(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x80u), 16u);
    /* 0C3B64 beq.w $c3c40 */
    if ((*cc & ZERO))
        goto L_0C3C40;
    /* 0C3B68 bftst ([$9c, a4], $20){12:1} */
    address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;
    value = memory_field(m, address, (int32_t)12u, 1u);
    *cc = logic_cc(*cc, value << (32u - (1u)), 32u);
    /* 0C3B72 beq.w $c3c40 */
    if ((*cc & ZERO))
        goto L_0C3C40;
    /* 0C3B76 bsr.w $c3a0e */
    push_long(m, r, 0xC3B7Au);
    if (rom_0C3A0E(m, r, cc) < 0)
        return -1;
    /* 0C3B7A beq.w $c3c40 */
    if ((*cc & ZERO))
        goto L_0C3C40;
    /* 0C3B7E move.w $6a(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C3B82 move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3B84 move.w #$5, -(a7) */
    value = 0x5u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3B88 move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3B8C jsr $bfa46.l */
    push_long(m, r, 0xC3B92u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C3B92 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3B94 move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3B96 addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C3B98 add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C3B9C add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C3BA0 tst.w $6a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x6Au), 16u);
    /* 0C3BA4 bne.b $c3baa */
    if (!(*cc & ZERO))
        goto L_0C3BAA;
    /* 0C3BA6 subq.w #$4, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x4u, 16u, 1, 1));
    /* 0C3BA8 bra.b $c3bac */
    goto L_0C3BAC;
L_0C3BAA:
    /* 0C3BAA addq.w #$4, d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], 0x4u, 16u, 0, 1));
L_0C3BAC:
    /* 0C3BAC move.w d0, $8(a0) */
    value = r->d[0];
    wr16(m, r->a[0] + 0x8u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3BB0 move.w d1, $c(a0) */
    value = r->d[1];
    wr16(m, r->a[0] + 0xCu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3BB4 move.b d2, $1(a0) */
    value = r->d[2];
    wr8(m, r->a[0] + 0x1u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C3BB8 move.w $b2(a4), $16(a0) */
    value = rd16(m, r->a[4] + 0xB2u);
    wr16(m, r->a[0] + 0x16u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3BBE move.l #$c3ef0, $4(a0) */
    value = 0xC3EF0u;
    wr32(m, r->a[0] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3BC6 move.w d0, $82c(a4) */
    value = r->d[0];
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3BCA move.w d1, $82e(a4) */
    value = r->d[1];
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3BCE bsr.w $c3a90 */
    push_long(m, r, 0xC3BD2u);
    if (rom_0C3A90(m, r, cc) < 0)
        return -1;
    /* 0C3BD2 beq.b $c3c28 */
    if ((*cc & ZERO))
        goto L_0C3C28;
    /* 0C3BD4 move.w $6a(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x6Au));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 0C3BD8 move.w d2, -(a7) */
    value = r->d[2];
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3BDA move.w #$6, -(a7) */
    value = 0x6u;
    r->a[7] -= 2u;
    wr16(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3BDE move.l $9c(a4), -(a7) */
    value = rd32(m, r->a[4] + 0x9Cu);
    r->a[7] -= 4u;
    wr32(m, r->a[7], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3BE2 jsr $bfa46.l */
    push_long(m, r, 0xC3BE8u);
    if (rom_0BFA46(m, r, cc) < 0)
        return -1;
    /* 0C3BE8 move.w (a7)+, d0 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], value);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3BEA move.w (a7)+, d1 */
    value = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], value);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3BEC addq.w #$4, a7 */
    r->a[7] += 0x4u;
    /* 0C3BEE add.w $a0(a4), d0 */
    r->d[0] = set_word(r->d[0], alu(cc, r->d[0], rd16(m, r->a[4] + 0xA0u), 16u, 0, 1));
    /* 0C3BF2 add.w $a4(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0xA4u), 16u, 0, 1));
    /* 0C3BF6 swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3BF8 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    *cc = logic_cc(*cc, r->d[1], 32u);
    /* 0C3BFA move.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], 0x8000u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C3BFE move.w #$8000, d1 */
    r->d[1] = set_word(r->d[1], 0x8000u);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C3C02 move.l d0, $8(a0) */
    value = r->d[0];
    wr32(m, r->a[0] + 0x8u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3C06 move.l d1, $c(a0) */
    value = r->d[1];
    wr32(m, r->a[0] + 0xCu, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3C0A move.b d2, $1(a0) */
    value = r->d[2];
    wr8(m, r->a[0] + 0x1u, value);
    *cc = logic_cc(*cc, value, 8u);
    /* 0C3C0E move.l #$c446c, $4(a0) */
    value = 0xC446Cu;
    wr32(m, r->a[0] + 0x4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C3C16 move.w #$3c, $2(a0) */
    value = 0x3Cu;
    wr16(m, r->a[0] + 0x2u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3C1C tst.w $b2(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB2u), 16u);
    /* 0C3C20 beq.b $c3c28 */
    if ((*cc & ZERO))
        goto L_0C3C28;
    /* 0C3C22 move.w #$28, $2(a0) */
    value = 0x28u;
    wr16(m, r->a[0] + 0x2u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C3C28:
    /* 0C3C28 tst.w $b2(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xB2u), 16u);
    /* 0C3C2C beq.b $c3c3c */
    if ((*cc & ZERO))
        goto L_0C3C3C;
    /* 0C3C2E subq.w #$1, $b4(a4) */
    wr16(m, r->a[4] + 0xB4u, alu(cc, rd16(m, r->a[4] + 0xB4u), 0x1u, 16u, 1, 1));
    /* 0C3C32 bgt.b $c3c3c */
    if (!(*cc & ZERO) && !signed_less(*cc))
        goto L_0C3C3C;
    /* 0C3C34 clr.w $b4(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0xB4u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C3C38 clr.w $b2(a4) */
    value = 0u;
    wr16(m, r->a[4] + 0xB2u, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C3C3C:
    /* 0C3C3C moveq #$ff, d0 */
    r->d[0] = 0xFFFFFFFFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3C3E rts */
    r->a[7] += 4u;
    return 0;
L_0C3C40:
    /* 0C3C40 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C3C42 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_0C76EA(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 0C76EA movem.l d0-d1/a1, -(a7) */
    push_movem(m, r, 0x0203u);
    /* 0C76EE moveq #$f, d0 */
    r->d[0] = 0xFu;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C76F0 lea.l $1b1c(a5), a0 */
    r->a[0] = r->a[5] + 0x1B1Cu;
    /* 0C76F4 move.w $1cac(a5), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x1CACu));
    *cc = logic_cc(*cc, r->d[1], 16u);
L_0C76F8:
    /* 0C76F8 addq.w #$4, d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], 0x4u, 16u, 0, 1));
    /* 0C76FA andi.w #$3c, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0x3Cu);
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 0C76FE tst.w (a0, d1.w) */
    *cc = logic_cc(*cc, rd16(m, r->a[0] + (int16_t)r->d[1]), 16u);
    /* 0C7702 beq.b $c7710 */
    if ((*cc & ZERO))
        goto L_0C7710;
    /* 0C7704 dbra d0, $c76f8 */
    if (!(0)) {
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((uint16_t)r->d[0] != 0xFFFFu)
            goto L_0C76F8;
    }
    /* 0C7708 movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C770C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C770E rts */
    r->a[7] += 4u;
    return 0;
L_0C7710:
    /* 0C7710 move.w d1, $1cac(a5) */
    value = r->d[1];
    wr16(m, r->a[5] + 0x1CACu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C7714 lea.l (a0, d1.w), a0 */
    r->a[0] = r->a[0] + (int16_t)r->d[1];
    /* 0C7718 addq.w #$1, $1cae(a5) */
    wr16(m, r->a[5] + 0x1CAEu, alu(cc, rd16(m, r->a[5] + 0x1CAEu), 0x1u, 16u, 0, 1));
    /* 0C771C move.w $1cae(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x1CAEu));
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 0C7720 lea.l $1adc(a5), a1 */
    r->a[1] = r->a[5] + 0x1ADCu;
    /* 0C7724 move.l a0, (a1, d0.w * 4) */
    value = r->a[0];
    wr32(m, r->a[1] + ((int16_t)r->d[0] * 4), value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C7728 movem.l (a7)+, d0-d1/a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0C772C rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_14FD52(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 14FD52 movea.l $4(a7), a0 */
    r->a[0] = rd32(m, r->a[7] + 0x4u);
    /* 14FD56 lea.l $4dca(a5), a1 */
    r->a[1] = r->a[5] + 0x4DCAu;
    /* 14FD5A move.w #$7, d3 */
    r->d[3] = set_word(r->d[3], 0x7u);
    *cc = logic_cc(*cc, r->d[3], 16u);
L_14FD5E:
    /* 14FD5E tst.l (a1) */
    *cc = logic_cc(*cc, rd32(m, r->a[1]), 32u);
    /* 14FD60 beq.w $14fd84 */
    if ((*cc & ZERO))
        goto L_14FD84;
    /* 14FD64 movea.l (a1), a4 */
    r->a[4] = rd32(m, r->a[1]);
    /* 14FD66 moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 14FD68 bsr.w $150172 */
    push_long(m, r, 0x14FD6Cu);
    if (rom_150172(m, r, cc) < 0)
        return -1;
    /* 14FD6C tst.w d0 */
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 14FD6E beq.w $14fd84 */
    if ((*cc & ZERO))
        goto L_14FD84;
    /* 14FD72 move.l a0, $d4(a4) */
    value = r->a[0];
    wr32(m, r->a[4] + 0xD4u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14FD76 move.w #$0, $56(a4) */
    value = 0x0u;
    wr16(m, r->a[4] + 0x56u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 14FD7C move.l #$0, (a1) */
    value = 0x0u;
    wr32(m, r->a[1], value);
    *cc = logic_cc(*cc, value, 32u);
    /* 14FD82 bra.b $14fd8e */
    goto L_14FD8E;
L_14FD84:
    /* 14FD84 lea.l $4(a1), a1 */
    r->a[1] = r->a[1] + 0x4u;
    /* 14FD88 dbra d3, $14fd5e */
    if (!(0)) {
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        if ((uint16_t)r->d[3] != 0xFFFFu)
            goto L_14FD5E;
    }
    /* 14FD8C moveq #$0, d0 */
    r->d[0] = 0x0u;
    *cc = logic_cc(*cc, r->d[0], 32u);
L_14FD8E:
    /* 14FD8E rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_150172(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    /* 150172 bsr.w $150266 */
    push_long(m, r, 0x150176u);
    if (rom_150266(m, r, cc) < 0)
        return -1;
    /* 150176 move.w $816(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x816u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15017A cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 150180 bcc.b $15018e */
    if (!(*cc & CARRY))
        goto L_15018E;
    /* 150182 move.w $818(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x818u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 150186 cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 15018C bcs.b $1501ac */
    if ((*cc & CARRY))
        goto L_1501AC;
L_15018E:
    /* 15018E move.w $81a(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x81Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 150192 cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 150198 bcc.b $1501a6 */
    if (!(*cc & CARRY))
        goto L_1501A6;
    /* 15019A move.w $81c(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x81Cu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15019E cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501A4 bcs.b $1501ac */
    if ((*cc & CARRY))
        goto L_1501AC;
L_1501A6:
    /* 1501A6 ori.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 1501AA rts */
    r->a[7] += 4u;
    return 0;
L_1501AC:
    /* 1501AC move.w $81e(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x81Eu));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501B0 cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501B6 bcc.b $1501c4 */
    if (!(*cc & CARRY))
        goto L_1501C4;
    /* 1501B8 move.w $820(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x820u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501BC cmp2.w $3776(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x3776u, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501C2 bcs.b $1501e2 */
    if ((*cc & CARRY))
        goto L_1501E2;
L_1501C4:
    /* 1501C4 move.w $822(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x822u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501C8 cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501CE bcc.b $1501dc */
    if (!(*cc & CARRY))
        goto L_1501DC;
    /* 1501D0 move.w $824(a0), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x824u));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 1501D4 cmp2.w $377a(a5), d1 */
    *cc = range_cc(m, *cc, r->a[5] + 0x377Au, (int32_t)(int16_t)(r->d[1]), 16u);
    /* 1501DA bcs.b $1501e2 */
    if ((*cc & CARRY))
        goto L_1501E2;
L_1501DC:
    /* 1501DC ori.w #$1, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] | 0x1u);
    *cc = logic_cc(*cc, r->d[0], 16u);
    /* 1501E0 rts */
    r->a[7] += 4u;
    return 0;
L_1501E2:
    /* 1501E2 rts */
    r->a[7] += 4u;
    return 0;
}

static int rom_150266(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    /* 150266 tst.w $ac(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0xACu), 16u);
    /* 15026A bne.b $150272 */
    if (!(*cc & ZERO))
        goto L_150272;
    /* 15026C move.w $70(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x70u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 150270 bra.b $150276 */
    goto L_150276;
L_150272:
    /* 150272 move.w $72(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x72u));
    *cc = logic_cc(*cc, r->d[2], 16u);
L_150276:
    /* 150276 move.w d2, $3776(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x3776u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15027A add.w $76(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x76u), 16u, 0, 1));
    /* 15027E move.w d2, $3778(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x3778u, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150282 move.w $74(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x74u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 150286 move.w d2, $377a(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x377Au, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 15028A add.w $78(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x78u), 16u, 0, 1));
    /* 15028E move.w d2, $377c(a5) */
    value = r->d[2];
    wr16(m, r->a[5] + 0x377Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 150292 move.w $46(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x46u));
    *cc = logic_cc(*cc, r->d[2], 16u);
    /* 150296 move.w $4a(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4Au));
    *cc = logic_cc(*cc, r->d[1], 16u);
    /* 15029A add.w $52(a4), d2 */
    r->d[2] = set_word(r->d[2], alu(cc, r->d[2], rd16(m, r->a[4] + 0x52u), 16u, 0, 1));
    /* 15029E add.w $54(a4), d1 */
    r->d[1] = set_word(r->d[1], alu(cc, r->d[1], rd16(m, r->a[4] + 0x54u), 16u, 0, 1));
    /* 1502A2 add.w d2, $3776(a5) */
    wr16(m, r->a[5] + 0x3776u, alu(cc, rd16(m, r->a[5] + 0x3776u), r->d[2], 16u, 0, 1));
    /* 1502A6 add.w d2, $3778(a5) */
    wr16(m, r->a[5] + 0x3778u, alu(cc, rd16(m, r->a[5] + 0x3778u), r->d[2], 16u, 0, 1));
    /* 1502AA add.w d1, $377a(a5) */
    wr16(m, r->a[5] + 0x377Au, alu(cc, rd16(m, r->a[5] + 0x377Au), r->d[1], 16u, 0, 1));
    /* 1502AE add.w d1, $377c(a5) */
    wr16(m, r->a[5] + 0x377Cu, alu(cc, rd16(m, r->a[5] + 0x377Cu), r->d[1], 16u, 0, 1));
    /* 1502B2 rts */
    r->a[7] += 4u;
    return 0;
}


/* ======================================================================
 * Hand-written part: the 0x0BE234 frame and the routines of its call tree
 * that no accepted file translates yet (0x0BE28A, 0x0BE3D6, 0x0BE522,
 * 0x0BF416, 0x0BF56A, 0x0BF4B6, 0x0C1A56, 0x0C1B68, 0x0C272C, 0x0C34BC,
 * 0x0C30FE, 0x0C3932/0x0C39BE, 0x0C3C44, 0x0C5778).  The helpers above
 * are the verified translations of this same code region kept in
 * ea_0C2AD8.c (rom_*) and ea_0BE43C.c (s_*), reused as static helpers.
 * ==================================================================== */

static int s_BE28A(const f3mem_t *m, f3regs_t *r);
static int s_BE400(const f3mem_t *m, f3regs_t *r);
static int s_BE3D6(const f3mem_t *m, f3regs_t *r);
static int s_C2BFA(const f3mem_t *m, f3regs_t *r);
static int s_C00A2(const f3mem_t *m, f3regs_t *r);
static int s_BE3A8(const f3mem_t *m, f3regs_t *r);
static int s_BE3BC(const f3mem_t *m, f3regs_t *r);
static int s_BE522(const f3mem_t *m, f3regs_t *r);
static int s_BF416(const f3mem_t *m, f3regs_t *r);
static int s_BF56A(const f3mem_t *m, f3regs_t *r);
static int s_BF4B6(const f3mem_t *m, f3regs_t *r);
static int s_C1A56(const f3mem_t *m, f3regs_t *r);
static int s_C1B68(const f3mem_t *m, f3regs_t *r);
static int s_C272C(const f3mem_t *m, f3regs_t *r);
static int s_C34BC(const f3mem_t *m, f3regs_t *r);
static int s_C30FE(const f3mem_t *m, f3regs_t *r);
static int s_C3932(const f3mem_t *m, f3regs_t *r);
static int s_C393C(const f3mem_t *m, f3regs_t *r);
static int s_C426A(const f3mem_t *m, f3regs_t *r);
static int s_C39BE(const f3mem_t *m, f3regs_t *r);
static int s_C3C44(const f3mem_t *m, f3regs_t *r);
static void s_C5778(const f3mem_t *m, f3regs_t *r);

/* 0x0C5778: clamp the level selector A5-0x6104 into the CMP2 bounds at
 * 0xC5772 (low 0xC5772, high 0xC5774, out-of-range replacement 0xC5776). */
static void s_C5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = set_word(r->d[0], rd16(m, r->a[5] - 0x6104u));
    int16_t lo = (int16_t)rd16(m, 0x000C5774u);
    int16_t hi = (int16_t)rd16(m, 0x000C5776u);

    /* 0x0C577C cmp2.w (bounds 0xC5774/0xC5776),d0 ; 0x0C5782 bcc.b $c5794 skips when inside */
    if ((int16_t)(uint16_t)d0 < lo || (int16_t)(uint16_t)d0 > hi) {
        /* 0x0C5784 cmp.w $c5774(pc),d0 ; 0x0C5788 bgt.b $c5790 */
        if ((int16_t)(uint16_t)d0 > lo)
            d0 = set_word(d0, rd16(m, 0x000C5776u));      /* 0x0C5790 */
        else
            d0 = set_word(d0, rd16(m, 0x000C5774u));      /* 0x0C578A */
    }
    r->d[0] = d0;                                         /* 0x0C5794 rts */
}

/* 0x0C272C: copy the global frame word A5+0x4EB4 into the actor's A4+0x50. */
static int s_C272C(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x50u, rd16(m, r->a[5] + 0x4EB4u));
    r->a[7] += 4u;
    return 0;
}

/* 0x0BE522: when the sprite cursor A4+0x836 is live, release the display list
 * through 0x0C27E0 and drop the animation state. */
static int s_BE522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0BE522 move.l $836(a4),d0 ; 0x0BE526 ble.b $be538 */
    if ((int32_t)rd32(m, a4 + 0x836u) <= 0)
        return 0;
    push_long(m, r, 0x000BE52Cu);                          /* 0x0BE528 bsr */
    if (Ea_0C27E0(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x62u, 0u);                               /* 0x0BE52C */
    wr16(m, a4 + 0x826u, 0u);                              /* 0x0BE530 */
    wr32(m, a4 + 0x5Au, 0u);                               /* 0x0BE534 */
    return 0;
}

/* 0x0C1B68: bit 12 of the frame descriptor's +0x20 word gates 0x0C3ADC. */
static int s_C1B68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t address = rd32(m, r->a[4] + 0x9Cu) + 0x20u;

    /* 0x0C1B68 bftst ([$9c, a4], $20){12:1} ; 0x0C1B72 beq.b $c1b7a */
    if (memory_field(m, address, 12, 1) != 0u) {
        push_long(m, r, 0x000C1B7Au);                      /* 0x0C1B74 jsr */
        if (Ea_0C3ADC(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                                         /* 0x0C1B7A rts */
    return 0;
}

/* 0x0C1A56: bit 14 of the descriptor's +0x20 word; when clear the shared
 * 0x0C1A1E body runs, otherwise the A4+0x42 record reloads A4+0x48/0x4A. */
static int s_C1A56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    unsigned cc = 0;

    /* 0x0C1A56 bftst ([$9c, a4], $20){14:1} ; 0x0C1A60 beq.b $c1a1e */
    if (memory_field(m, rd32(m, a4 + 0x9Cu) + 0x20u, 14, 1) == 0u)
        return rom_0C1A1E(m, r, &cc);
    /* 0x0C1A62 move.l $42(a4),d0 ; 0x0C1A66 ble.b $c1a8a */
    if ((int32_t)rd32(m, a4 + 0x42u) <= 0)
        return 0;
    a0 = rd32(m, a4 + 0x42u);                              /* 0x0C1A68 movea.l d0,a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x18u));      /* 0x0C1A6A */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a0 + 0x1Au)));
    if ((uint16_t)r->d[0] == 0u) {                         /* 0x0C1A72 beq.b $c1a86 */
        wr32(m, a4 + 0x42u, 0u);                           /* 0x0C1A86 */
        return 0;
    }
    wr16(m, a4 + 0x48u, rd16(m, a0 + 0x18u));              /* 0x0C1A74 */
    wr16(m, a4 + 0x4Au, rd16(m, a0 + 0x1Au));              /* 0x0C1A7A */
    /* 0x0C1A80 tst.w $86(a4) ; 0x0C1A84 bpl.b $c1a8a */
    if ((int16_t)rd16(m, a4 + 0x86u) < 0)
        wr32(m, a4 + 0x42u, 0u);                           /* 0x0C1A86 */
    return 0;                                              /* 0x0C1A8A rts */
}

/* 0x0BF416: per-frame mode hook. The clamped mode word indexes the pointer
 * table at 0xBF424; entry 0xBF446 stops the BGM once at 0x490, the rest are
 * bare rts. */
static int s_BF416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target;

    s_C5778(m, r);                                         /* 0x0BF416 jsr 0x0C5778 */
    /* 0x0BF41C jmp ([$bf424,pc,d0.w*4]) */
    target = rd32(m, 0x000BF424u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u);
    switch (target) {
    case 0x000BF444u:                                      /* 0x0BF444 rts */
        break;
    case 0x000BF446u:
        /* 0x0BF446 tst.w $1bce(a5) ; 0x0BF44A beq.b $bf46e */
        if (rd16(m, r->a[5] + 0x1BCEu) == 0u)
            break;
        /* 0x0BF44C cmpi.w #$490,$66(a4) ; 0x0BF452 bne.b $bf46e */
        if (rd16(m, r->a[4] + 0x66u) != 0x0490u)
            break;
        wr16(m, r->a[5] + 0x34FAu, 0xFFFFu);               /* 0x0BF454 */
        /* 0x0BF45A btst.b #$0,-$7854(a5) ; 0x0BF460 beq.b $bf46e */
        if ((rd8(m, r->a[5] - 0x7854u) & 1u) == 0u)
            break;
        push_word(m, r, 0x01C2u);                          /* 0x0BF462 */
        push_long(m, r, 0x000BF46Cu);                      /* 0x0BF466 jsr $3136 */
        if (Ea_003136(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                     /* 0x0BF46C addq.l #$2,a7 */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                         /* 0x0BF46E rts */
    return 0;
}

/* 0x0BF56A: drop the four "already used" words at A4+0x84C.. and blank the
 * sprite slots 0x61C000+0x40 (side 1) or +0x00 (side 0) of the panel. */
static int s_BF56A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x0BF56A..0x0BF586: all five already negative -> straight rts. */
    if ((int32_t)rd32(m, a4 + 0x84Cu) < 0
        && (int16_t)rd16(m, a4 + 0x850u) < 0
        && (int16_t)rd16(m, a4 + 0x852u) < 0
        && (int16_t)rd16(m, a4 + 0x854u) < 0
        && (int16_t)rd16(m, a4 + 0x856u) < 0)
        return 0;                                          /* 0x0BF586 bmi $bf568 */
    wr32(m, a4 + 0x84Cu, 0xFFFFFFFFu);                     /* 0x0BF588 */
    wr16(m, a4 + 0x850u, 0xFFFFu);                         /* 0x0BF590 */
    wr16(m, a4 + 0x852u, 0xFFFFu);                         /* 0x0BF596 */
    wr16(m, a4 + 0x854u, 0xFFFFu);                         /* 0x0BF59C */
    wr16(m, a4 + 0x856u, 0xFFFFu);                         /* 0x0BF5A2 */
    a0 = 0x0061C000u;                                      /* 0x0BF5A8 lea */
    /* 0x0BF5AE tst.w $4(a4) ; 0x0BF5B2 bne.w $bf5ea */
    if (rd16(m, a4 + 4u) != 0u) {
        wr32(m, a0 + 0x040u, 0u);                          /* 0x0BF5EA */
        wr32(m, a0 + 0x044u, 0u);
        wr32(m, a0 + 0x048u, 0u);
        wr32(m, a0 + 0x04Cu, 0u);
        wr32(m, a0 + 0x0BCu, 0u);                          /* 0x0BF5FA */
        wr32(m, a0 + 0x0C0u, 0u);
        wr32(m, a0 + 0x0C4u, 0u);
        wr32(m, a0 + 0x0C8u, 0u);
        wr32(m, a0 + 0x0CCu, 0u);                          /* 0x0BF60A */
        wr32(m, a0 + 0x14Cu, 0u);                          /* 0x0BF60E */
        wr32(m, a0 + 0x148u, 0u);
        wr32(m, a0 + 0x144u, 0u);
        wr32(m, a0 + 0x140u, 0u);
        return 0;                                          /* 0x0BF61E rts */
    }
    wr32(m, a0 + 0x000u, 0u);                              /* 0x0BF5B6 */
    wr32(m, a0 + 0x004u, 0u);
    wr32(m, a0 + 0x008u, 0u);
    wr32(m, a0 + 0x00Cu, 0u);
    wr32(m, a0 + 0x080u, 0u);                              /* 0x0BF5C4 */
    wr32(m, a0 + 0x084u, 0u);
    wr32(m, a0 + 0x088u, 0u);
    wr32(m, a0 + 0x08Cu, 0u);
    wr32(m, a0 + 0x090u, 0u);                              /* 0x0BF5D4 */
    wr32(m, a0 + 0x100u, 0u);                              /* 0x0BF5D8 */
    wr32(m, a0 + 0x104u, 0u);
    wr32(m, a0 + 0x108u, 0u);
    wr32(m, a0 + 0x10Cu, 0u);
    return 0;                                              /* 0x0BF5E8 rts */
}

/* 0x0BF4B6: "is the actor off the panel" probe. 0 = not yet, -1 = fire the
 * 0x0BEE60 panel repaint and the 0x0C38F0 sound. */
static int s_BF4B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d4;
    unsigned cc = 0;

    /* 0x0BF4B6 tst.w $1bee(a5) ; 0x0BF4BA bne.w $bf542 */
    if (rd16(m, a5 + 0x1BEEu) != 0u)
        goto L_bf542;
    /* 0x0BF4BE tst.w $1c30(a5) ; 0x0BF4C2 bne.w $bf542 */
    if (rd16(m, a5 + 0x1C30u) != 0u)
        goto L_bf542;
    /* 0x0BF4C6 tst.l $56(a4) ; 0x0BF4CA ble.w $bf55c */
    if ((int32_t)rd32(m, a4 + 0x56u) <= 0)
        goto L_bf55c;
    /* 0x0BF4CE move.w $e4(a4),d0 ; add.w $a4(a4),d0 ;
     * 0x0BF4D6 sub.w $1bca(a5),d0 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0xE4u) + rd16(m, a4 + 0xA4u)));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu)));
    r->d[0] = d0;
    /* 0x0BF4DA cmp.w $bf4b2(pc),d0 ; 0x0BF4DE bgt.b $bf500 */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, 0x000BF4B2u))
        goto L_bf500;
    /* 0x0BF4E0 tst.l $ae(a4) ; 0x0BF4E4 ble.b $bf500 */
    if ((int32_t)rd32(m, a4 + 0xAEu) <= 0)
        goto L_bf500;
    /* 0x0BF4E6 tst.w $2(a4) ; 0x0BF4EA bpl.b $bf500 */
    if ((int16_t)rd16(m, a4 + 2u) >= 0)
        goto L_bf500;
    /* 0x0BF4EC tst.w (a4) ; 0x0BF4EE bpl.b $bf500 */
    if ((int16_t)rd16(m, a4) >= 0)
        goto L_bf500;
    /* 0x0BF4F0 move.l ([$ae,a4],$c),d1 ; andi.l #$100,d1 ; bne.b $bf508 */
    d1 = rd32(m, rd32(m, a4 + 0xAEu) + 0xCu) & 0x0100u;
    r->d[1] = d1;
    if (d1 != 0u)
        goto L_bf508;
L_bf500:
    /* 0x0BF500 cmp2.w $bf4b0(pc),d0 ; 0x0BF506 bcs.b $bf546
     * (bounds 0x013F/0x0000: low > high, so the reversed range test applies) */
    if (s_cmp2_out((int16_t)(uint16_t)d0, (int16_t)rd16(m, 0x000BF4B2u),      /* the pair sits at 0xBF4B2/0xBF4B4 */
                   (int16_t)rd16(m, 0x000BF4B4u)))
        goto L_bf546;
L_bf508:
    /* 0x0BF508 moveq #$35,d4 ; 0x0BF50A tst.w $82a(a4) ; bmi.b $bf512 */
    d4 = 0x35u;
    if ((int16_t)rd16(m, a4 + 0x82Au) >= 0)
        d4 = 0x6Du;                                        /* 0x0BF510 moveq #$6d,d4 */
    r->d[4] = d4;                                          /* moveq is a long write */
    r->d[4] = d4;                                          /* moveq writes the register */
    /* 0x0BF512 move.w $f4(a4),d0 ; 0x0BF516 cmp.w $ec(a4),d0 ;
     * 0x0BF51A bge.b $bf520 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0xF4u));
    if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0xECu))
        d0 = set_word(d0, rd16(m, a4 + 0xECu));            /* 0x0BF51C */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;         /* 0x0BF520 ext.l */
    r->d[0] = d0;
    /* 0x0BF522 move.w $a4(a4),d1 ; sub.w $1bc6(a5),d1 ;
     * 0x0BF52A add.w $1bcc(a5),d1 ; add.w $1c10(a5),d1 ; ext.l */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0xA4u) - rd16(m, a5 + 0x1BC6u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a5 + 0x1BCCu)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a5 + 0x1C10u)));
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;         /* 0x0BF532 ext.l */
    r->d[1] = d1;
    d0 += d1;                                              /* 0x0BF534 add.l d1,d0 */
    /* 0x0BF536 move.w $68(a4),d1 ; ext.l d1 ; sub.l d1,d0 */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x68u);
    r->d[1] = d1;
    d0 -= d1;
    r->d[0] = d0;
    /* 0x0BF53E cmp.l d4,d0 ; 0x0BF540 bge.b $bf546 */
    if ((int32_t)d0 >= (int32_t)d4)
        goto L_bf546;
L_bf542:
    r->d[0] = 0u;                                          /* 0x0BF542 moveq #$0,d0 */
    r->a[7] += 4u;                                         /* 0x0BF544 rts */
    return 0;
L_bf546:
    wr32(m, a4 + 0x52u, 0u);                               /* 0x0BF546 */
    wr32(m, a4 + 0x56u, 0u);                               /* 0x0BF54A */
    push_long(m, r, 0x000BF552u);                          /* 0x0BF54E bsr $bee60 */
    s_BEE60(m, r);
    push_long(m, r, 0x000BF558u);                          /* 0x0BF552 jsr $c38f0 */
    if (rom_0C38F0(m, r, &cc) < 0)
        return -1;
    r->d[0] = 0xFFFFFFFFu;                                 /* 0x0BF558 moveq #$ff,d0 */
    r->a[7] += 4u;                                         /* 0x0BF55A rts */
    return 0;
L_bf55c:
    wr32(m, a4 + 0x52u, 0u);                               /* 0x0BF55C */
    wr32(m, a4 + 0x56u, 0u);                               /* 0x0BF560 */
    r->d[0] = 0xFFFFFFFFu;                                 /* 0x0BF564 moveq #$ff,d0 */
    r->a[7] += 4u;                                         /* 0x0BF566 rts */
    return 0;
}

/* 0x0C3C44: push the two "jump" display entries for the actor's current
 * descriptor (0x0C3A0E reserves the 0xA4-list object, 0x0C3A90 the
 * 0x150-list one) and run the A4+0xB2/B4 effect countdown. */
static int s_C3C44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0, d0, d1, d2;
    unsigned cc = 0;

    /* 0x0C3C44 tst.w $80(a4) ; 0x0C3C48 beq.w $c3d24 */
    if (rd16(m, a4 + 0x80u) == 0u)
        goto L_C3D24;
    /* 0x0C3C4C bftst ([$9c,a4],$20){12:1} ; 0x0C3C56 beq.w $c3d24 */
    if (memory_field(m, rd32(m, a4 + 0x9Cu) + 0x20u, 12, 1) == 0u)
        goto L_C3D24;
    /* 0x0C3C5A bsr.w $c3a0e ; 0x0C3C5E beq.w $c3d24 */
    push_long(m, r, 0x000C3C5Eu);
    if (rom_0C3A0E(m, r, &cc) < 0)
        return -1;
    if ((uint16_t)r->d[0] == 0u)
        goto L_C3D24;
    /* 0x0C3C62..0x0C3C70: template pair 5 at the actor's box origin */
    d2 = set_word(r->d[2], rd16(m, a4 + 0x6Au));
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);
    push_word(m, r, 0x0005u);
    push_long(m, r, rd32(m, a4 + 0x9Cu));
    push_long(m, r, 0x000C3C76u);
    if (Ea_0BFA46(m, r) < 0)
        return -1;
    d0 = set_word(r->d[0], rd16(m, r->a[7]));              /* 0x0C3C76 */
    r->a[7] += 2u;
    d1 = set_word(r->d[1], rd16(m, r->a[7]));              /* 0x0C3C78 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                         /* 0x0C3C7A */
    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x0C3C7C add.w $a0(a4),d0 ; 0x0C3C80 add.w $a4(a4),d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0xA0u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0xA4u)));
    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x0C3C84 tst.w $6a(a4) ; 0x0C3C88 bne.b $c3c8e */
    if (rd16(m, a4 + 0x6Au) == 0u)
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 4u));  /* 0x0C3C8A subq.w #$4 */
    else
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 4u));  /* 0x0C3C8E addq.w #$4 */
    r->d[0] = d0;
    a0 = r->a[0];
    wr16(m, a0 + 0x08u, (uint16_t)d0);                     /* 0x0C3C90 */
    wr16(m, a0 + 0x0Cu, (uint16_t)d1);                     /* 0x0C3C94 */
    wr8(m, a0 + 0x01u, (uint8_t)(d2 & 0xFFu));             /* 0x0C3C98 move.b d2 */
    wr16(m, a0 + 0x16u, rd16(m, a4 + 0xB2u));              /* 0x0C3C9C */
    wr32(m, a0 + 0x04u, 0x000C4234u);                      /* 0x0C3CA2 */
    wr16(m, a4 + 0x82Cu, (uint16_t)d0);                    /* 0x0C3CAA */
    wr16(m, a4 + 0x82Eu, (uint16_t)d1);                    /* 0x0C3CAE */
    /* 0x0C3CB2 bsr.w $c3a90 ; 0x0C3CB6 beq.b $c3d0c */
    push_long(m, r, 0x000C3CB6u);
    if (rom_0C3A90(m, r, &cc) < 0)
        return -1;
    if ((uint16_t)r->d[0] != 0u) {
        /* 0x0C3CB8..0x0C3CC6: template pair 6 */
        d2 = set_word(r->d[2], rd16(m, a4 + 0x6Au));
        r->d[2] = d2;
        push_word(m, r, (uint16_t)d2);
        push_word(m, r, 0x0006u);
        push_long(m, r, rd32(m, a4 + 0x9Cu));
        push_long(m, r, 0x000C3CCCu);
        if (Ea_0BFA46(m, r) < 0)
            return -1;
        d0 = set_word(r->d[0], rd16(m, r->a[7]));          /* 0x0C3CCC */
        r->a[7] += 2u;
        d1 = set_word(r->d[1], rd16(m, r->a[7]));          /* 0x0C3CCE */
        r->a[7] += 2u;
        r->a[7] += 4u;                                     /* 0x0C3CD0 */
        r->d[0] = d0;
        r->d[1] = d1;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0xA0u)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0xA4u)));
        /* 0x0C3CDA swap d0 ; 0x0C3CDC swap d1 */
        d0 = (d0 << 16) | (d0 >> 16);
        d1 = (d1 << 16) | (d1 >> 16);
        d0 = set_word(d0, 0x8000u);                        /* 0x0C3CDE/0x0C3CE2 */
        d1 = set_word(d1, 0x8000u);
        r->d[0] = d0;
        r->d[1] = d1;
        a0 = r->a[0];
        wr32(m, a0 + 0x08u, d0);                           /* 0x0C3CE6 */
        wr32(m, a0 + 0x0Cu, d1);                           /* 0x0C3CEA */
        wr8(m, a0 + 0x01u, (uint8_t)(d2 & 0xFFu));         /* 0x0C3CEE */
        wr32(m, a0 + 0x04u, 0x000C446Cu);                  /* 0x0C3CF2 */
        wr16(m, a0 + 0x02u, 0x003Cu);                      /* 0x0C3CFA */
        if (rd16(m, a4 + 0xB2u) != 0u)                     /* 0x0C3D00 beq */
            wr16(m, a0 + 0x02u, 0x0028u);                  /* 0x0C3D06 */
    }
    /* 0x0C3D0C tst.w $b2(a4) ; 0x0C3D10 beq.b $c3d20 */
    if (rd16(m, a4 + 0xB2u) != 0u) {
        uint16_t v = (uint16_t)(rd16(m, a4 + 0xB4u) - 1u); /* 0x0C3D12 subq.w */

        wr16(m, a4 + 0xB4u, v);
        if ((int16_t)v <= 0) {                             /* 0x0C3D16 bgt.b $c3d20 */
            wr16(m, a4 + 0xB4u, 0u);                       /* 0x0C3D18 */
            wr16(m, a4 + 0xB2u, 0u);                       /* 0x0C3D1C */
        }
    }
    r->d[0] = 0xFFFFFFFFu;                                 /* 0x0C3D20 moveq #$ff,d0 */
    r->a[7] += 4u;                                         /* 0x0C3D22 rts */
    return 0;
L_C3D24:
    r->d[0] = 0u;                                          /* 0x0C3D24 moveq #$0,d0 */
    r->a[7] += 4u;                                         /* 0x0C3D26 rts */
    return 0;
}

/* 0x0C39BE: run and compact the A4+0x190 handler list (count A4+0x14E). */
static int s_C39BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp = r->a[7];
    uint32_t a2, a3, d0, d1, d7;

    /* 0x0C39BE movem.l d0-d1/d7/a2-a3,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    wr32(m, r->a[7] + 16u, r->a[3]);

    /* 0x0C39C2 move.w $14e(a4),d7 ; 0x0C39C6 bmi.b $c39fc */
    d7 = rd16(m, a4 + 0x14Eu);
    r->d[7] = set_word(r->d[7], (uint16_t)d7);
    if ((int16_t)d7 >= 0) {
        a3 = a4 + 0x190u;                                  /* 0x0C39C8 lea */
        for (;;) {
            a2 = rd32(m, a3);                              /* 0x0C39CC */
            r->a[2] = a2;
            r->a[3] = a3;
            {
                uint32_t fn = rd32(m, a2 + 4u);            /* 0x0C39CE jsr ([$4,a2]) */
                push_long(m, r, 0x000C39D4u);
                if (fn != 0x000C44CAu || Ea_0C44CA(m, r) < 0)
                    return -1;
            }
            a3 += 4u;                                      /* 0x0C39D4 */
            d7 = (d7 - 1u) & 0xFFFFu;                      /* 0x0C39D6 dbra */
            if (d7 == 0xFFFFu)
                break;
        }
        /* 0x0C39DA..0x0C39F2: drop the null slots */
        d7 = rd16(m, a4 + 0x14Eu);
        a3 = a4 + 0x190u;
        a2 = a3;                                           /* 0x0C39E2 lea.l (a3),a2 */
        d1 = 0xFFFFFFFFu;     /* 0x0C39E4 moveq #$ff,d1 (sign-extended, 0-based count) */
        for (;;) {
            d0 = rd32(m, a3);                              /* 0x0C39E6 move.l (a3)+,d0 */
            a3 += 4u;
            if (d0 != 0u) {
                d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C39EA */
                wr32(m, a2, d0);                           /* 0x0C39EC */
                a2 += 4u;
            }
            d7 = (d7 - 1u) & 0xFFFFu;                      /* 0x0C39EE dbra */
            if (d7 == 0xFFFFu)
                break;
        }
        wr16(m, a4 + 0x14Eu, (uint16_t)d1);                /* 0x0C39F2 */
    } else {
        wr16(m, a4 + 0x14Eu, 0xFFFFu);                     /* 0x0C39FC */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                       /* 0x0C39F6/0x0C3A02 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[3] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;
    return 0;
}


/* 0x0C426A: one state of the panel object at A2. It probes up to five points
 * along the object's velocity (0x0BD546); when all are free it queues the
 * moving 0xC44 marker record on A5+0x1D04 and re-arms A2+4. The impact states
 * (0x0C4122 / 0x0C431E / 0x0C4352) are not translated here.  Ea_0C426A
 * (ea_0C426A.c) does not keep the stack balanced on this path, so this file
 * carries its own faithful copy. */
static int s_C426A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a5 = r->a[5];
    uint32_t d1, d2, d3, d5, d6, a0;
    int8_t flag = (int8_t)rd8(m, a2 + 0x1Cu);
    unsigned cc = 0;

    if (flag < 0)                                          /* 0x0C426E bmi */
        return -1;                                         /* -> 0x0C4122 */
    if (flag > 0)                                          /* 0x0C4272 bgt */
        return -1;                                         /* -> 0x0C4352 */
    r->d[4] = 4u;                                          /* 0x0C4276 moveq #$4,d4 */
    d5 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x10u);   /* 0x0C4278/0x0C4280 */
    d6 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x12u);   /* 0x0C427C/0x0C4282 */
    r->d[5] = d5;
    r->d[6] = d6;
    d5 <<= 2;                                              /* 0x0C4284 lsl.l #$2 */
    d6 <<= 2;                                              /* 0x0C4286 lsl.l #$2 */
    for (;;) {
        /* 0x0C4292 move.w $c(a2),d1 ; move.w $8(a2),d0 ; jsr $bd546 */
        r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0Cu));
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));
        push_long(m, r, 0x000C42A0u);
        if (rom_0BD546(m, r, &cc) < 0)
            return -1;
        if (!(cc & ZERO) && !(cc & NEGATIVE))              /* 0x0C42A0 bgt */
            return -1;                                     /* -> 0x0C431E */
        if (!(cc & ZERO))                                  /* 0x0C42A4 bne */
            return -1;                                     /* -> 0x0C4352 */
        {
            uint16_t d4 = (uint16_t)(r->d[4] - 1u);        /* 0x0C42A8 dbra d4 */

            r->d[4] = set_word(r->d[4], d4);
            if (d4 == 0xFFFFu)
                break;
        }
        wr32(m, a2 + 0x08u, rd32(m, a2 + 0x08u) + d5);     /* 0x0C428A */
        wr32(m, a2 + 0x0Cu, rd32(m, a2 + 0x0Cu) + d6);     /* 0x0C428E */
    }
    /* 0x0C42AC..0x0C431C: queue the marker record and re-arm */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a2 + 0x08u) - rd16(m, a5 + 0x1BC4u)));
    if (rd8(m, a2 + 0x01u) != 0u) {                        /* 0x0C42B4 tst.b ; bne */
        if ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, 0x000C412Au)) /* 0x0C42CA blt */
            return -1;
        d3 = 0u;                                           /* 0x0C42D2 moveq #$0,d3 */
    } else {
        if ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, 0x000C412Cu)) /* 0x0C42BA bgt */
            return -1;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x000Fu));  /* 0x0C42C2 */
        d3 = 1u;                                           /* 0x0C42C6 moveq #$1,d3 */
    }
    r->d[1] = d1;
    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 0x0Cu) - rd16(m, a5 + 0x1BC6u)));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));      /* 0x0C42DC subq.w */
    r->d[2] = d2;
    r->d[0] = 0x0003FBD2u;                                 /* 0x0C42DE move.l */
    if (rd16(m, a2 + 0x16u) != 0u)                         /* 0x0C42E4 beq */
        r->d[0] = 0x0003FBEAu;                            /* 0x0C42EA */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {                     /* 0x0C42F0 beq */
        a0 = rd32(m, a5 + 0x1D04u);                        /* 0x0C42F6 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C42FA */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);               /* 0x0C42FC */
        a0 -= 2u; wr16(m, a0, 0x0044u);                    /* 0x0C42FE */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);               /* 0x0C4302 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);               /* 0x0C4304 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C4306 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C4308 */
        a0 -= 4u; wr32(m, a0, r->d[0]);                    /* 0x0C430A */
        wr16(m, a5 + 0x1CF2u,                              /* 0x0C0C430C subq.w */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                         /* 0x0C4310 */
        r->a[0] = a0;
    }
    wr32(m, a2 + 0x04u, 0x000C426Au);                      /* 0x0C4314 */
    r->a[7] += 4u;                                         /* 0x0C431C rts */
    return 0;
}

/* 0x0C3EDA: kill the object A2 and clear its slot A3. */
static void h_C3EDA(const f3mem_t *m, uint32_t a2, uint32_t a3)
{
    wr32(m, a3, 0u);                                       /* 0x0C3EDA clr.l (a3) */
    wr16(m, a2, 0u);                                       /* 0x0C3EDC clr.w (a2) */
}

/* 0x0C412E: unlink A2 from the A4+0x10C handler list (count at A4+0x108).
 * Leaves A0 just past the slot it stopped on and D0 at the remaining count. */
static void h_C412E(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a2)
{
    uint32_t a0 = a4 + 0x010Cu;                            /* 0x0C412E */
    uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0108u)); /* 0x0C4132 */
    for (;;) {
        uint32_t v = rd32(m, a0);                          /* 0x0C4136 cmpa.l (a0)+ */
        a0 += 4u;
        if (v == a2) {                                     /* 0x0C4138 bne */
            wr32(m, a0 - 4u, 0u);                          /* 0x0C413A clr.l -4(a0) */
            break;
        }
        if ((uint16_t)d0 == 0u)                            /* 0x0C4140 dbra */
            break;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
    }
    r->a[0] = a0;
    r->d[0] = d0;
}

/* 0x0C408A: one frame of the "shoot out of the wall" effect at A2. It counts
 * A2+0x14 down, steps to the next 8-byte record of the ROM table at 0x0C41AC
 * (a negative record pointer ends the effect), reloads A2+0x14 from the record,
 * pushes the 0x44 display entry for the record's descriptor and re-arms. */
static void h_C408A(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t a3,
                    uint32_t a5)
{
    uint32_t d0, d1, d2, d3, a0 = r->a[0], a1 = r->a[1];
    uint16_t v;

    v = (uint16_t)(rd16(m, a2 + 0x0014u) - 1u);            /* 0x0C408A */
    wr16(m, a2 + 0x0014u, v);
    if ((int16_t)v > 0)                                    /* 0x0C408E bgt */
        goto L_C40AA;
    wr16(m, a2 + 0x0002u, (uint16_t)(rd16(m, a2 + 0x0002u) + 1u)); /* 0x0C4090 */
    d0 = set_word(r->d[0], rd16(m, a2 + 0x0002u));         /* 0x0C4094 */
    if ((int32_t)rd32(m, 0x000C41ACu + (uint32_t)(int32_t)(int16_t)d0 * 8u) < 0)
        goto L_C3EDA;                                      /* 0x0C40A0 bmi */
    wr16(m, a2 + 0x0014u,                                 /* 0x0C40A4 */
         rd16(m, 0x000C41ACu + (uint32_t)(int32_t)(int16_t)d0 * 8u + 4u));

L_C40AA:
    d0 = set_word(r->d[0], rd16(m, a2 + 0x0002u));         /* 0x0C40AA */
    /* 0x0C40AE lea ([$c41ac,pc,d0.w*8]),a1: memory indirect, so A1 is the
     * descriptor long stored in the record. */
    a1 = rd32(m, 0x000C41ACu + (uint32_t)(int32_t)(int16_t)d0 * 8u);
    d1 = set_word(r->d[1], 0u);                            /* 0x0C40B6 moveq #0,d1 */
    d1 = (d1 & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 0x0001u); /* 0x0C40B8 */
    d2 = set_word(r->d[2], rd16(m, a2 + 0x0008u));         /* 0x0C40BC */
    d3 = set_word(r->d[3], rd16(m, a2 + 0x000Cu));         /* 0x0C40C0 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC4u))); /* 0x0C40C4 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - rd16(m, a5 + 0x1BC6u))); /* 0x0C40C8 */
    if (rd8(m, a2 + 0x001Fu) != 0u) {                      /* 0x0C40CC beq */
        a0 = rd32(m, a2 + 0x0018u);                        /* 0x0C40D2 */
        d0 = set_word(r->d[0], rd16(m, a0 + 0x001Au));     /* 0x0C40D6 */
        wr16(m, a2 + 0x000Cu,                              /* 0x0C40DA add.w d0,$c(a2) */
             (uint16_t)(rd16(m, a2 + 0x000Cu) + (uint16_t)d0));
    }
    if (rd8(m, a2 + 0x0001u) == 0u)                        /* 0x0C40DE bne */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x0010u)); /* 0x0C40E6 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 0x001Bu)); /* 0x0C40EA */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {                     /* 0x0C40EE beq */
        a0 = rd32(m, a5 + 0x1D08u);                        /* 0x0C40F4 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C40F8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);               /* 0x0C40FC */
        a0 -= 2u; wr16(m, a0, 0x0044u);                    /* 0x0C40FE */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);               /* 0x0C4102 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);               /* 0x0C4104 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C4106 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C410A */
        a0 -= 4u; wr32(m, a0, a1);                         /* 0x0C410E */
        wr16(m, a5 + 0x1CF4u,                              /* 0x0C4110 */
             (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);                         /* 0x0C4114 */
    }
    wr32(m, a2 + 0x0004u, 0x000C408Au);                    /* 0x0C4118 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[0] = a0; r->a[1] = a1;
    return;

L_C3EDA:
    /* 0x0C4126 bra.w $c3eda */
    r->d[0] = d0;
    h_C3EDA(m, a2, a3);
}

/* 0x0C3EEA: drop the object and its A4+0x10C entry, then kill the slot. */
static void h_C3EEA(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t a3, uint32_t a4)
{
    h_C412E(m, r, a4, a2);                                 /* 0x0C3EEA bsr.w */
    h_C3EDA(m, a2, a3);                                    /* 0x0C3EEE bra */
}

static int s_C393C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0, d1, d2, d7, a2, a3;
    uint32_t tgt;

    /* 0x0C393C movem.l d0-d1/d7/a2-a3,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    d7 = set_word(r->d[7], rd16(m, a4 + 0x014Cu));         /* 0x0C3940 */
    if ((int16_t)d7 < 0)                                   /* 0x0C3944 bmi */
        goto L_C39B2;
    a3 = a4 + 0x0150u;                                     /* 0x0C3946 */
    a3 += (uint32_t)(int32_t)(int16_t)d7 * 4u;             /* 0x0C394A */

    for (;;) {
        /* 0x0C394E */
        d0 = rd32(m, a3);
        if ((int32_t)d0 > 0) {                             /* 0x0C3950 ble */
            a2 = d0;                                       /* 0x0C3952 */
            d0 = rd32(m, a2 + 0x0004u);                    /* 0x0C3954 */
            if ((int32_t)d0 > 0) {                         /* 0x0C3958 ble */
                tgt = d0;
                push_long(m, r, 0x000C395Eu);              /* 0x0C395A jsr (d0) */
                if (tgt == 0x000C3EE0u) {
                    wr32(m, a2 + 0x0004u, 0x000C3EEAu);    /* 0x0C3EE0 */
                    r->a[7] += 4u;
                } else if (tgt == 0x000C3EEAu) {
                    h_C3EEA(m, r, a2, a3, a4);
                    r->a[7] += 4u;
                } else if (tgt == 0x000C408Au) {
                    h_C408A(m, r, a2, a3, a5);
                    r->a[7] += 4u;
                } else if (tgt == 0x000C426Au) {
                    if (s_C426A(m, r) < 0)
                        return -1;
                } else if (tgt == 0x000C4234u) {
                    /* the jump entry 0x0C3C44 pushes on its 0xA4 objects */
                    if (Ea_0C4234(m, r) < 0)
                        return -1;
                } else {
                    return -1;                             /* target not translated */
                }
            }
        }
        a3 -= 4u;                                          /* 0x0C395E */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));  /* 0x0C3960 dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    /* 0x0C3964: compact the A4+0x150 list */
    d7 = set_word(r->d[7], rd16(m, a4 + 0x014Cu));
    a3 = a4 + 0x0150u;                                     /* 0x0C3968 */
    a2 = a3;                                               /* 0x0C396C */
    d1 = set_word(r->d[1], 0xFFFFu);                       /* 0x0C396E moveq #-1,d1 */
    for (;;) {
        d0 = rd32(m, a3);                                  /* 0x0C3970 move.l (a3)+,d0 */
        a3 += 4u;
        if (d0 != 0u) {                                    /* 0x0C3972 beq */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C3974 */
            wr32(m, a2, d0);                               /* 0x0C3976 move.l d0,(a2)+ */
            a2 += 4u;
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));  /* 0x0C3978 dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    wr16(m, a4 + 0x014Cu, (uint16_t)d1);                   /* 0x0C397C */

    /* 0x0C3980: compact the A4+0x10C list */
    d1 = set_word(d1, 0xFFFFu);                            /* 0x0C3980 moveq #-1,d1 */
    d2 = 0xFFFFFFFFu;                                /* 0x0C3982 moveq #-1,d2 */
    d7 = set_word(r->d[7], rd16(m, a4 + 0x0108u));         /* 0x0C3984 */
    if ((int16_t)d7 < 0)                                   /* 0x0C3988 bmi */
        goto L_C39A2;
    a3 = a4 + 0x010Cu;                                     /* 0x0C398A */
    a2 = a3;                                               /* 0x0C398E */
    for (;;) {
        d0 = rd32(m, a3);                                  /* 0x0C3990 move.l (a3)+,d0 */
        a3 += 4u;
        if (d0 != 0u) {                                    /* 0x0C3992 beq */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C3994 */
            wr32(m, a2, d0);                               /* 0x0C3996 move.l d0,(a2)+ */
            a2 += 4u;
            d2 = (d2 & 0xFFFFFF00u)                        /* 0x0C3998 sub.b $1d(d0),d2 */
                 | (((d2 & 0xFFu) - (uint32_t)rd8(m, d0 + 0x001Du)) & 0xFFu);
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));  /* 0x0C399E dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

L_C39A2:
    d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)(uint8_t)d2); /* 0x0C39A2 ext.w d2 */
    wr16(m, a4 + 0x0108u, (uint16_t)d1);                   /* 0x0C39A4 */
    wr16(m, a4 + 0x010Au, (uint16_t)d2);                   /* 0x0C39A8 */
    r->d[2] = d2;
    goto L_restore;

L_C39B2:
    wr16(m, a4 + 0x014Cu, 0xFFFFu);                        /* 0x0C39B2 */

L_restore:
    /* 0x0C39AC / 0x0C39B8 movem.l (a7)+,d0-d1/d7/a2-a3 */
    d0 = rd32(m, r->a[7] + 0u);
    d1 = rd32(m, r->a[7] + 4u);
    d7 = rd32(m, r->a[7] + 8u);
    a2 = rd32(m, r->a[7] + 12u);
    a3 = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x0C3932: the two per-frame list ticks, 0x0C393C then 0x0C39BE. */
static int s_C3932(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C3936u);                          /* 0x0C3932 bsr */
    if (s_C393C(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C393Au);                          /* 0x0C3936 bsr */
    return s_C39BE(m, r);
}

/* 0x0BE3A8: (re)arm the actor as "alive, display enabled". */
static int s_BE3A8(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4], 1u);                                  /* 0x0BE3A8 */
    wr16(m, r->a[4] + 2u, 1u);                             /* 0x0BE3AC */
    wr32(m, r->a[4] + 8u, 0x000BE3BCu);                    /* 0x0BE3B2 */
    r->a[7] += 4u;                                         /* 0x0BE3BA rts */
    return 0;
}

/* 0x0BE3BC: kill the actor, hand its sprite list back to the pool and drop
 * into the 0x0BE400 step with A4+0x836 pointing at the escape table. */
static int s_BE3BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4, 0xFFFFu);                                  /* 0x0BE3BC */
    push_long(m, r, 0x000BE3C4u);                          /* 0x0BE3C0 bsr $be9d2 */
    if (Ea_0BE9D2(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x836u, 0x000BE772u);                     /* 0x0BE3C4 */
    wr16(m, a4 + 0x83Au, 0x0019u);                         /* 0x0BE3CC */
    return s_BE400(m, r);                                  /* 0x0BE3D2 bra.w */
}

/* ---- 0x0C00A2 (verified source copy, entry-CCR corrected) ---- */

/* ROM 0x0C00A2: one frame of the elevator-door/step object at A4. Arms the
 * A4+0xA8/0xAA copy of the mode and cell pointer, bumps the per-frame counter
 * A4+0x834 and counts A4+0x84 down; while it is still positive the frame ends
 * there. Otherwise it advances the A4+0x82 record index inside the cell list
 * *(*(A4+0x72)), flips A4+0x6A when the previous frame flagged 0x7C, switches
 * A4+0x72/0x76 to the newly selected record, re-resolves the cell at
 * A4+0xB2 into A4+0x9C, seeds the frame timer from the cell's +4 word and
 * refreshes the corner pairs (0x0BFA96), the eased target box (0x0C019E) and
 * the collision box (0x0C04A2). The saved CCR decides whether the closing
 * block re-anchors A4+0xAA/0xBA/0xBE/0x83E from the side-4 corner. */

static uint32_t swap32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* 0x0BFA46: read the packed signed-byte cell offset of side `side` from the
 * table at `tbl` (+0xA + side*2, high byte = x, low byte = y) and mirror x
 * inside the sprite cell when the attribute word is non-zero. */
static void h_BFA46(const f3mem_t *m, uint32_t tbl, uint16_t side, uint16_t attr,
                    uint32_t *xp, uint32_t *yp)
{
    uint32_t d0 = 0u, d1 = 0u, d2 = side;

    if ((int16_t)side >= 0) {
        if ((uint16_t)side <= 3u && attr != 0u)   /* 0x0BFA58 cmpi #3 ; bhi */
            d2 = (uint16_t)(side ^ 1u);           /* 0x0BFA64 eori.w #1,d2 */
        /* 0x0BFA68 move.w $a(a0,d2.w*2),d1 (extension 0x220A: scale 2) */
        d1 = rd16(m, tbl + 0x000Au + (uint32_t)(int16_t)d2 * 2u);
        /* 0x0BFA6C bfexts d1{16:8},d0 ; 0x0BFA70 ext.w d1 */
        d0 = (uint32_t)(int32_t)(int16_t)(int8_t)((d1 >> 8) & 0xFFu);
        d1 = (uint32_t)(int32_t)(int16_t)(int8_t)(d1 & 0xFFu);
    }
    if (attr != 0u) {                             /* 0x0BFA72 tst.w $1a(a7) */
        uint32_t t;

        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(0u - (uint16_t)d0);  /* neg.w */
        t = rd16(m, rd32(m, tbl) + 2u);           /* 0x0BFA7A move.w ([a0],$2),d2 */
        t = (uint16_t)((t + 1u) << 4);
        t = (uint16_t)(t - 1u);
        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)((uint16_t)d0 + (uint16_t)t);
    }
    *xp = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    *yp = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
}

/* 0x0BFA96: refresh the five cell corner pairs A4+0xD2..0xE4 from A4+0x9C.
 * Leaves D3 = *(A4+0x9C) and D4 = (D4 & 0xFFFF0000)|word(A4+0x6A) behind, and
 * the caller's 0x0C04A2 uses that D4 as its second side. */
static void h_BFA96(const f3mem_t *m, uint32_t a4, uint32_t *d3p, uint32_t *d4p)
{
    uint32_t side, x, y;

    if (rd16(m, a4 + 0x080u) == 0u)               /* 0x0BFA96 tst.w $80(a4) */
        return;
    *d3p = rd32(m, a4 + 0x09Cu);                  /* 0x0BFA9E move.l $9c(a4),d3 */
    *d4p = set_word(*d4p, rd16(m, a4 + 0x06Au));  /* 0x0BFAA2 move.w $6a(a4),d4 */
    for (side = 0u; side < 5u; ++side) {          /* 0x0BFAA6..0x0BFB18 */
        h_BFA46(m, *d3p, (uint16_t)side, (uint16_t)*d4p, &x, &y);
        wr16(m, a4 + 0x0D2u + side * 4u, (uint16_t)x);
        wr16(m, a4 + 0x0D4u + side * 4u, (uint16_t)y);
    }
}

/* 0x0C04A2: refresh the collision box A4+0x8E..0x94; D4 = the side value. */
static void h_C04A2(const f3mem_t *m, uint32_t a4, uint32_t *d0p, uint32_t *d1p,
                    uint32_t *d2p, uint32_t *d3p, uint32_t *d4p)
{
    uint32_t d0 = *d0p, d1 = *d1p, d2 = *d2p, d3 = *d3p, d4 = *d4p, a0, x, y;

    /* 0x0C04A2 tst.w ([$72,a4],$c) */
    if (rd16(m, rd32(m, a4 + 0x072u) + 0x0Cu) != 0u) {
        a0 = rd32(m, a4 + 0x09Cu) + 0x1Cu;                 /* 0x0C04AC */
        d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)rd8(m, a0));      /* 0x0C04B4 */
        d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u)); /* 0x0C04B6 */
        d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)(rd16(m, a0 + 2u) & 0xFFu)); /* 0x0C04BE */
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);     /* 0x0C04C0 */
        d0 = set_word(d0, asr16((uint16_t)d0, 1));          /* 0x0C04C2 */
        if (rd16(m, a4 + 0x06Au) != 0u) {                   /* 0x0C04C4 */
            a0 = rd32(m, rd32(m, a4 + 0x09Cu));             /* 0x0C04CA double load */
            d1 = set_word(d1, (uint16_t)(rd16(m, a0 + 2u) + 1u));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1));
        }
        wr16(m, a4 + 0x08Eu, (uint16_t)d0);
        wr16(m, a4 + 0x090u, (uint16_t)d2);
        wr16(m, a4 + 0x092u, (uint16_t)d0);
        wr16(m, a4 + 0x094u, (uint16_t)d2);
        *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4;
        return;
    }
    d3 = rd16(m, rd32(m, a4 + 0x09Cu) + 8u);               /* 0x0C04F0 */
    if ((uint16_t)d3 <= 3u) {                              /* 0x0C04F8 bhi */
        if (rd16(m, a4 + 0x06Au) != 0u)
            d3 = (uint16_t)(d3 ^ 1u);
    }
    h_BFA46(m, rd32(m, a4 + 0x09Cu), (uint16_t)d3, rd16(m, a4 + 0x06Au), &x, &y);
    d0 = set_word(d0, (uint16_t)x);                        /* 0x0C0518 */
    d1 = set_word(d1, (uint16_t)y);                        /* 0x0C051A */
    d2 = set_word(d2, rd16(m, a4 + 0x0E6u));   /* 0x0C051E move.w $e6(a4),d2 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
        d2 = set_word(d2, rd16(m, a4 + 0x0EEu));
    if ((int16_t)d0 < (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0530 move.w d2,d0 */
    d2 = set_word(d2, rd16(m, a4 + 0x0E8u));   /* 0x0C0532 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
        d2 = set_word(d2, rd16(m, a4 + 0x0F0u));
    if ((int16_t)d0 > (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0544 */
    wr16(m, a4 + 0x08Eu, (uint16_t)d0);
    wr16(m, a4 + 0x090u, (uint16_t)d1);
    if ((uint16_t)d4 <= 3u) {                              /* 0x0C054E bhi $c0598 */
        d4 = set_word(d4, (uint16_t)(d4 ^ 1u));            /* 0x0C0556 eori.w */
        h_BFA46(m, rd32(m, a4 + 0x09Cu), (uint16_t)d4, rd16(m, a4 + 0x06Au), &x, &y);
        d0 = set_word(d0, (uint16_t)x);                        /* 0x0C056A */
        d1 = set_word(d1, (uint16_t)y);                        /* 0x0C056C */
        d2 = set_word(d2, rd16(m, a4 + 0x0E6u));   /* 0x0C051E move.w $e6(a4),d2 */
        if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
            d2 = set_word(d2, rd16(m, a4 + 0x0EEu));
        if ((int16_t)d0 < (int16_t)d2)
            d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0530 move.w d2,d0 */
        d2 = set_word(d2, rd16(m, a4 + 0x0E8u));   /* 0x0C0532 */
        if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
            d2 = set_word(d2, rd16(m, a4 + 0x0F0u));
        if ((int16_t)d0 > (int16_t)d2)
            d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0544 */
    }
    wr16(m, a4 + 0x092u, (uint16_t)d0);
    wr16(m, a4 + 0x094u, (uint16_t)d1);
    *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4;
}

static int s_C00A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    /* 0x0C00B0 move.l $9c(a4),$aa(a4) sets the flags the 0x0C00B6 save
     * carries; only Z matters downstream (0x0C0156 bne). */
    uint16_t ccr = (uint16_t)((rd32(m, a4 + 0x009Cu) == 0u) ? 0x04u : 0x00u);

    wr16(m, a4 + 0x07Eu, 0u);                            /* 0x0C00A2 clr.w $7e(a4) */
    wr16(m, a4 + 0x080u, 0u);                            /* 0x0C00A6 clr.w $80(a4) */
    wr16(m, a4 + 0x0A8u, rd16(m, a4 + 0x06Au));          /* 0x0C00AA */
    wr32(m, a4 + 0x0AAu, rd32(m, a4 + 0x09Cu));          /* 0x0C00B0 */

    push_word(m, r, ccr);                                /* 0x0C00B6 move.w ccr,-(a7) */

    wr16(m, a4 + 0x834u, (uint16_t)(rd16(m, a4 + 0x834u) + 1u)); /* 0x0C00B8 */
    {
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x084u) - 1u); /* 0x0C00BC subq.w */

        wr16(m, a4 + 0x084u, t);
        if ((int16_t)t <= 0) {                           /* 0x0C00C0 bgt.w $c0154 */
            wr16(m, a4 + 0x080u, 0xFFFFu);               /* 0x0C00C4 */
            wr16(m, a4 + 0x082u, (uint16_t)(rd16(m, a4 + 0x082u) + 1u)); /* 0x0C00CA */
            d0 = set_word(d0, rd16(m, a4 + 0x082u));     /* 0x0C00CE */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 16); /* 0x0C00D2 muls.w #$10 */
            a0 = rd32(m, rd32(m, a4 + 0x072u));          /* 0x0C00D6 memory indirect */
            /* 0x0C00DC tst.w (a0,d0.w) ; 0x0C00E0 bpl.b $c011a */
            if ((int16_t)rd16(m, a0 + (uint32_t)(int16_t)(uint16_t)d0) < 0) {
                if (rd16(m, a4 + 0x07Cu) != 0u)          /* 0x0C00E2 */
                    wr16(m, a4 + 0x06Au,                   /* 0x0C00E8 eori.w #1 */
                         (uint16_t)(rd16(m, a4 + 0x06Au) ^ 1u));
                wr16(m, a4 + 0x07Cu, 0u);                /* 0x0C00EE */
                d0 = 0u;                                 /* 0x0C00F2 moveq #$0 */
                a0 = rd32(m, a4 + 0x076u);               /* 0x0C00F4 */
                wr32(m, a4 + 0x072u, a0);                /* 0x0C00F8 */
                wr32(m, a4 + 0x076u, rd32(m, a0 + 8u));  /* 0x0C00FC */
                wr16(m, a4 + 0x082u, 0u);                /* 0x0C0102 */
                a0 = rd32(m, rd32(m, a4 + 0x072u));      /* 0x0C0106 */
                wr16(m, a4 + 0x07Eu, 0xFFFFu);           /* 0x0C010C */
                wr16(m, a4 + 0x834u, 0u);                /* 0x0C0112 */
                wr16(m, a4 + 0x07Au, 0u);                /* 0x0C0116 */
            }
            a0 += (uint32_t)(int16_t)(uint16_t)d0;       /* 0x0C011A adda.w d0,a0 */
            wr32(m, a4 + 0x0AEu, a0);                    /* 0x0C011C */
            d1 = set_word(d1, rd16(m, a4 + 0x0B2u));     /* 0x0C0120 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2)); /* 0x0C0124 lsl.w #2 */
            a0 = rd32(m, a0 + (uint32_t)(int16_t)(uint16_t)d1); /* 0x0C0126 */
            wr32(m, a4 + 0x09Cu, a0);                    /* 0x0C012A */
            /* 0x0C012E bftst $20(a0){10:1} ; sne.b d0 ; andi.w #$1,d0 -
             * bit offset 10 from the MSB of the byte at A0+0x20: byte 1,
             * third bit -> mask 0x20 */
            d0 = ((rd8(m, a0 + 0x21u) & 0x20u) != 0u) ? 1u : 0u;
            wr16(m, a4 + 0x07Cu,                          /* 0x0C013A or.w d0,$7c(a4) */
                 (uint16_t)(rd16(m, a4 + 0x07Cu) | (uint16_t)d0));
            wr16(m, a4 + 0x084u, rd16(m, a0 + 4u));      /* 0x0C013E */
            {
                uint32_t a0saved = a0;

                push_long(m, r, a0);                     /* 0x0C0144 move.l a0,-(a7) */
                h_BFA96(m, a4, &d3, &d4);                /* 0x0C0146 bsr $bfa96 */
                /* 0x0C014A bsr $c019e - the callee works on the live register
                 * file, so hand it the current D0-D4/A0 and read them back. */
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
                r->d[3] = d3; r->d[4] = d4; r->a[0] = a0;
                push_long(m, r, 0x0C014Eu);
                Ea_0C019E(m, r);
                d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
                d3 = r->d[3]; d4 = r->d[4]; a0 = r->a[0];
                h_C04A2(m, a4, &d0, &d1, &d2, &d3, &d4); /* 0x0C014E bsr $c04a2 */
                a0 = a0saved;                            /* 0x0C0152 movea.l (a7)+,a0 */
            }
        }
    }

    r->a[7] += 2u;                                       /* 0x0C0154 move.w (a7)+,ccr */
    if ((ccr & 0x04u) != 0u) {                           /* 0x0C0156 bne.b $c0194 */
        uint32_t x, y;

        wr32(m, a4 + 0x0AAu, a0);                        /* 0x0C0158 */
        d0 = 4u;                                         /* 0x0C015C moveq #$4,d0 */
        /* 0x0C015E..0x0C016A jsr $bfa46 (tbl, side 4, attr $6a) */
        h_BFA46(m, rd32(m, a4 + 0x09Cu), 4u, rd16(m, a4 + 0x06Au), &x, &y);
        d0 = set_word(d0, (uint16_t)x);                  /* 0x0C0170 move.w (a7)+,d0 */
        d1 = set_word(d1, (uint16_t)y);                  /* 0x0C0172 move.w (a7)+,d1 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0A0u))); /* 0x0C0176 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0A4u))); /* 0x0C017A */
        wr16(m, a4 + 0x0BAu, (uint16_t)d0);              /* 0x0C017E */
        wr16(m, a4 + 0x0BEu, (uint16_t)d1);              /* 0x0C0182 */
        d1 = set_word(d1, (uint16_t)d0);                 /* 0x0C0186 move.w d0,d1 */
        d0 = swap32(d0);                                 /* 0x0C0188 swap d0 */
        d0 = set_word(d0, (uint16_t)d1);                 /* 0x0C018A move.w d1,d0 */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C018C */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C0190 */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;                                  /* 0x0C0194 rts */
    return 0;
}

/* ---- 0x0C2BFA per-frame script body (jump target of the A4+0x72 record) ---- */

/* ROM 0x0C2BFA: per-frame driver for the object at A4: a mode gate at the top,
 * then the movement/pose sub-steps, the "can it walk" tests (0x0C216E /
 * 0x0C20D6) with their pose changes, and the closing 0x0C2416 / 0x0C2706 /
 * 0x0C24D4 chain. */

/* A callee that returns < 0 reached a path the project has not decompiled
 * yet; hand that up instead of continuing on a half-run register file. */
#define RC(x) do { if ((x) < 0) return -1; } while (0)

/* ---------------------------------------------------------------- helpers */

/* 0xCMP2-style bounds test: true when v is outside the signed word pair at
 * ea (lower) / ea+2 (upper), i.e. when CMP2 would leave carry set. */
static int outside16(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, ea) ||
           (int16_t)v > (int16_t)rd16(m, ea + 2u);
}

/* What 0x0BD546 leaves in D0 (and therefore in the condition codes):
 * TILE - D0 = 0xFFFF, N=1; NONE - D0 = 0, Z=1; BOX1/BOX2 - D0 = 1/2. */
enum { BD546_TILE, BD546_NONE, BD546_BOX1, BD546_BOX2 };

/* 0x0BD546: find the object under (D0.w, D1.w). 0x0BD516 probes the map tile
 * and, when its bit is set, 0x0BD546 returns D0 = 0xFFFF with N set;
 * otherwise it walks the 0x41B81C list (count at 0x41B818), comparing (D0,D1)
 * against each object's body box and its optional extra box. */
static int h_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t in_d0 = r->d[0], in_d1 = r->d[1];
    uint32_t d0, d1, a0, a1, d2;
    uint16_t c;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr 0xBD516 */
    push_word(m, r, (uint16_t)in_d1);
    push_word(m, r, (uint16_t)in_d0);
    push_long(m, r, 0x000BD54Cu);
    (void)Ea_0BD516(m, r);                               /* never returns < 0 */

    /* 0x0BD54C movem.w (a7)+,d0-d1: both registers come back from their low
     * words and MOVEM.W to a data register sign-extends the word. */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    a0 = r->a[0];

    if ((uint16_t)d0 != 0u) {                            /* 0x0BD550 bne */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[7] += 4u;                                   /* 0x0BD59C rts */
        return BD546_TILE;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {               /* 0x0BD552 tst.w ; bmi */
        r->d[0] = 0u;                                    /* 0x0BD59A moveq #$0,d0 */
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[7] += 4u;
        return BD546_NONE;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7): both are restored on every exit, so the
     * frame lives in locals (r->d[2] / r->a[1] never change). */
    d2 = rd16(m, 0x41B818u);                             /* 0x0BD55E move.w */
    a1 = 0x41B81Cu;                                      /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                                /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!outside16(m, a0 + 0x34u, (uint16_t)d0)) {   /* 0x0BD56C cmp2.w ; bcs */
            if (!outside16(m, a0 + 0x3Cu, (uint16_t)d1)) { /* 0x0BD574 cmp2.w ; bcc */
                r->d[0] = 1u;                            /* 0x0BD5AA moveq #$1,d0 */
                r->d[1] = d1;
                r->a[0] = a0;
                r->a[7] += 4u;
                return BD546_BOX1;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u) {                 /* 0x0BD57C tst.l ; beq */
            if (!outside16(m, a0 + 0x24u, (uint16_t)d0)) { /* 0x0BD582 cmp2.w ; bcs */
                if (!outside16(m, a0 + 0x2Cu, (uint16_t)d1)) { /* 0x0BD58A cmp2.w ; bcc */
                    r->d[0] = 2u;                        /* 0x0BD5A2 moveq #$2,d0 */
                    r->d[1] = d1;
                    r->a[0] = a0;
                    r->a[7] += 4u;
                    return BD546_BOX2;
                }
            }
        }
        c = (uint16_t)d2;                                /* 0x0BD592 dbra d2,0x0BD56A */
        if (c == 0u)
            break;
        d2 = (uint16_t)(c - 1u);
    }
    r->d[0] = 0u;                                        /* 0x0BD59A moveq #$0,d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                       /* 0x0BD59C rts */
    return BD546_NONE;
}

/* 0x0C03F6: second entry of the 0x0C03F0 handler (and handler 2 of the
 * 0x0C03CC table): step the A4+0xA0/A4+0xA4 position words by the pose
 * deltas at [A4+0x9C]+0x22 / +0x26, then drop the residual motion while the
 * object is not falling. */
static int s_C03F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = set_word(r->d[0], rd16(m, rd32(m, a4 + 0x9Cu) + 0x22u)); /* 0x0C03F6 */

    if (rd16(m, a4 + 0x6Au) != 0u)                       /* 0x0C03FE tst.w ; beq */
        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));          /* 0x0C0404 neg.w */
    wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) + (uint16_t)d0)); /* 0x0C0406 add.w */

    d0 = set_word(d0, rd16(m, rd32(m, a4 + 0x9Cu) + 0x26u)); /* 0x0C040A */
    wr16(m, a4 + 0xA4u, (uint16_t)(rd16(m, a4 + 0xA4u) + (uint16_t)d0)); /* 0x0C0412 */

    r->d[0] = d0;
    if ((int16_t)rd16(m, a4 + 0x86u) >= 0) {             /* 0x0C0416 tst.w ; bmi */
        wr32(m, a4 + 0xC2u, 0u);                         /* 0x0C041C clr.l */
        wr32(m, a4 + 0xC6u, 0u);                         /* 0x0C0420 clr.l */
    }
    r->a[7] += 4u;                                       /* 0x0C0424 rts */
    return 0;
}

/* 0x0C0488: handler 1 of the 0x0C03CC table: integrate the stored motion
 * vectors A4+0xC2 / A4+0xC6 into A4+0xA0 / A4+0xA4, ramping the vertical one
 * by 0x2000 per frame. */
static int s_C0488(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr32(m, a4 + 0xC6u, rd32(m, a4 + 0xC6u) + 0x2000u);  /* 0x0C0488 addi.l */
    d0 = rd32(m, a4 + 0xC2u);                            /* 0x0C0490 */
    wr32(m, a4 + 0xA0u, rd32(m, a4 + 0xA0u) + d0);       /* 0x0C0494 */
    d0 = rd32(m, a4 + 0xC6u);                            /* 0x0C0498 */
    wr32(m, a4 + 0xA4u, rd32(m, a4 + 0xA4u) + d0);       /* 0x0C049C */
    r->d[0] = d0;
    r->a[7] += 4u;                                       /* 0x0C04A0 rts */
    return 0;
}

/* 0x0C03CC: dispatch on bits 1..0 of the word at [A4+0x9C]+0x20 (bfextu
 * ([$9c,a4],$20){14:2}). The ROM jump-table sits at 0x0C03E0:
 *   0 -> 0x0C03F0  1 -> 0x0C0488  2 -> 0x0C03F6  3 -> 0x0C0426
 * The entries are code pointers reached with jmp (a0), so the chosen handler
 * returns straight to 0x0C03CC's caller (tail jump, no extra return address). */
static int s_C03CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = rd16(m, rd32(m, r->a[4] + 0x9Cu) + 0x20u) & 3u; /* 0x0C03CC */

    r->d[0] = idx;                                       /* bfextu zero-fills D0 */
    switch (idx) {
    case 0:
        RC(Ea_0C03F0(m, r));                             /* 0x0C03F0 */
        return 0;
    case 1:
        return s_C0488(m, r);                            /* 0x0C0488 */
    case 2:
        return s_C03F6(m, r);                            /* 0x0C03F6 */
    default:
        RC(Ea_0C0426(m, r));                             /* 0x0C0426 */
        return 0;
    }
}

/* 0x0C0196: when A4+0x7E is clear, fall through into 0x0C019E (tail jump, so
 * 0x0C019E's rts pops 0x0C0196's own return address); otherwise just rts. */
static int s_C0196(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x7Eu) != 0u) {                /* 0x0C0196 tst.w ; bne */
        r->a[7] += 4u;                                   /* 0x0C03CA rts */
        return 0;
    }
    RC(Ea_0C019E(m, r));                                 /* 0x0C019E falls through */
    return 0;
}

/* 0x0C1A1E: refresh the pose deltas A4+0x48 / A4+0x4A from the pose record at
 * A4+0x42, or drop that record while the object is not falling. */
static int s_C1A1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x42u);                   /* 0x0C1A1E move.l */

    r->d[0] = d0;
    if ((int32_t)d0 <= 0)                                /* 0x0C1A22 ble */
        goto L_C1A4C;

    r->a[0] = d0;                                        /* 0x0C1A24 movea.l d0,a0 */
    if (rd16(m, d0 + 0x4u) == 0u)                        /* 0x0C1A26 tst.w ; beq */
        goto L_C1A48;
    d0 = set_word(d0, rd16(m, d0 + 0x18u));              /* 0x0C1A2C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | rd16(m, r->a[0] + 0x1Au))); /* 0x0C1A30 or.w */
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u)                              /* 0x0C1A34 beq */
        goto L_C1A48;

    wr16(m, a4 + 0x48u, rd16(m, r->a[0] + 0x18u));       /* 0x0C1A36 */
    wr16(m, a4 + 0x4Au, rd16(m, r->a[0] + 0x1Au));       /* 0x0C1A3C */
    if ((int16_t)rd16(m, a4 + 0x86u) >= 0)               /* 0x0C1A42 tst.w ; bpl */
        goto L_C1A54;

L_C1A48:
    wr32(m, a4 + 0x42u, 0u);                             /* 0x0C1A48 clr.l */
L_C1A4C:
    wr16(m, a4 + 0x48u, 0u);                             /* 0x0C1A4C clr.w */
    wr16(m, a4 + 0x4Au, 0u);                             /* 0x0C1A50 clr.w */
L_C1A54:
    r->a[7] += 4u;                                       /* 0x0C1A54 rts */
    return 0;
}

/* 0x0C20D6: the second "can it walk" test. Builds the probe point from
 * A4+0xE2+A4+0xA0 (nudged by +-6 according to bit 13 of the A4+0xAE record),
 * rejects anything the floor probe at 0xBD8CE does not accept, then needs two
 * 0xBD546 hits (the second one the extra box) on an object whose A4+0x1E word
 * is negative. Success returns D2 = -1 with the step D3 negated, failure
 * D2 = 0 (the caller branches on that). */
static int s_C20D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, d3, a0;
    int st;

    if (rd32(m, a4 + 0x9Cu) == 0u)                       /* 0x0C20D6 tst.l ; beq */
        goto reject;
    if ((int16_t)rd16(m, a4 + 0x86u) < 0)                /* 0x0C20DE tst.w ; bmi */
        goto reject;
    if ((int32_t)rd32(m, a4 + 0x42u) <= 0)               /* 0x0C20E6 tst.l ; ble */
        goto reject;
    if (rd16(m, a4 + 0x46u) != 0u)                       /* 0x0C20EC tst.w ; bne */
        goto reject;

    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0xE2u) + rd16(m, a4 + 0xA0u))); /* 0x0C20F2 */
    d3 = set_word(r->d[3], rd16(m, a4 + 0x66u));         /* 0x0C20FA */
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x0C20FE move.l ([$ae,a4],$c),d0 ; 0x0C2106 andi.l #$2000 */
    d0 = rd32(m, rd32(m, a4 + 0xAEu) + 0xCu) & 0x00002000u;
    if (d0 != 0u) {                                      /* 0x0C210C beq */
        if (rd16(m, a4 + 0x6Au) != 0u)                   /* 0x0C210E tst.w ; bne */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 6u)); /* 0x0C2118 addq.w */
        else
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 6u)); /* 0x0C2114 subq.w */
        r->d[2] = d2;
    }

    d1 = set_word(r->d[1], (uint16_t)d3);                /* 0x0C211A move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                     /* 0x0C211C move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u));    /* 0x0C211E addq.w #1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C2126u);                        /* 0x0C2120 jsr $bd8ce */
    RC(Ea_0BD8CE(m, r));

    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0xEAu) + rd16(m, a4 + 0xA4u))); /* 0x0C2126 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));    /* 0x0C212E subq.w #1 */
    d0 = r->d[0];
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d0)   /* 0x0C2130 cmp.w d0,d1 ; bgt */
        goto reject;

    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d0)); /* 0x0C2134 sub.w d0,d3 */
    d1 = set_word(d1, (uint16_t)d0);                     /* 0x0C2136 move.w d0,d1 */
    d0 = set_word(d0, (uint16_t)d2);                     /* 0x0C2138 move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = d3;
    push_long(m, r, 0x000C2142u);                        /* 0x0C213A jsr $bd546 */
    st = h_BD546(m, r);
    if (st != BD546_TILE)                                /* 0x0C2140 bpl */
        goto reject;

    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0xF4u) + rd16(m, a4 + 0xA4u))); /* 0x0C2142 */
    d0 = set_word(r->d[0], (uint16_t)d2);                /* 0x0C214A move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C2154u);                        /* 0x0C214C jsr $bd546 */
    st = h_BD546(m, r);
    if (st != BD546_BOX1 && st != BD546_BOX2)            /* 0x0C2152 ble */
        goto reject;

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 2u)); /* 0x0C2154 subq.w #2,d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 != 0u)                              /* 0x0C2156 bne */
        goto reject;

    a0 = r->a[0];
    if (rd16(m, a0 + 0x4u) == 0u)                        /* 0x0C2158 tst.w ; beq */
        goto reject;
    if ((int16_t)rd16(m, a0 + 0x1Eu) >= 0)               /* 0x0C215E tst.w ; bge */
        goto reject;

    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3])); /* 0x0C2164 neg.w d3 */
    r->d[2] = 0xFFFFFFFFu;                               /* 0x0C2166 moveq #$ff,d2 */
    r->a[7] += 4u;                                       /* 0x0C2168 rts */
    return 0;

reject:
    r->d[2] = 0u;                                        /* 0x0C216A moveq #$0,d2 */
    r->a[7] += 4u;                                       /* 0x0C216C rts */
    return 0;
}

/* 0x0C2204: same as 0x0C2216 (install a pose record into A4+0x72 and run its
 * prologue) but reading the second half of the same pose table: the ROM loads
 * from 0x0C21F8, i.e. entry 3+ of the 0x0C21EC table that 0x0C2216 uses.
 * 0x0C2216 reads A4+0x4E exactly once (0x0C221A) before touching anything, so
 * shifting the stored index selects the right record; the movem frame and the
 * shared body are 0x0C2216's own. */
static int s_C2204(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx = rd16(m, a4 + 0x4Eu);
    int rc;

    wr16(m, a4 + 0x4Eu, (uint16_t)(idx + 3u));           /* 0x0C2204..0x0C2222 */
    rc = Ea_0C2216(m, r);
    wr16(m, a4 + 0x4Eu, idx);
    return rc;
}

/* 0x0C2416: pose bookkeeping, then the floor-contact / pose sound choice. */
static int s_C2416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a1, d0, d1, d2;

    push_long(m, r, 0x000C241Au);                        /* 0x0C2416 bsr 0x0C25A6 */
    RC(Ea_0C25A6(m, r));

    wr16(m, a4 + 0x846u, 0u);                            /* 0x0C241A */
    if ((int16_t)rd16(m, a4 + 0x70u) < 0)                /* 0x0C241E tst.w ; bmi */
        goto L_C2428;
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) - 1u)); /* 0x0C2424 subq.w #1 */
L_C2428:
    if (rd16(m, a4 + 0x80u) == 0u)                       /* 0x0C2428 tst.w ; beq */
        goto L_C24CC;

    /* 0x0C2430 bftst ([$9c,a4],$20){9:1} = bit 6 of the word at [A4+0x9C]+0x20 */
    if ((rd16(m, rd32(m, a4 + 0x9Cu) + 0x20u) & 0x0040u) == 0u)
        goto L_C24CC;

    /* 0x0C243E tst.w ([$9c,a4],$2e) */
    if ((int16_t)rd16(m, rd32(m, a4 + 0x9Cu) + 0x2Eu) >= 0)
        goto L_C2462;
    if ((int16_t)rd16(m, a4 + 0x70u) < 0)                /* 0x0C2448 */
        goto L_C24CC;
    wr16(m, a4 + 0x82Cu, rd16(m, a4 + 0xBAu));           /* 0x0C2450 */
    wr16(m, a4 + 0x82Eu, rd16(m, a4 + 0xBEu));           /* 0x0C2456 */
    wr16(m, a4 + 0x70u, 0xFFFFu);                        /* 0x0C245C move.w #$ffff */

L_C2462:
    a1 = rd32(m, rd32(m, a4 + 0x9Cu) + 0x2Au);           /* 0x0C2462 movea.l ([$9c,a4],$2a) */
    d1 = set_word(r->d[1], rd16(m, a1));                 /* 0x0C246A move.w (a1)+,d1 */
    a1 += 2u;
    r->d[1] = d1;
    if ((uint16_t)d1 != 0u) {                            /* 0x0C246C beq */
        uint16_t w = rd16(m, a5 - 0x785Eu);              /* 0x0C246E move.w -$785e(a5) */
        uint32_t prod;

        w = (uint16_t)((uint16_t)(w << 8) | (uint16_t)(w >> 8)); /* 0x0C2472 rol.w #8 */
        d0 = set_word(r->d[0], w);
        prod = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1;  /* 0x0C2474 mulu.w d1,d0 */
        d0 = (prod << 16) | (prod >> 16);                /* 0x0C2476 swap d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x0C2478 lsl.w #3 */
        r->d[0] = d0;
        /* 0x0C247A tst.l (a1,d0.w) */
        if ((int32_t)rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) <= 0)
            goto L_C24CC;
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x0C2482 adda.w d0,a1 */
    }

    d0 = set_word(r->d[0], rd16(m, a4 + 0x4u));          /* 0x0C2484 move.w $4(a4),d0 */
    /* 0x0C2488 movea.l (a1,d0.w*4),a1 */
    a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);
    d1 = set_word(r->d[1], rd16(m, a4 + 0x82Eu));        /* 0x0C248C */
    d0 = set_word(d0, rd16(m, a4 + 0x82Cu));             /* 0x0C2490 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C249Au);                        /* 0x0C2494 jsr $bde8c */
    RC(Ea_0BDE8C(m, r));

    /* 0x0C249A move.w (a1,d0.w*2),d3 */
    r->d[3] = set_word(r->d[3],
                       rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
    d2 = set_word(r->d[2], rd16(m, a4 + 0x82Cu));        /* 0x0C249E */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC8u))); /* 0x0C24A2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x00A0u)); /* 0x0C24A6 subi.w #$a0 */
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1)); /* 0x0C24AA asr.w #1 */
    r->d[2] = d2;

    push_word(m, r, (uint16_t)r->d[3]);                  /* 0x0C24AC move.w d3,-(a7) */
    push_long(m, r, 0x000C24B4u);                        /* 0x0C24AE jsr $2f3a */
    RC(Ea_002F3A(m, r));
    r->a[7] += 2u;                                       /* 0x0C24B4 addq.l #2,a7 */

    /* 0x0C24B6 tst.w ([$9c,a4],$30) */
    if ((int16_t)rd16(m, rd32(m, a4 + 0x9Cu) + 0x30u) < 0) {
        push_word(m, r, (uint16_t)r->d[2]);              /* 0x0C24C0 move.w d2,-(a7) */
        push_word(m, r, (uint16_t)r->d[3]);              /* 0x0C24C2 move.w d3,-(a7) */
        push_long(m, r, 0x000C24CAu);                    /* 0x0C24C4 jsr $34a0 */
        RC(Ea_0034A0(m, r));
        r->a[7] += 4u;                                   /* 0x0C24CA addq.l #4,a7 */
    }

L_C24CC:
    wr16(m, a4 + 0x830u, rd16(m, a4 + 0x80u));           /* 0x0C24CC */
    r->a[7] += 4u;                                       /* 0x0C24D2 rts */
    return 0;
}

/* ------------------------------------------------------------------ entry */

static int s_C2BFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1BEEu) != 0u)                     /* 0x0C2BFA tst.w ; bne */
        goto L_C2C28;
    if ((int32_t)rd32(m, a4 + 0x9Cu) <= 0)               /* 0x0C2C00 tst.l ; ble */
        goto L_C2C2E;
    if (rd16(m, a4 + 0x828u) != 0u) {                    /* 0x0C2C06 tst.w ; bne.w */
        RC(Ea_0C2AD8(m, r));                             /* 0x0C2C0A -> 0x0C2AD8 (jmp) */
        return 0;
    }
    if ((int16_t)rd16(m, a4 + 0x82Au) >= 0)              /* 0x0C2C0E tst.w ; bpl */
        goto L_C2C2E;
    if (rd16(m, a4 + 0x826u) == 0u)                      /* 0x0C2C14 tst.w ; beq.w */
        goto L_C2C2E;
    r->d[0] = rd32(m, a4 + 0x5Au);                       /* 0x0C2C1C move.l $5a(a4),d0 */
    wr32(m, a4 + 0x52u, rd32(m, a4 + 0x52u) - r->d[0]);  /* 0x0C2C20 sub.l d0,$52(a4) */
    RC(Ea_0C2AD8(m, r));                                 /* 0x0C2C24 bra.w -> 0x0C2AD8 */
    return 0;

L_C2C28:
    wr16(m, a4 + 0x82Au, 0x00B4u);                       /* 0x0C2C28 move.w #$b4 */

L_C2C2E:
    wr16(m, a4 + 0x82Cu, rd16(m, a4 + 0xBAu));           /* 0x0C2C2E */
    wr16(m, a4 + 0x82Eu, rd16(m, a4 + 0xBEu));           /* 0x0C2C34 */

    push_long(m, r, 0x000C2C40u);                        /* 0x0C2C3A */
    RC(Ea_0BFA38(m, r));
    push_long(m, r, 0x000C2C46u);                        /* 0x0C2C40 */
    RC(s_C1A1E(m, r));
    push_long(m, r, 0x000C2C4Cu);                        /* 0x0C2C46 */
    RC(Ea_0C18F2(m, r));
    push_long(m, r, 0x000C2C52u);                        /* 0x0C2C4C */
    RC(s_C00A2(m, r));
    push_long(m, r, 0x000C2C58u);                        /* 0x0C2C52 */
    RC(Ea_0C1A8C(m, r));
    push_long(m, r, 0x000C2C5Eu);                        /* 0x0C2C58 */
    RC(Ea_0C05A2(m, r));
    push_long(m, r, 0x000C2C64u);                        /* 0x0C2C5E */
    RC(s_C03CC(m, r));
    push_long(m, r, 0x000C2C6Au);                        /* 0x0C2C64 */
    RC(Ea_0BFB20(m, r));
    push_long(m, r, 0x000C2C70u);                        /* 0x0C2C6A */
    RC(Ea_0BFA96(m, r));
    push_long(m, r, 0x000C2C76u);                        /* 0x0C2C70 */
    RC(s_C0196(m, r));

    if (rd16(m, a4 + 0x848u) == 0u) {                    /* 0x0C2C76 tst.w ; bne */
        push_long(m, r, 0x000C2C82u);                    /* 0x0C2C7C */
        RC(Ea_0C07D6(m, r));
        push_long(m, r, 0x000C2C88u);                    /* 0x0C2C82 */
        RC(Ea_0C177A(m, r));
        push_long(m, r, 0x000C2C8Eu);                    /* 0x0C2C88 */
        RC(Ea_0C0E92(m, r));
    }
    push_long(m, r, 0x000C2C94u);                        /* 0x0C2C8E */
    RC(Ea_0C2062(m, r));

    if (rd16(m, a5 + 0x1BEEu) != 0u)                     /* 0x0C2C94 tst.w ; bne */
        goto L_C2CDC;

    push_long(m, r, 0x000C2CA0u);                        /* 0x0C2C9A */
    RC(Ea_0C216E(m, r));
    if (r->d[2] == 0u)                                   /* 0x0C2CA0 beq (D2 = 0: no way) */
        goto L_C2CBC;

    /* 0x0C2CA2: way clear, adopt the new pose. */
    push_long(m, r, 0x000C2CA8u);
    RC(Ea_0C2216(m, r));
    wr32(m, a4 + 0x52u, 0u);                             /* 0x0C2CA8 clr.l $52(a4) */
    push_long(m, r, 0x000C2CB2u);                        /* 0x0C2CAC bsr 0x0C38F0 */
    RC(Ea_0C38F0(m, r));
    /* 0x0C2CB0 movea.l ([$72,a4],$4),a0 ; 0x0C2CB8 jmp (a0): the pose record's
     * second long is the per-pose script. That indirect tail jump is not
     * translated here. */
    a0 = rd32(m, rd32(m, a4 + 0x72u) + 0x4u);
    r->a[0] = a0;
    return -1;

L_C2CBC:
    push_long(m, r, 0x000C2CC2u);                        /* 0x0C2CBC */
    RC(s_C20D6(m, r));
    if (r->d[2] == 0u)                                   /* 0x0C2CC2 beq (D2 = 0: rejected) */
        goto L_C2CDC;

    /* 0x0C2CC4: step onto the new pose. */
    push_long(m, r, 0x000C2CCAu);
    RC(s_C2204(m, r));
    wr32(m, a4 + 0x52u, 0u);                             /* 0x0C2CCA clr.l $52(a4) */
    push_long(m, r, 0x000C2CD4u);                        /* 0x0C2CCE bsr 0x0C38F0 */
    RC(Ea_0C38F0(m, r));
    a0 = rd32(m, rd32(m, a4 + 0x72u) + 0x4u);            /* 0x0C2CD2 movea.l ; jmp (a0) */
    r->a[0] = a0;
    return -1;

L_C2CDC:
    push_long(m, r, 0x000C2CE2u);                        /* 0x0C2CDC */
    RC(s_C2416(m, r));
    push_long(m, r, 0x000C2CE8u);                        /* 0x0C2CE2 */
    RC(Ea_0C2706(m, r));
    RC(Ea_0C24D4(m, r));                                 /* 0x0C2CE8 jmp $c24d4.l */
    return 0;
}

/* 0x0BE400: the actor's own step. A positive A4+0x56 ("waiting") runs the
 * script-VM frame and the contact probes; otherwise the panel is re-seeded
 * and the countdown A4+0x50 is ticked by the shared 0x0BE43C body. */
static int s_BE400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;

    push_long(m, r, 0x000BE406u);                          /* 0x0BE400 jsr $c2892 */
    s_C2892(m, r);
    /* 0x0BE406 tst.l $56(a4) ; 0x0BE40A bgt.w $be47c */
    if ((int32_t)rd32(m, a4 + 0x56u) > 0) {
        push_long(m, r, 0x000BE480u);                      /* 0x0BE47C bsr $be522 */
        if (s_BE522(m, r) < 0)
            return -1;
        /* 0x0BE480 movea.l ([$72,a4],$4),a0 ; 0x0BE488 jsr (a0) */
        a0 = rd32(m, rd32(m, a4 + 0x72u) + 4u);
        r->a[0] = a0;
        push_long(m, r, 0x000BE48Au);
        if (a0 == 0x000C34BCu) {
            if (s_C34BC(m, r) < 0)
                return -1;
        } else if (a0 == 0x000C30FEu) {
            if (s_C30FE(m, r) < 0)
                return -1;
        } else if (a0 == 0x000C2BFAu) {
            if (s_C2BFA(m, r) < 0)
                return -1;
        } else {
            return -1;
        }
        push_long(m, r, 0x000BE48Eu);                      /* 0x0BE48A bsr $be53a */
        if (Ea_0BE53A(m, r) < 0)
            return -1;
        push_long(m, r, 0x000BE492u);                      /* 0x0BE48E bsr $be4a8 */
        Ea_0BE4A8(m, r);
        push_long(m, r, 0x000BE496u);                      /* 0x0BE492 bsr $bf4b6 */
        if (s_BF4B6(m, r) < 0)
            return -1;
        /* 0x0BE496 bne.w $be40e */
        if (r->d[0] != 0u)
            goto L_be40e;
        push_long(m, r, 0x000BE49Eu);                      /* 0x0BE49A bsr $bf622 */
        Ea_0BF622(m, r);
        wr32(m, a4 + 8u, 0x000BE400u);                     /* 0x0BE49E */
        r->a[7] += 4u;                                     /* 0x0BE4A6 rts */
        return 0;
    }
L_be40e:
    wr32(m, a4 + 0x836u, 0x000BE772u);                     /* 0x0BE40E */
    /* 0x0BE416 move.w $a0(a4),d0 ; 0x0BE41A move.w $a4(a4),d1 ;
     * 0x0BE41E add.w $e2(a4),d0 ; 0x0BE422 add.w $e4(a4),d1 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0xA0u) + rd16(m, a4 + 0xE2u)));
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0xA4u) + rd16(m, a4 + 0xE4u)));
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a4 + 0x83Au, (uint16_t)d0);                    /* 0x0BE426 */
    wr16(m, a4 + 0x83Cu, (uint16_t)d1);                    /* 0x0BE42A */
    /* 0x0BE42E tst.w $2(a3) ; 0x0BE432 beq.b $be43c */
    if (rd16(m, r->a[3] + 2u) != 0u) {
        uint32_t t = r->a[3];                              /* 0x0BE434 exg.l a3,a4 */
        r->a[3] = r->a[4];
        r->a[4] = t;
        push_long(m, r, 0x000BE43Au);                      /* 0x0BE436 bsr $bf244 */
        Ea_0BF244(m, r);
        t = r->a[3];                                       /* 0x0BE43A exg.l a3,a4 */
        r->a[3] = r->a[4];
        r->a[4] = t;
    }
    return Ea_0BE43C(m, r);                                /* 0x0BE43C shared body */
}

/* 0x0BE3D6: mode-change reset. With the actor's display word A4+2 zero the two
 * countdowns A4+0x52/0x56 are dropped and the shared 0x0BE43C body runs from
 * 0x0BE44E (skipping its cursor prologue); otherwise the actor is re-armed,
 * A4+0x3C takes the global mode word, 0x0BE9AC re-seeds it and the 0x0BE400
 * per-frame body follows. */
static int s_BE3D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;

    /* 0x0BE3D6 tst.w $2(a4) ; 0x0BE3DA bne.b $be3e8 */
    if (rd16(m, a4 + 2u) == 0u) {
        wr32(m, a4 + 0x52u, 0u);                           /* 0x0BE3DC */
        wr32(m, a4 + 0x56u, 0u);                           /* 0x0BE3E0 */
        /* 0x0BE3E4 bra.w $be44e: the 0x0BE43C body without its prologue. */
        push_long(m, r, 0x000BE454u);                      /* 0x0BE44E jsr $c2892 */
        s_C2892(m, r);
        d0 = (uint16_t)(rd16(m, a4 + 0x0050u) - 1u);       /* 0x0BE454 subq.w #1 */
        wr16(m, a4 + 0x0050u, (uint16_t)d0);
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        if ((int16_t)d0 >= 0) {                            /* 0x0BE458 bpl $be3a8 */
            wr16(m, a4 + 0x0000u, 1u);                     /* 0x0BE3A8 */
            wr16(m, a4 + 0x0002u, 1u);                     /* 0x0BE3AC */
            wr32(m, a4 + 0x0008u, 0x000BE3BCu);            /* 0x0BE3B2 */
            r->a[7] += 4u;                                 /* 0x0BE3BA rts */
            return 0;
        }
        wr16(m, a4 + 0x0000u, 0u);                         /* 0x0BE45C clr.w (a4) */
        d0 = (uint16_t)(rd16(m, a4 + 0x0004u) + 4u);       /* 0x0BE45E..0x0BE466 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        d1 = rd32(m, a5 - 0x6108u);                        /* 0x0BE462 */
        d1 |= 1u << (d0 & 31u);                            /* 0x0BE468 bset d0,d1 (long) */
        r->d[1] = d1;
        wr32(m, a5 - 0x6108u, d1);                         /* 0x0BE46A */
        push_long(m, r, 0x000BE472u);                      /* 0x0BE46E bsr $bee60 */
        s_BEE60(m, r);
        wr32(m, a4 + 0x0008u, 0x000BE43Cu);                /* 0x0BE472 */
        r->a[7] += 4u;                                     /* 0x0BE47A rts */
        return 0;
    }
    wr32(m, a4 + 0x836u, 0u);                              /* 0x0BE3E8 */
    wr16(m, a4, 0xFFFFu);                                  /* 0x0BE3EC */
    wr16(m, a4 + 2u, 0xFFFFu);                             /* 0x0BE3F0 */
    wr16(m, a4 + 0x3Cu, rd16(m, r->a[5] - 0x6104u));       /* 0x0BE3F6 */
    push_long(m, r, 0x000BE400u);                          /* 0x0BE3FC bsr $be9ac */
    if (Ea_0BE9AC(m, r) < 0)
        return -1;
    return s_BE400(m, r);                                  /* falls into 0x0BE400 */
}

/* 0x0BE28A: one actor tick. An inactive actor (state word 0) is initialised
 * through 0x0BF56A/0x0C272C and armed when its id bit is set in the flag long
 * at A5-0x6108; an active one refreshes the mode word, runs the handler at
 * A4+8, the list ticks and the 0x0BF416 mode hook. */
static int s_BE28A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;

    /* 0x0BE28A tst.w (a4) ; 0x0BE28C beq.w $be2c8 */
    if (rd16(m, a4) == 0u)
        goto L_be2c8;

    /* 0x0BE290 move.w -$6104(a5),d0 ; 0x0BE294 cmp.w $3c(a4),d0 ;
     * 0x0BE298 beq.b $be2ac */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x6104u));
    r->d[0] = d0;
    if ((uint16_t)d0 != rd16(m, a4 + 0x3Cu)) {
        push_long(m, r, 0x000BE2A0u);                      /* 0x0BE29A jsr $c3904 */
        if (Ea_0C3904(m, r) < 0)
            return -1;
        /* 0x0BE2A0 cmpi.l #$1ff01,(a4) ; 0x0BE2A6 beq.b $be2ac */
        if (rd32(m, a4) != 0x0001FF01u) {
            push_long(m, r, 0x000BE2ACu);                  /* 0x0BE2A8 bsr $be3d6 */
            if (s_BE3D6(m, r) < 0)
                return -1;
        }
    }
    wr8(m, a4 + 2u, 0xFFu);                                /* 0x0BE2AC st.b */
    /* 0x0BE2B0 jsr ([$8,a4]) */
    {
        uint32_t fn = rd32(m, a4 + 8u);

        push_long(m, r, 0x000BE2B6u);
        if (fn == 0x000BE400u) {
            if (s_BE400(m, r) < 0)
                return -1;
        } else if (fn == 0x000BE43Cu) {
            if (Ea_0BE43C(m, r) < 0)
                return -1;
        } else if (fn == 0x000BE3BCu) {
            if (s_BE3BC(m, r) < 0)
                return -1;
        } else if (fn == 0x000BE3A8u) {
            if (s_BE3A8(m, r) < 0)
                return -1;
        } else {
            return -1;
        }
    }
    push_long(m, r, 0x000BE2BCu);                          /* 0x0BE2B6 jsr $c3932 */
    if (s_C3932(m, r) < 0)
        return -1;
    push_long(m, r, 0x000BE2C0u);                          /* 0x0BE2BC bsr $bf416 */
    if (s_BF416(m, r) < 0)
        return -1;
    /* 0x0BE2C0 move.w $66(a4),$68(a4) */
    wr16(m, a4 + 0x68u, rd16(m, a4 + 0x66u));
    r->a[7] += 4u;                                         /* 0x0BE2C6 rts */
    return 0;

L_be2c8:
    wr32(m, a4 + 0x42u, 0u);                               /* 0x0BE2C8 */
    wr16(m, a4 + 2u, 0u);                                  /* 0x0BE2CC */
    wr32(m, a4 + 0x72u, 0u);                               /* 0x0BE2D0 */
    push_long(m, r, 0x000BE2D8u);                          /* 0x0BE2D4 bsr $bf56a */
    if (s_BF56A(m, r) < 0)
        return -1;
    push_long(m, r, 0x000BE2DEu);                          /* 0x0BE2D8 jsr $c272c */
    if (s_C272C(m, r) < 0)
        return -1;
    /* 0x0BE2DE move.w $4(a4),d0 ; 0x0BE2E2 move.l -$6108(a5),d1 ;
     * 0x0BE2E6 btst.l d0,d1 ; 0x0BE2E8 beq.b $be304 */
    d0 = set_word(r->d[0], rd16(m, a4 + 4u));
    d1 = rd32(m, a5 - 0x6108u);
    r->d[0] = d0;
    r->d[1] = d1;
    if ((d1 & (1u << ((uint16_t)d0 & 31u))) != 0u) {
        push_long(m, r, 0x000BE2EEu);                      /* 0x0BE2EA bsr $be30c */
        if (Ea_0BE30C(m, r) < 0)
            return -1;
        wr16(m, a4 + 0xB2u, 0u);                           /* 0x0BE2EE */
        wr16(m, a4 + 0xB4u, 0u);                           /* 0x0BE2F2 */
        push_long(m, r, 0x000BE2FCu);                      /* 0x0BE2F6 jsr $c3932 */
        if (s_C3932(m, r) < 0)
            return -1;
        wr16(m, a4 + 2u, 1u);                              /* 0x0BE2FC */
        r->a[7] += 4u;                                     /* 0x0BE302 rts */
        return 0;
    }
    push_long(m, r, 0x000BE30Au);                          /* 0x0BE304 jsr $c3932 */
    if (s_C3932(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                         /* 0x0BE30A rts */
    return 0;
}

/* 0x0C34BC: the player-object frame body (the 0x0BFxxx/0xC0xxx detector
 * chain, the A4+0xAE record probes and the 0xC216E/0xC20D6 state switch). */
static int s_C34BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;
    unsigned cc = 0;

    /* 0x0C34BC tst.w $1bee(a5) ; 0x0C34C0 bne.b $c34ea */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u) {
        wr16(m, a4 + 0x82Au, 0x00B4u);                     /* 0x0C34EA */
        goto L_C34F0;
    }
    /* 0x0C34C2 tst.l $9c(a4) ; 0x0C34C6 ble.b $c34f0 */
    if ((int32_t)rd32(m, a4 + 0x9Cu) > 0) {
        /* 0x0C34C8 tst.w $828(a4) ; 0x0C34CC bne.w $c2ad8 */
        if (rd16(m, a4 + 0x828u) != 0u)
            return Ea_0C2AD8(m, r);
        /* 0x0C34D0 tst.w $82a(a4) ; 0x0C34D4 bpl.b $c34f0 */
        if ((int16_t)rd16(m, a4 + 0x82Au) < 0
            && rd16(m, a4 + 0x826u) != 0u) {               /* 0x0C34D6/0x0C34DA */
            uint32_t d0 = rd32(m, a4 + 0x5Au);             /* 0x0C34DE */

            r->d[0] = d0;
            wr32(m, a4 + 0x52u, rd32(m, a4 + 0x52u) - d0); /* 0x0C34E2 */
            return Ea_0C2AD8(m, r);                        /* 0x0C34E6 bra.w */
        }
    }
L_C34F0:
    push_long(m, r, 0x000C34F6u); if (Ea_0BFA38(m, r) < 0) return -1;
    push_long(m, r, 0x000C34FCu); if (s_C1A56(m, r) < 0) return -1;
    push_long(m, r, 0x000C3502u); if (Ea_0C18F2(m, r) < 0) return -1;
    push_long(m, r, 0x000C3508u); if (Ea_0C00A2(m, r) < 0) return -1;
    push_long(m, r, 0x000C350Eu); if (Ea_0C1A8C(m, r) < 0) return -1;
    push_long(m, r, 0x000C3514u); if (Ea_0C05A2(m, r) < 0) return -1;
    push_long(m, r, 0x000C351Au); if (rom_0C03CC(m, r, &cc) < 0) return -1;
    push_long(m, r, 0x000C3520u); if (Ea_0BFB20(m, r) < 0) return -1;
    push_long(m, r, 0x000C3526u); if (Ea_0BFA96(m, r) < 0) return -1;
    push_long(m, r, 0x000C352Cu); if (rom_0C0196(m, r, &cc) < 0) return -1;
    /* 0x0C352C tst.w $848(a4) ; 0x0C3530 bne.b $c3544 */
    if (rd16(m, a4 + 0x848u) == 0u) {
        push_long(m, r, 0x000C3538u); if (Ea_0C07D6(m, r) < 0) return -1;
        push_long(m, r, 0x000C353Eu); if (Ea_0C177A(m, r) < 0) return -1;
        push_long(m, r, 0x000C3544u); if (Ea_0C0E92(m, r) < 0) return -1;
    }
    push_long(m, r, 0x000C354Au); if (s_C1B68(m, r) < 0) return -1;
    push_long(m, r, 0x000C3550u); if (Ea_0C2062(m, r) < 0) return -1;
    /* 0x0C3550 move.w $ba(a4),$82c(a4) ; 0x0C3556 move.w $be(a4),$82e(a4) */
    wr16(m, a4 + 0x82Cu, rd16(m, a4 + 0xBAu));
    wr16(m, a4 + 0x82Eu, rd16(m, a4 + 0xBEu));
    /* 0x0C355C tst.w $1bee(a5) ; 0x0C3560 bne.b $c35a4 */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u)
        goto L_C35A4;
    push_long(m, r, 0x000C3568u);                          /* 0x0C3562 jsr $c216e */
    if (Ea_0C216E(m, r) < 0) return -1;
    /* 0x0C3568 beq.b $c3584 (the callee's verdict is D2) */
    if ((uint16_t)r->d[2] != 0u) {
        push_long(m, r, 0x000C3570u);                      /* 0x0C356A jsr $c2216 */
        if (Ea_0C2216(m, r) < 0) return -1;
        wr32(m, a4 + 0x52u, 0u);                           /* 0x0C3570 */
        push_long(m, r, 0x000C3578u);                      /* 0x0C3574 bsr $c38f0 */
        if (rom_0C38F0(m, r, &cc) < 0) return -1;
    } else {
        push_long(m, r, 0x000C358Au);                      /* 0x0C3584 jsr $c20d6 */
        if (rom_0C20D6(m, r, &cc) < 0) return -1;
        /* 0x0C358A beq.b $c35a4 (verdict in D2) */
        if ((uint16_t)r->d[2] == 0u)
            goto L_C35A4;
        push_long(m, r, 0x000C3592u);                      /* 0x0C358C jsr $c2204 */
        if (rom_0C2204(m, r, &cc) < 0) return -1;
        wr32(m, a4 + 0x52u, 0u);                           /* 0x0C3592 */
        push_long(m, r, 0x000C359Au);                      /* 0x0C3596 bsr $c38f0 */
        if (rom_0C38F0(m, r, &cc) < 0) return -1;
    }
    /* 0x0C3578/0x0C359A movea.l ([$72,a4],$4),a0 ; jmp (a0) */
    a0 = rd32(m, rd32(m, a4 + 0x72u) + 4u);
    r->a[0] = a0;
    if (a0 == 0x000C34BCu)
        return s_C34BC(m, r);
    if (a0 == 0x000C30FEu)
        return s_C30FE(m, r);
    if (a0 == 0x000C382Au)                                 /* script handler */
        return Ea_0C382A(m, r);
    if (a0 == 0x000C3880u)                                 /* script handler */
        return Ea_0C3880(m, r);
    return -1;
L_C35A4:
    push_long(m, r, 0x000C35AAu);                          /* 0x0C35A4 jsr $c2416 */
    if (rom_0C2416(m, r, &cc) < 0) return -1;
    push_long(m, r, 0x000C35B0u);                          /* 0x0C35AA jsr $c2706 */
    if (rom_0C2706(m, r, &cc) < 0) return -1;
    return Ea_0C24D4(m, r);                                /* 0x0C35B0 jmp $c24d4 */
}

/* 0x0C30FE: the second script-handler frame body (the 0x0C1A1E record arm and
 * the 0x0C3C44 display entries instead of the 0x0C1A56/0x0C1B68 pair). */
static int s_C30FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;
    unsigned cc = 0;

    /* 0x0C30FE tst.w $1bee(a5) ; 0x0C3102 bne.b $c312c */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u) {
        wr16(m, a4 + 0x82Au, 0x00B4u);                     /* 0x0C312C */
        goto L_C3132;
    }
    /* 0x0C3104 tst.l $9c(a4) ; 0x0C3108 ble.b $c3132 */
    if ((int32_t)rd32(m, a4 + 0x9Cu) > 0) {
        /* 0x0C310A tst.w $828(a4) ; 0x0C310E bne.w $c2ad8 */
        if (rd16(m, a4 + 0x828u) != 0u)
            return Ea_0C2AD8(m, r);
        /* 0x0C3112 tst.w $82a(a4) ; 0x0C3116 bpl.b $c3132 */
        if ((int16_t)rd16(m, a4 + 0x82Au) < 0
            && rd16(m, a4 + 0x826u) != 0u) {               /* 0x0C3118/0x0C311C */
            uint32_t d0 = rd32(m, a4 + 0x5Au);             /* 0x0C3120 */

            r->d[0] = d0;
            wr32(m, a4 + 0x52u, rd32(m, a4 + 0x52u) - d0); /* 0x0C3124 */
            return Ea_0C2AD8(m, r);                        /* 0x0C3128 bra.w */
        }
    }
L_C3132:
    push_long(m, r, 0x000C3138u); if (Ea_0BFA38(m, r) < 0) return -1;
    push_long(m, r, 0x000C313Eu); if (rom_0C1A1E(m, r, &cc) < 0) return -1;
    push_long(m, r, 0x000C3144u); if (Ea_0C18F2(m, r) < 0) return -1;
    push_long(m, r, 0x000C314Au); if (Ea_0C00A2(m, r) < 0) return -1;
    push_long(m, r, 0x000C3150u); if (Ea_0C1A8C(m, r) < 0) return -1;
    push_long(m, r, 0x000C3156u); if (Ea_0C05A2(m, r) < 0) return -1;
    push_long(m, r, 0x000C315Cu); if (rom_0C03CC(m, r, &cc) < 0) return -1;
    push_long(m, r, 0x000C3162u); if (Ea_0BFB20(m, r) < 0) return -1;
    push_long(m, r, 0x000C3168u); if (Ea_0BFA96(m, r) < 0) return -1;
    push_long(m, r, 0x000C316Eu); if (rom_0C0196(m, r, &cc) < 0) return -1;
    /* 0x0C316E tst.w $848(a4) ; 0x0C3172 bne.b $c3186 */
    if (rd16(m, a4 + 0x848u) == 0u) {
        push_long(m, r, 0x000C317Au); if (Ea_0C07D6(m, r) < 0) return -1;
        push_long(m, r, 0x000C3180u); if (Ea_0C177A(m, r) < 0) return -1;
        push_long(m, r, 0x000C3186u); if (Ea_0C0E92(m, r) < 0) return -1;
    }
    push_long(m, r, 0x000C318Cu); if (s_C3C44(m, r) < 0) return -1;
    push_long(m, r, 0x000C3192u); if (Ea_0C2062(m, r) < 0) return -1;
    /* 0x0C3192 tst.w $1bee(a5) ; 0x0C3196 bne.b $c31da */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u)
        goto L_C31DA;
    push_long(m, r, 0x000C3198u);                          /* 0x0C3198 jsr $c216e */
    if (Ea_0C216E(m, r) < 0) return -1;
    /* 0x0C319E beq.b $c31ba (verdict in D2) */
    if ((uint16_t)r->d[2] != 0u) {
        push_long(m, r, 0x000C31A0u);                      /* 0x0C31A0 jsr $c2216 */
        if (Ea_0C2216(m, r) < 0) return -1;
        wr32(m, a4 + 0x52u, 0u);                           /* 0x0C31A6 */
        push_long(m, r, 0x000C31AAu);                      /* 0x0C31AA bsr $c38f0 */
        if (rom_0C38F0(m, r, &cc) < 0) return -1;
    } else {
        push_long(m, r, 0x000C31C0u);                      /* 0x0C31BA jsr $c20d6 */
        if (rom_0C20D6(m, r, &cc) < 0) return -1;
        /* 0x0C31C0 beq.b $c31da (verdict in D2) */
        if ((uint16_t)r->d[2] == 0u)
            goto L_C31DA;
        push_long(m, r, 0x000C31C8u);                      /* 0x0C31C2 jsr $c2204 */
        if (rom_0C2204(m, r, &cc) < 0) return -1;
        wr32(m, a4 + 0x52u, 0u);                           /* 0x0C31C8 */
        push_long(m, r, 0x000C31CCu);                      /* 0x0C31CC bsr $c38f0 */
        if (rom_0C38F0(m, r, &cc) < 0) return -1;
    }
    /* 0x0C31AE/0x0C31D0 movea.l ([$72,a4],$4),a0 ; jmp (a0) */
    a0 = rd32(m, rd32(m, a4 + 0x72u) + 4u);
    r->a[0] = a0;
    if (a0 == 0x000C34BCu)
        return s_C34BC(m, r);
    if (a0 == 0x000C30FEu)
        return s_C30FE(m, r);
    if (a0 == 0x000C382Au)                                 /* script handler */
        return Ea_0C382A(m, r);
    if (a0 == 0x000C3880u)                                 /* script handler */
        return Ea_0C3880(m, r);
    return -1;
L_C31DA:
    push_long(m, r, 0x000C31E0u);                          /* 0x0C31DA jsr $c2416 */
    if (rom_0C2416(m, r, &cc) < 0) return -1;
    push_long(m, r, 0x000C31E6u);                          /* 0x0C31E0 jsr $c2706 */
    if (rom_0C2706(m, r, &cc) < 0) return -1;
    return Ea_0C24D4(m, r);                                /* 0x0C31E6 jmp $c24d4 */
}

/* ROM 0x0BE234: dispatch the two continue-screen actors. The one at A4 goes
 * first (with A3/A4 swapped when both actors are alive and the "swap sides"
 * bit A5+0x979 is set), the partner second; A4+4 of the first is published
 * as the panel word A5+0x97E. */
static int s_BE234_root(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], t, sp = r->a[7];

    /* 0x0BE234 tst.w (a4) ; 0x0BE236 bpl.b $be258 */
    if ((int16_t)rd16(m, r->a[4]) < 0) {
        /* 0x0BE238 tst.w (a3) ; 0x0BE23A bpl.b $be246 */
        if ((int16_t)rd16(m, r->a[3]) < 0) {
            /* 0x0BE23C btst.b #$0,$979(a5) ; 0x0BE242 beq.b $be246 */
            if ((rd8(m, a5 + 0x979u) & 1u) != 0u) {
                t = r->a[3];                                /* 0x0BE244 exg.l a3,a4 */
                r->a[3] = r->a[4];
                r->a[4] = t;
            }
        }
    } else {
        /* 0x0BE258 tst.w (a3) ; 0x0BE25A bpl.b $be246 */
        if ((int16_t)rd16(m, r->a[3]) < 0) {
            t = r->a[3];                                    /* 0x0BE25C exg.l a3,a4 */
            r->a[3] = r->a[4];
            r->a[4] = t;
        }
    }
    /* 0x0BE246 move.w $4(a4),$97e(a5) */
    wr16(m, a5 + 0x97Eu, rd16(m, r->a[4] + 4u));
    push_long(m, r, 0x000BE250u);                           /* 0x0BE24C bsr $be28a */
    if (s_BE28A(m, r) < 0)
        return -1;
    t = r->a[3];                                            /* 0x0BE250 exg.l a3,a4 */
    r->a[3] = r->a[4];
    r->a[4] = t;
    push_long(m, r, 0x000BE256u);                           /* 0x0BE252 bsr $be28a */
    if (s_BE28A(m, r) < 0)
        return -1;
    r->a[7] = sp + 4u;                                      /* 0x0BE256 rts */
    return 0;
}

/* ROM 0x0BE3D6 entry: the ROM's two tails both end in an rts that pops the
 * bsr return address, so SP is entry SP + 4 on every path. */
int Ea_0BE3D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int ret = s_BE3D6(m, r);
    r->a[7] = sp + 4u;
    return ret;
}
