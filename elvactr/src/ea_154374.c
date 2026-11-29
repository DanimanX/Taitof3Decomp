/* ROM 0x154374: initialise the elevator-platform object at A4 -- clear bit 14
 * of the +0x5E status word, seed the travel/anim fields (+0x90 = 0x4C00,
 * +0x64/+0x68 = 0, +0x4E = 2, +0x52/+0x54 = 0, +0x56 = 1, +0xBA = 0), probe
 * the floor map at (A4+0x46,A4+0x4A) through 0x14F550 (which fills +0xBC..+0xC4
 * from the 0x0BD9F2 record and +0xC6 from the 0x0BD546 region hit), install the
 * per-stage script 0x154402 at +0x1C and then fall into the shared object
 * prologue 0x003A4A (four handler slots, +0x20 = A4+0x34, (A4) = A6 = 0x3A7A).
 *
 *   154374  bfclr $5e(a4){1:1}                 (bit 14 of the word)
 *   15437A  move.l #$4c00,$90(a4) ; clr.l $64(a4) ; clr.l $68(a4)
 *   154392  move.w #2,$4e(a4) ; clr.w $52(a4) ; clr.w $54(a4)
 *   1543A4  move.w #1,$56(a4) ; clr.w $ba(a4)
 *   1543B0  move.w $4a(a4),-(a7) ; move.w $46(a4),-(a7) ; jsr $14f550
 *   1543BE  addq.w #4,a7
 *   1543C0  move.l #$154402,$1c(a4) ; lea $34(a4),a0 ; move.l a0,$20(a4)
 *   1543D0  clr.w $44(a4) ; jmp $3a4a
 *
 * The caller is the 0xA6352 object-type initialiser table (entry 18), and the
 * two word pushes are the callee's unused arguments: 0x14F550 re-reads
 * A4+0x4A/A4+0x46 itself, so they only move SP and leave their bytes on the
 * stack. */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: 1 when the word is outside the signed {lo, hi} pair. */
