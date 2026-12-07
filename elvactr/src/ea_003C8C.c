/* ROM 0x003C8C: script-driven sound trigger. If the object at A4 lies inside
 * the camera window, convert its world position to a map-cell nibble, add the
 * per-cell byte to the script word (A3)+ and hand the sum to the sound driver
 * 0x002F3A. Either way the script pointer is advanced by one word and stored
 * at A4+0x1C. The whole body sits between movem.l d0-d1/a0 and its restore, so
 * D0, D1 and A0 come back unchanged.
 *
 *   003C8C  movem.l D0-D1/A0,-(A7)
 *   003C90  jsr 0x150B26           ; on-screen gate -> D0 = 0 or -1
 *   003C96  bne.w 0x3CD4           ; off screen: just consume the script word
 *   003C9A  D1 = (A4+0x4A).w ; D0 = (A4+0x46).w ; jsr 0x0BDE8C (nibble)
 *   003CA8  D1 = (A3)+ ; A0 = 0x3CC4 ; D0 = (A0 + D0.w*2).w ; D1 += D0
 *   003CB6  push.w D1 ; jsr 0x2F3A ; lea 2(A7),A7
 *   003CC2  bra 0x3CD6
 *   003CD4  tst.w (A3)+
 *   003CD6  movem.l (A7)+,D0-D1/A0 ; bra 0x3DBE -> move.l A3,(A4+0x1C) ; rts
 *
 * 0x3CC4 is an 8-word table of per-cell pitch deltas (0 or 0xE0). */
#include "ea_auto.h"

/* cmp2: C set when the value is outside [lo,hi] (reversed bounds are invalid). */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* ROM 0x0150B26: 1 when the object leaves the camera window, else 0. The two
 * cmp2 bound pairs sit at 0x150B52 (X: -16..336) and 0x150B56 (Y: -16..239);
 * each operand's 32-bit base displacement is relative to its own word. */
static uint32_t s_150B26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int16_t v;

    v = (int16_t)(uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u)); /* 0x150B26 sub.w $1bc4(a5) */
    if (cmp2_w_out(v, (int16_t)rd16(m, 0x150B52u), (int16_t)rd16(m, 0x150B54u)))
        return 0xFFFFFFFFu;                                                /* 0x150B4E */
    v = (int16_t)(uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u)); /* 0x150B38 sub.w $1bc6(a5) */
    if (cmp2_w_out(v, (int16_t)rd16(m, 0x150B56u), (int16_t)rd16(m, 0x150B58u)))
        return 0xFFFFFFFFu;
    return 0u;                                                             /* 0x150B4A */
}

/* ROM 0x0BDE8C: map-cell nibble for the point (D0,D1), or 0 off the map.
 * D1 supplies the row, the long at A5+0x9A0 is the row-pointer table, and the
 * ext.l/lsl.l #2 on D0 is the 4-bit cell's bit offset for bfextu (a0){D0:4}. */
static uint32_t s_0BDE8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t row, col;
    uint32_t a0;

    row = (int16_t)(uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x09A6u)); /* 0x0BDE8C */
    row = (int16_t)(row >> 3);                                            /* 0x0BDE90 */
    if ((uint16_t)row >= rd16(m, a5 + 0x09AAu))                           /* 0x0BDE92 bcc */
        return 0u;
    col = (int16_t)(uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x09A4u)); /* 0x0BDE98 */
    col = (int16_t)(col >> 3);                                            /* 0x0BDE9C */
    if ((uint16_t)col >= rd16(m, a5 + 0x09A8u))                           /* 0x0BDE9E bcc */
        return 0u;
    /* 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0: memory-indirect post-indexed --
     * the long at A5+0x9A0 is the row-pointer table, the index selects a row. */
    a0 = rd32(m, rd32(m, a5 + 0x09A0u) + (uint32_t)(int32_t)row * 4u);
    /* 0x0BDEAE bfextu (a0){D0:4}: 4-bit cell at bit offset row-independent
     * column*4 (what the ext.l/lsl.l #2 above computed). */
    {
        uint32_t off = (uint32_t)(int32_t)col * 4u;
        uint16_t bits = rd16(m, a0 + (off >> 3));

        return (uint32_t)((bits >> (16u - (off & 7u) - 4u)) & 0xFu);
    }
}

