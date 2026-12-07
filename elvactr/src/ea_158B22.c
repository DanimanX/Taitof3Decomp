/* ROM 0x158B22: move the object at A4 one step along the floor it stands on -
 * probe the floor height under (A4+0x46, A4+0x4A) with 0x0BD9F2, look that cell
 * up in the 0x41B81C tile list with 0x0BD546 and, when the list says the target
 * cell is walkable (1) or enterable (2), add the entry's +0x18/+0x1A step to
 * A4+0x46/+0x4A. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* cmp2.w: C set (=bcs taken) when the value is outside the bounds pair at
 * addr (reversed range when lo > hi; equal to a bound counts as inside). */
static int cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x0BD516: map (D0.w, D1.w) into the cell grid of the map at A5+0x994 -
 * returns 0 when outside the A5+0x99C/A5+0x99E extents, else the bit of the
 * cell's byte picked by D0 (bftst (A0){D0:1}, offset counted from the MSB, the
 * ext.l d0 of 0x0BD52E makes it the field offset). A0 ends at the cell address
 * once it is computed. */
static int Sub_0BD516(const f3mem_t *m, uint32_t a5, uint16_t d0in, uint16_t d1in,
                      uint32_t *pa0)
{
    uint16_t d0, d1;
    uint32_t a0;
    int32_t off;

    d0 = (uint16_t)(d0in - rd16(m, a5 + 0x0998u));   /* 0x0BD516 sub.w $998(a5),d0 */
    d0 = (uint16_t)((int32_t)(int16_t)d0 >> 2);      /* 0x0BD51A asr.w #$2,d0 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))       /* 0x0BD51C cmp.w ; bcc $bd542 */
        return 0;
    d1 = (uint16_t)(d1in - rd16(m, a5 + 0x099Au));   /* 0x0BD522 sub.w $99a(a5),d1 */
    d1 = (uint16_t)((int32_t)(int16_t)d1 >> 1);      /* 0x0BD526 asr.w #$1,d1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))       /* 0x0BD528 cmp.w ; bcc $bd542 */
        return 0;

    a0 = rd32(m, a5 + 0x0994u);                      /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)               /* 0x0BD534 adda.w (a0,d1.w*2),a0 */
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1 * 2u);
    *pa0 = a0;

    off = (int32_t)(int16_t)d0;                      /* 0x0BD52E ext.l d0 */
    return ((rd8(m, a0 + (uint32_t)(off >> 3))       /* 0x0BD538 bftst (a0){d0:1} */
             & (uint8_t)(0x80u >> (off & 7))) != 0u) ? 1 : 0; /* 0x0BD53C sne */
}

/* 0x0BD546: find the (D0.w, D1.w) cell in the W(0x41B818)+1 entries of the
 * 0x41B81C list. Returns 1 for the +0x34/+0x3C box hit (walkable) and 2 for the
 * +0x24/+0x2C box hit (enterable); on a hit or a miss D0/A0 hold what the ROM
 * leaves. The returned int is non-zero exactly when the caller's `ble` falls
 * through (the ROM's flags come from the `moveq` that set D0). */
static int Sub_0BD546(const f3mem_t *m, uint32_t a5, uint32_t d0in, uint32_t d1in,
                      uint32_t a0in, uint32_t *pa0, uint32_t *pd0)
{
    uint16_t d0w = (uint16_t)d0in, d1w = (uint16_t)d1in;
    uint16_t d2;
    uint32_t a0 = a0in, a1;

    if (Sub_0BD516(m, a5, d0w, d1w, &a0) != 0) {     /* 0x0BD54A bsr ; bne $bd59c */
        *pa0 = a0;
        *pd0 = (uint32_t)(int32_t)(int16_t)d0w;      /* 0x0BD54C movem.w (a7)+ sign-extends */
        return 0;
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {         /* 0x0BD552 tst.w ; bmi */
        *pa0 = a0;
        *pd0 = 0u;                                   /* 0x0BD59A moveq #$0,d0 */
        return 0;
    }

    d2 = rd16(m, 0x0041B818u);                       /* 0x0BD55E move.w $41b818.l,d2 */
    a1 = 0x0041B81Cu;                                /* 0x0BD564 lea.l $41b81c.l,a1 */
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!cmp2_out(m, a0 + 0x34u, d0w)) {         /* 0x0BD56C cmp2.w $34(a0),d0 */
            if (!cmp2_out(m, a0 + 0x3Cu, d1w)) {     /* 0x0BD574 bcc $bd5a6 */
                *pa0 = a0;
                *pd0 = 1u;                           /* 0x0BD5A6 moveq #$1,d0 */
                return 1;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u) {             /* 0x0BD57C tst.l $24(a0) */
            if (!cmp2_out(m, a0 + 0x24u, d0w)) {     /* 0x0BD582 */
                if (!cmp2_out(m, a0 + 0x2Cu, d1w)) { /* 0x0BD590 bcc $bd59e */
                    *pa0 = a0;
                    *pd0 = 2u;                       /* 0x0BD59E moveq #$2,d0 */
                    return 1;
                }
            }
        }
        if (d2 == 0u)                                /* 0x0BD592 dbra d2,$bd56a */
            break;
        d2--;
    }

    *pa0 = a0;
    *pd0 = 0u;                                       /* 0x0BD59A moveq #$0,d0 */
    return 0;
}

int Ea_158B22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, a0;
    int moved;

    d1 = wset(r->d[1], rd16(m, a4 + 0x004Au));       /* 0x158B22 move.w $4a(a4),d1 */
    d0 = wset(r->d[0], rd16(m, a4 + 0x0046u));       /* 0x158B26 move.w $46(a4),d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00158B30u);                    /* 0x158B2A jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    d1 = wset(r->d[1], (uint16_t)r->d[0]);           /* 0x158B30 move.w d0,d1 */
    d0 = wset(r->d[0], rd16(m, a4 + 0x0046u));       /* 0x158B32 move.w $46(a4),d0 */
    a0 = r->a[0];
    r->d[1] = d1;

    moved = Sub_0BD546(m, a5, d0, d1, a0, &a0, &d0); /* 0x158B36 jsr $bd546.l */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;   /* 0x0BD54C movem.w (a7)+,d0-d1 sign-extends D1 too */
    r->d[0] = d0;
    r->a[0] = a0;
    if (!moved) {                                    /* 0x158B3C ble.w $158b50 */
        r->d[1] = d1;
        r->a[7] = sp + 4u;                           /* 0x158B50 rts */
        return 0;
    }

    d0 = wset(d0, rd16(m, a0 + 0x0018u));            /* 0x158B40 move.w $18(a0),d0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)d0)); /* 0x158B44 */
    d0 = wset(d0, rd16(m, a0 + 0x001Au));            /* 0x158B48 move.w $1a(a0),d0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)d0)); /* 0x158B4C */

    r->d[1] = d1;
    r->a[7] = sp + 4u;                               /* 0x158B50 rts */
    return 0;
}
