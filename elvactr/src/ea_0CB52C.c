/* ROM 0x0CB52C: drive a 5-step sprite overlay. Every 4th call (reload timer at
 * A5+0x1C5A) it steps the index at A5+0x1C4C through 4..0 and caches the three
 * 5-long script tables at 0x0CB67C/0x0CB668/0x0CB690 into A5+0x1C4E/0x1C52/
 * 0x1C56. It then emits up to three vertical bands of 0x12-byte sprite records
 * into the ring buffer whose cursor is A5+0x1D1C (band steps -0x10 / +0x20,
 * counts 6 / 1 / 22), gated by the screen bounds tables at 0x0CB650..0x0CB666
 * (cmp2.w) and by the free-slot counter at A5+0x1CFE. */
#include "ea_auto.h"

/* CMP2.W <ea>,Dn: C is set when the signed word is outside [lo,hi]. */
static int s_out_of_bounds(const f3mem_t *m, uint32_t bounds, uint16_t v)
{
    int16_t x = (int16_t)v;
    int16_t lo = (int16_t)rd16(m, bounds);
    int16_t hi = (int16_t)rd16(m, bounds + 2u);
    return x < lo || x > hi;
}

/* 0x0CB594..0x0CB5AC: push one 0x12-byte record (two zero words, sprite id
 * 0xBE, D1, D0, two zero words, then the 4-byte script pointer) in front of the
 * cursor, then charge one free slot. */
static void s_row(const f3mem_t *m, uint32_t a5, uint16_t d0w, uint16_t d1w,
                  uint32_t tag)
{
    uint32_t a0 = rd32(m, a5 + 0x1D1Cu);

    a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0CB594 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0CB596 */
    a0 -= 2u; wr16(m, a0, 0x00BEu);                  /* 0x0CB598 */
    a0 -= 2u; wr16(m, a0, d1w);                      /* 0x0CB59C */
    a0 -= 2u; wr16(m, a0, d0w);                      /* 0x0CB59E */
    a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0CB5A0 */
    a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0CB5A2 */
    a0 -= 4u; wr32(m, a0, tag);                      /* 0x0CB5A4 */
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 0x0CB5A8 */
    wr32(m, a5 + 0x1D1Cu, a0);                       /* 0x0CB5AC */
}

int Ea_0CB52C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d7 = r->d[7];
    uint16_t w;

    /* 0x0CB52C subq.w #$1,$1c5a(a5) ; 0x0CB530 bpl.b $cb568 */
    w = (uint16_t)(rd16(m, a5 + 0x1C5Au) - 1u);
    wr16(m, a5 + 0x1C5Au, w);
    if ((int16_t)w < 0) {
        wr16(m, a5 + 0x1C5Au, 3u);                   /* 0x0CB532 move.w #$3 */
        w = (uint16_t)(rd16(m, a5 + 0x1C4Cu) - 1u);  /* 0x0CB538 subq.w #$1 */
        wr16(m, a5 + 0x1C4Cu, w);
        if ((int16_t)w < 0)
            wr16(m, a5 + 0x1C4Cu, 4u);               /* 0x0CB53E move.w #$4 */

        d0 = set_word(d0, rd16(m, a5 + 0x1C4Cu));    /* 0x0CB544 move.w <ea>,d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 2)); /* 0x0CB548 lsl.w #$2,d0 */
        r->a[0] = 0x000CB67Cu;                       /* 0x0CB54A lea.l */
        wr32(m, a5 + 0x1C4Eu,                        /* 0x0CB54E */
             rd32(m, 0x000CB67Cu + (uint32_t)(int32_t)(int16_t)d0));
        r->a[0] = 0x000CB668u;                       /* 0x0CB554 lea.l */
        wr32(m, a5 + 0x1C52u,                        /* 0x0CB558 */
             rd32(m, 0x000CB668u + (uint32_t)(int32_t)(int16_t)d0));
        r->a[0] = 0x000CB690u;                       /* 0x0CB55E lea.l */
        wr32(m, a5 + 0x1C56u,                        /* 0x0CB562 */
             rd32(m, 0x000CB690u + (uint32_t)(int32_t)(int16_t)d0));
    }

    /* 0x0CB568..0x0CB5B4: band 1, six rows 0x10 apart */
    d0 = set_word(d0, 0xFF60u);                      /* 0x0CB568 move.w #$ff60 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
    if (!s_out_of_bounds(m, 0x000CB650u, (uint16_t)d0)) {  /* 0x0CB570 */
        d1 = set_word(d1, 0x0190u);                  /* 0x0CB578 move.w #$190 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BCCu)));
        d7 = 5u;                                     /* 0x0CB580 moveq #$5,d7 */
        for (;;) {                                   /* 0x0CB582 */
            if (!s_out_of_bounds(m, 0x000CB654u, (uint16_t)d1) &&
                rd16(m, a5 + 0x1CFEu) != 0u)         /* 0x0CB58A tst.w/beq */
                s_row(m, a5, (uint16_t)d0, (uint16_t)d1,
                      rd32(m, a5 + 0x1C4Eu));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x10u)); /* 0x0CB5B0 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);
            if ((uint16_t)d7 == 0xFFFFu) break;      /* 0x0CB5B4 dbra d7 */
        }
    }

    /* 0x0CB5B8..0x0CB5FA: band 2, one row */
    d0 = set_word(d0, 0xFF48u);                      /* 0x0CB5B8 move.w #$ff48 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
    if (!s_out_of_bounds(m, 0x000CB658u, (uint16_t)d0)) {  /* 0x0CB5C0 */
        d1 = set_word(d1, 0x01A0u);                  /* 0x0CB5C8 move.w #$1a0 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BCCu)));
        if (!s_out_of_bounds(m, 0x000CB65Cu, (uint16_t)d1) &&  /* 0x0CB5D0 */
            rd16(m, a5 + 0x1CFEu) != 0u)             /* 0x0CB5D8 */
            s_row(m, a5, (uint16_t)d0, (uint16_t)d1, rd32(m, a5 + 0x1C52u));
    }

    /* 0x0CB5FE..0x0CB64C: band 3, 22 rows 0x20 apart */
    d0 = set_word(d0, 0xFF58u);                      /* 0x0CB5FE move.w #$ff58 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
    if (!s_out_of_bounds(m, 0x000CB660u, (uint16_t)d0)) {  /* 0x0CB606 */
        d1 = set_word(d1, 0x01E0u);                  /* 0x0CB60E move.w #$1e0 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BCCu)));
        d7 = 0x15u;                                  /* 0x0CB616 moveq #$15,d7 */
        for (;;) {                                   /* 0x0CB618 */
            if (!s_out_of_bounds(m, 0x000CB664u, (uint16_t)d1) &&
                rd16(m, a5 + 0x1CFEu) != 0u)         /* 0x0CB620 */
                s_row(m, a5, (uint16_t)d0, (uint16_t)d1,
                      rd32(m, a5 + 0x1C56u));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x20u)); /* 0x0CB646 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);
            if ((uint16_t)d7 == 0xFFFFu) break;      /* 0x0CB64A dbra d7 */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[7] = sp + 4u;                               /* 0x0CB64E rts */
    return 0;
}
