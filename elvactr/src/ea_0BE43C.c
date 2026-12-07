/* ROM 0x0BE43C: per-frame body of a HUD/counter object. Clears three fields,
 * steps the display-list cursor (0x0BE4C2), runs the game-VM step (0x0C2892)
 * and the countdown at A4+0x50; when the countdown runs out it clears the state
 * word, sets bit (A4+4)+4 of the flag long at A5-0x6108 and repaints the panel
 * text (0x0BEE60). Either way it re-arms itself at A4+8.
 *
 *   0BE43C  clr.l (A4+0x42) ; clr.w (A4+2) ; clr.l (A4+0x62)
 *   0BE448  bsr 0x0BE4C2 ; bne 0x0BE472
 *   0BE44E  jsr 0x0C2892
 *   0BE454  subq.w #1,(A4+0x50) ; bpl 0x0BE3A8  (-> (A4)=1,(A4+2)=1,(A4+8)=0x0BE3BC)
 *   0BE45C  clr.w (A4) ; D0 = (A4+4).w + 4 ; D1 = [A5-0x6108] ; bset.b D0,D1
 *   0BE46A  [A5-0x6108] = D1 ; bsr 0x0BEE60
 *   0BE472  (A4+8).l = 0x0BE43C ; rts
 *
 * The helpers leave the registers the ROM leaves: 0x0BF03A ends with D1 = the
 * 10-bit count, and 0x006AA8 returns the buffer end in D0 with D1-D5/A0
 * restored (its movem list is d1-d5/a0). */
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
        d0 = (d0 & 0xFFFF00FFu) | rd8(m, a5 - 0x7F48u);
    } else {
        d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)rd8(m, a5 - 0x7F43u) << 8);
        d0 = (d0 & 0xFFFF00FFu) | rd8(m, a5 - 0x7F44u);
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
        r->d[2] = 0x0000FFFFu;                          /* 0x0BEE70 moveq #7,d2 ; dbra */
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

int Ea_0BE43C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0, d1, list;
    int z;

    wr32(m, a4 + 0x0042u, 0u);                          /* 0x0BE43C */
    wr16(m, a4 + 0x0002u, 0u);                          /* 0x0BE440 */
    wr32(m, a4 + 0x0062u, 0u);                          /* 0x0BE444 */

    /* 0x0BE448 bsr 0x0BE4C2. Its Z (the following bne) is decided by the same
     * two tests the callee makes: a non-positive cursor long leaves Z per that
     * long, a non-positive record head clears the cursor (Z=1). */
    list = rd32(m, a4 + 0x0836u);
    if ((int32_t)list <= 0)
        z = (list == 0u);
    else
        z = ((int32_t)rd32(m, list) <= 0);
    push_long(m, r, 0x000BE44Cu);
    Ea_0BE4C2(m, r);
    if (!z) {
        wr32(m, a4 + 0x0008u, 0x000BE43Cu);             /* 0x0BE472 */
        r->a[7] = sp + 4u;
        return 0;
    }

    s_C2892(m, r);                                      /* 0x0BE44E jsr 0x0C2892 */

    d0 = (uint16_t)(rd16(m, a4 + 0x0050u) - 1u);        /* 0x0BE454 subq.w #1 */
    wr16(m, a4 + 0x0050u, (uint16_t)d0);                /* on memory: D0 keeps what 0x0C2892 left */
    if ((int16_t)d0 >= 0) {                             /* 0x0BE458 bpl 0x0BE3A8 */
        wr16(m, a4 + 0x0000u, 1u);
        wr16(m, a4 + 0x0002u, 1u);
        wr32(m, a4 + 0x0008u, 0x000BE3BCu);
        r->a[7] = sp + 4u;
        return 0;
    }

    wr16(m, a4 + 0x0000u, 0u);                          /* 0x0BE45C clr.w (a4) */
    d0 = (uint16_t)(rd16(m, a4 + 0x0004u) + 4u);        /* 0x0BE45E..0x0BE466 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = rd32(m, a5 - 0x6108u);                         /* 0x0BE462 */
    d1 |= 1u << (d0 & 31u);                             /* 0x0BE468 bset d0,d1 (long, bit mod 32) */
    r->d[1] = d1;
    wr32(m, a5 - 0x6108u, d1);                          /* 0x0BE46A */
    s_BEE60(m, r);                                      /* 0x0BE46E bsr 0x0BEE60 */

    wr32(m, a4 + 0x0008u, 0x000BE43Cu);                 /* 0x0BE472 */
    r->a[7] = sp + 4u;                                  /* 0x0BE47A rts */
    return 0;
}
