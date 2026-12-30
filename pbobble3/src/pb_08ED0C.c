/* ROM 0x08ED0C: spawn 64 radial burst sprite objects (Pb_08A49C with init 0x08EDA4) using PRNG 0x000F1E and sin/cos table 0x00A65C. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG PRNG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped long in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);                     /* 0x000F1E move.l -$250a(a5), d0 */

    d0 = (uint32_t)((int32_t)d0 * 7);               /* 0x000F22 muls.l #$7, d0 */
    d0 += 5u;                                       /* 0x000F2A addq.l #$5, d0 */
    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 << 16) | (d0 >> 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

int Pb_08ED0C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = 0x003Fu;                         /* 0x08ED0C move.w #$3f, d7 */
    int rc;

    r->d[7] = set_word(r->d[7], d7w);

    for (;;) {
        uint16_t d1w = (uint16_t)(d7w << 4);        /* 0x08ED10..08ED12 move.w d7, d1 ; lsl.w #$4, d1 */
        uint16_t d0w;
        uint16_t d2w;
        uint32_t d1, d2;
        uint32_t a0;

        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x0008ED1Au);               /* 0x08ED14 jsr $f1e.l */
        sub_000F1E(m, r);

        d0w = (uint16_t)(((uint16_t)r->d[0] & 7u) - 4u); /* 0x08ED1A..08ED1E andi.w #$7, d0 ; subq.w #$4, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d1w = (uint16_t)(d1w + d0w);                /* 0x08ED20 add.w d0, d1 */
        r->d[3] = set_word(r->d[3], d1w);           /* 0x08ED22 move.w d1, d3 */

        d1w = (uint16_t)(int16_t)(int8_t)d1w;       /* 0x08ED24 ext.w d1 */
        d1w = (uint16_t)(d1w << 2);                 /* 0x08ED26..08ED28 add.w d1, d1 ; add.w d1, d1 */
        d2w = (uint16_t)(d1w - 0x0100u);            /* 0x08ED2A..08ED2C move.w d1, d2 ; subi.w #$100, d2 */

        a0 = 0x0000A65Cu;                           /* 0x08ED30 lea.l $a65c.l, a0 */
        d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x08ED36 move.l (a0, d2.w), d2 */
        d1 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x08ED3A move.l (a0, d1.w), d1 */
        r->a[0] = a0;
        r->d[1] = d1;
        r->d[2] = d2;

        push_long(m, r, 0x0008ED44u);               /* 0x08ED3E jsr $f1e.l */
        sub_000F1E(m, r);
        d0w = (uint16_t)(r->d[0] & 0x1Fu);          /* 0x08ED44 andi.w #$1f, d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;  /* 0x08ED48 ext.l d0 */
        d0w = (uint16_t)(d0w + 0x10u);              /* 0x08ED4A addi.w #$10, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d1 = (uint32_t)((int32_t)d1 * (int32_t)r->d[0]); /* 0x08ED4E muls.l d0, d1 */
        r->d[1] = d1;

        push_long(m, r, 0x0008ED58u);               /* 0x08ED52 jsr $f1e.l */
        sub_000F1E(m, r);
        d0w = (uint16_t)(r->d[0] & 0x1Fu);          /* 0x08ED58 andi.w #$1f, d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;  /* 0x08ED5C ext.l d0 */
        d2 = (uint32_t)((int32_t)d2 * (int32_t)r->d[0]); /* 0x08ED5E muls.l d0, d2 */

        d1 = (d1 << 16) | (d1 >> 16);               /* 0x08ED62 swap d1 */
        d2 = (d2 << 16) | (d2 >> 16);               /* 0x08ED64 swap d2 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x00A0u)); /* 0x08ED66 addi.w #$a0, d1 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x0074u)); /* 0x08ED6A addi.w #$74, d2 */
        r->d[1] = d1;
        r->d[2] = d2;

        push_long(m, r, 0x0008ED74u);               /* 0x08ED6E jsr $f1e.l */
        sub_000F1E(m, r);
        d0w = (uint16_t)(r->d[0] & 3u);             /* 0x08ED74 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = rd32(m, 0x0008ED94u + (uint32_t)d0w * 4u); /* 0x08ED78 movea.l $8ed94(pc, d0.w*4), a0 */

        push_long(m, r, 0x0008EDA4u);               /* 0x08ED80 move.l #$8eda4, -(a7) */
        push_long(m, r, 0x0008ED8Cu);               /* 0x08ED86 jsr $8a49c.l */
        rc = Pb_08A49C(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x08ED8C addq.w #$4, a7 */

        d7w = (uint16_t)(d7w - 1u);                 /* 0x08ED8E dbra d7, $8ed10 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x08ED92 rts */
    return 0;
}
