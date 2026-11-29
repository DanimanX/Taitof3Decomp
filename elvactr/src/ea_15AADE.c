/* ROM 0x15AADE: arm the "probe the map" state of the object at A4 -- store A0
 * into +0x20, clear the +0x44 word, then (0x15ABA0) seed +0xD6 from the frame
 * counter, clear +0x64/+0x68, set +0x90 = 0x3100 and run the world probe
 * 0x14F550 with this record's (+0x46,+0x4A) cell coordinates. */
#include "ea_auto.h"

/* asr.w #n: arithmetic (sign-preserving) shift of a 16-bit word. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended to a 32-bit delta (adda.w / Dn.w*2 / movem.w). */
static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: C set (out of bounds) when v is outside the signed bounds. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD516: terrain bit test at (D0.w,D1.w) -- reject either coordinate past the
 * map bounds, else A0 = row list of A5+0x994 plus that row's word offset and the
 * result is bftst (A0){D0:1} (bit D0 of the row bytes, MSB first). Returns the
 * bit as 0xFFFF/0 in D0 (sne sets a whole byte, ext.w signs it) and leaves A0
 * on the row byte, which the bit field EA does not advance.
 *
 *   0BD516  D0.w = (D0.w - A5+0x998) asr 2 ; 0BD520 bcc -> out (D0 = 0)
 *   0BD522  D1.w = (D1.w - A5+0x99A) asr 1 ; 0BD52C bcc -> out (D0 = 0)
 *   0BD52E  ext.l D0 ; A0 = (A5+0x994).l ; adda.w (A0,D1.w*2),A0
 *   0BD538  bftst (A0){D0:1} ; sne.b D0 ; ext.w D0 ; rts */
static uint16_t h_bd516(const f3mem_t *m, f3regs_t *r, int *nf, int *zf)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t w, col;
    uint32_t a0, row, bit;
    uint8_t b;

    w = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));      /* 0x0BD516 */
    w = asr_w(w, 2);                                            /* 0x0BD51A */
    col = w;
    if (w >= rd16(m, a5 + 0x099Cu)) {                           /* 0x0BD51C bcc */
        r->d[0] = 0u;                                           /* 0x0BD542 moveq #0 */
        r->a[7] += 4u;                                          /* 0x0BD544 rts */
        *nf = 0;
        *zf = 1;
        return 0u;
    }
    w = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));  /* 0x0BD522 */
    w = asr_w(w, 1);                                            /* 0x0BD526 */
    if (w >= rd16(m, a5 + 0x099Eu)) {                           /* 0x0BD528 bcc */
        r->d[0] = 0u;                                           /* 0x0BD542 */
        r->a[7] += 4u;                                          /* 0x0BD544 */
        *nf = 0;
        *zf = 1;
        return 0u;
    }
    d0 = (uint32_t)(int32_t)(int16_t)col;                       /* 0x0BD52E ext.l */
    r->d[0] = d0;
    a0 = rd32(m, a5 + 0x0994u);                                 /* 0x0BD530 */
    row = sx16(w) * 2u;                                         /* 0x0BD534 index */
    a0 += sx16(rd16(m, a0 + row));                              /* 0x0BD534 adda.w */
    bit = (uint16_t)d0;                                         /* 0x0BD538 bftst */
    b = rd8(m, a0 + (bit >> 3));                                /* 0x0BD538 */
    b = (uint8_t)((b >> (7u - (bit & 7u))) & 1u);
    w = (uint16_t)(int16_t)(int8_t)(b ? 0xFF : 0x00);           /* 0x0BD53C sne.b */
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;                      /* 0x0BD53E ext.w */
    r->a[7] += 4u;                                              /* 0x0BD540 rts */
    *nf = (w & 0x8000u) != 0u;                                  /* ext.w */
    *zf = w == 0u;
    return w;
}

/* 0x0BD546: with the terrain free at (D0.w,D1.w), walk the 0x41B818+1 object
 * pointers at 0x41B81C and return 2 when (D0.w,D1.w) is inside the second box
 * (+0x24/+0x2c), 1 when inside the first (+0x34/+0x3c), 0 on no hit. A solid
 * terrain cell short-circuits straight to the rts with D0 = the argument word.
 * D1 is left sign-extended from its word (movem.w), A0 = the last record tried.
 * *ble gets the condition the caller's {ble} sees at 0x14F584: the flags the
 * bsr left (Z=1 out of map, N=1 solid, both 0 for a hit) or the moveq #0/#1/#2
 * at the exits. V stays 0, so LE is Z|N. */