/* ROM 0x002E8C: flush the record staged at A5-0x7E2C into the sound DPRAM at
 * A1 + D1, one leading count byte followed by that many bytes, index wrapping
 * at 0x400. */
static void s_2E8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t src = a5 - 0x7E2Cu;
    uint32_t dst = r->a[1];
    uint32_t idx = (uint16_t)r->d[1];
    uint8_t count = rd8(m, src);
    uint8_t i;

    src += 1u;
    wr8(m, dst + (idx & 0x3FFu), count);
    idx = (idx + 1u) & 0x3FFu;
    for (i = (uint8_t)(count - 1u); i > 0u; i--) {
        wr8(m, dst + (idx & 0x3FFu), rd8(m, src));
        src += 1u;
        idx = (idx + 1u) & 0x3FFu;
    }
    r->d[0] = 0x0000FFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | idx;
    r->a[2] = src;
}

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18. The word at A5-0x7E1C selects the sign of the correction. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);
    int16_t m16 = (int16_t)rd16(m, a5 - 0x7E1Au);
    uint16_t sub = (uint16_t)(d0 - 0x20u);
    int32_t s = (int32_t)(int16_t)d0 - 0x20;
    int n = (int)(sub >> 15) & 1;
    int v = (s < -32768 || s > 32767);
    int16_t res;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {
        if (n == v) {
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16);
        }
    } else {
        if (sub == 0u || n != v) {
            res = m16;
        } else {
            int32_t p = (int32_t)(int16_t)sub * m16;
            int16_t lo = (int16_t)(uint16_t)p;
            lo = (int16_t)(lo >> 8);
            lo = (int16_t)(uint16_t)(0u - (uint16_t)lo);
            res = (int16_t)(uint16_t)((uint16_t)lo + (uint16_t)m16);
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)res & 0x7Fu));   /* 0x003740 */
}

/* ROM 0x002F8E (sound handler 0): voice select for the byte at (A0). A byte
 * with bit 7 set is also re-sent from the saved copy in D2. */
static void s_2F8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t b = rd8(m, a0);
    uint8_t idx = (uint8_t)(b & 0x7Fu);

    if ((b & 0x80u) != 0u) {                               /* 0x002F92 bmi */
        r->d[0] = idx;
        wr8(m, a5 - 0x7EACu + idx, b);                     /* 0x002FD8 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | idx;           /* 0x002FDC */

        wr16(m, a5 - 0x7E2Cu, 0x0381u);
        wr8(m, a5 - 0x7E2Au, b);
        s_2E8C(m, r);

        wr16(m, a5 - 0x7E1Cu, 0u);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
        s_3706(m, r);

        wr16(m, a5 - 0x7E2Cu, 0x0486u);
        wr8(m, a5 - 0x7E2Au, b);
        wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
        s_2E8C(m, r);

        wr16(m, a5 - 0x7E2Cu, 0x0486u);
        wr8(m, a5 - 0x7E2Au, (uint8_t)r->d[2]);
        wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
        s_2E8C(m, r);
    } else {
        wr8(m, a5 - 0x7EACu + idx, b);                     /* 0x002F98 */

        wr16(m, a5 - 0x7E2Cu, 0x0381u);
        wr8(m, a5 - 0x7E2Au, b);
        s_2E8C(m, r);

        wr16(m, a5 - 0x7E1Cu, 0u);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
        s_3706(m, r);

        wr16(m, a5 - 0x7E2Cu, 0x0486u);
        wr8(m, a5 - 0x7E2Au, b);
        wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
        s_2E8C(m, r);
    }
}

/* ROM 0x003024 (sound handler 1): same three records as handler 0, but the
 * voice index is always (byte & 0x7F) and a 0x488 record ends the sequence. */
