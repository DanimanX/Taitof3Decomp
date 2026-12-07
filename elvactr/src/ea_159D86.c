/* ROM 0x159D86: re-arm one laser/trap cell of the 0x626200 word array.
 * Decrements D0, stores it at A4+0xD8, looks the word at
 * 0x626200+2*(D0+0x10)+A5-0x7EC0 up: 0x0B0B or anything else selects the
 * "reset script" path (position 0x159808, pointer A4+0x34), 0xBBBB/0xCBFB
 * selects the "fire" path (paint the array at 0x626200 through 0x150F1C and
 * 0x150DF0 with value 0x0B0B, clear A5+0x4DC8). Both paths store 0x3C at
 * A4+0x56 and then call 0x14F550 (which finds the tile under A4+0x46/0x4A and
 * caches its bounds at A4+0xBC..0xC6). */
#include "ea_auto.h"

/* cmp2.w (d16,An),Dn: true when the value lies outside the signed bounds. */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (lo <= hi) ? !((int16_t)v >= lo && (int16_t)v <= hi)
                      : !((int16_t)v > hi || (int16_t)v < lo);
}

/* ROM 0x0BD516: map-tile probe; D0/D1 in, returns D0 (0 or 0xFFFF) and
 * leaves A0 at the tile record. */
static int h_bd516(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];
    uint32_t x, y, tbl, ea;
    int bit;

    x = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));      /* 0x0BD516 */
    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    if (x >= rd16(m, a5 + 0x099Cu)) {                /* 0x0BD51C bcc */
        r->d[0] = set_word(r->d[0], 0u);             /* 0x0BD542 moveq #0 */
        return 0;
    }
    y = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));      /* 0x0BD522 */
    y = (uint16_t)((int16_t)y >> 1);                 /* 0x0BD526 asr.w #1 */
    if (y >= rd16(m, a5 + 0x099Eu)) {                /* 0x0BD528 bcc */
        r->d[0] = set_word(r->d[0], 0u);
        return 0;
    }
    tbl = rd32(m, a5 + 0x0994u);                     /* 0x0BD530 */
    ea = tbl + (uint32_t)((int32_t)(int16_t)y * 2);  /* 0x0BD534 adda.w */
    r->a[0] = tbl + (uint32_t)(int32_t)(int16_t)rd16(m, ea);
    /* 0x0BD538 bftst (a0){D0:1}: the column selects the bit, MSB first. */
    bit = (int16_t)x & 0x1F;
    bit = (rd8(m, r->a[0] + (uint32_t)(bit >> 3)) &
           (uint8_t)(0x80u >> (bit & 7u))) != 0u;
    r->d[0] = set_word(r->d[0], bit ? 0xFFFFu : 0u); /* sne/ext.w */
    return bit;
}

/* ROM 0x0BD546: is the position solid / which walkable rectangle holds it?
 * D0/D1 in; D0 out, A0 out; returns 1 when the caller's "ble" is taken. */
static int h_bd546(const f3mem_t *m, f3regs_t *r)
{
    const uint16_t arg0 = (uint16_t)r->d[0];
    const uint16_t arg1 = (uint16_t)r->d[1];
    uint32_t a1;
    int16_t d2;

    if (h_bd516(m, r) != 0) {                        /* 0x0BD54A bsr + bne */
        r->d[0] = set_word(r->d[0], arg0);           /* movem.w restore */
        r->d[1] = set_word(r->d[1], arg1);
        return 1;                                    /* ext.w left N=1 */
    }
    r->d[0] = set_word(r->d[0], arg0);
    r->d[1] = set_word(r->d[1], arg1);
    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 bmi */
        r->d[0] = set_word(r->d[0], 0u);             /* 0x0BD59A */
        return 1;
    }
    d2 = (int16_t)rd16(m, 0x41B818u);                /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 */
    for (;;) {
        r->a[0] = rd32(m, a1);                       /* 0x0BD56A */
        a1 += 4u;
        if (!cmp2_out(m, r->a[0] + 0x34u, arg0)) {   /* 0x0BD56C bcs */
            if (!cmp2_out(m, r->a[0] + 0x3Cu, arg1)) { /* 0x0BD574 bcc */
                r->d[0] = set_word(r->d[0], 1u);     /* 0x0BD5A6 */
                return 0;
            }
            if (rd32(m, r->a[0] + 0x24u) == 0u)      /* 0x0BD57C beq */
                goto next;
            if (cmp2_out(m, r->a[0] + 0x24u, arg0))      /* 0x0BD582 bcs */
                goto next;
            if (!cmp2_out(m, r->a[0] + 0x2Cu, arg1)) {   /* 0x0BD58A bcc */
                r->d[0] = set_word(r->d[0], 2u);     /* 0x0BD59E */
                return 0;
            }
        }
next:
        if (d2-- == 0)                               /* 0x0BD592 dbra */
            break;
    }
    r->d[0] = set_word(r->d[0], 0u);                 /* 0x0BD59A */
    return 1;
}

