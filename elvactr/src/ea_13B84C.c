/* ROM 0x13B84C: emit up to four 0x18-byte layer descriptors of a background
 * row into the display list at A5+0x1D1C (count A5+0x1CFE): 0x13B876 seeds
 * A4 = a4+0x5E, A1/A2 = the ROM offset/table bases and D0/D1 = the row origin
 * relative to the camera; then for the four records it queues a sprite entry
 * through 0x13B894 whenever the record's index word (+4) is >= 0x14. */
#include "ea_auto.h"

/* 0x13B894: turn the descriptor at A4 into one display-list entry. D2/D3 =
 * D0/D1 + the record's (x,y) deltas + the tile's hotspot + the palette-relative
 * offset from the (A1 + D6.w*4) table; the 8-byte table at A2 (index word
 * A4+4, scale 8) gives the sprite pointer and its two deltas. */
static void s_13b894(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a3 = r->a[3];
    uint32_t ea;
    uint16_t c;

    if ((int16_t)rd16(m, a4 + 4u) < 0)              /* 0x13B894 tst.w/bmi */
        goto done;

    d2 = set_word(d2, (uint16_t)d0);                /* 0x13B89C move.w d0,d2 */
    d3 = set_word(d3, (uint16_t)d1);                /* 0x13B89E */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x08u))); /* 0x13B8A0 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x0Cu))); /* 0x13B8A4 */
    d4 = set_word(d4, rd16(m, a4 + 0x04u));         /* 0x13B8A8 */

    /* 0x13B8AC lea.l (a2,d4.w*8),a0 */
    a0 = r->a[2] + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 8);
    a3 = rd32(m, a0);                               /* 0x13B8B0 movea.l (a0)+,a3 */
    a0 += 4u;
    d4 = set_word(d4, rd16(m, a0));                 /* 0x13B8B2 move.w (a0)+,d4 */
    a0 += 2u;
    d5 = set_word(d5, rd16(m, a0));                 /* 0x13B8B4 move.w (a0)+,d5 */
    a0 += 2u;

    d6 = set_word(d6, rd16(m, a4 + 0x02u));         /* 0x13B8B6 move.w 2(a4),d6 */
    if ((uint16_t)d6 != 0u) {                       /* 0x13B8BA beq */
        d7 = set_word(d7, rd16(m, a3 + 0x02u));     /* 0x13B8BE */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u)); /* 0x13B8C2 addq.w #1 */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 << 4)); /* 0x13B8C4 lsl.w #4 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d7)); /* 0x13B8C6 */
        d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4)); /* 0x13B8C8 neg.w */
    }

    ea = r->a[1] + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 4);
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 + rd16(m, ea)));      /* 0x13B8CA */
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 + rd16(m, ea + 2u))); /* 0x13B8CE */

    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d4)); /* 0x13B8D2 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d5)); /* 0x13B8D4 */

    if (rd16(m, a5 + 0x1CFEu) == 0u)                /* 0x13B8D6 tst.w/beq */
        goto done;

    a0 = rd32(m, a5 + 0x1D1Cu);                     /* 0x13B8DC movea.l $1d1c(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x13B8E0 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d6);            /* 0x13B8E2 move.w d6,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x008Cu);                 /* 0x13B8E4 move.w #$8c,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d3);            /* 0x13B8E8 move.w d3,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)d2);            /* 0x13B8EA move.w d2,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x13B8EC clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x13B8EE clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, a3);                      /* 0x13B8F0 move.l a3,-(a0) */
    c = (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u);     /* 0x13B8F2 subq.w #1 */
    wr16(m, a5 + 0x1CFEu, c);
    wr32(m, a5 + 0x1D1Cu, a0);                      /* 0x13B8F6 move.l a0,$1d1c(a5) */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] += 4u;                                  /* 0x13B8FA rts */
}

int Ea_13B84C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint16_t ctr;

    /* 0x13B84C movem.l d0-d7/a0-a4,-(a7): 52 bytes, D0 lowest */
    r->a[7] = sp - 52u;
    wr32(m, sp - 52u, r->d[0]);
    wr32(m, sp - 48u, r->d[1]);
    wr32(m, sp - 44u, r->d[2]);
    wr32(m, sp - 40u, r->d[3]);
    wr32(m, sp - 36u, r->d[4]);
    wr32(m, sp - 32u, r->d[5]);
    wr32(m, sp - 28u, r->d[6]);
    wr32(m, sp - 24u, r->d[7]);
    wr32(m, sp - 20u, r->a[0]);
    wr32(m, sp - 16u, r->a[1]);
    wr32(m, sp - 12u, r->a[2]);
    wr32(m, sp - 8u, r->a[3]);
    wr32(m, sp - 4u, r->a[4]);

    push_long(m, r, 0x13B854u);                     /* 0x13B850 bsr $13b876 */
    Ea_13B876(m, r);

    push_word(m, r, 3u);                            /* 0x13B854 move.w #3,-(a7) */
    for (;;) {
        /* 0x13B858 cmpi.w #$14,$4(a4) ; 0x13B85E bcs */
        if ((uint16_t)rd16(m, r->a[4] + 4u) >= 0x0014u) {
            push_long(m, r, 0x13B866u);             /* 0x13B862 bsr $13b894 */
            s_13b894(m, r);
        }
        r->a[4] += 0x18u;                           /* 0x13B866 lea 0x18(a4),a4 */
        ctr = (uint16_t)(rd16(m, r->a[7]) - 1u);    /* 0x13B86A subq.w #1,(a7) */
        wr16(m, r->a[7], ctr);
        if ((int16_t)ctr < 0)                       /* 0x13B86C bpl */
            break;
    }
    r->a[7] = sp;                                   /* 0x13B86E addq.w #2 / movem */

    r->d[0] = rd32(m, sp - 52u);
    r->d[1] = rd32(m, sp - 48u);
    r->d[2] = rd32(m, sp - 44u);
    r->d[3] = rd32(m, sp - 40u);
    r->d[4] = rd32(m, sp - 36u);
    r->d[5] = rd32(m, sp - 32u);
    r->d[6] = rd32(m, sp - 28u);
    r->d[7] = rd32(m, sp - 24u);
    r->a[0] = rd32(m, sp - 20u);
    r->a[1] = rd32(m, sp - 16u);
    r->a[2] = rd32(m, sp - 12u);
    r->a[3] = rd32(m, sp - 8u);
    r->a[4] = rd32(m, sp - 4u);

    r->a[7] = sp + 4u;                              /* 0x13B874 rts */
    return 0;
}
