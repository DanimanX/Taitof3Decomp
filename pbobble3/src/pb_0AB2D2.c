/* ROM 0x0AB2D2: Draw 8-digit BCD score from (A2) at X=D0.w, Y=D1.w with leading-zero suppression. */
#include "pb_auto.h"

int Pb_0AB2D2(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret1_tbl[8] = {
        0x000AB2FAu, 0x000AB352u, 0x000AB3AAu, 0x000AB404u,
        0x000AB45Cu, 0x000AB4B6u, 0x000AB50Eu, 0x000AB568u
    };
    static const uint32_t ret2_tbl[8] = {
        0x000AB31Au, 0x000AB372u, 0x000AB3CAu, 0x000AB424u,
        0x000AB47Cu, 0x000AB4D6u, 0x000AB52Eu, 0x000AB588u
    };

    uint32_t a2 = r->a[2];
    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB2D2 clr.b $41f7ca.l */

    /* Unrolled 8-nibble BCD loop: 0x0AB2D8..0x0AB322, 0x0AB326..0x0AB37A,
     * 0x0AB37E..0x0AB3D2, 0x0AB3D6..0x0AB42C, 0x0AB430..0x0AB484,
     * 0x0AB488..0x0AB4DE, 0x0AB4E2..0x0AB536, 0x0AB53A..0x0AB590. */
    for (int i = 0; i < 8; i++) {
        uint8_t byte = rd8(m, a2 + (uint32_t)(i >> 1));
        uint8_t nib = (i & 1) ? (byte & 0x0Fu) : (byte >> 4);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;    /* move.b (n,a2), d3 ; lsr/andi #4/#f, d3 */

        if (nib != 0u || (i > 0 && rd8(m, 0x0041F7CAu) != 0u)) { /* beq/bne + tst.b $41f7ca.l */
            wr8(m, 0x0041F7CAu, 1u);                /* move.b #$1, $41f7ca.l */
            r->a[7] -= 8u;                          /* movem.l d0-d1, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);

            int16_t d3w = (int16_t)(int8_t)nib;     /* ext.w d3 */
            r->d[3] = set_word(r->d[3], (uint16_t)d3w);
            /* move.b (0xAA634,pc,d3.w), d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)d3w);
            r->d[1] &= 0xFFFFFF00u;                 /* move.b #$0, d1 */
            push_long(m, r, ret1_tbl[i]);           /* bsr.w $a9326 */
            if (Pb_0A9326(m, r) < 0) return -1;

            r->d[0] = rd32(m, r->a[7] + 0u);        /* movem.l (a7)+, d0-d1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->a[7] -= 16u;                         /* movem.l d0-d2/a0, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->a[0]);

            push_word(m, r, 0u);                    /* move.w #$0, -(a7) */
            push_word(m, r, 0x0126u);               /* move.w #$126, -(a7) */
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* move.w d1, -(a7) */
            push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* move.w d0, -(a7) */
            push_word(m, r, 0u);                    /* move.w #$0, -(a7) */
            push_long(m, r, r->a[1]);               /* move.l a1, -(a7) */
            push_long(m, r, ret2_tbl[i]);           /* jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;                         /* lea.l $e(a7), a7 */

            r->d[0] = rd32(m, r->a[7] + 0u);        /* movem.l (a7)+, d0-d2/a0 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[0] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + 8u)); /* addi.w #$8, d0 */
    }

    r->a[7] += 4u;                                  /* 0x0AB594 rts */
    return 0;
}
