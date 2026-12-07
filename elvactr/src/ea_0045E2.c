/* ROM 0x0045E2: classify the map position in front of the object at A4 (x =
 * +0x46, y = +0x4A, the x probe shifted +8 when the +0xAC flip word is set,
 * -8 otherwise) through the 0x0BD546 solid/box test: a solid cell or a
 * non-rectangle hit becomes -1, an empty one 0, a rectangle hit keeps 1/2.
 *
 *   0045E2  d0 = w[A4+0x46] ; 0045E6 d1 = w[A4+0x4A]
 *   0045EA  tst.w $AC(A4) ; beq -> d0 -= 8 ; else d0 += 8
 *   0045F8  jsr 0x0BD546
 *   0045FE  blt 0x4612 (D0 = -1) ; 004602 beq 0x4618 (D0 = 0)
 *   004606  cmpi.w #2,D0 ; 00460A beq 0x4610 ; 00460C/0x4610/0x461A rts
 *
 * 0x0BD546 leaves D0/A0 from its probe and its condition codes from the last
 * flag-setting step, so `blt` follows the solid-cell path (N=1 from the
 * 0xFFFF ext.w), not the restored D0 value. */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: true when v lies OUTSIDE the signed inclusive bounds
 * {w[ea], w[ea+2]}. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD516: solid-bit probe of the 0x994 column map cell at (D0, D1).
 * Returns 0xFFFF when the cell's high bit is set, 0 when the coordinates are
 * out of bounds or the bit is clear; A0 = the cell on the hit path. */
static uint16_t s_0BD516(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint32_t a0;

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));    /* 0x0BD516/0x0BD51A */
    d0 = (uint16_t)((int16_t)d0 >> 2);              /* asr.w #2 */
    if (d0 >= rd16(m, a5 + 0x099Cu)) {              /* 0x0BD51C bcc 0x0BD542 */
        *a0_out = r->a[0];
        return 0u;
    }
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));    /* 0x0BD522/0x0BD526 */
    d1 = (uint16_t)((int16_t)d1 >> 1);              /* asr.w #1 */
    if (d1 >= rd16(m, a5 + 0x099Eu)) {              /* 0x0BD528 bcc 0x0BD542 */
        *a0_out = r->a[0];
        return 0u;
    }

    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ; 0x0BD534 adda.w */
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d1 * 2));
    *a0_out = a0;

    /* 0x0BD538 bftst (a0){d0:1} -> bit d0 (signed, from MSB of (a0)) */
    {
        int32_t off = (int32_t)(int16_t)d0;
        int32_t byte_off = (off >= 0) ? (off >> 3) : -(((-off) + 7) >> 3);
        unsigned bit = (unsigned)(off & 7);

        return ((rd8(m, a0 + (uint32_t)byte_off) & (0x80u >> bit)) != 0u)
               ? 0xFFFFu : 0u;
    }
}

/* ROM 0x0BD546: 0 when the cell is free, else 1/2 for the first 0x41B81C
 * rectangle that spans (D0, D1), or the solid-probe result. Returns a flag
 * class: 1 = solid (N=1), 2 = "0" (Z=1), 0 = a 1/2 hit (N=0,Z=0).
 * D0/D1 are restored by the movem.w pair; D2/A1 by the movem.l pair. */
static int s_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint16_t probe, d2w;
    uint32_t a0, a1;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr.b 0x0BD516 */
    push_word(m, r, d1w);
    push_word(m, r, d0w);
    push_long(m, r, 0x000BD54Cu);
    probe = s_0BD516(m, r, &a0);
    r->a[7] += 4u;

    /* 0x0BD54C movem.w (a7)+,d0-d1: sign-extends both words; flags unchanged */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1w = rd16(m, r->a[7] + 2u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
    r->a[7] += 4u;
    r->a[0] = a0;

    /* 0x0BD550 bne.b 0x0BD59C: solid cell -> bare rts, D0 keeps the restored
     * word over the probe's zeroed high word. */
    if (probe != 0u) {
        r->a[7] += 4u;
        return 1;
    }

    /* 0x0BD552 tst.w $41B818 ; 0x0BD558 bmi.b 0x0BD59A */
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 2;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                     /* 0x0BD55E */
    a1 = 0x0041B81Cu;                               /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                           /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs.b 0x0BD57C */
        if (!outside(m, a0 + 0x0034u, d0w)) {
            /* 0x0BD574 cmp2.w $3C(a0),d1 ; 0x0BD57A bcc.b 0x0BD5A6 */
            if (!outside(m, a0 + 0x003Cu, d1w)) {
                r->d[2] = rd32(m, r->a[7] + 0u);    /* 0x0BD5A6 movem.l (a7)+ */
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;                       /* moveq #1,d0 */
                r->a[0] = a0;
                r->a[7] += 4u;                      /* 0x0BD5AC rts */
                return 0;
            }
        }
        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b 0x0BD592 */
        if (rd32(m, a0 + 0x0024u) != 0u) {
            /* 0x0BD582 cmp2.w $24(a0),d0 ; 0x0BD588 bcs.b 0x0BD592 */
            if (!outside(m, a0 + 0x0024u, d0w)) {
                /* 0x0BD58A cmp2.w $2C(a0),d1 ; 0x0BD590 bcc.b 0x0BD59E */
                if (!outside(m, a0 + 0x002Cu, d1w)) {
                    r->d[2] = rd32(m, r->a[7] + 0u); /* 0x0BD59E movem.l (a7)+ */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;                   /* moveq #2,d0 */
                    r->a[0] = a0;
                    r->a[7] += 4u;                  /* 0x0BD5A4 rts */
                    return 0;
                }
            }
        }
        d2w = (uint16_t)(d2w - 1u);                 /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;
    }

    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #0,d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0BD59C rts */
    return 2;
}

int Ea_0045E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0, d1;
    int cls;

    d0 = rd16(m, a4 + 0x0046u);                     /* 0x0045E2 */
    d1 = rd16(m, a4 + 0x004Au);                     /* 0x0045E6 */

    /* 0x0045EA tst.w $ac(a4) ; 0x0045EE beq.b 0x0045F4 */
    if (rd16(m, a4 + 0x00ACu) != 0u)
        d0 = (uint16_t)(d0 + 8u);                   /* 0x0045F0 addq.w #8,d0 */
    else
        d0 = (uint16_t)(d0 - 8u);                   /* 0x0045F4 addi.w #$fff8,d0 */

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0045FEu);                     /* 0x0045F8 jsr 0x0BD546 */
    cls = s_0BD546(m, r);

    /* 0x0045FE blt.w 0x004612 / 0x004602 beq.w 0x004618 */
    if (cls == 1)
        r->d[0] = set_word(r->d[0], 0xFFFFu);       /* 0x004612 move.w #$ffff,d0 */
    else if (cls == 2)
        r->d[0] = set_word(r->d[0], 0u);            /* 0x004618 clr.w d0 */
    /* 0x004606 cmpi.w #2,d0 ; both branches land on 0x00461A */

    r->a[7] += 4u;                                  /* 0x00461A rts */
    return 0;
}
