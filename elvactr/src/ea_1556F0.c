/* ROM 0x1556F0: fill the two A5+0x4A68 / 0x626200 buffers between the object's
 * (+0xDA, +0xDC) columns, both biased by A5+0x1BC6 and by the A5+0x376C/6E/70
 * words selected by bits 1-3 of A5+0x376A, then clamped to the [-0x80, 0x168]
 * window at 0x1557A6: 0x1503C6 writes the 0xBBBB marker over the span and,
 * when the span really ends on that marker, 0x150DF0 refills the 0x626200 run
 * with it. */
#include "ea_auto.h"

/* ROM 0x1503C6: word-fill (D7..D6 ordered, both from the frame) with the word
 * at frame +0x10 over the buffer at frame +8. */
static void sub_1503C6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a6 = r->a[7] - 4u;           /* 0x1503C6 link.w a6,#0 */
    uint32_t a0, d4, d6, d7;

    /* 0x1503CA movem.l d4-d7,-(a7) */
    wr32(m, a6 - 16u, r->d[4]);
    wr32(m, a6 - 12u, r->d[5]);
    wr32(m, a6 - 8u, r->d[6]);
    wr32(m, a6 - 4u, r->d[7]);

    a0 = rd32(m, a6 + 8u);                      /* 0x1503CE movea.l 8(a6),a0 */
    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);   /* 0x1503D2 */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, a6 + 0x0Eu);   /* 0x1503D6 */
    d4 = (r->d[4] & 0xFFFF0000u) | rd16(m, a6 + 0x10u);   /* 0x1503DA */
    /* 0x1503DE cmp.w d6,d7 ; 0x1503E0 ble 0x1503E6 ; 0x1503E4 exg.l d6,d7 */
    if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) {
        uint32_t t = d6;
        d6 = d7;
        d7 = t;
    }
    for (;;) {                                  /* 0x1503E6 move.w d4,(a0,d7.w*2) */
        wr16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2), (uint16_t)d4);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + 1u);
        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6)   /* 0x1503EE ble loop */
            break;
    }
    r->a[0] = a0;
    r->d[4] = rd32(m, a6 - 16u);                /* 0x1503F0 movem.l (a7)+ */
    r->d[5] = rd32(m, a6 - 12u);
    r->d[6] = rd32(m, a6 - 8u);
    r->d[7] = rd32(m, a6 - 4u);
    r->a[7] = a6 + 4u;                          /* unlk + rts */
}

/* ROM 0x150DF0: fill the word run [D6..D7] of the frame's buffer with D0, the
 * pair clamped to the 0x150E6E/0x150E70 window; nothing while A5+0x1C36 is set. */
static void sub_150DF0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a6 = r->a[7] - 4u;           /* 0x150DF0 link.w a6,#0 */
    const uint16_t lo = rd16(m, 0x00150E6Eu), hi = rd16(m, 0x00150E70u);
    uint32_t a0 = r->a[0], d0 = r->d[0], d5, d6, d7;

    /* 0x150DF4 movem.l d5-d7,-(a7) */
    wr32(m, a6 - 12u, r->d[5]);
    wr32(m, a6 - 8u, r->d[6]);
    wr32(m, a6 - 4u, r->d[7]);

    if (rd16(m, a5 + 0x1C36u) != 0u)            /* 0x150DF8 bne 0x150E66 */
        goto l150E66;
    a0 = rd32(m, a6 + 8u);                      /* 0x150E00 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);   /* 0x150E04 */
    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);        /* 0x150E08 */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, a6 + 0x0Eu);        /* 0x150E0C */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x10u);        /* 0x150E10 */
    d5 = 0u;                                    /* 0x150E14 moveq #0,d5 */

    /* 0x150E16 cmp2.w (0x150E6E),d6 ; 0x150E1C bcc 0x150E30 */
    if ((int16_t)(uint16_t)d6 >= (int16_t)lo) {
        d5 = 1u;                                /* 0x150E1E moveq #1,d5 */
        if ((int16_t)(uint16_t)d6 > (int16_t)lo)    /* 0x150E20 bgt 0x150E2C */
            d6 = (d6 & 0xFFFF0000u) | hi;       /* 0x150E2C */
        else
            d6 = (d6 & 0xFFFF0000u) | lo;       /* 0x150E26 */
    }
    /* 0x150E30 cmp2.w (0x150E6E),d7 ; 0x150E36 bcc 0x150E54 */
    if ((int16_t)(uint16_t)d7 >= (int16_t)lo) {
        if ((uint16_t)d5 != 0u)                 /* 0x150E38 tst.w d5 ; bne 0x150E66 */
            goto l150E66;
        if ((uint16_t)d7 == (uint16_t)d6)       /* 0x150E3E cmp.w d6,d7 ; beq 0x150E66 */
            goto l150E66;
        if ((int16_t)(uint16_t)d7 > (int16_t)lo)    /* 0x150E44 bgt 0x150E50 */
            d7 = (d7 & 0xFFFF0000u) | hi;       /* 0x150E50 */
        else
            d7 = (d7 & 0xFFFF0000u) | lo;       /* 0x150E4A */
    }
    /* 0x150E54 cmp.w d6,d7 ; 0x150E56 ble 0x150E5C ; 0x150E5A exg.l d6,d7 */
    if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) {
        uint32_t t = d6;
        d6 = d7;
        d7 = t;
    }
    for (;;) {                                  /* 0x150E5C move.w d0,(a0,d7.w*2) */
        wr16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2), (uint16_t)d0);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + 1u);
        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6)   /* 0x150E64 ble loop */
            break;
    }
