/* ROM 0x0C177A: vertical placement of the object at A4 against the map.
 * Clears A4+0x6C, computes the object centre (A4+0xE6/A4+0xE8 halved, plus
 * the A4+0xA0/0xA4 offset), snaps x to A4+0xE2 when the current cell record
 * sets bit 7 of its +0xC long, then asks the map/object probe 0x0BD8CE for
 * the floor under the centre. When the floor leaves the object's low edge
 * above A4+0xEA/0xF2 the object is pushed down (or its fall blocked by a
 * platform), and the point is re-probed with 0x0BD546 to clamp the fall to
 * the object it lands on. Finally 0x0BD9F2 resolves the ground word into
 * A4+0x8A. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* cmp2.w (ea),Dn: true when v is outside the signed word bounds {lo,hi}. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD516: solidity of the map cell holding (D0,D1). D0.w becomes 0xFFFF
 * when the cell's bit is set (NZ), 0 when the cell is lost or the point is
 * off the map (Z); A0 ends on the row entry. */
static int h_BD516(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                   uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t col, row;

    col = asr16((uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)), 2); /* 0x0BD516 */
    d0 = set_word(d0, col);
    if (col >= rd16(m, a5 + 0x099Cu)) {                 /* 0x0BD520 bcc */
        d0 = set_word(d0, 0u);                          /* 0x0BD542 moveq #$0 */
        *d0p = d0; *d1p = d1; *a0p = a0;
        return 1;
    }
    row = asr16((uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)), 1); /* 0x0BD522 */
    d1 = set_word(d1, row);
    if (row >= rd16(m, a5 + 0x099Eu)) {                 /* 0x0BD52C bcc */
        d0 = set_word(d0, 0u);
        *d0p = d0; *d1p = d1; *a0p = a0;
        return 1;
    }
    d0 = (uint32_t)(int32_t)(int16_t)col;               /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                         /* 0x0BD530 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)row * 2u);
    a0 += (uint32_t)((uint16_t)d0 >> 3);                /* the byte holding the bit */
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    d0 = set_word(d0, (EA_MAP_BIT(m, a0, d0)) ? 0xFFFFu : 0x0000u);
    *d0p = d0; *d1p = d1; *a0p = a0;
    return (uint16_t)d0 == 0u;                          /* Z=1 when the cell is clear */
}

/* 0x0BD546: solidity probe at (D0,D1) against the map and every object box.
 * Returns via D0 (0 = clear, 1/2 = object hit, the input word when the map is
 * solid) and A0 (the map row entry, or the object that was hit). */
