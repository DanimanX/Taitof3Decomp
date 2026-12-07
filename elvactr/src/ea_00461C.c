/* ROM 0x00461C: three-point ground probe around the actor at (0x46(a4),
 * 0x4A(a4)): probe at dx = 0, +4 and -4, keep the best non-negative result in
 * D4 (-1 when all three are negative) and return it in D0.w:
 *
 *   00461C  movem.l d2-d4,-(a7) ; d2 = word 0x46(a4) ; d3 = word 0x4a(a4)
 *           d4 = 0xFFFF
 *   00462C  (d2,d3) probe ; (d2+4,d3) probe ; (d2-4,d3) probe
 *   004648  d0.w = d4 ; movem.l (a7)+,d2-d4 ; rts
 *
 * 0x04650 runs one probe (0x0BD546) and folds its result into D4: negative
 * keeps D4, 0 resets a negative D4 to 0, positive copies the word into D4. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo,hi} at ea. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD516: map probe. Column (D0.w - A5+0x998) asr 2 and row
 * (D1.w - A5+0x99A) asr 1; out of the strip map -> D0 = 0 (Z set). Otherwise
 * A0 = A5+0x994 table + row word, D0 = sign-extended column with its low byte
 * replaced by SNE of bit 7 of the map byte. Returns the callee's Z flag. */
static int h_BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, asr_w((uint16_t)d0, 2));          /* 0x0BD516/0x0BD51A */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {        /* 0x0BD51C bcc */
        r->d[0] = 0u;                                   /* 0x0BD542 moveq #0,d0 */
        return 1;
    }
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)));
    d1 = set_word(d1, asr_w((uint16_t)d1, 1));          /* 0x0BD522/0x0BD526 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {        /* 0x0BD528 bcc */
        r->d[0] = 0u;
        return 1;
    }
    d0 = set_word(d0, (uint16_t)d0);                    /* 0x0BD52E ext.l d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    r->d[1] = d1;

    {
        /* 0x0BD530/0x0BD534: A0 = A5+0x994 entry + signed row word */
        uint32_t a0 = rd32(m, a5 + 0x0994u);
        a0 += sx16(rd16(m, a0 + sx16((uint16_t)d1) * 2u));
        r->a[0] = a0;
        /* 0x0BD538 bftst (a0){0:1} tests bit 7 of the byte: set -> Z clear,
         * 0x0BD53C sne.b d0 gives 0xFF, 0x0BD53E ext.w -> 0xFFFF. */
        if ((EA_MAP_BIT(m, a0, d0)) != 0u) {
            d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
            r->d[0] = d0;
            return 0;                                   /* Z clear */
        }
        d0 = (d0 & 0xFFFF0000u) | 0x0000u;
        r->d[0] = d0;
        return 1;                                       /* Z set */
    }
}

/* ROM 0x0BD546: D0.w/D1.w probe. The map bit at 0x0BD516 decides first: bit
 * set -> the pushed D0/D1 words come back (sign-extended; N=1, Z=0). Otherwise
 * walk the object list at 0x41B81C (count 0x41B818) and return 1 when the point
 * is inside the 0x34/0x3C box, 2 inside the 0x24/0x2C box, 0 for no hit
 * (moveq: N=0, Z = value==0). A0 ends at the last record, or at the map byte
 * 0x0BD516 found. Returns the callee's N/Z as 0 (Z=1), 1 (N=0,Z=0) or
 * 2 (N=1,Z=0); V is always clear. */
