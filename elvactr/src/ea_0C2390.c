/* ROM 0x0C2390: probe four points around the A4 object's averaged position
 * (A4+0xE6/A4+0xE8 midpoint plus A4+0xA0/A4+0xA4) against the floor-region
 * records; the first hit installs A0 as the object's ground pointer (A4+0x42)
 * and derives its A0+0x22 field, and the stored pointer's A0+0x1A word is
 * latched into the A4+0x4A field.
 *
 *   0C2390  tst.w $80(a4) ; beq 0C2404
 *   0C2396  D2 = (A4+0xE6 + A4+0xE8) >> 1 + A4+0xA0
 *   0C23A0  D3 = A4+0xF4 + A4+0xA4
 *   0C23B0  probe (D2,D3)
 *   0C23BC  probe (D2,D3+6)
 *   0C23CE  probe (D2,D3-4)
 *   0C23E0  probe (D2,D3+0xC)
 *   0C23F4  A4+0x42 = A0 ; A0+0x22 = -2 * A0+0x1E
 *   0C2404  D0 = A4+0x42 ; if > 0: A4+0x4A = word at D0+0x1A
 *   0C2414  rts
 *
 * A probe that hits the second box of a record (D0 == 2) takes 0C23F4. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* cmp2.w (ea),Dn: 1 when the word falls outside the signed {lo, hi} pair. */
static int outside_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* 0x0BD516: solid-tile test of the map grid at D0.w/D1.w. Each coordinate is
 * biased and shifted off the A5+0x998/0x99A origin, range checked against
 * A5+0x99C/0x99E, then used as a signed word offset into the pointer at
 * A5+0x994. D0 becomes 0x00FF (tile bit 7 set) or 0, A0 = the grid byte.
 * Returns Z (1 = D0 zero). Pops its own return address. */
static int sub_bd516(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    int z = 1;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    if (x < rd16(m, a5 + 0x099Cu)) {                 /* 0x0BD51C bcc 0x0BD542 */
        uint16_t y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));

        y = (uint16_t)((int16_t)y >> 1);             /* 0x0BD526 asr.w #1 */
        d1 = set_word(d1, y);
        if (y < rd16(m, a5 + 0x099Eu)) {             /* 0x0BD52C bcc 0x0BD542 */
            uint32_t a0 = rd32(m, a5 + 0x0994u);     /* 0x0BD530 */

            /* 0x0BD534 adda.w (a0, d1.w * 2), a0 */
            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)y);
            /* 0x0BD538 bftst (a0){0:1} ; sne.b ; ext.w */
            d0 = set_word((uint32_t)(int32_t)(int16_t)x,
                          (EA_MAP_BIT(m, a0, x)) != 0u ? 0x00FFu : 0x0000u);
            *pa0 = a0;
            z = (d0 & 0xFFFFu) == 0u;
        } else {
            d0 = 0u;                                 /* 0x0BD542 moveq #0,d0 */
        }
    } else {
        d0 = 0u;
    }
    *pd0 = d0;
    *pd1 = d1;
    r->a[7] += 4u;                                   /* 0x0BD540 rts */
    return z;
}

/* 0x0BD546: region lookup. The grid probe at 0x0BD516 first; when it is solid
 * the record list (word count at 0x41B818, long pointers at 0x41B81C) is
 * scanned, each record testing its {+0x34,+0x3C} box and the optional
 * {+0x24,+0x2C} one. D0 = 1 (first box), 2 (second box) or 0. Returns 1 when
 * the flags at its rts make the caller's `ble` branch. Pops its return
 * address. */