static uint32_t h_BD546(const f3mem_t *m, uint32_t a5, uint32_t d0, uint32_t d1,
                        uint32_t *a0p)
{
    uint32_t a0 = 0u;
    int z;

    z = h_BD516(m, a5, &d0, &d1, &a0);
    if (!z) {                                           /* 0x0BD550 bne $bd59c */
        *a0p = a0;
        return d0;                                      /* the input d0, unchanged */
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {              /* 0x0BD558 bmi $bd59a */
        *a0p = a0;
        return 0u;                                      /* 0x0BD59A moveq #$0 */
    }
    {
        uint32_t d2 = (uint16_t)rd16(m, 0x41B818u);     /* 0x0BD55E */
        uint32_t a1 = 0x41B81Cu;                        /* 0x0BD564 */

        for (;;) {
            a0 = rd32(m, a1);                           /* 0x0BD56A movea.l (a1)+,a0 */
            a1 += 4u;
            if (!outside(m, a0 + 0x34u, (uint16_t)d0)) {          /* 0x0BD56C */
                if (!outside(m, a0 + 0x3Cu, (uint16_t)d1)) {      /* 0x0BD574 */
                    *a0p = a0;
                    return 1u;                          /* 0x0BD5A6 moveq #$1 */
                }
            }
            if (rd32(m, a0 + 0x24u) != 0u) {                      /* 0x0BD57C */
                if (!outside(m, a0 + 0x24u, (uint16_t)d0)) {      /* 0x0BD582 */
                    if (!outside(m, a0 + 0x2Cu, (uint16_t)d1)) {  /* 0x0BD58A */
                        *a0p = a0;
                        return 2u;                      /* 0x0BD59E moveq #$2 */
                    }
                }
            }
            if (d2 == 0u) {                             /* 0x0BD592 dbra d2 */
                *a0p = a0;
                return 0u;                              /* 0x0BD59A moveq #$0 */
            }
            d2--;
        }
    }
}

/* 0x0BD8CE: floor probe. D0/D1 = the point; returns D0.w = the floor word
 * (0x8000 off the map) and A0 = the map entry or the object it landed on. */
static uint32_t h_BD8CE(const f3mem_t *m, uint32_t a5, uint32_t d0, uint32_t d1,
                        uint32_t *a0p)
{
    uint32_t a0 = 0u, d2 = set_word(0u, (uint16_t)d0), d4;

    d4 = set_word(0u, (uint16_t)d1);                    /* 0x0BD8D6 */
    d4 = set_word(d4, asr16((uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x099Au)), 1));
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu)) {        /* 0x0BD8DE bcc $bd896 */
        d0 = set_word(d0, 0x8000u);                     /* 0x0BD896 */
        a0 = 0x000BD5AEu;
        goto objects;
    }
    d4 = set_word(0u, (uint16_t)d0);                    /* 0x0BD8E4 */
    d4 = set_word(d4, asr16((uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x0998u)), 2));
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu)) {        /* 0x0BD8EC bcc $bd896 */
        d0 = set_word(d0, 0x8000u);
        a0 = 0x000BD5AEu;
        goto objects;
    }
    a0 = rd32(m, a5 + 0x0984u);                         /* 0x0BD8F2 */
    d4 = set_word(d4, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d4 * 2u)); /* 0x0BD8F6 */
    d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4));   /* 0x0BD8FA neg.w d4 */
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d4 * 2u - 2u); /* 0x0BD8FC */
    a0 -= 4u;                                           /* 0x0BD900 subq.w #$4,a0 */
    do {                                                /* 0x0BD902 */
        a0 += 4u;
    } while ((int16_t)d1 < (int16_t)rd16(m, a0));       /* 0x0BD904 cmp.w (a0),d1 ; blt */
    d0 = set_word(d0, rd16(m, a0));                     /* 0x0BD908 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);      /* 0x0BD90A adda.w (a0),a0 */

objects:
    /* 0x0BD912 tst.w d3 ; 0x0BD914 bne $bd96a - D3 is 0xFF here, so the
     * 0x0BD916 leg is unreachable and only this object scan runs. */
    {
        uint32_t a2 = 0x41B81Cu;                        /* 0x0BD90C */
        uint32_t d3 = (uint16_t)rd16(m, 0x41B818u);     /* 0x0BD96A */

        if ((int16_t)d3 >= 0) {                         /* 0x0BD970 bmi $bd9b6 */
            for (;;) {
                uint32_t a1 = rd32(m, a2);              /* 0x0BD972 movea.l (a2)+,a1 */

                a2 += 4u;
                if (rd32(m, a1 + 0x24u) != 0u) {        /* 0x0BD974 */
                    if (!outside(m, a1 + 0x24u, (uint16_t)d2)) {      /* 0x0BD97A */
                        if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x2Eu)) { /* 0x0BD982 */
                            if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x2Eu)) { /* 0x0BD988 */
                                d0 = set_word(d0, rd16(m, a1 + 0x2Eu));
                                a0 = a1 + 0x24u;
                            }
                        }
                    }
                }
                if (!outside(m, a1 + 0x34u, (uint16_t)d2)) {          /* 0x0BD996 */
                    if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x3Eu)) { /* 0x0BD99E */
                        if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x3Eu)) { /* 0x0BD9A4 */
                            d0 = set_word(d0, rd16(m, a1 + 0x3Eu));
                            a0 = a1 + 0x34u;
                        }
                    }
                }
                if (d3 == 0u)                           /* 0x0BD9B2 dbra d3 */
                    break;
                d3--;
            }
        }
    }
    *a0p = a0;
    return d0;
}

/* 0x0BD9F2: like 0x0BD8CE but the bounds test is inclusive on the far side
 * and the floor word of a struck object is its +0x2C/+0x3C word. */
