/* ROM 0x0BE3BC: (re)start one continue-screen actor in A4 and run its first
 * frame. Mark the actor dead, run the panel reset 0x0BE9D2, arm the display
 * list at A4+0x836 with the 0x19 dwell, then fall into the actor step
 * 0x0BE400:
 *
 *   0BE3BC  move.w #$ffff,(a4)                    dead
 *   0BE3C0  bsr.w  $be9d2                         panel / sprite reset
 *   0BE3C4  move.l #$be772,$836(a4)               display list
 *   0BE3CC  move.w #$19,$83a(a4)                  dwell
 *   0BE3D2  bra.w  $be400                         step (this entry has no rts)
 *
 * Ghidra splits the step off at the bra. 0x0BE400 runs the game-VM tick
 * 0x0C2892 and, with the "waiting" count A4+0x56 positive (as in the
 * capture), the script-record path:
 *
 *   0BE400  jsr $c2892                     game-VM step (pad ring, modifiers)
 *   0BE406  tst.l $56(a4) ; bgt 0BE47C     waiting -> script frame
 *   0BE47C  bsr $be522                     release the old display list
 *   0BE480  a0 = ([[$72,a4]]+4) ; jsr (a0)  script record -> frame body
 *   0BE48A  bsr $be53a                     rebuild the display list
 *   0BE48E  bsr $be4a8                     copy the box position
 *   0BE492  bsr $bf4b6                     "is the actor off the panel" probe
 *   0BE496  bne 0BE40E                     probe fired -> re-seed the panel
 *   0BE49A  bsr $bf622                     elevator travel trigger
 *   0BE49E  $8(a4) = 0x0BE400 ; rts         re-arm
 *
 * The script record that 0x0BE9D2 installs at A4+0x72 is 0x0E38F6 in ROM;
 * its +4 entry, the frame body this stage runs, is 0x0C2BFA.  rom_0C2BFA
 * below is the accepted 0x0C2F22 body relocated to its real ROM addresses
 * (the same instruction stream sits 0x328 bytes lower, at 0x0C2BFA) with two
 * differences: it starts the panel words A4+0x82C/A4+0x82E from A4+0xBA/
 * A4+0xBE at 0x0C2C2E, and it has no `jsr $c3b60` at 0x0C2C8E.  Both are
 * marked in rom_0C2BFA.
 *
 * Everything below is the reachable part of that tree, lifted from the
 * accepted 0x0BE234 / 0x0C2F22 transcripts (they share one text; only their
 * call targets differ, and Ea_0BFA96 is used throughout here), with two
 * corrections this stage's capture needs and theirs never exercised:
 *
 *   - 0x0C2C4C (jsr $c00a2): 0x0C00A2 saves the entry CCR at 0x0C00B6,
 *     restores it at 0x0C0154 and branches on it at 0x0C0156, so the CCR has
 *     to cross the call.  See the comment at that call site.
 *   - 0x0C25A6's faded copy takes a WORD plus TWO bytes per record, not three
 *     (see rom_0C25A6).
 */
#include "ea_auto.h"

static int rom_0C25A6(const f3mem_t *m, f3regs_t *r);