static void s_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t idx = (uint16_t)(rd8(m, a0) & 0x7Fu);          /* 0x003026-0x003028 */

    wr8(m, a5 - 0x7EACu + idx, rd8(m, a0));                 /* 0x003030 */

    wr16(m, a5 - 0x7E2Cu, 0x0381u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    s_2E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    s_2E8C(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0488u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    s_2E8C(m, r);
}

/* ROM 0x00307A (sound handler 2): per-voice effect records 0x68D/0x68E plus an
 * optional 0x58F, then the duration word into the voice table at A5+0x9EAE
 * (the byte array at A5+0x9E8F holds the effect index). */
static void s_307A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0;
    uint32_t p1, p2;
    uint8_t t;

    d0 = rd8(m, a0);                                        /* 0x00307C */
    d0 = (uint16_t)(d0 - 1u);                               /* 0x00307E subi.w #1 */
    d0 = (uint16_t)((int16_t)d0 << 3);                      /* 0x003082 asl.w #3 */
    d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u))); /* 0x003084 add.b */

    p1 = a5 - 0x6152u + (uint32_t)(int32_t)(int16_t)d0 * 2u; /* 0x003088 pea A5+0x9EAE */
    p2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)d0;      /* 0x00308E pea A5+0x9E8F */

    if (rd16(m, p1) != 0u) {                                /* 0x003094 */
        t = rd8(m, p2);                                     /* 0x00309C */
        if (t != 0u) {                                      /* 0x0030A2 beq */
            wr16(m, a5 - 0x7E2Cu, 0x058Fu);
            wr8(m, a5 - 0x7E2Au, rd8(m, a0));
            wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
            wr8(m, a5 - 0x7E28u, t);
            s_2E8C(m, r);
        }
    }

    wr16(m, a5 - 0x7E2Cu, 0x068Du);                         /* 0x0030BC */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 3u));
    wr8(m, a5 - 0x7E27u, rd8(m, a0 + 4u));
    s_2E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                         /* 0x0030D2 */
    wr16(m, a5 - 0x7E1Au, 0u);
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x068Eu);                         /* 0x0030EA */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 5u));
    wr8(m, a5 - 0x7E27u, rd8(m, a5 - 0x7E18u));
    s_2E8C(m, r);

    wr8(m, p2, rd8(m, a0 + 5u));                            /* 0x003102 move.b $5(a0),(a2) */

    d0 = (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 6u);        /* 0x003108..0x00310E */
    if ((int16_t)d0 >= 0) {                                 /* 0x003110 bmi */
        if (d0 == 0u)                                       /* 0x003112 bne */
            d0 = 1u;                                        /* 0x003114 */
        d0 = (uint16_t)((int16_t)d0 * 0x3C);                /* 0x003116 muls.w #$3c */
    }
    wr16(m, p1, d0);                                        /* 0x00311A move.w d0,(a2) */
}

/* ROM 0x00311E (sound handler 3): copy (A0)+ bytes to A1+D1, D1 wrapping at
 * 0x400. */