static int h_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t arg0 = (uint16_t)r->d[0], arg1 = (uint16_t)r->d[1];
    int z = h_BD516(m, r);
    uint16_t d2;
    uint32_t a1, a0;

    /* 0x0BD54C movem.w (a7)+,d0-d1: MOVEM.W into a data register sign-extends
     * the loaded word over the whole register. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)arg0;
    r->d[1] = (uint32_t)(int32_t)(int16_t)arg1;
    if (!z) {                                           /* 0x0BD550 bne -> rts */
        r->a[7] += 4u;
        return 2;                                       /* ext.w left N=1, Z=0 */
    }

    if ((int16_t)rd16(m, 0x0041B818u) < 0) {            /* 0x0BD552 bmi */
        r->d[0] = 0u;                                   /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }

    d2 = rd16(m, 0x0041B818u);                          /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                   /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                               /* 0x0BD56A movea.l (a1)+ */
        a1 += 4u;
        r->a[0] = a0;
        if (!outside(m, a0 + 0x34u, (uint16_t)r->d[0]) && /* 0x0BD56C bcs */
            !outside(m, a0 + 0x3Cu, (uint16_t)r->d[1])) { /* 0x0BD574 bcc */
            r->d[0] = 1u;                               /* 0x0BD5A6 moveq #1,d0 */
            r->a[7] += 4u;
            return 1;
        }
        if (rd32(m, a0 + 0x24u) != 0u) {                /* 0x0BD57C tst.l */
            if (!outside(m, a0 + 0x24u, (uint16_t)r->d[0]) && /* 0x0BD582 bcs */
                !outside(m, a0 + 0x2Cu, (uint16_t)r->d[1])) { /* 0x0BD58A bcc */
                r->d[0] = 2u;                           /* 0x0BD59E moveq #2 */
                r->a[7] += 4u;
                return 1;
            }
        }
        d2 = (uint16_t)(d2 - 1u);                       /* 0x0BD592 dbra d2 */
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                       /* 0x0BD59A moveq #0,d0 */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x04650: one probe; fold D0 into D4. The branches read the callee's
 * condition codes, not D0: 0x0BD546's early return leaves N=1 (blt), and the
 * box-scan moveq leaves Z = (result == 0). */
static void h_04650(const f3mem_t *m, f3regs_t *r)
{
    int f;

    push_long(m, r, 0x004656u);                        /* 0x004650 jsr $bd546.l */
    f = h_BD546(m, r);

    if (f == 2)                                        /* 0x004656 blt */
        return;
    if (f == 0) {                                      /* 0x004658 beq */
        if ((int16_t)(uint16_t)r->d[4] < 0)             /* 0x00465E tst.w d4 ; bge */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0000u; /* 0x004662 clr.w d4 */
        return;
    }
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x00465A move.w d0,d4 */
}

int Ea_00461C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d2, d3;

    /* 0x00461C movem.l d2-d4,-(a7) */
    const uint32_t sp = r->a[7];
    r->a[7] = sp - 12u;                                /* D2 at the lowest address */
    wr32(m, sp - 12u, r->d[2]);
    wr32(m, sp - 8u, r->d[3]);
    wr32(m, sp - 4u, r->d[4]);

    d2 = set_word(r->d[2], rd16(m, a4 + 0x46u));       /* 0x004620 */
    d3 = set_word(r->d[3], rd16(m, a4 + 0x4Au));       /* 0x004624 */
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = set_word(r->d[4], 0xFFFFu);             /* 0x004628 move.w #$ffff,d4 */

    r->d[0] = set_word(r->d[0], (uint16_t)d2);         /* 0x00462C */
    r->d[1] = set_word(r->d[1], (uint16_t)d3);
    push_long(m, r, 0x004634u);                        /* 0x004630 bsr $4650 */
    h_04650(m, r);
    r->a[7] = sp - 12u;                                /* 0x004664 rts */

    r->d[0] = set_word(r->d[0], (uint16_t)d2);         /* 0x004634 */
    r->d[1] = set_word(r->d[1], (uint16_t)d3);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)d2 + 4u)); /* 0x004638 addq.w #4 */
    push_long(m, r, 0x00463Eu);                        /* 0x00463A bsr $4650 */
    h_04650(m, r);
    r->a[7] = sp - 12u;                                /* 0x004664 rts */

    r->d[0] = set_word(r->d[0], (uint16_t)d2);         /* 0x00463E */
    r->d[1] = set_word(r->d[1], (uint16_t)d3);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)d2 - 4u)); /* 0x004642 subq.w #4 */
    push_long(m, r, 0x004648u);                        /* 0x004644 bsr $4650 */
    h_04650(m, r);
    r->a[7] = sp - 12u;                                /* 0x004664 rts */

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);    /* 0x004648 move.w d4,d0 */
    r->d[2] = rd32(m, sp - 12u);                       /* 0x00464A movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, sp - 8u);
    r->d[4] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                 /* 0x00464E rts */
    return 0;
}