l150E66:                                        /* 0x150E66 movem.l (a7)+ */
    r->d[5] = rd32(m, a6 - 12u);
    r->d[6] = rd32(m, a6 - 8u);
    r->d[7] = rd32(m, a6 - 4u);
    r->a[7] = a6 + 4u;                          /* unlk + rts */
    r->a[0] = a0;                               /* not saved: A0 survives */
    r->d[0] = d0;                               /* D0 = the fill word survives */
}

int Ea_1556F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0, d1, d2, d3, a0, save_sp;
    uint16_t w;

    /* 0x1556F0 move.w 0xDA(a4),d0 ; 0x1556F4 move.w 0xDC(a4),d2 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0xDAu);
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0xDCu);
    /* 0x1556F8 sub.w 0x1BC6(a5),d0 ; 0x1556FC sub.w 0x1BC6(a5),d2 */
    w = rd16(m, a5 + 0x1BC6u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - w);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - w);
    /* 0x155700 moveq #0,d3 */
    d3 = 0u;
    /* 0x155702 move.w 0x376A(a5),d1 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x376Au);
    /* 0x155706 btst #1,d1 ; 0x15570A beq 0x155712 */
    if ((d1 & 0x2u) != 0u)
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a5 + 0x376Cu);   /* 0x15570E */
    /* 0x155712 btst #2,d1 ; 0x155716 beq 0x15571E */
    if ((d1 & 0x4u) != 0u)
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x376Eu));
    /* 0x15571E btst #3,d1 ; 0x155722 beq 0x15572A */
    if ((d1 & 0x8u) != 0u)
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x3770u));
    /* 0x15572A add.w d3,d0 ; 0x15572C add.w d3,d2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d3);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d3);
    /* 0x15572E subq.w #2,d0 ; 0x155730 addq.w #4,d2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 2u);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 4u);
    /* 0x155732 lea 0x4A68(a5),a0 */
    a0 = a5 + 0x4A68u;

    /* 0x155736 cmp2.w (0x1557A6 = 0xFF80 .. 0x1557A8 = 0x168),d0 */
    if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, 0x001557A6u)) {
        if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, 0x001557A6u))   /* 0x15573E bgt */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x001557A8u);          /* 0x15574A */
        else
            d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x001557A6u);          /* 0x155744 */
    }
    /* 0x15574E cmp2.w ...,d2 */
    if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, 0x001557A6u)) {
        if ((int16_t)(uint16_t)d2 > (int16_t)rd16(m, 0x001557A6u))   /* 0x155756 bgt */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, 0x001557A8u);          /* 0x155762 */
        else
            d2 = (d2 & 0xFFFF0000u) | rd16(m, 0x001557A6u);          /* 0x15575C */
    }

    /* 0x155766 movem.l d0/d2,-(a7): D2 goes in first (higher address) */
    push_long(m, r, d2);
    push_long(m, r, d0);
    save_sp = r->a[7];
    /* 0x15576A..0x155772: marker 0xBBBB, d2, d0, buffer */
    push_word(m, r, 0xBBBBu);
    push_word(m, r, (uint16_t)d2);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, a0);
    push_long(m, r, 0x0015577Au);               /* 0x155774 jsr 0x1503C6 */
    sub_1503C6(m, r);
    r->a[7] = save_sp;                          /* 0x15577A lea 0xA(a7),a7 */
    d0 = rd32(m, r->a[7]);                      /* 0x15577E movem.l (a7)+,d0/d2 */
    d2 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    a0 = r->a[0];

    /* 0x155782 cmpi.w #0xBBBB,(a0,d0.w*2) ; 0x155788 bne.w 0x1557A4 */
    if (rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)) == 0xBBBBu) {
        /* 0x15578C..0x155794: marker 0xBBBB, d2, d0, the 0x626200 buffer */
        r->d[0] = d0;
        r->d[2] = d2;
        push_word(m, r, 0xBBBBu);
        push_word(m, r, (uint16_t)d2);
        push_word(m, r, (uint16_t)d0);
        push_long(m, r, 0x00626200u);
        push_long(m, r, 0x001557A0u);           /* 0x15579A jsr 0x150DF0 */
        sub_150DF0(m, r);
        r->a[7] = save_sp;                      /* 0x1557A0 lea 0xA(a7),a7 */
        d0 = r->d[0];                           /* the callee leaves D0 = 0xBBBB */
        a0 = r->a[0];                           /* and A0 on its 0x626200 run */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x1557A4 rts */
    return 0;
}