static int h_outside(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* asr.w #n on a 16-bit word: arithmetic (sign-preserving) shift. */
static uint16_t h_asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended to a 32-bit delta (adda.w / Dn.w*2 / disp16). */
static uint32_t h_sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* 0x0BDA44..0x0BDA86 (alt == 0) and 0x0BDA96..0x0BDAD8 (alt != 0): walk the
 * object list at 0x41B81C for D3+1 entries, keeping the last record that
 * contains the probe. The two arms use the record's two box slots with the
 * roles swapped. A hit replaces D0.w with the record word and A0 with the
 * record base; the second slot re-reads the D0 the first may just have
 * written, exactly as the ROM does. */
static void h_scan(const f3mem_t *m, int alt, uint16_t d2, uint16_t d1,
                   uint32_t *d0p, uint32_t *a0p)
{
    uint32_t d0 = *d0p, a0 = *a0p, a1, a2 = 0x41B81Cu;
    uint32_t d3 = rd16(m, 0x41B818u);      /* 0x0BDA3A / 0x0BDA8E */
    uint16_t w;

    if ((int16_t)d3 < 0)                   /* 0x0BDA40 / 0x0BDA94 bmi -> rts */
        return;
    for (;;) {
        a1 = rd32(m, a2);                  /* 0x0BDA44 / 0x0BDA96 movea.l (a2)+ */
        a2 += 4u;
        if (alt) {
            if (rd32(m, a1 + 0x24u) != 0u) {                    /* 0x0BDA98 */
                if (!h_outside(m, a1 + 0x24u, d2)) {            /* 0x0BDA9E */
                    w = rd16(m, a1 + 0x2Cu);
                    if ((int16_t)d0 > (int16_t)w &&             /* 0x0BDAA6 */
                        (int16_t)d1 <= (int16_t)w) {            /* 0x0BDAB0 */
                        d0 = (d0 & 0xFFFF0000u) | w;            /* 0x0BDAB2 */
                        a0 = a1 + 0x24u;                        /* 0x0BDAB6 */
                    }
                }
            }
            if (!h_outside(m, a1 + 0x34u, d2)) {                /* 0x0BDABA */
                w = rd16(m, a1 + 0x3Cu);
                if ((int16_t)d0 > (int16_t)w &&                 /* 0x0BDAC2 */
                    (int16_t)d1 <= (int16_t)w) {                /* 0x0BDACC */
                    d0 = (d0 & 0xFFFF0000u) | w;                /* 0x0BDACE */
                    a0 = a1 + 0x34u;                            /* 0x0BDAD2 */
                }
            }
        } else {
            if (rd32(m, a1 + 0x24u) != 0u) {                    /* 0x0BDA46 */
                if (!h_outside(m, a1 + 0x2Cu, d2)) {            /* 0x0BDA4C */
                    w = rd16(m, a1 + 0x24u);
                    if ((int16_t)d0 > (int16_t)w &&             /* 0x0BDA54 */
                        (int16_t)d1 <= (int16_t)w) {            /* 0x0BDA5A */
                        d0 = (d0 & 0xFFFF0000u) | w;            /* 0x0BDA60 */
                        a0 = a1 + 0x2Cu;                        /* 0x0BDA64 */
                    }
                }
            }
            if (!h_outside(m, a1 + 0x3Cu, d2)) {                /* 0x0BDA68 */
                w = rd16(m, a1 + 0x34u);
                if ((int16_t)d0 > (int16_t)w &&                 /* 0x0BDA70 */
                    (int16_t)d1 <= (int16_t)w) {                /* 0x0BDA76 */
                    d0 = (d0 & 0xFFFF0000u) | w;                /* 0x0BDA7C */
                    a0 = a1 + 0x3Cu;                            /* 0x0BDA80 */
                }
            }
        }
        if (d3 == 0u)                      /* 0x0BDA84 / 0x0BDAD6 dbra d3 */
            break;
        d3 = (d3 - 1u) & 0xFFFFu;
    }
    *d0p = d0;
    *a0p = a0;
}

/* 0x0BD9F2: probe the map/object world at (D0.w,D1.w) -- index the strip table
 * at A5+0x988, walk that strip's row list for the bucket covering D1.w, then
 * scan the D3+1 object pointers at 0x41B81C and keep the last box whose {cmp2}
 * bounds and edges contain the probe; returns the found key word in D0.w and
 * its record address in A0. Off the map (either coordinate outside the
 * A5+0x99C/0x99E grid counts) the ROM loads D0.w = 0x7FFF (0x0BD9BC
 * move.w #$7fff) and A0 = 0x0BD5AE, then still runs the object scan. Only
 * D0/D1/A0 change; D2-D4/A1/A2 are restored by the movem. */
static void h_BD9F2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];          /* entry SP: the return address */
    const uint32_t sp = sp0 - 20u;         /* 0x0BD9F2 movem.l d2-d4/a1-a2 */
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2, d3, d4, a0;
    uint32_t row, ea;
    int in_map = 1;

    r->a[7] = sp;
    wr32(m, sp + 0x00u, r->d[2]);
    wr32(m, sp + 0x04u, r->d[3]);
    wr32(m, sp + 0x08u, r->d[4]);
    wr32(m, sp + 0x0Cu, r->a[1]);
    wr32(m, sp + 0x10u, r->a[2]);

    d3 = 0xFFu;                            /* 0x0BD9F6 moveq #$ff,d3 */
    d2 = (uint16_t)d0;                     /* 0x0BD9F8 move.w d0,d2 */

    /* 0x0BD9FA..0x0BDA06: row = (D1.w - A5+0x99A).w asr 1, reject if past rows */
    d4 = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    d4 = h_asr_w((uint16_t)d4, 1);                     /* 0x0BDA00 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu))         /* 0x0BDA02 bcc */
        in_map = 0;
    /* 0x0BDA08..0x0BDA14: column = (D0.w - A5+0x998).w asr 2, reject if past */
    if (in_map) {
        d4 = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
        d4 = h_asr_w((uint16_t)d4, 2);                 /* 0x0BDA0E */
        if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu))     /* 0x0BDA10 bcc */
            in_map = 0;
    }

    if (in_map) {
        /* 0x0BDA16..0x0BDA24: A0 = row-list base of the strip at A5+0x988 */
        a0 = rd32(m, a5 + 0x0988u);
        row = rd16(m, a0 + h_sx16((uint16_t)d4) * 2u); /* 0x0BDA1A */
        d4 = (uint16_t)(0u - row);                     /* 0x0BDA1E neg.w d4 */
        ea = a0 + h_sx16((uint16_t)d4) * 2u - 2u;      /* 0x0BDA20 -$2(a0,d4.w) */
        a0 += h_sx16(rd16(m, ea));                     /* adda.w, sign-extended */
        a0 -= 4u;                                      /* 0x0BDA24 subq.w #4,a0 */
        /* 0x0BDA26..0x0BDA2A: first bucket whose top word is >= D1.w */
        do {
            a0 += 4u;                                  /* 0x0BDA26 addq.w #4 */
        } while ((int16_t)d1 > (int16_t)rd16(m, a0));  /* 0x0BDA28 bgt */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);         /* 0x0BDA2C move.w (a0)+,d0 */
        a0 += 2u;
        a0 += h_sx16(rd16(m, a0));                     /* 0x0BDA2E adda.w (a0),a0 */
    } else {
        /* 0x0BD9BC: off the map -> D0.w = 0x7FFF and the sentinel record. */
        d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;             /* move.w #$7fff,d0 */
        a0 = 0x000BD5AEu;                              /* movea.l #$bd5ae,a0 */
    }

    /* 0x0BDA30..0x0BDA38: D3.w != 0 picks the second arm (D3 is always 0xFF
     * here, so the 0x0BDA3A arm is unreachable from this entry). */
    if ((uint16_t)d3 != 0u)                            /* 0x0BDA36 bne $bda8e */
        h_scan(m, 1, (uint16_t)d2, (uint16_t)d1, &d0, &a0);
    else
        h_scan(m, 0, (uint16_t)d2, (uint16_t)d1, &d0, &a0);

    /* 0x0BDA88 / 0x0BDADA: movem.l (a7)+,d2-d4/a1-a2 ; rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->d[2] = rd32(m, sp + 0x00u);
    r->d[3] = rd32(m, sp + 0x04u);
    r->d[4] = rd32(m, sp + 0x08u);
    r->a[1] = rd32(m, sp + 0x0Cu);
    r->a[2] = rd32(m, sp + 0x10u);
    r->a[7] = sp0 + 4u;
}

/* 0x0BD516: probe the floor grid at (D0.w,D1.w). Bias/scale each coordinate,
 * range-check it against the A5+0x99C/0x99E grid counts, take the row's byte
 * pointer from the A5+0x994 table and test bit (column mod 32) of the 5-byte
 * window there with bftst: D0.w becomes 0xFFFF when the bit is set, else
 * 0x0000 (sne.b + ext.w), and A0 = the row byte. Off the grid D0 = 0 and A0
 * keeps its value. Returns the Z flag the ROM leaves for the caller's
 * 0x0BD550 bne (0 = bit set, so the caller's `ble` sees N). */