static void h_bd546(const f3mem_t *m, f3regs_t *r, int *ble)
{
    const uint32_t sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, a0, a1, sp;
    uint16_t solid;
    int nf = 0, zf = 0;

    push_word(m, r, (uint16_t)d1);                 /* 0x0BD546 movem.w d0-d1 */
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x000BD54Cu);
    solid = h_bd516(m, r, &nf, &zf);               /* 0x0BD54A bsr */
    a0 = r->a[0];
    sp = r->a[7];                                  /* 0x0BD54C movem.w (a7)+ */
    d0 = sx16(rd16(m, sp));
    d1 = sx16(rd16(m, sp + 2u));
    r->a[7] = sp + 4u;
    if (solid != 0u) {                             /* 0x0BD550 bne -> rts */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[7] = sp0 + 4u;
        *ble = zf || nf;                           /* movem.w keeps the flags */
        return;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {         /* 0x0BD552 bmi -> 0BD59A */
        r->d[0] = 0u;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[7] = sp0 + 4u;
        *ble = 1;                                  /* moveq #0: Z=1 */
        return;
    }
    push_long(m, r, r->a[1]);                      /* 0x0BD55A movem.l d2/a1 */
    push_long(m, r, r->d[2]);
    d2 = ((uint16_t)rd16(m, 0x41B818u));           /* 0x0BD55E move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    a1 = 0x41B81Cu;                                /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+ */
        a1 += 4u;
        if (!outside(m, a0 + 0x34u, (uint16_t)d0)) {           /* 0x0BD56C bcs */
            if (!outside(m, a0 + 0x3Cu, (uint16_t)d1)) {        /* 0x0BD574 bcc */
                sp = r->a[7];                                  /* 0x0BD5A6 */
                r->d[2] = rd32(m, sp);
                r->a[1] = rd32(m, sp + 4u);
                r->a[7] = sp + 8u;
                r->d[0] = 1u;                                  /* 0x0BD5A2 moveq #1 */
                r->d[1] = d1;
                r->a[0] = a0;
                r->a[7] = sp0 + 4u;
                *ble = 0;                                  /* moveq #1: Z=0,N=0 */
                return;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u                     /* 0x0BD57C beq */
            && !outside(m, a0 + 0x24u, (uint16_t)d0)      /* 0x0BD582 bcs */
            && !outside(m, a0 + 0x2Cu, (uint16_t)d1)) {   /* 0x0BD58A bcc */
            sp = r->a[7];                                  /* 0x0BD59E */
            r->d[2] = rd32(m, sp);
            r->a[1] = rd32(m, sp + 4u);
            r->a[7] = sp + 8u;
            r->d[0] = 2u;                                  /* 0x0BD5A2 moveq #2 */
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[7] = sp0 + 4u;
            *ble = 0;                                  /* moveq #2: Z=0,N=0 */
            return;
        }
        if ((uint16_t)d2 == 0u)                        /* 0x0BD592 dbra d2 */
            break;                                     /* 0 -> -1 falls through */
        d2 = (uint16_t)(d2 - 1u);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    }
    sp = r->a[7];                                      /* 0x0BD596 movem.l (a7)+ */
    r->d[2] = rd32(m, sp);
    r->a[1] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    r->d[0] = 0u;                                      /* 0x0BD59A moveq #0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;
    *ble = 1;                                          /* moveq #0: Z=1 */
}

/* 0x14F550: probe the world at (0x46,0x4A) of the record -- D0 = map key, A0 =
 * the record 0x0BD9F2 found; copy that record's first four words into
 * +0xBE..+0xC4, then ask 0x0BD546 what box (0x46,0x4A) is in and keep A0 in
 * +0xC6 only when 0x14F584's {ble} is false, i.e. only for a 1 or 2 hit (a
 * solid cell also returns non-zero but leaves N=1, so it clears +0xC6). */
static void h_14F550(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a4 = r->a[4];
    uint32_t a0;
    int ble;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);   /* 0x14F550 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x14F554 */
    push_long(m, r, 0x0014F55Eu);
    Ea_0BD9F2(m, r);                                           /* 0x14F558 */
    a0 = r->a[0];
    wr16(m, a4 + 0xBCu, (uint16_t)r->d[0]);                    /* 0x14F55E */
    wr16(m, a4 + 0xBEu, rd16(m, a0));                          /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 2u));                     /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 4u));                     /* 0x14F56C */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 6u));                     /* 0x14F572 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);   /* 0x14F578 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);   /* 0x14F57A */
    push_long(m, r, 0x0014F584u);
    h_bd546(m, r, &ble);                                       /* 0x14F57E */
    if (!ble)
        wr32(m, a4 + 0xC6u, r->a[0]);                          /* 0x14F588 */
    else
        wr32(m, a4 + 0xC6u, 0u);                               /* 0x14F58E */
    r->a[7] = sp0 + 4u;                                        /* 0x14F596 rts */
}

int Ea_15AADE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x20u, r->a[0]);                /* 0x15AADE move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                     /* 0x15AAE2 clr.w $44(a4) */
    /* 0x15AAE6 bra.w 0x15ABA0 */

    wr16(m, a4 + 0xD6u, rd16(m, r->a[5] + 0x1BC6u));  /* 0x15ABA0 */
    wr32(m, a4 + 0x64u, 0u);                     /* 0x15ABA6 clr.l $64(a4) */
    wr32(m, a4 + 0x68u, 0u);                     /* 0x15ABAA clr.l $68(a4) */
    wr32(m, a4 + 0x90u, 0x3100u);                /* 0x15ABAE move.l #$3100 */

    push_word(m, r, rd16(m, a4 + 0x4Au));        /* 0x15ABB6 move.w $4a(a4) */
    push_word(m, r, rd16(m, a4 + 0x46u));        /* 0x15ABBA move.w $46(a4) */
    push_long(m, r, 0x0015ABC4u);
    h_14F550(m, r);                              /* 0x15ABBE jsr 0x14F550 */
    r->a[7] += 4u;                               /* 0x15ABC4 addq.w #4,a7 */
    r->a[7] = sp0 + 4u;                          /* 0x15ABC6 rts */
    return 0;
}