static uint32_t h_BD9F2(const f3mem_t *m, uint32_t a5, uint32_t d0, uint32_t d1,
                        uint32_t *a0p)
{
    uint32_t a0 = 0u, d2 = set_word(0u, (uint16_t)d0), d4;

    d4 = set_word(0u, (uint16_t)d1);                    /* 0x0BD9F8 */
    d4 = set_word(d4, asr16((uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x099Au)), 1));
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu)) {        /* 0x0BDA06 bcc $bd9bc */
        d0 = set_word(d0, 0x7FFFu);                     /* 0x0BD9BC */
        a0 = 0x000BD5AEu;
        goto objects;
    }
    d4 = set_word(0u, (uint16_t)d0);                    /* 0x0BDA08 */
    d4 = set_word(d4, asr16((uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x0998u)), 2));
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu)) {        /* 0x0BDA14 */
        d0 = set_word(d0, 0x7FFFu);
        a0 = 0x000BD5AEu;
        goto objects;
    }
    a0 = rd32(m, a5 + 0x0988u);                         /* 0x0BDA16 */
    d4 = set_word(d4, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d4 * 2u)); /* 0x0BDA1A */
    d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4));   /* 0x0BDA1E neg.w d4 */
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d4 * 2u - 2u); /* 0x0BDA20 */
    a0 -= 4u;                                           /* 0x0BDA24 subq.w #$4,a0 */
    do {                                                /* 0x0BDA26 */
        a0 += 4u;
    } while ((int16_t)d1 > (int16_t)rd16(m, a0));       /* 0x0BDA28 cmp.w (a0),d1 ; bgt */
    d0 = set_word(d0, rd16(m, a0));                     /* 0x0BDA2C */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);      /* 0x0BDA2E */

objects:
    /* 0x0BDA36 tst.w d3 ; bne $bda8e - D3 is 0xFF, so only this leg runs. */
    {
        uint32_t a2 = 0x41B81Cu;                        /* 0x0BDA30 */
        uint32_t d3 = (uint16_t)rd16(m, 0x41B818u);     /* 0x0BDA8E */

        if ((int16_t)d3 >= 0) {                         /* 0x0BDA94 bmi $bdada */
            for (;;) {
                uint32_t a1 = rd32(m, a2);              /* 0x0BDA96 movea.l (a2)+,a1 */

                a2 += 4u;
                if (rd32(m, a1 + 0x24u) != 0u) {        /* 0x0BDA98 */
                    if (!outside(m, a1 + 0x24u, (uint16_t)d2)) {      /* 0x0BDA9E */
                        if ((int16_t)d0 > (int16_t)rd16(m, a1 + 0x2Cu)) { /* 0x0BDAA6 */
                            if ((int16_t)d1 <= (int16_t)rd16(m, a1 + 0x2Cu)) { /* 0x0BDAB0 */
                                d0 = set_word(d0, rd16(m, a1 + 0x2Cu));
                                a0 = a1 + 0x24u;
                            }
                        }
                    }
                }
                if (!outside(m, a1 + 0x34u, (uint16_t)d2)) {          /* 0x0BDABA */
                    if ((int16_t)d0 > (int16_t)rd16(m, a1 + 0x3Cu)) { /* 0x0BDAC2 */
                        if ((int16_t)d1 <= (int16_t)rd16(m, a1 + 0x3Cu)) { /* 0x0BDACC */
                            d0 = set_word(d0, rd16(m, a1 + 0x3Cu));
                            a0 = a1 + 0x34u;
                        }
                    }
                }
                if (d3 == 0u)                           /* 0x0BDAD6 dbra d3 */
                    break;
                d3--;
            }
        }
    }
    *a0p = a0;
    return d0;
}