int Ea_0BE3BC(const f3mem_t *m, f3regs_t *r);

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

    if (rd16(m, a4 + 0x084Au) != 0u) {                     /* 0x0C2892 bne */
        a0 = a4 + 0x000Eu;                                 /* 0x0C27E0 */
        for (i = 0; i < 8u; i++) {
            wr32(m, a0, 0u);
            a0 += 4u;
        }
        wr32(m, a4 + 0x0030u, 0xFFFFFFFFu);
        wr32(m, a4 + 0x0034u, 0xFFFFFFFFu);
        wr32(m, a4 + 0x0038u, 0xFFFFFFFFu);
        r->a[0] = a0;
        return;
    }
    if ((int16_t)rd16(m, a5 + 0x1C2Eu) <= 0x14) {          /* 0x0C289A ble */
        a0 = a4 + 0x000Eu;
        for (i = 0; i < 8u; i++) {                         /* 0x0C2822 / 0x0C2848 */
            wr32(m, a0, 0u);
            a0 += 4u;
        }
        wr32(m, a4 + 0x0030u, 0xFFFFFFFFu);
        wr32(m, a4 + 0x0034u, 0xFFFFFFFFu);
        if (rd16(m, a4 + 0x00B2u) == 1u)                   /* 0x0C280E */
            wr32(m, a4 + 0x0038u, 0xFFFF0020u);
        else
            wr32(m, a4 + 0x0038u, 0x00200020u);            /* 0x0C2844 */
        r->a[0] = a0;
        return;
    }

    /* 0x0C28A4 bsr 0x0C2872: pad word from A5-0x7F47/48 or -0x7F43/44, inverted. */
    if (rd16(m, a4 + 0x0004u) == 0u) {
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)rd8(m, a5 - 0x7F47u) << 8);
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F48u);
    } else {
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)rd8(m, a5 - 0x7F43u) << 8);
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F44u);
    }
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)~(d0 & 0xFFu);   /* 0x0C288E not.b */

    d1 = (uint16_t)(rd16(m, a4 + 0x000Cu) + 2u);                    /* 0x0C28A6 */
    d1 = (uint16_t)(d1 & 0x001Eu);                                  /* 0x0C28AA */
    wr16(m, a4 + 0x000Cu, (uint16_t)d1);
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;                  /* 0x0C28B0 */
    wr16(m, a4 + 0x000Eu + d1, (uint16_t)d0);                       /* 0x0C28B4 */
    d2 = (r->d[2] & 0xFFFF0000u) | (d0 & 0xFFFFu);                  /* 0x0C28B8 move.w d0,d2 */
    a0 = a4 + 0x0030u;                                              /* 0x0C28BA */
    d1 = 5u;                                                        /* 0x0C28BE */
    for (;;) {
        uint16_t w = (uint16_t)(d2 & 0xFFFFu);
        /* 0x0C28C0 ror.w #1,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((w >> 1) | (uint16_t)(w << 15));
        if ((d2 & 0x8000u) == 0u) {
            wr16(m, a0, 0xFFFFu);                                   /* 0x0C28CE */
            a0 += 2u;
        } else {
            uint16_t v = (uint16_t)(rd16(m, a0) + 1u);              /* 0x0C28C4 */
            wr16(m, a0, v);
            a0 += 2u;
            if ((int16_t)v < 0)                                     /* 0x0C28C6 bmi */
                wr16(m, a0 - 2u, 0x7FFFu);                          /* 0x0C28D8 */
        }
        if (d1 == 0u)                                               /* dbra d1 */
            break;
        d1--;
    }
    r->d[0] = d0;
    r->d[1] = 0x0000FFFFu;                                          /* moveq #5 then dbra to -1 */
    r->d[2] = d2;
    r->a[0] = a0;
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

    /* 0C2416 bsr.w $c25a6 (the local copy: see rom_0C25A6) */
    push_long(m, r, 0xC241Au);
    if (rom_0C25A6(m, r) < 0)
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

static int rom_0C2BFA(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t address;
    uint32_t value;
    goto L_0C2BFA;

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
    if (rom_0BFA38(m, r, cc) < 0)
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
    if (rom_0C1E20(m, r, cc) < 0)
        return -1;
    /* 0C2B06 bra.w $c2b48 */
    goto L_0C2B48;
L_0C2B48:
    /* 0C2B48 jsr $c1a8c.l */
    push_long(m, r, 0xC2B4Eu);
    if (rom_0C1A8C(m, r, cc) < 0)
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
    if (rom_0BFA96(m, r, cc) < 0)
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
L_0C2BFA:
    /* 0C2BFA tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C2BFE bne.b $c2c28 */
    if (!(*cc & ZERO))
        goto L_0C2C28;
    /* 0C2C00 tst.l $9c(a4) */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x9Cu), 32u);
    /* 0C2C04 ble.b $c2c2e */
    if ((*cc & ZERO) || signed_less(*cc))
        goto L_0C2C2E;
    /* 0C2C06 tst.w $828(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x828u), 16u);
    /* 0C2C0A bne.w $c2ad8 */
    if (!(*cc & ZERO))
        goto L_0C2AD8;
    /* 0C2C0E tst.w $82a(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x82Au), 16u);
    /* 0C2C12 bpl.b $c2c2e */
    if (!(*cc & NEGATIVE))
        goto L_0C2C2E;
    /* 0C2C14 tst.w $826(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x826u), 16u);
    /* 0C2C18 beq.w $c2c2e */
    if ((*cc & ZERO))
        goto L_0C2C2E;
    /* 0C2C1C move.l $5a(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0x5Au);
    *cc = logic_cc(*cc, r->d[0], 32u);
    /* 0C2C20 sub.l d0, $52(a4) */
    wr32(m, r->a[4] + 0x52u, alu(cc, rd32(m, r->a[4] + 0x52u), r->d[0], 32u, 1, 1));
    /* 0C2C24 bra.w $c2ad8 */
    goto L_0C2AD8;