static void s_311E(const f3mem_t *m, f3regs_t *r)
{
    uint8_t n = rd8(m, r->a[0]);                            /* 0x003120 */
    uint16_t idx = (uint16_t)r->d[1];

    r->a[0] += 1u;
    for (uint16_t i = 0; i < n; i++) {                      /* 0x00312E dbra */
        wr8(m, r->a[1] + idx, rd8(m, r->a[0]));
        r->a[0] += 1u;
        idx = (uint16_t)((idx + 1u) & 0x3FFu);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | idx;
}

/* ROM 0x003134 (sound handler 4): bare rts. */
static void s_3134(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
}

/* ROM 0x002F3A: sound command dispatcher. The command word is the caller's
 * pushed argument (0x1C(A7) after the 24-byte movem). A non-zero mute byte at
 * A5-0x7EB0, a negative id or an id above the 0x8334 limit drop the command.
 * Otherwise the id selects a record from the pointer table at [A5-0x7EB4] and
 * the record's first byte picks one of five handlers through the word jump
 * table at 0x2F84 (entries 0x2F8E, 0x3024, 0x307A, 0x311E, 0x3134). The
 * DPRAM word at 0xC00480 is halved around the handler and restored doubled. */
static void s_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t base = sp - 24u;
    uint16_t arg = rd16(m, sp + 4u);
    uint32_t d0, d1, a0, a1;

    r->a[7] = base;                                         /* 0x002F3A movem.l */
    wr32(m, base + 0u, r->d[0]);
    wr32(m, base + 4u, r->d[1]);
    wr32(m, base + 8u, r->d[2]);
    wr32(m, base + 12u, r->a[0]);
    wr32(m, base + 16u, r->a[1]);
    wr32(m, base + 20u, r->a[2]);

    if (rd8(m, a5 - 0x7EB0u) != 0u)                         /* 0x002F3E tst.b */
        goto done;
    if ((int16_t)arg < 0)                                   /* 0x002F48 bmi */
        goto done;
    if ((int16_t)arg > (int16_t)rd16(m, 0x8334u))           /* 0x002F50 cmp ; bgt */
        goto done;

    a1 = 0x00C00000u;                                       /* 0x002F54 */
    d1 = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);            /* 0x002F5A lsr.w #1 */
    a0 = rd32(m, a5 - 0x7EB4u);                             /* 0x002F60 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)arg * 4u); /* 0x002F64 */
    d0 = rd8(m, a0);                                        /* 0x002F68 moveq #0 + move.b */
    a0 += 1u;

    r->a[0] = a0;                                           /* registers the handler sees */
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    switch (rd16(m, 0x2F84u + d0 * 2u)) {                   /* 0x002F6C */
    case 0x000Au: s_2F8E(m, r); break;                      /* 0x002F8E */
    case 0x00A0u: s_3024(m, r); break;                      /* 0x003024 */
    case 0x00F6u: s_307A(m, r); break;                      /* 0x00307A */
    case 0x019Au: s_311E(m, r); break;                      /* 0x00311E */
    case 0x01B0u: s_3134(m, r); break;                      /* 0x003134 */
    default: break;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                               /* 0x002F78 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1);                              /* 0x002F7A */

done:
    r->d[0] = rd32(m, base + 0u);                           /* 0x002F7E movem.l (A7)+ */
    r->d[1] = rd32(m, base + 4u);
    r->d[2] = rd32(m, base + 8u);
    r->a[0] = rd32(m, base + 12u);
    r->a[1] = rd32(m, base + 16u);
    r->a[2] = rd32(m, base + 20u);
    r->a[7] = base + 24u + 4u;                              /* pops the caller PC */
}

int Ea_003C8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t sp = r->a[7];
    uint32_t save = sp - 12u;
    uint32_t d0, d1;

    r->a[7] = save;                                         /* 0x003C8C movem.l */
    wr32(m, save + 0u, r->d[0]);
    wr32(m, save + 4u, r->d[1]);
    wr32(m, save + 8u, r->a[0]);

    r->d[0] = s_150B26(m, r);                               /* 0x003C90 jsr 0x150B26 */
    if (r->d[0] != 0u) {                                    /* 0x003C96 bne.w 0x3CD4 */
        a3 += 2u;                                           /* 0x003CD4 tst.w (A3)+ */
        goto epilogue;
    }

    d1 = rd16(m, a4 + 0x004Au);                             /* 0x003C9A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d0 = rd16(m, a4 + 0x0046u);                             /* 0x003C9E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = s_0BDE8C(m, r);                                    /* 0x003CA2 jsr 0x0BDE8C */

    d1 = rd16(m, a3);                                       /* 0x003CA8 move.w (A3)+,D1 */
    a3 += 2u;
    d0 = rd16(m, 0x3CC4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x003CB0 */
    d1 = (uint16_t)(d1 + d0);                               /* 0x003CB4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    push_word(m, r, (uint16_t)d1);                          /* 0x003CB6 */
    push_long(m, r, 0x003CBEu);                             /* 0x003CB8 jsr 0x2F3A */
    s_2F3A(m, r);
    r->a[7] += 2u;                                          /* 0x003CBE lea 2(A7),A7 */

epilogue:
    r->d[0] = rd32(m, save + 0u);                           /* 0x003CD6 movem.l (A7)+ */
    r->d[1] = rd32(m, save + 4u);
    r->a[0] = rd32(m, save + 8u);
    r->a[7] = save + 12u;
    r->a[3] = a3;                                           /* 0x003DBE move.l A3,(A4+0x1C) */
    wr32(m, a4 + 0x001Cu, a3);
    r->a[7] += 4u;                                          /* 0x003DC2 rts */
    return 0;
}
