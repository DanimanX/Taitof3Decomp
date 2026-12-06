/* ROM 0x0CFB96: submit one sprite record at A4 (position at A4+0xA/0xC,
 * descriptor at *(A4+0x12), frame index at A4+0x10). Bail out when the
 * descriptor's two-word X/Y extents plus the camera (A5+0x1BC4/0x1BC6) leave
 * the 0x140 x 0xE8 screen. Otherwise push two 18-byte sprite-list nodes into
 * the ring whose head/count pairs live at A5+0x1D00[n] / A5+0x1CF0[n] (n = 6
 * for the shadow copy, 3 for the body), record the sprite centre at A5+0x1C24/
 * 0x1C26, and on the "flag" byte at A4 set the A5+0x1BEA/0x1C22/0x1C14 trio. */
#include "ea_auto.h"

/* One 18-byte node pushed onto the list at head slot d3 (a5+0x1D00+n*4):
 *   +0: sprite pointer (long)  +4: 0  +6: 0  +8: x  +0xA: y
 *   +0xC: 0x0048 or A4+2       +0xE: 0  +0x10: 0
 * The predecrementing pushes write it in ROM order; the slot's count word at
 * a5+0x1CF0+n*2 must be non-zero, and is decremented. */
static void ea_push_sprite(const f3mem_t *m, f3regs_t *r, uint32_t *d3,
                           uint32_t a5, uint32_t n,
                           uint32_t sprite, uint16_t mid, uint16_t x, uint16_t y)
{
    uint32_t cnt = a5 + 0x1CF0u + n * 2u;
    uint32_t head = a5 + 0x1D00u + n * 4u;
    uint32_t a2;
    uint32_t slot;

    r->a[2] = cnt;                                 /* 0x0CFBFA/0x0CFBFE lea */
    if (rd16(m, cnt) == 0u)                        /* 0x0CFC02 tst.w (a2) */
        return;
    wr16(m, cnt, (uint16_t)(rd16(m, cnt) - 1u));   /* 0x0CFC06 subq.w #1,(a2) */
    slot = head;                                   /* 0x0CFC08..0x0CFC10 */
    *d3 = head;                                    /* 0x0CFC10 move.l a2,d3 */
    a2 = rd32(m, head);                            /* 0x0CFC12 movea.l (a2),a2 */

    a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFC14 */
    a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFC18 */
    a2 -= 2u; wr16(m, a2, mid);                    /* 0x0CFC1C/0x0CFC5A */
    a2 -= 2u; wr16(m, a2, y);                      /* 0x0CFC20/0x0CFC5C */
    a2 -= 2u; wr16(m, a2, x);                      /* 0x0CFC22/0x0CFC5E */
    a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFC24/0x0CFC60 */
    a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFC28/0x0CFC64 */
    a2 -= 4u; wr32(m, a2, sprite);                 /* 0x0CFC2C/0x0CFC68 */
    wr32(m, slot, a2);                             /* 0x0CFC2E/0x0CFC6A */
    r->a[2] = a2;
}