/* ROM 0x14F550: find the tile under the object's +0x46/+0x4A position and
 * cache the record at A4+0xBC..0xC6 (the +0xC6 pointer only when walkable). */
static void h_14F550(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));   /* 0x14F550 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));   /* 0x14F554 */
    push_long(m, r, 0x0014F55Eu);                       /* 0x14F558 jsr */
    Ea_0BD9F2(m, r);
    wr16(m, a4 + 0xBCu, (uint16_t)r->d[0]);             /* 0x14F55E */
    wr16(m, a4 + 0xBEu, rd16(m, r->a[0] + 0u));         /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0] + 2u));         /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 4u));         /* 0x14F56A */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 6u));         /* 0x14F56E */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);     /* 0x14F572 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));   /* 0x14F57A */
    if (h_bd546(m, r))                                  /* 0x14F57E jsr */
        wr32(m, a4 + 0xC6u, 0u);                        /* 0x14F58E */
    else
        wr32(m, a4 + 0xC6u, r->a[0]);                   /* 0x14F588 */
    r->a[7] += 4u;                                      /* 0x14F596 rts */
}

int Ea_159D86(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d3;
    uint32_t w;

    d0 = (uint16_t)((uint16_t)r->d[0] - 1u);            /* 0x159D86 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a4 + 0xD8u, d0);                            /* 0x159D88 */
    a0 = 0x626200u;                                     /* 0x159D8C */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u); /* move.w/ext.l */
    a0 += r->d[1];                                      /* 0x159D98 adda.l */
    d3 = (uint16_t)(d0 + 0x10u);                        /* 0x159D9A */
    r->d[3] = set_word(r->d[3], d3);
    r->a[0] = a0;
    w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d3 * 2));
    if (w == 0x0B0Bu)                                   /* 0x159DA0 */
        goto L_RESET;
    if (w == 0xBBBBu || w == 0xCBFBu)                   /* 0x159DAA/159DB4 */
        goto L_FIRE;
L_RESET:                                                /* 0x159DFE */
    wr16(m, a4 + 0x56u, 0x3Cu);
    wr32(m, a4 + 0x1Cu, 0x00159808u);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);
    goto L_TAIL;

L_FIRE:                                                 /* 0x159DC2 */
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d0);
    push_long(m, r, 0x00626200u);                       /* 0x159DC6 pea */
    push_long(m, r, 0x00159DD2u);
    Ea_150F1C(m, r);
    r->a[7] += 8u;                                      /* 0x159DD2 */
    push_word(m, r, 0x0B0Bu);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d0);
    push_long(m, r, 0x00626200u);
    push_long(m, r, 0x00159DEAu);
    Ea_150DF0(m, r);
    r->a[7] += 0xAu;                                    /* 0x159DEA */
    wr16(m, a5 + 0x4DC8u, 0xFFFFu);                     /* 0x159DEE */
    wr16(m, a4 + 0x56u, 0x3Cu);                         /* 0x159DF4 */

L_TAIL:                                                 /* 0x159E18 */
    wr16(m, a4 + 0xD6u, rd16(m, a5 + 0x1BC6u));
    wr32(m, a4 + 0x64u, 0u);
    wr32(m, a4 + 0x68u, 0u);
    wr32(m, a4 + 0x90u, 0x00003100u);
    push_word(m, r, rd16(m, a4 + 0x4Au));               /* 0x159E2E */
    push_word(m, r, rd16(m, a4 + 0x46u));
    push_long(m, r, 0x00159E3Cu);
    h_14F550(m, r);                                     /* 0x159E36 jsr */
    r->a[7] = sp0 + 4u;                                 /* 0x159E3E rts */
    return 0;
}