static int h_BD516(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                   uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, off, b;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));  /* 0x0BD516 */
    int z;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    d0 = (d0 & 0xFFFF0000u) | x;
    if ((uint16_t)x >= rd16(m, a5 + 0x099Cu)) {      /* 0x0BD51C bcc 0x0BD542 */
        d0 = 0u;                                     /* 0x0BD542 moveq #0,d0 */
        z = 1;
    } else {
        uint16_t y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));

        y = (uint16_t)((int16_t)y >> 1);             /* 0x0BD526 asr.w #1 */
        d1 = (d1 & 0xFFFF0000u) | y;
        if ((uint16_t)y >= rd16(m, a5 + 0x099Eu)) {  /* 0x0BD52C bcc 0x0BD542 */
            d0 = 0u;
            z = 1;
        } else {
            uint32_t a0 = rd32(m, a5 + 0x0994u);     /* 0x0BD530 */

            d0 = (uint32_t)(int32_t)(int16_t)x;      /* 0x0BD52E ext.l d0 */
            /* 0x0BD534 adda.w (a0, d1.w * 2), a0 */
            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)y);
            /* 0x0BD538 bftst (a0){D0:1}: the bit offset is D0 itself (the
             * column just sign-extended), counted from the MSB of the byte at
             * A0 -- the byte address is A0 + offset/8, so the column selects
             * the bit inside the row. 0x0BD53C sne.b + 0x0BD53E ext.w then
             * make the low word 0xFFFF when the bit is set (sign-extending
             * the 0xFF byte, so N is set and the caller's `ble` fires) and
             * 0x0000 when it is clear. */
            off = (uint32_t)(int32_t)(int16_t)(uint16_t)d0 >> 3;
            b = rd8(m, a0 + off);
            d0 = (d0 & 0xFFFF0000u) |
                 ((b & (0x80u >> (d0 & 7u))) != 0u ? 0xFFFFu : 0x0000u);
            *pa0 = a0;
            z = (d0 & 0xFFFFu) == 0u;
        }
    }
    *pd0 = d0;
    *pd1 = d1;
    r->a[7] += 4u;                                   /* 0x0BD540 rts */
    return z;
}

