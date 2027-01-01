/* ROM 0x091F34: tile a 10x8 grid of 2x2-tile RLE blocks from 0x02658A into tile RAM 0x610000 via Pb_0053A0. */
#include "pb_auto.h"

int Pb_091F34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_outer = r->a[7] - 16u;
    uint16_t d7w;
    int rc;

    r->a[7] = save_outer;                           /* 0x091F34 movem.l d0-d1/d6-d7, -(a7) */
    wr32(m, save_outer + 0u, r->d[0]);
    wr32(m, save_outer + 4u, r->d[1]);
    wr32(m, save_outer + 8u, r->d[6]);
    wr32(m, save_outer + 12u, r->d[7]);

    d7w = 9u;                                       /* 0x091F38 move.w #$9, d7 */
    for (;;) {
        uint16_t d6w = 7u;                          /* 0x091F3C move.w #$7, d6 */
        for (;;) {
            uint16_t d1w = (uint16_t)(d6w << 1);    /* 0x091F40..0x091F44 move.w d6, d1 ; lsl.w #$1, d1 */
            uint16_t d0w = (uint16_t)(d7w << 1);    /* 0x091F42..0x091F46 move.w d7, d0 ; lsl.w #$1, d0 */
            uint32_t d0_saved = set_word(r->d[0], d0w);
            uint32_t d1_saved = set_word(r->d[1], d1w);
            uint32_t save_inner = r->a[7] - 8u;
            uint32_t d0_l;

            r->a[7] = save_inner;                   /* 0x091F48 movem.l d0-d1, -(a7) */
            wr32(m, save_inner + 0u, d0_saved);
            wr32(m, save_inner + 4u, d1_saved);

            push_word(m, r, 0u);                    /* 0x091F4C clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x091F4E clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x091F50 clr.w -(a7) */
            push_word(m, r, 0x0020u);               /* 0x091F52 move.w #$20, -(a7) */

            d0w = (uint16_t)(d0w << 2);             /* 0x091F56 asl.w #$2, d0 */
            d1w = (uint16_t)(d1w << 7);             /* 0x091F58 asl.w #$7, d1 */
            d0w = (uint16_t)(d0w + d1w);            /* 0x091F5A add.w d1, d0 */
            d0_l = (uint32_t)(int32_t)(int16_t)d0w; /* 0x091F5C ext.l d0 */
            d0_l += 0x00610000u;                    /* 0x091F5E addi.l #$610000, d0 */

            r->d[0] = d0_l;
            r->d[1] = set_word(d1_saved, d1w);
            r->d[6] = set_word(r->d[6], d6w);
            r->d[7] = set_word(r->d[7], d7w);

            push_long(m, r, d0_l);                  /* 0x091F64 move.l d0, -(a7) */
            push_long(m, r, 0x0002658Au);           /* 0x091F66 move.l #$2658a, -(a7) */
            push_long(m, r, 0x00091F72u);           /* 0x091F6C jsr $53a0.l */
            if ((rc = Pb_0053A0(m, r)) < 0) return rc;
            r->a[7] += 16u;                         /* 0x091F72 lea.l $10(a7), a7 */

            r->d[0] = rd32(m, save_inner + 0u);     /* 0x091F76 movem.l (a7)+, d0-d1 */
            r->d[1] = rd32(m, save_inner + 4u);
            r->a[7] = save_inner + 8u;

            d6w = (uint16_t)(d6w - 1u);             /* 0x091F7A dbra d6, $91f40 */
            if (d6w == 0xFFFFu) break;
        }
        d7w = (uint16_t)(d7w - 1u);                 /* 0x091F7E dbra d7, $91f3c */
        if (d7w == 0xFFFFu) break;
    }

    r->d[0] = rd32(m, save_outer + 0u);             /* 0x091F82 movem.l (a7)+, d0-d1/d6-d7 */
    r->d[1] = rd32(m, save_outer + 4u);
    r->d[6] = rd32(m, save_outer + 8u);
    r->d[7] = rd32(m, save_outer + 12u);
    r->a[7] = save_outer + 16u;
    r->a[7] += 4u;                                  /* 0x091F86 rts */
    return 0;
}
