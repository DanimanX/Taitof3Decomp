/* ROM 0x0AAD6C: if game mode 0x41F76C is 1 or 3, draw "CONGRATULATIONS" sprite banner at (0x28, 0x28) via Pb_0A9326 and Pb_002A70, then branch to 0AA00C. */
#include "pb_auto.h"

int Pb_0AAD6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d1w, d2w, d3w;
    int rc;

    if (mode != 3u) {                               /* 0x0AAD6C..0x0AAD74 cmpi.w #$3, $41f76c.l ; beq.b $aad84 */
        if (mode != 1u) {                           /* 0x0AAD76..0x0AAD7E cmpi.w #$1, $41f76c.l ; beq.b $aad84 */
            r->a[7] = sp;                           /* 0x0AAD80 bra.w $aa00c */
            return 0;
        }
    }

    d0w = 0u;                                       /* 0x0AAD84 clr.w d0 */
    d1w = 0x0028u;                                  /* 0x0AAD86 move.w #$28, d1 */
    d2w = 0x0028u;                                  /* 0x0AAD8A move.w #$28, d2 */
    d3w = 0x0130u;                                  /* 0x0AAD8E move.w #$130, d3 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    for (;;) {
        uint8_t ch;

        r->a[7] -= 16u;                             /* 0x0AAD92 movem.l d0-d3, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);

        r->a[1] = 0x000AADDAu;                      /* 0x0AAD96 lea.l $aadda.l, a1 */
        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0AAD9C move.b (a1, d0.w), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0AADA0 beq.b $aadd2 */
            break;
        }

        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;     /* 0x0AADA2 move.b #$2, d1 */
        push_long(m, r, 0x000AADAAu);               /* 0x0AADA6 bsr.w $a9326 */
        if ((rc = Pb_0A9326(m, r)) < 0) return rc;

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0AADAA movem.l (a7)+, d0-d3 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        push_word(m, r, 0x0000u);                   /* 0x0AADAE move.w #$0, -(a7) */
        push_word(m, r, d3w);                       /* 0x0AADB2 move.w d3, -(a7) */
        push_word(m, r, d2w);                       /* 0x0AADB4 move.w d2, -(a7) */
        push_word(m, r, d1w);                       /* 0x0AADB6 move.w d1, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x0AADB8 move.w #$0, -(a7) */
        push_long(m, r, r->a[1]);                   /* 0x0AADBC move.l a1, -(a7) */
        push_long(m, r, 0x000AADC4u);               /* 0x0AADBE jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x0AADC4 lea.l $e(a7), a7 */

        d1w = (uint16_t)(d1w + 0x0010u);            /* 0x0AADC8 addi.w #$10, d1 */
        d0w = (uint16_t)(d0w + 1u);                 /* 0x0AADCC addi.w #$1, d0 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[0] = set_word(r->d[0], d0w);           /* 0x0AADD0 bra.b $aad92 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AADD2 movem.l (a7)+, d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = sp;                                   /* 0x0AADD6 bra.w $aa00c */
    return 0;
}
