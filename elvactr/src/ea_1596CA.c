/* ROM 0x1596CA: "tile picked" handler for object A4. D0 (an index) is
 * decremented and stored at A4+0xD8, then the tile word at
 * 0x626200 + (int16)w[A5-0x7EC0] + (D0+0x10)*2 decides the outcome:
 *   0x0B0B            -> 0x159742: restart the object's script
 *                        (A4+0x56 = 0x3C, A4+0x1C = 0x158F7E, A4+0x20 = A4+0x34,
 *                        A4+0x44 = 0)
 *   0xBBBB or 0xCBFB  -> 0x159706: clear the tile run through 0x150F1C, refill it
 *                        with 0x0B0B through 0x150DF0, A5+0x4DC8 = 0xFFFF
 *   anything else     -> 0x159742
 * and all paths meet at 0x15975C: A4+0xD6 = A5+0x1BC6, A4+0x64/0x68 cleared,
 * A4+0x90 = 0x3100, then 0x14F550 re-centres the sprite block from the
 * A4+0x46/0x4A origin. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* .w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* CMP2.w: BCC means "inside" the SIGNED inclusive bounds {lo.w,hi.w} at ea. */
static int cmp2_inside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return !((int16_t)v < lo || (int16_t)v > hi);
}

/* ROM 0x0BD516: map probe. Column (D0.w - A5+0x998) asr 2 and row
 * (D1.w - A5+0x99A) asr 1; out of the strip map -> D0 = 0 (Z set). Otherwise
 * A0 = long[A5+0x994] + the row word and D0's low word becomes 0xFFFF when bit
 * 7 of the map byte is set (Z clear). Returns 1 when Z is set. */
static int h_BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)));
    d0 = wset(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD516/0x0BD51A */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {           /* 0x0BD51C bcc */
        r->d[0] = 0u;                                     /* 0x0BD542 moveq #0,d0 */
        return 1;
    }
    d1 = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)));
    d1 = wset(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1)); /* 0x0BD522/0x0BD526 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {           /* 0x0BD528 bcc */
        r->d[0] = 0u;
        return 1;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;         /* 0x0BD52E ext.l d0 */
    r->d[1] = d1;

    {
        uint32_t a0 = rd32(m, a5 + 0x0994u);               /* 0x0BD530 */
        a0 += (uint32_t)(int32_t)(int16_t)rd16(
            m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2)); /* 0x0BD534 */
        r->a[0] = a0;
        if ((EA_MAP_BIT(m, a0, d0)) != 0u) {                  /* 0x0BD538 bftst */
            r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu;        /* 0x0BD53C/0x0BD53E */
            return 0;
        }
        r->d[0] = d0 & 0xFFFF0000u;
        return 1;
    }
}

/* ROM 0x0BD546: D0.w/D1.w probe. The map bit from 0x0BD516 decides first (set
 * -> the pushed words come back sign-extended); otherwise walk the object list
 * at 0x41B81C (count 0x41B818) and return 1 inside the 0x34/0x3C box, 2 inside
 * the 0x24/0x2C box, 0 for no hit, leaving that value in D0 so the caller's
 * `ble` sees the same N/Z the ROM leaves. A0 ends at the last record probed.
 * D0-D1 are restored through `movem.w`, which sign-extends the words. */
static void h_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t arg0 = (uint16_t)r->d[0], arg1 = (uint16_t)r->d[1];
    int z = h_BD516(m, r);
    uint16_t d2;
    uint32_t a1, a0;

    r->d[0] = (uint32_t)(int32_t)(int16_t)arg0;            /* 0x0BD54C movem.w */
    r->d[1] = (uint32_t)(int32_t)(int16_t)arg1;
    if (!z)                                               /* 0x0BD550 bne -> rts */
        return;

    if ((int16_t)rd16(m, 0x0041B818u) < 0) {              /* 0x0BD552 bmi */
        r->d[0] = 0u;                                     /* 0x0BD59A moveq #0,d0 */
        return;
    }

    d2 = rd16(m, 0x0041B818u);                            /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                     /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                                 /* 0x0BD56A movea.l (a1)+ */
        a1 += 4u;
        r->a[0] = a0;
        if (cmp2_inside(m, a0 + 0x34u, (uint16_t)r->d[0]) &&   /* 0x0BD56C bcs */
            cmp2_inside(m, a0 + 0x3Cu, (uint16_t)r->d[1])) {   /* 0x0BD574 bcc */
            r->d[0] = 1u;                                 /* 0x0BD5A6 moveq #1,d0 */
            return;
        }
        if (rd32(m, a0 + 0x24u) != 0u) {                  /* 0x0BD57C tst.l */
            if (cmp2_inside(m, a0 + 0x24u, (uint16_t)r->d[0]) && /* 0x0BD582 */
                cmp2_inside(m, a0 + 0x2Cu, (uint16_t)r->d[1])) { /* 0x0BD58A */
                r->d[0] = 2u;                             /* 0x0BD59E moveq #2 */
                return;
            }
        }
        d2 = (uint16_t)(d2 - 1u);                         /* 0x0BD592 dbra d2 */
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                         /* 0x0BD59A moveq #0,d0 */
}