int Ea_0CFB96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0, d1, d2, d4, a3;
    uint32_t d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint16_t t;
    int neg;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0Au));   /* 0x0CFB96 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x0Cu));   /* 0x0CFB9A */
    d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(d1, (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u)));
    a3 = rd32(m, a4 + 0x12u);                      /* 0x0CFBA6 movea.l $12(a4),a3 */

    d2 = rd32(m, a3 - 0x08u);                      /* 0x0CFBAA */
    neg = (int16_t)d2 + (int16_t)d1 < 0;            /* add.w, blt = N^V */
    d2 = set_word(d2, (uint16_t)(d2 + d1));
    if (neg)                                       /* 0x0CFBB0 blt */
        goto out;
    d2 = (d2 << 16) | (d2 >> 16);                  /* 0x0CFBB4 swap */
    d2 = set_word(d2, (uint16_t)(d2 + d1));
    if ((int16_t)(d2 & 0xFFFFu) >= 0x00E8)         /* 0x0CFBBC bge */
        goto out;

    d2 = rd32(m, a3 - 0x0Cu);                      /* 0x0CFBC0 */
    neg = (int16_t)d2 + (int16_t)d0 < 0;            /* add.w, blt = N^V */
    d2 = set_word(d2, (uint16_t)(d2 + d0));
    if (neg)                                       /* 0x0CFBC6 blt */
        goto out;
    d2 = (d2 << 16) | (d2 >> 16);                  /* 0x0CFBCA swap */
    d2 = set_word(d2, (uint16_t)(d2 + d0));
    if ((int16_t)(d2 & 0xFFFFu) >= 0x0140)         /* 0x0CFBD2 bge */
        goto out;

    d3 = set_word(r->d[3], rd16(m, a4 + 0x10u));   /* 0x0CFBD6 */
    a0 = rd32(m, a3 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3 * 4u);
    d2 = set_word(d2, rd16(m, a4 + 0x02u));        /* 0x0CFBDE move.w $2(a4),d2 */
    d3 = 6u;                                       /* 0x0CFBE2 moveq #6,d3 */

    if (rd16(m, a4 + 0x10u) != 0u) {               /* 0x0CFBE4 tst.w $10(a4) */
        a1 = rd32(m, a3 - 0x04u);                  /* 0x0CFBEA */
        d4 = set_word(r->d[4], (uint16_t)d0);      /* 0x0CFBEE move.w d0,d4 */
        d4 = set_word(d4, (uint16_t)(d4 + rd16(m, a3 - 0x0Cu)));
        d4 = set_word(d4, (uint16_t)(d4 - 4u));    /* 0x0CFBF4 subq.w #4,d4 */
        d3 = set_word(d3, 6u & 7u);                /* 0x0CFBF6 andi.w #7,d3 */
        /* 0x0CFBFA..0x0CFC2E: n = 6, "b" = 0x48, "x" = d4, "y" = d1 */
        ea_push_sprite(m, r, &d3, a5, (uint16_t)d3, a1, 0x0048u, (uint16_t)d4,
                       (uint16_t)d1);
        r->d[4] = d4;
        d3 = 3u;                                   /* 0x0CFC32 moveq #3,d3 */
    }

    /* 0x0CFC34..0x0CFC6A: n = 3, "b" = A4+2, "x" = d0, "y" = d1 */
    d3 = set_word(d3, (uint16_t)(d3 & 7u));        /* 0x0CFC34 andi.w #7,d3 */
    ea_push_sprite(m, r, &d3, a5, (uint16_t)d3, a0, (uint16_t)d2,
                   (uint16_t)d0, (uint16_t)d1);

    /* 0x0CFC6E: sprite centre X / Y into A5+0x1C24 / 0x1C26. */
    t = (uint16_t)((int16_t)(uint16_t)((uint16_t)rd16(m, a3 - 0x0Cu)
                              + (uint16_t)rd16(m, a3 - 0x0Au)) >> 1);
    d0 = set_word(d0, (uint16_t)(t + rd16(m, a4 + 0x0Au)));
    wr16(m, a5 + 0x1C24u, (uint16_t)d0);

    t = (uint16_t)((int16_t)(uint16_t)((uint16_t)rd16(m, a3 - 0x08u)
                              + (uint16_t)rd16(m, a3 - 0x06u)) >> 1);
    d0 = set_word(d0, (uint16_t)(t + rd16(m, a4 + 0x0Cu)));
    wr16(m, a5 + 0x1C26u, (uint16_t)d0);

    if ((int8_t)rd8(m, a4) < 0) {                  /* 0x0CFC92 tst.b (a4) */
        wr32(m, a5 + 0x1BEAu, 0x000C6E38u);        /* 0x0CFC96 */
        wr16(m, a5 + 0x1C22u, 0xFFFFu);
        wr16(m, a5 + 0x1C14u, 0x7FFFu);
    }

out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                             /* 0x0CFCAA rts */
    return 0;
}