int Ea_0C177A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4], sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0];

    wr16(m, a4 + 0x06Cu, 0u);                            /* 0x0C177A clr.w $6c(a4) */
    d0 = set_word(d0, rd16(m, a4 + 0x0E6u));             /* 0x0C177E */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0E8u))); /* 0x0C1782 */
    d0 = set_word(d0, asr16((uint16_t)d0, 1));           /* 0x0C1786 */
    d1 = set_word(d1, rd16(m, a4 + 0x082u));             /* 0x0C1788 */
    d1 = (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 0x10); /* 0x0C178C muls.w #$10 */
    a0 = rd32(m, rd32(m, a4 + 0x072u));                  /* 0x0C1790 memory indirect */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1;      /* 0x0C1796 adda.w d1,a0 */
    d1 = rd32(m, a0 + 0x000Cu);                          /* 0x0C1798 */
    d1 &= 0x00000080u;                                   /* 0x0C179C andi.l #$80 */
    if (d1 != 0u)                                        /* 0x0C17A2 beq */
        d0 = set_word(d0, rd16(m, a4 + 0x0E2u));         /* 0x0C17A4 */

    d1 = set_word(d1, rd16(m, a4 + 0x0E4u));             /* 0x0C17A8 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0ECu))); /* 0x0C17AC */
    d1 = set_word(d1, asr16((uint16_t)d1, 1));           /* 0x0C17B0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0A0u))); /* 0x0C17B2 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0A4u))); /* 0x0C17B6 */
    if ((int32_t)rd32(m, a4 + 0x0C6u) < 0) {             /* 0x0C17BA bge */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a4 + 0x0C6u))); /* 0x0C17C0 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C17C4 */
    }
    wr16(m, a4 + 0x088u, (uint16_t)d0);                  /* 0x0C17C6 */
    d0 = h_BD8CE(m, a5, d0, d1, &a0);                    /* 0x0C17CA jsr $bd8ce */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));    /* 0x0C17D0 */

    d2 = set_word(d2, rd16(m, a4 + 0x0EAu));             /* 0x0C17D2 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0F2u))     /* 0x0C17D6 ble */
        d2 = set_word(d2, rd16(m, a4 + 0x0F2u));         /* 0x0C17DC */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x0A4u))); /* 0x0C17E0 */
    wr16(m, a4 + 0x08Au, (uint16_t)d2);                  /* 0x0C17E4 */

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;       /* 0x0C17E8 ext.l d0 */
    d2 = (uint32_t)(int32_t)(int16_t)(uint16_t)d2;       /* 0x0C17EA ext.l d2 */
    d2 -= d0;                                            /* 0x0C17EC sub.l d0,d2 */
    if ((int32_t)d2 < 0) {                               /* 0x0C17EE bpl $c1850 */
        /* 0x0C17F0..0x0C1800: the push-down runs when A4+0x42 <= 0, or when
         * A4+0x86 is negative, or when A4+0x46 is clear; a live platform
         * (A4+0x42 > 0 with no negative A4+0x86) and a set A4+0x46 block it. */
        int drop = (int32_t)rd32(m, a4 + 0x042u) <= 0
                || (int16_t)rd16(m, a4 + 0x086u) < 0
                || rd16(m, a4 + 0x046u) == 0u;

        if (drop)
            wr16(m, a4 + 0x0A4u,                        /* 0x0C1802 sub.w d2,$a4(a4) */
                 (uint16_t)(rd16(m, a4 + 0x0A4u) - (uint16_t)d2));
        wr8(m, a4 + 0x06Du, 0xFFu);                      /* 0x0C1806 st.b $6d(a4) */

        d0 = set_word(d0, rd16(m, a4 + 0x0E6u));         /* 0x0C180A */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0E8u)));
        d0 = set_word(d0, asr16((uint16_t)d0, 1));       /* 0x0C1812 */
        d1 = set_word(d1, rd16(m, a4 + 0x0EAu));         /* 0x0C1814 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0A0u))); /* 0x0C1818 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0A4u))); /* 0x0C181C */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0C1820 */
        d0 = h_BD546(m, a5, d0, d1, &a0);                /* 0x0C1822 jsr $bd546 */
        if ((int16_t)d0 <= 0)                            /* 0x0C1828 ble $c186c */
            a0 = 0x000C1872u;                            /* 0x0C186C lea.l $c1872(pc),a0 */

        d0 = rd32(m, a4 + 0x04Au) & 0xFFFF0000u;         /* 0x0C182A move.l $4a(a4),d0 */
        d0 += rd32(m, a4 + 0x0C6u);                      /* 0x0C182E clr.w ; 0x0C1830 add.l */
        d1 = rd32(m, a0 + 0x01Au) & 0xFFFF0000u;         /* 0x0C1834..0x0C1838 */
        if ((int32_t)d0 < (int32_t)d1) {                 /* 0x0C183A bge $c1850 */
            d0 = rd32(m, a0 + 0x01Au) & 0xFFFF0000u;     /* 0x0C183E..0x0C1842 */
            wr32(m, a4 + 0x0C6u, d0);                    /* 0x0C1844 */
            wr16(m, a4 + 0x04Au, 0u);                    /* 0x0C1848 clr.w $4a(a4) */
            wr32(m, a4 + 0x042u, 0u);                    /* 0x0C184C clr.l $42(a4) */
        }
    }

    /* 0x0C1850..0x0C1862 */
    d1 = set_word(d1, rd16(m, a4 + 0x08Au));
    d0 = set_word(d0, rd16(m, a4 + 0x088u));
    d0 = h_BD9F2(m, a5, d0, d1, &a0);
    wr16(m, a4 + 0x08Au, (uint16_t)d0);

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;                                  /* 0x0C1862 rts */
    return 0;
}