/* ROM 0x14F550: re-centre the sprite block at A4+0x8 on the A4+0x46/0x4A
 * origin: 0x0BD9F2 finds the map record under the point, its first four words
 * are copied to A4+0xBE..0xC4 and the record pointer (or 0 when the probe says
 * "not on this map") goes to A4+0xC6. */
static void sub_14F550(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t a0;

    r->d[1] = wset(r->d[1], rd16(m, a4 + 0x4Au));        /* 0x14F550 */
    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x46u));        /* 0x14F554 */
    push_long(m, r, 0x14F55Eu);
    Ea_0BD9F2(m, r);                                     /* 0x14F558 */
    a0 = r->a[0];

    wr16(m, a4 + 0xBCu, (uint16_t)r->d[0]);              /* 0x14F55E */
    wr16(m, a4 + 0xBEu, rd16(m, a0));                    /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 2u));               /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 4u));               /* 0x14F56C */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 6u));               /* 0x14F572 */

    r->d[1] = wset(r->d[1], (uint16_t)r->d[0]);          /* 0x14F578 move.w d0,d1 */
    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x46u));        /* 0x14F57A */
    h_BD546(m, r);                                       /* 0x14F57E jsr $bd546 */
    if ((int32_t)r->d[0] <= 0)                           /* 0x14F584 ble.w */
        wr32(m, a4 + 0xC6u, 0u);                         /* 0x14F58E */
    else
        wr32(m, a4 + 0xC6u, r->a[0]);                    /* 0x14F588 */
}

int Ea_1596CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t d3, tile;
    uint32_t ea;

    /* 0x1596CA subq.w #$1,d0 ; 0x1596CC move.w d0,$d8(a4) */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 - 1u));
    r->d[0] = d0;
    wr16(m, a4 + 0xD8u, (uint16_t)d0);

    /* 0x1596D0 lea.l $626200,a0 ; 0x1596D6..0x1596DC adda.l ext.l w[A5-0x7EC0] */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);
    r->a[0] = 0x00626200u + r->d[1];

    /* 0x1596DE move.w d0,d3 ; 0x1596E0 addi.w #$10,d3 */
    d3 = (uint16_t)((uint16_t)d0 + 0x10u);
    r->d[3] = wset(r->d[3], d3);
    ea = r->a[0] + (uint32_t)((int32_t)(int16_t)d3 * 2); /* 0x1596E4 (a0,d3.w*2) */
    tile = rd16(m, ea);

    if (tile != 0x0B0Bu && (tile == 0xBBBBu || tile == 0xCBFBu)) {
        /* 0x159706..0x159716: push d2, d0, 0x626200 ; jsr $150f1c ; lea $8 */
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00626200u);
        push_long(m, r, 0x159716u);
        Ea_150F1C(m, r);
        r->a[7] += 8u;
        /* 0x15971A..0x15972E: push 0xB0B, d2, d0, 0x626200 ;
         * jsr $150df0 ; lea $a */
        push_word(m, r, 0x0B0Bu);
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00626200u);
        push_long(m, r, 0x15972Eu);
        Ea_150DF0(m, r);
        r->a[7] += 10u;
        wr16(m, a5 + 0x4DC8u, 0xFFFFu);                  /* 0x159732 */
        wr16(m, a4 + 0x56u, 0x003Cu);                    /* 0x159738 */
    } else {
        /* 0x159742: restart the script */
        wr16(m, a4 + 0x56u, 0x003Cu);
        wr32(m, a4 + 0x1Cu, 0x00158F7Eu);
        r->a[0] = a4 + 0x34u;                            /* 0x159750 lea $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);
        wr16(m, a4 + 0x44u, 0u);                         /* 0x159758 clr.w */
    }

    /* 0x15975C..0x15976A */
    wr16(m, a4 + 0xD6u, rd16(m, a5 + 0x1BC6u));
    wr32(m, a4 + 0x64u, 0u);
    wr32(m, a4 + 0x68u, 0u);
    wr32(m, a4 + 0x90u, 0x00003100u);

    /* 0x159772..0x159780: push w[A4+0x4A], w[A4+0x46] ; jsr $14f550 */
    push_word(m, r, rd16(m, a4 + 0x4Au));
    push_word(m, r, rd16(m, a4 + 0x46u));
    sub_14F550(m, r, a4);
    r->a[7] += 4u;                                       /* 0x159780 addq.w #$4,a7 */

    r->a[7] = sp + 4u;                                   /* 0x159782 rts */
    return 0;
}