L_0C2C28:
    /* 0C2C28 move.w #$b4, $82a(a4) */
    value = 0xB4u;
    wr16(m, r->a[4] + 0x82Au, value);
    *cc = logic_cc(*cc, value, 16u);
L_0C2C2E:
    /* 0C2C2E move.w $ba(a4), $82c(a4) */
    value = rd16(m, r->a[4] + 0xBAu);
    wr16(m, r->a[4] + 0x82Cu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2C34 move.w $be(a4), $82e(a4) */
    value = rd16(m, r->a[4] + 0xBEu);
    wr16(m, r->a[4] + 0x82Eu, value);
    *cc = logic_cc(*cc, value, 16u);
    /* 0C2C3A jsr $bfa38.l */
    push_long(m, r, 0xC2C40u);
    if (rom_0BFA38(m, r, cc) < 0)
        return -1;
    /* 0C2C40 jsr $c1a1e.l */
    push_long(m, r, 0xC2C46u);
    if (rom_0C1A1E(m, r, cc) < 0)
        return -1;
    /* 0C2C46 jsr $c18f2.l */
    push_long(m, r, 0xC2C4Cu);
    if (Ea_0C18F2(m, r) < 0)
        return -1;
    /* 0C2C4C jsr $c00a2.l. 0x0C00A2 is the one routine of this tree that
     * reads the caller's flags across the call: it saves the entry CCR at
     * 0x0C00B6, restores it with `move.w (a7)+,ccr` at 0x0C0154 and branches
     * on it at 0x0C0156, deciding whether A4+0xAA / A4+0xBA / A4+0xBE /
     * A4+0x83E are re-synced. The CCR in force is the one 0x0C18F2 (the call
     * just before) leaves, and 0x0C18F2 returns at 0x0C19E6 straight from its
     * own `tst.l $9c(a4) ; ble.w.w` whenever A4+0x9C is non-positive - which
     * it always is here, because the panel reset 0x0BE9D2 zeroes it. So the
     * CCR to hand over is exactly that `tst.l`, and with A4+0x9C == 0 its Z
     * takes the 0x0C0158 arm. */
    *cc = logic_cc(*cc, rd32(m, r->a[4] + 0x09Cu), 32u);
    {
        uint32_t sr_saved = r->sr;

        r->sr = (r->sr & 0xFFFFFF00u) | (*cc & 0x1Fu);
        push_long(m, r, 0xC2C52u);
        if (Ea_0C00A2(m, r) < 0) {
            r->sr = sr_saved;
            return -1;
        }
        r->sr = sr_saved;
    }
    /* 0C2C52 jsr $c1a8c.l */
    push_long(m, r, 0xC2C58u);
    if (rom_0C1A8C(m, r, cc) < 0)
        return -1;
    /* 0C2C58 jsr $c05a2.l */
    push_long(m, r, 0xC2C5Eu);
    if (Ea_0C05A2(m, r) < 0)
        return -1;
    /* 0C2C5E jsr $c03cc.l */
    push_long(m, r, 0xC2C64u);
    if (rom_0C03CC(m, r, cc) < 0)
        return -1;
    /* 0C2C64 jsr $bfb20.l */
    push_long(m, r, 0xC2C6Au);
    if (rom_0BFB20(m, r, cc) < 0)
        return -1;
    /* 0C2C6A jsr $bfa96.l */
    push_long(m, r, 0xC2C70u);
    if (rom_0BFA96(m, r, cc) < 0)
        return -1;
    /* 0C2C70 jsr $c0196.l */
    push_long(m, r, 0xC2C76u);
    if (rom_0C0196(m, r, cc) < 0)
        return -1;
    /* 0C2C76 tst.w $848(a4) */
    *cc = logic_cc(*cc, rd16(m, r->a[4] + 0x848u), 16u);
    /* 0C2C7A bne.b $c2c8e */
    if (!(*cc & ZERO))
        goto L_0C2C8E;
    /* 0C2C7C jsr $c07d6.l */
    push_long(m, r, 0xC2C82u);
    if (Ea_0C07D6(m, r) < 0)
        return -1;
    /* 0C2C82 jsr $c177a.l */
    push_long(m, r, 0xC2C88u);
    if (Ea_0C177A(m, r) < 0)
        return -1;
    /* 0C2C88 jsr $c0e92.l */
    push_long(m, r, 0xC2C8Eu);
    if (Ea_0C0E92(m, r) < 0)
        return -1;
L_0C2C8E:
    /* The copy of this body at 0x0C2F22 has a `jsr $c3b60` here; 0x0C2BFA
     * runs the $c2062 call directly. */
    /* 0C2C8E jsr $c2062.l */
    push_long(m, r, 0xC2C94u);
    if (rom_0C2062(m, r, cc) < 0)
        return -1;
    /* 0C2C94 tst.w $1bee(a5) */
    *cc = logic_cc(*cc, rd16(m, r->a[5] + 0x1BEEu), 16u);
    /* 0C2C98 bne.b $c2cdc */
    if (!(*cc & ZERO))
        goto L_0C2CDC;
    /* 0C2C9A jsr $c216e.l */
    push_long(m, r, 0xC2CA0u);
    if (rom_0C216E(m, r, cc) < 0)
        return -1;
    /* 0C2CA0 beq.b $c2cbc */
    if ((*cc & ZERO))
        goto L_0C2CBC;
    /* 0C2CA2 jsr $c2216.l */
    push_long(m, r, 0xC2CA8u);
    if (rom_0C2216(m, r, cc) < 0)
        return -1;
    /* 0C2CA8 clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2CAC bsr.w $c38f0 */
    push_long(m, r, 0xC2CB0u);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2CB0 movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2CB8 jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2CBC:
    /* 0C2CBC jsr $c20d6.l */
    push_long(m, r, 0xC2CC2u);
    if (rom_0C20D6(m, r, cc) < 0)
        return -1;
    /* 0C2CC2 beq.b $c2cdc */
    if ((*cc & ZERO))
        goto L_0C2CDC;
    /* 0C2CC4 jsr $c2204.l */
    push_long(m, r, 0xC2CCAu);
    if (rom_0C2204(m, r, cc) < 0)
        return -1;
    /* 0C2CCA clr.l $52(a4) */
    value = 0u;
    wr32(m, r->a[4] + 0x52u, value);
    *cc = logic_cc(*cc, value, 32u);
    /* 0C2CCE bsr.w $c38f0 */
    push_long(m, r, 0xC2CD2u);
    if (rom_0C38F0(m, r, cc) < 0)
        return -1;
    /* 0C2CD2 movea.l ([$72, a4], $4), a0 */
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u) + 0x4u);
    /* 0C2CDA jmp (a0) */
    address = r->a[0];
    switch (address) {
    case 0x0C382Au:
        return rom_0C382A(m, r, cc);
    case 0x0C3880u:
        return rom_0C3880(m, r, cc);
    default:
        return -1;
    }
