/* ROM 0x0D1BA4: one frame of the stage/boss task: run the two stage ticks,
 * decrement the A5+0x6F24 delay (on underflow clear it and bump A5+0x1A6),
 * run 0x00D4BE and the 0x0D1D7A sub-tick, count the frame in A5+0x6F20 and
 * call 0x0D1ECC when it reaches A5+0x6F22. Then, unless A5+0x6F1F says the
 * script is paused, run the three 0x00D0BC callback slots, call the A5+0x150
 * handler, and poll the Line-A 0xA041 service (push 5, or 6 when A5+0x1F6 is
 * set) until it reports a negative result.
 *
 * The capture closes on the 0xA041 trap (0x0D1C0E): the 0x0D1C2A tail
 * (jsr $0D1C34 / 0x01C6F2 / 0x0F456E / 0x01C7AE / 0x0D1D50 and the 0xA012
 * yield) is not reached by it. */
#include "bb_auto.h"

/* ROM 0x00D0BC: run the three 10-byte callback slots at A5+0x106. For each
 * armed slot (nonzero long at +0) advance the word at +4 and, when it reaches
 * the limit at +6, step the index at +8 (wrapping to 0 when the 8-byte entry
 * at a0+2 is empty), reload +6, clear +4 and call 0x01B4A0 with the long at
 * a0+4+index*8. d0/a0-a1 are saved and restored. */
static void sub_00D0BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a1 = r->a[5] + 0x106u;
    uint32_t a0, frame = sp - 16u;
    uint16_t d0, d7 = 3u;

    wr32(m, frame + 0u, r->d[0]);              /* 0x00D0BC movem.l d0/d7/a0-a1 */
    wr32(m, frame + 4u, r->d[7]);
    wr32(m, frame + 8u, r->a[0]);
    wr32(m, frame + 12u, r->a[1]);
    r->a[7] = frame;
    for (;;) {
        a0 = rd32(m, a1);                      /* 0x00D0C8 movea.l (a1),a0 */
        if (a0 == 0u)                          /* 0x00D0CA cmpa.l #0,a0 */
            goto next;
        d0 = (uint16_t)(rd16(m, a1 + 4u) + 1u); /* 0x00D0D2 addq.w #1 */
        wr16(m, a1 + 4u, d0);                  /* 0x00D0D8 */
        if ((int16_t)d0 < (int16_t)rd16(m, a1 + 6u)) /* 0x00D0DC cmp.w ; bmi */
            goto next;
        d0 = (uint16_t)(rd16(m, a1 + 8u) + 1u); /* 0x00D0E2 */
        if (rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 8u) == 0u) /* 0x00D0E8 */
            d0 = 0u;                           /* 0x00D0EE */
        wr16(m, a1 + 8u, d0);                  /* 0x00D0F2 */
        wr16(m, a1 + 6u, rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 8u)); /* 0x00D0F6 */
        wr16(m, a1 + 4u, 0u);                  /* 0x00D0FC */
        push_long(m, r, rd32(m, a0 + 4u + (uint32_t)(int32_t)(int16_t)d0 * 8u)); /* 0x00D102 */
        push_long(m, r, 0x0000D10Cu);          /* 0x00D106 jsr $1b4a0.l */
        if (Bb_01B4A0(m, r) < 0)
            return;                            /* (untranslated callee; not reached here) */
        r->a[7] += 4u;                         /* 0x00D10C adda.w #$4,a7 */
next:
        a1 += 0x0Au;                           /* 0x00D110 adda.w #$a,a1 */
        d7 = (uint16_t)(d7 - 1u);              /* 0x00D114 dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, frame + 0u);             /* 0x00D118 movem.l (a7)+ */
    r->d[7] = rd32(m, frame + 4u);
    r->a[0] = rd32(m, frame + 8u);
    r->a[1] = rd32(m, frame + 12u);
    r->a[7] = sp + 4u;                          /* 0x00D11C rts */
}

int Bb_0D1BA4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, t;

    r->a[7] += 2u;                             /* 0x0D1BA4 addq.l #$2,a7 */
    push_long(m, r, 0x000D1BACu);              /* 0x0D1BA6 jsr $19772.l */
    if (Bb_019772(m, r) < 0)
        return -1;
    push_long(m, r, 0x000D1BB2u);              /* 0x0D1BAC jsr $f008.l */
    if (Bb_00F008(m, r) < 0)
        return -1;

    if (rd16(m, a5 + 0x49Cu) == 0u) {          /* 0x0D1BB2 tst.w $49c(a5) */
        t = (uint16_t)(rd16(m, a5 + 0x6F24u) - 1u); /* 0x0D1BB8 subq.w #$1 */
        wr16(m, a5 + 0x6F24u, t);
        if (t & 0x8000u) {                     /* 0x0D1BBC bpl */
            wr16(m, a5 + 0x6F24u, 0u);         /* 0x0D1BBE */
            wr16(m, a5 + 0x1A6u, (uint16_t)(rd16(m, a5 + 0x1A6u) + 1u)); /* 0x0D1BC2 */
        }
        push_long(m, r, 0x000D1BCCu);          /* 0x0D1BC6 jsr $d4be.l */
        if (Bb_00D4BE(m, r) < 0)
            return -1;
        push_long(m, r, 0x000D1BD0u);          /* 0x0D1BCC bsr $d1d7a */
        if (Bb_0D1D7A(m, r) < 0)
            return -1;
        wr16(m, a5 + 0x6F20u, (uint16_t)(rd16(m, a5 + 0x6F20u) + 1u)); /* 0x0D1BD0 */
        d0 = rd16(m, a5 + 0x6F20u);            /* 0x0D1BD4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == rd16(m, a5 + 0x6F22u)) {      /* 0x0D1BD8 cmp.w ; bne */
            push_long(m, r, 0x000D1BE2u);      /* 0x0D1BDE bsr $d1ecc */
            if (Bb_0D1ECC(m, r) < 0)
                return -1;
        }
    }

    if (rd8(m, a5 + 0x6F1Fu) != 0u)            /* 0x0D1BE2 tst.b $6f1f(a5) */
        return -1;                             /* 0x0D1C2A tail, no capture */
    push_long(m, r, 0x000D1BEEu);              /* 0x0D1BE8 jsr $d0bc.l */
    sub_00D0BC(m, r);
    a0 = rd32(m, a5 + 0x150u);                 /* 0x0D1BEE movea.l $150(a5),a0 */
    r->a[0] = a0;
    if (a0 != 0u)                              /* 0x0D1BF2 cmpa.l #0,a0 */
        return -1;                             /* 0x0D1BFA jsr (a0): no capture */
    if (rd32(m, a5 - 0x3280u) == 0u)           /* 0x0D1BFC tst.l -$3280(a5) */
        return -1;                             /* 0x0D1C2A tail, no capture */
    if (rd8(m, a5 + 0x1F6u) != 0u) {           /* 0x0D1C04 tst.b $1f6(a5) */
        push_word(m, r, 6u);                   /* 0x0D1C0A move.w #$6,-(a7) */
        return 0;                              /* 0x0D1C0E dc.w $a041: capture exit */
    }
    push_word(m, r, 5u);                       /* 0x0D1C1A move.w #$5,-(a7) */
    return 0;                                  /* 0x0D1C1E dc.w $a041: capture exit */
}
