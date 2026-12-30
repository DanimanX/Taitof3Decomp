/* ROM 0x08A770: tile RLE block at A0 across (D3+1)x(D4+1) grid in tile RAM layer 0x610000 with strides D6 and palette D5. */
#include "pb_auto.h"

int Pb_08A770(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x08A770 move.w d1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A772 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x08A774 move.w d3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A776 swap d0 */

    for (;;) {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x08A778 move.w d0, d1 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A77A swap d0 */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x08A77C move.w d0, d3 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A77E swap d0 */

        for (;;) {
            uint32_t save_sp = r->a[7] - 8u;
            uint16_t col, row;

            r->a[7] = save_sp;                      /* 0x08A780 movem.l d1-d2, -(a7) */
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->d[2]);

            push_word(m, r, 0u);                    /* 0x08A784 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A786 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A788 clr.w -(a7) */
            push_word(m, r, (uint16_t)r->d[5]);     /* 0x08A78A move.w d5, -(a7) */

            col = (uint16_t)((uint16_t)r->d[1] << 2); /* 0x08A78C asl.w #$2, d1 */
            row = (uint16_t)((uint16_t)r->d[2] << 7); /* 0x08A78E asl.w #$7, d2 */
            col = (uint16_t)(col + row);            /* 0x08A790 add.w d2, d1 */
            r->d[2] = set_word(r->d[2], row);
            r->d[1] = (uint32_t)(int32_t)(int16_t)col + 0x00610000u; /* 0x08A792..0x08A794 ext.l d1 ; addi.l #$610000, d1 */

            push_long(m, r, r->d[1]);               /* 0x08A79A move.l d1, -(a7) */
            push_long(m, r, r->a[0]);               /* 0x08A79C move.l a0, -(a7) */
            push_long(m, r, 0x0008A7A4u);           /* 0x08A79E jsr $53a0.l */
            rc = Pb_0053A0(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 16u;                         /* 0x08A7A4 lea.l $10(a7), a7 */

            r->d[1] = rd32(m, save_sp + 0u);        /* 0x08A7A8 movem.l (a7)+, d1-d2 */
            r->d[2] = rd32(m, save_sp + 4u);
            r->a[7] += 8u;

            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[6])); /* 0x08A7AC add.w d6, d1 */
            if ((uint16_t)r->d[3] == 0u) {          /* 0x08A7AE dbra d3, $8a780 */
                r->d[3] = set_word(r->d[3], 0xFFFFu);
                break;
            }
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        }

        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16); /* 0x08A7B2 swap d6 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + r->d[6])); /* 0x08A7B4 add.w d6, d2 */
        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16); /* 0x08A7B6 swap d6 */
        if ((uint16_t)r->d[4] == 0u) {              /* 0x08A7B8 dbra d4, $8a778 */
            r->d[4] = set_word(r->d[4], 0xFFFFu);
            break;
        }
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));
    }

    r->a[7] += 4u;                                  /* 0x08A7BC rts */
    return 0;
}
