/* ROM 0x09F8C6: queue a null-terminated 16-byte sprite entry table at A0 offset by (D0.w, D1.w, D2.w) via Pb_08A5E2 unless A5+0x30FE is nonzero. */
#include "pb_auto.h"

int Pb_09F8C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;

    push_long(m, r, r->a[6]);                       /* 0x09F8C6 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = r->a[7] - 28u;                        /* 0x09F8CA movem.l d0-d5/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);

    if (rd8(m, a5 + 0x30FEu) == 0u) {               /* 0x09F8CE..0x09F8D2 tst.b $30fe(a5) ; bne.b $9f916 */
        uint16_t d3w = (uint16_t)r->d[0];           /* 0x09F8D4 move.w d0, d3 */
        uint16_t d4w = (uint16_t)r->d[1];           /* 0x09F8D6 move.w d1, d4 */
        uint16_t d5w = (uint16_t)r->d[2];           /* 0x09F8D8 move.w d2, d5 */
        uint32_t a0 = r->a[0];

        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);

        for (;;) {
            uint32_t d0 = rd32(m, a0);              /* 0x09F8DA move.l (a0), d0 */
            uint16_t d1w, d2w, d6w;
            int rc;

            r->d[0] = d0;
            if (d0 == 0u) {                         /* 0x09F8DC beq.w $9f916 */
                break;
            }
            d1w = (uint16_t)(rd16(m, a0 + 4u) + d3w); /* 0x09F8E0..0x09F8EC */
            d2w = (uint16_t)(rd16(m, a0 + 6u) + d4w); /* 0x09F8E4..0x09F8EE */
            d6w = (uint16_t)(rd16(m, a0 + 14u) + d5w); /* 0x09F8E8..0x09F8F0 */

            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            r->d[6] = set_word(r->d[6], d6w);

            push_word(m, r, d6w);                   /* 0x09F8F2 move.w d6, -(a7) */
            push_word(m, r, rd16(m, a0 + 12u));     /* 0x09F8F4 move.w $c(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 10u));     /* 0x09F8F8 move.w $a(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 8u));      /* 0x09F8FC move.w $8(a0), -(a7) */
            push_word(m, r, d2w);                   /* 0x09F900 move.w d2, -(a7) */
            push_word(m, r, d1w);                   /* 0x09F902 move.w d1, -(a7) */
            push_long(m, r, d0);                    /* 0x09F904 move.l d0, -(a7) */
            push_long(m, r, 0x0009F90Cu);           /* 0x09F906 jsr $8a5e2.l */
            rc = Pb_08A5E2(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 16u;                         /* 0x09F90C lea.l $10(a7), a7 */
            a0 += 16u;                              /* 0x09F910 lea.l $10(a0), a0 */
            r->a[0] = a0;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x09F916 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[7] = save_sp + 28u;

    r->a[7] = a6;                                   /* 0x09F91A unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x09F91C rts */
    return 0;
}