L_0C2CDC:
    /* 0C2CDC jsr $c2416.l */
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

static int s_BE400(const f3mem_t *m, f3regs_t *r);
static int s_BE522(const f3mem_t *m, f3regs_t *r);
static int s_BF4B6(const f3mem_t *m, f3regs_t *r);
static int s_C1A56(const f3mem_t *m, f3regs_t *r);
static int s_C1B68(const f3mem_t *m, f3regs_t *r);
static int s_C34BC(const f3mem_t *m, f3regs_t *r);
static int s_C30FE(const f3mem_t *m, f3regs_t *r);
static int s_C3C44(const f3mem_t *m, f3regs_t *r);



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












/* 0x0BE400: the actor's own step. A positive A4+0x56 ("waiting") runs the
 * script-VM frame and the contact probes; otherwise the panel is re-seeded
 * and the countdown A4+0x50 is ticked by the shared 0x0BE43C body. */
static int s_BE400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;

    push_long(m, r, 0x000BE406u);                          /* 0x0BE400 jsr $c2892 */
    s_C2892(m, r);
    r->a[7] += 4u;                                         /* 0x0C28E2 rts */
    /* 0x0BE406 tst.l $56(a4) ; 0x0BE40A bgt.w $be47c */
    if ((int32_t)rd32(m, a4 + 0x56u) > 0) {
        push_long(m, r, 0x000BE480u);                      /* 0x0BE47C bsr $be522 */
        if (s_BE522(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                     /* 0x0BE538 rts */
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
            unsigned sc = 0;
            if (rom_0C2BFA(m, r, &sc) < 0)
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

/* ROM 0x0C25A6: build the HUD strip that belongs to the object at A4 and queue
 * it for drawing. The 0x80-byte block at A4+0x85A gets its payload copied from
 * the ROM record selected by the word at A4+0x4E (pointer table at 0x0C26FA),
 * either verbatim (A4+0x858 == 0) or faded towards 0xFF by the counter left in
 * A4+0x858 after the decrement. The last four bytes are the object's slant,
 * (0xD8 * D7) >> 5 and (0x38 * D7) >> 5, where D7 comes from the alternating
 * field phase A5+0x1C2E; then the block is queued through 0x000C58 as type
 * 0x5000 (0x5080 for player 2, word at A4+4) with a height of 0x20.
 *
 * This is the accepted 0x0C25A6 translation with one correction. The faded
 * copy takes a WORD and then TWO bytes per record - 0x0C260A and 0x0C261E are
 * the only two `move.b (a1)+,d0 ; ... ; move.b d0,(a0)+` blocks before
 * `dbra d6` - so a record is 4 bytes, which also matches the copy path's
 * `move.l (a1)+,(a0)+` x 30 = 0x78 bytes. The accepted file faded three bytes
 * per record (5-byte records); its own capture only ever took the
 * A4+0x858 == 0 copy path, so the difference never showed there. This stage's
 * capture enters with A4+0x858 = 0x80 and does take the fade path. */

/* 0x000C58 (not translated yet): append one draw block to the 0x30-entry queue
 * at 0x417242/0x417240. The args follow the jsr: 4(SP) = block, 8(SP) = type
 * word, 0xC(SP) = height word. D0 = 0, or 0xFFFFFFFF when the queue is full.
 * D1, D2, A0 and A2 are saved and restored. */
static void s_c58_queue(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7] + 4u);             /* 0x000C64 movea.l $8(a6),a0 */
    uint32_t d0 = rd32(m, r->a[7] + 8u);             /* 0x000C68 move.l $c(a6),d0 */
    uint32_t d1 = rd32(m, r->a[7] + 12u);            /* 0x000C6C move.l $10(a6),d1 */
    uint16_t d2 = rd16(m, 0x00417240u);              /* 0x000C70 */

    if ((int16_t)d2 >= 0x0030) {                     /* 0x000C76 bge 0x000CAC */
        r->d[0] = 0xFFFFFFFFu;                       /* 0x000CAC moveq #$ff,d0 */
    } else {
        uint32_t a2 = 0x00416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x000C7C..84 */

        wr16(m, a2, (uint16_t)d1);                   /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                        /* 0x000C88 */
        wr16(m, a2 + 6u, (uint16_t)d0);              /* 0x000C8C */
        wr16(m, 0x00417242u, 0x0002u);               /* 0x000C90 */
        wr16(m, 0x00417240u, (uint16_t)(d2 + 1u));   /* 0x000C98 */
        r->d[0] = 0u;                                /* 0x000C9E moveq #$0,d0 */
    }
    r->a[7] += 4u;                                   /* 0x000CAA rts */
}

/* 0x0C25F6..0x0C2604 / 0x0C2632..0x0C2648: one faded sample, D1 = value,
 * D0 = 0xFF - value, D1 *= D5, D1 >>= 7 (32-bit), D0 += D1.w. */
static uint16_t s_hud_fade(uint16_t v, uint16_t d5)
{
    int32_t t = (int32_t)(int16_t)(uint16_t)(0x00FFu - v) * (int32_t)(int16_t)d5; /* sub.w ; muls.w */

    return (uint16_t)(v + (uint16_t)(t >> 7));
}

/* 0x0C2634 / 0x0C2652 / 0x0C26AE / 0x0C26C0: D0 = (D1 * D7) >> 5 with a
 * signed 16x16 product and a 32-bit arithmetic shift. */
static uint16_t s_hud_slant(uint16_t k, uint32_t d7)
{
    int32_t t = (int32_t)(int16_t)k * (int32_t)(int16_t)(uint16_t)d7;

    return (uint16_t)(t >> 5);
}

static int rom_0C25A6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    if (rd16(m, a4 + 0x0002u) == 0u)                 /* 0x0C25A6 beq 0x0C25A4 */
        goto done;                                   /* bare rts, nothing changes */
    if (rd32(m, a4 + 0x0052u) == 0u)                 /* 0x0C25AC beq 0x0C25A4 */
        goto done;

    a0 = a4 + 0x085Au;                               /* 0x0C25B2 lea.l $85a(a4),a0 */
    a1 = 0x000C26FAu;                                /* 0x0C25B6 lea.l $c26fa(pc),a1 */
    d0 = set_word(d0, rd16(m, a4 + 0x004Eu));        /* 0x0C25BA move.w $4e(a4),d0 */
    a1 += 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0C25BE */
    /* 0x0C25C2 movea.l (a1)+,a1: with the row taken from and written to A1 the
     * post-increment is lost, so A1 becomes the record pointer itself. */
    a1 = rd32(m, a1);

    d7 = set_word(d7, (uint16_t)(rd16(m, a5 + 0x1C2Eu) & 0x003Fu)); /* 0x0C25C4 */
    if (((uint8_t)d7 & 0x20u) != 0u) {               /* 0x0C25CC btst.b #5,d7 */
        d7 = set_word(d7, (uint16_t)(0u - (uint16_t)((uint16_t)d7 & 0x001Fu)));
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 0x0020u)); /* 0x0C25D8 */
    }

    a0 += 4u;                                        /* 0x0C25DC addq.w #4,a0 */
    a1 += 4u;                                        /* 0x0C25DE addq.w #4,a1 */

    if (rd16(m, a4 + 0x0858u) == 0u)                 /* 0x0C25E0 beq 0x0C2670 */
        goto copy;
    {
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x0858u) - 1u);

        wr16(m, a4 + 0x0858u, w);                    /* 0x0C25E8 subq.w #1 */
        if (w == 0u)                                 /* 0x0C25EC beq 0x0C2670 */
            goto copy;

        /* ---- 0x0C25F0: fade the 30 records towards white --------------- */
        d5 = set_word(d5, w);                        /* 0x0C25F0 */
        d6 = 0x001Du;                                /* 0x0C25F4 moveq #$1d,d6 */
        do {
            d0 = set_word(d0, rd16(m, a1));          /* 0x0C25F6 move.w (a1)+,d0 */
            a1 += 2u;
            d0 = set_word(d0, s_hud_fade((uint16_t)d0, (uint16_t)d5)); /* 0x0C25F8..04 */
            wr16(m, a0, (uint16_t)d0);               /* 0x0C2604 move.w d0,(a0)+ */
            a0 += 2u;
            for (unsigned i = 0; i < 2u; i++) {      /* 0x0C260A..0x0C262C: two bytes */
                d0 = 0u;                             /* 0x0C2606 moveq #$0,d0 */
                d1 = 0u;                             /* 0x0C2608 moveq #$0,d1 */
                d0 = set_word(d0, rd8(m, a1));       /* 0x0C260A move.b (a1)+,d0 */
                a1 += 1u;
                d0 = set_word(d0, s_hud_fade((uint16_t)d0, (uint16_t)d5));
                wr8(m, a0, (uint8_t)d0);             /* 0x0C2618 move.b d0,(a0)+ */
                a0 += 1u;
            }
            d6 = (uint16_t)(d6 - 1u);                /* 0x0C262E dbra d6 */
        } while (d6 != 0xFFFFu);
    }
    /* 0x0C2632: the two slant samples, faded as well */
    d0 = set_word(0u, s_hud_slant(0x00D8u, d7));           /* 0x0C2632..0x0C263C */
    d0 = set_word(d0, s_hud_fade((uint16_t)d0, (uint16_t)d5));
    wr16(m, a0, (uint16_t)d0);                       /* 0x0C264A */
    a0 += 2u;
    d1 = 0u;                                         /* 0x0C264C..0x0C264E */
    d0 = set_word(0u, s_hud_slant(0x0038u, d7));           /* 0x0C2650..0x0C265A */
    d0 = set_word(d0, s_hud_fade((uint16_t)d0, (uint16_t)d5));
    wr8(m, a0, (uint8_t)d0);                         /* 0x0C2668 move.b d0,(a0)+ */
    a0 += 1u;
    wr8(m, a0, 0u);                                  /* 0x0C266A clr.b (a0)+ */
    a0 += 1u;
    goto queue;                                      /* 0x0C266C bra.w 0x0C26CE */