/* 0x0BD546: region lookup at (D0.w,D1.w) over the count at 0x41B818 and the
 * record pointers at 0x41B81C (box 1 = +0x34..+0x3E, optional box 2 =
 * +0x24..+0x2E). D0 = 1 first box, 2 second box, 0 no hit; A0 = the record (or
 * the grid byte when 0x0BD516 short-circuits). Returns 1 when its rts leaves
 * the flags that make the caller's `ble` branch, 0 when the caller falls
 * through. */
static int h_BD546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                   uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, d2 = r->d[2], a1 = r->a[1];
    uint32_t a0 = *pa0;
    uint16_t d2w;
    int z, res = 0;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)d0);
    wr16(m, r->a[7] + 2u, (uint16_t)d1);
    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr 0x0BD516 */
    z = h_BD516(m, r, a5, &d0, &d1, &a0);
    /* 0x0BD54C movem.w (a7)+,d0-d1: a word load into a data register is
     * sign-extended to 32 bits, so D0/D1 get their full entry values back. */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    if (!z) {                                        /* 0x0BD550 bne 0x0BD59C */
        /* D0.w = 0xFFFF from ext.w, so the caller's `ble` (N != V) is taken. */
        *pd0 = d0;
        *pd1 = d1;
        *pa0 = a0;
        r->a[7] += 4u;                               /* rts */
        return 1;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 bmi 0x0BD59A */
        *pd0 = 0u;                                   /* moveq #0,d0 */
        *pd1 = d1;
        *pa0 = a0;
        r->a[7] += 4u;
        return 1;
    }
    push_long(m, r, a1);                             /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, d2);
    d2 = (d2 & 0xFFFF0000u) | rd16(m, 0x41B818u);    /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 lea */
    d2w = (uint16_t)d2;
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!h_outside(m, a0 + 0x0034u, (uint16_t)d0) &&
            !h_outside(m, a0 + 0x003Cu, (uint16_t)d1)) {
            res = 1;                                 /* 0x0BD574 bcc 0x0BD5A6 */
            break;
        }
        if (rd32(m, a0 + 0x0024u) != 0u &&           /* 0x0BD57C second box */
            !h_outside(m, a0 + 0x0024u, (uint16_t)d0) &&
            !h_outside(m, a0 + 0x002Cu, (uint16_t)d1)) {
            res = 2;                                 /* 0x0BD58A bcc 0x0BD59E */
            break;
        }
        d2w = (uint16_t)(d2w - 1u);                  /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;                                   /* 0x0BD596 */
    }
    a1 = rd32(m, r->a[7] + 4u);                      /* movem.l (a7)+,d2/a1 */
    d2 = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->d[2] = d2;
    r->a[1] = a1;
    *pd1 = d1;
    *pa0 = a0;
    if (res == 0) {
        *pd0 = 0u;                                   /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 1;
    }
    *pd0 = (uint32_t)res;                            /* 0x0BD5A2/0x0BD5AA moveq */
    r->a[7] += 4u;
    return 0;
}