static int sub_bd546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, d2 = r->d[2];
    uint32_t a0 = *pa0, a1 = r->a[1];
    uint16_t d2w;
    int z, res = 0;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1 */
    wr16(m, r->a[7] + 0u, (uint16_t)d0);
    wr16(m, r->a[7] + 2u, (uint16_t)d1);
    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr 0x0BD516 */
    z = sub_bd516(m, r, a5, &d0, &d1, &a0);
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 0u));        /* 0x0BD54C movem.w (a7)+ */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 2u));
    r->a[7] += 4u;
    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
    if (!z) {                                        /* 0x0BD550 bne 0x0BD59C */
        r->a[7] += 4u;
        return 1;                                    /* ext.w left 0xFFFF: N set, the ble branches */
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 bmi 0x0BD59A */
        *pd0 = 0u;
        r->a[7] += 4u;
        return 1;
    }
    push_long(m, r, a1);                             /* 0x0BD55A movem.l d2/a1 */
    push_long(m, r, d2);
    d2w = rd16(m, 0x41B818u);                        /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!outside_w(m, a0 + 0x0034u, (uint16_t)d0) &&
            !outside_w(m, a0 + 0x003Cu, (uint16_t)d1)) {
            res = 1;                                 /* 0x0BD574 bcc 0x0BD5A6 */
            break;
        }
        if (rd32(m, a0 + 0x0024u) != 0u &&           /* 0x0BD57C tst.l $24(a0) */
            !outside_w(m, a0 + 0x0024u, (uint16_t)d0) &&
            !outside_w(m, a0 + 0x002Cu, (uint16_t)d1)) {
            res = 2;                                 /* 0x0BD58A bcc 0x0BD59E */
            break;
        }
        d2w = (uint16_t)(d2w - 1u);                  /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;
    }
    a1 = rd32(m, r->a[7] + 4u);                      /* 0x0BD596 movem.l (a7)+ */
    d2 = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->d[2] = d2;
    r->a[1] = a1;
    *pa0 = a0;                                       /* A0 stays on the last record scanned */
    if (res == 0) {                                  /* 0x0BD59A moveq #0,d0 */
        *pd0 = 0u;
        r->a[7] += 4u;
        return 1;
    }
    *pd0 = (uint32_t)res;                            /* 0x0BD5A2/0x0BD5AA */
    r->a[7] += 4u;
    return 0;
}

int Ea_0C2390(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0];
    int ble;

    if (rd16(m, a4 + 0x0080u) == 0u)                 /* 0x0C2390 beq 0x0C2404 */
        goto tail;

    /* 0x0C2396..0x0C23A8: the probe box centre and its depth */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x00E6u) + rd16(m, a4 + 0x00E8u)));
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1));   /* asr.w #1 */
    d3 = set_word(d3, rd16(m, a4 + 0x00F4u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x00A0u)));
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x00A4u)));

    /* 0x0C23AC..0x0C23BA: probe at the centre */
    d1 = set_word(d1, (uint16_t)d3);
    d0 = set_word(d0, (uint16_t)d2);
    push_long(m, r, 0x0C23B6u);
    ble = sub_bd546(m, r, a5, &d0, &d1, &a0);
    if (!ble) {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));
        if ((d0 & 0xFFFFu) == 0u)
            goto found;
    }

    /* 0x0C23BC..0x0C23CC: probe 6 below */
    d1 = set_word(d1, (uint16_t)d3);
    d0 = set_word(d0, (uint16_t)d2);
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 6u));
    push_long(m, r, 0x0C23C8u);
    ble = sub_bd546(m, r, a5, &d0, &d1, &a0);
    if (!ble) {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));
        if ((d0 & 0xFFFFu) == 0u)
            goto found;
    }

    /* 0x0C23CE..0x0C23DE: probe 4 above */
    d1 = set_word(d1, (uint16_t)d3);
    d0 = set_word(d0, (uint16_t)d2);
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 4u));
    push_long(m, r, 0x0C23DAu);
    ble = sub_bd546(m, r, a5, &d0, &d1, &a0);
    if (!ble) {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));
        if ((d0 & 0xFFFFu) == 0u)
            goto found;
    }

    /* 0x0C23E0..0x0C23F2: probe 12 below */
    d1 = set_word(d1, (uint16_t)d3);
    d0 = set_word(d0, (uint16_t)d2);
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0Cu));
    push_long(m, r, 0x0C23EEu);
    ble = sub_bd546(m, r, a5, &d0, &d1, &a0);
    if (ble)                                         /* 0x0C23EE ble 0x0C2404 */
        goto tail;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));
    if ((d0 & 0xFFFFu) != 0u)                        /* 0x0C23F2 bne 0x0C2404 */
        goto tail;

found:
    /* 0x0C23F4: latch the record and its facing word */
    wr32(m, a4 + 0x0042u, a0);
    d0 = set_word(d0, rd16(m, a0 + 0x001Eu));
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));            /* neg.w d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0));  /* add.w d0,d0 */
    wr16(m, a0 + 0x0022u, (uint16_t)d0);

tail:
    /* 0x0C2404: publish the ground pointer's face word */
    d0 = rd32(m, a4 + 0x0042u);
    if ((int32_t)d0 > 0) {                           /* ble 0x0C2414 */
        d0 = set_word(d0, rd16(m, d0 + 0x001Au));
        wr16(m, a4 + 0x004Au, (uint16_t)d0);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                               /* the rts pops the PC */
    return 0;
}