copy:                                                /* 0x0C2670 */
    for (unsigned i = 0; i < 30u; i++) {             /* move.l (a1)+,(a0)+ */
        wr32(m, a0, rd32(m, a1));
        a1 += 4u;
        a0 += 4u;
    }
    /* 0x0C26AC: the slant samples without any fading */
    d0 = set_word(0u, s_hud_slant(0x00D8u, d7));           /* 0x0C26AC..0x0C26B6 */
    wr16(m, a0, (uint16_t)d0);                       /* 0x0C26B8 */
    a0 += 2u;
    d1 = 0u;                                         /* 0x0C26BA..0x0C26BC */
    d0 = set_word(0u, s_hud_slant(0x0038u, d7));           /* 0x0C26BE..0x0C26C8 */
    wr8(m, a0, (uint8_t)d0);                         /* 0x0C26CA */
    a0 += 1u;
    wr8(m, a0, 0u);                                  /* 0x0C26CC clr.b (a0)+ */
    a0 += 1u;

queue:                                               /* 0x0C26CE */
    a1 = a4 + 0x085Au;                               /* 0x0C26CE lea.l $85a(a4),a1 */
    d1 = 0x00005000u;                                /* 0x0C26D2 move.l #$5000,d1 */
    if (rd16(m, a4 + 0x0004u) != 0u)                 /* 0x0C26D8 beq 0x0C26E4 */
        d1 = 0x00005080u;                            /* 0x0C26DE move.l #$5080,d1 */
    push_long(m, r, 0x00000020u);                    /* 0x0C26E4 move.l #$20,-(a7) */
    push_long(m, r, d1);                             /* 0x0C26EA move.l d1,-(a7) */
    push_long(m, r, a1);                             /* 0x0C26EC move.l a1,-(a7) */
    push_long(m, r, 0x0C26F4u);                      /* 0x0C26EE jsr $c58 */
    s_c58_queue(m, r);
    d0 = r->d[0];
    r->a[7] += 12u;                                  /* 0x0C26F4 lea.l $c(a7),a7 */

done:                                                /* 0x0C25A4 / 0x0C26F8 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

/* The 0x0BE400 step is off-limits here only because it is a separate Ghidra
 * function: 0x0BE3BC reaches it through the bra at 0x0BE3D2. */
int Ea_0BE3BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4, 0xFFFFu);                                  /* 0x0BE3BC */
    push_long(m, r, 0x000BE3C4u);                          /* 0x0BE3C0 bsr $be9d2 */
    if (Ea_0BE9D2(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x836u, 0x000BE772u);                     /* 0x0BE3C4 */
    wr16(m, a4 + 0x83Au, 0x0019u);                         /* 0x0BE3CC */
    return s_BE400(m, r);                                  /* 0x0BE3D2 bra.w $be400 */
}