/* 0x14F550: probe the floor at the object origin (A4+0x46,A4+0x4A) -- the
 * 0x0BD9F2 map record fills +0xBC (key) and +0xBE..+0xC4 (its first four
 * words), then 0x0BD546 stores itself at +0xC6 when the origin is inside an
 * object region, 0 when it is not. Its own word arguments are ignored. */
static void h_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0;

    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x004Au); /* 0x14F550 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x14F554 */

    push_long(m, r, 0x14F55Eu);                      /* 0x14F558 jsr 0x0BD9F2 */
    r->d[0] = d0;
    r->d[1] = d1;
    h_BD9F2(m, r);
    d0 = r->d[0];
    a0 = r->a[0];

    wr16(m, a4 + 0x00BCu, (uint16_t)d0);             /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0u));         /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 2u));         /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 4u));         /* 0x14F56Cu */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 6u));         /* 0x14F572 */

    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;          /* 0x14F578 move.w d0,d1 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x14F57A */

    push_long(m, r, 0x14F584u);                      /* 0x14F57E jsr 0x0BD546 */
    {
        int ble = h_BD546(m, r, r->a[5], &d0, &d1, &a0);

        if (ble)
            wr32(m, a4 + 0x00C6u, 0u);               /* 0x14F58E move.l #0 */
        else
            wr32(m, a4 + 0x00C6u, a0);               /* 0x14F588 move.l a0 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;                                    /* 0x14F596 A0 = the record */
    r->a[7] += 4u;                                   /* 0x14F596 rts */
}

int Ea_154374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f;

    f = (uint16_t)(rd16(m, a4 + 0x005Eu) & 0xBFFFu); /* 0x154374 bfclr {1:1} */
    wr16(m, a4 + 0x005Eu, f);
    wr32(m, a4 + 0x0090u, 0x00004C00u);              /* 0x15437A */
    wr32(m, a4 + 0x0064u, 0u);                       /* 0x154382 */
    wr32(m, a4 + 0x0068u, 0u);                       /* 0x15438A */
    wr16(m, a4 + 0x004Eu, 2u);                       /* 0x154392 */
    wr16(m, a4 + 0x0052u, 0u);                       /* 0x154398 */
    wr16(m, a4 + 0x0054u, 0u);                       /* 0x15439E */
    wr16(m, a4 + 0x0056u, 1u);                       /* 0x1543A4 */
    wr16(m, a4 + 0x00BAu, 0u);                       /* 0x1543AA */

    push_word(m, r, rd16(m, a4 + 0x004Au));          /* 0x1543B0 */
    push_word(m, r, rd16(m, a4 + 0x0046u));          /* 0x1543B4 */
    push_long(m, r, 0x1543BEu);                      /* 0x1543B8 jsr 0x14F550 */
    h_14F550(m, r);
    r->a[7] += 4u;                                   /* 0x1543BE addq.w #4,a7 */

    wr32(m, a4 + 0x001Cu, 0x00154402u);              /* 0x1543C0 */
    r->a[0] = a4 + 0x0034u;                          /* 0x1543C8 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                  /* 0x1543CC */
    wr16(m, a4 + 0x0044u, 0u);                       /* 0x1543D0 */

    /* 0x1543D4 jmp 0x003A4A: the shared object prologue. */
    wr32(m, a4 + 0x000Cu, 0x00003A9Au);              /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);              /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);              /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);              /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                          /* 0x003A6A */
    wr32(m, a4 + 0x0020u, r->a[0]);                  /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                           /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                  /* 0x003A76 */

    r->a[7] += 4u;                                   /* 0x003A78 rts */
    return 0;
}
