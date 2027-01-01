/* ROM 0x05D73A: UNVERIFIED (no callers in unver_ok.tsv; callee 0x12BD1E holds ROM data, not code): draw 16-byte sprite table entries from (A0) offset by (D0.w, D1.w, D2.w) while A5+0x3074 == 0. */
#include "pb_auto.h"

int Pb_05D73A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 28u;
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w, d4w, d5w, d6w;

    /* 0x05D73A link.w a6, #$0 */
    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;

    /* 0x05D73E movem.l d0-d5/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, a0);

    if (rd8(m, a5 + 0x3074u) == 0u) {              /* 0x05D742..0x05D746 tst.b $3074(a5) ; bne.b $5d78a */
        d3w = (uint16_t)d0;                         /* 0x05D748 move.w d0, d3 */
        d4w = d1w;                                  /* 0x05D74A move.w d1, d4 */
        d5w = d2w;                                  /* 0x05D74C move.w d2, d5 */
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);

        for (;;) {
            d0 = rd32(m, a0);                       /* 0x05D74E move.l (a0), d0 */
            r->d[0] = d0;
            if (d0 == 0u) {                         /* 0x05D750 beq.w $5d78a */
                break;
            }
            d1w = (uint16_t)(rd16(m, a0 + 4u) + d3w); /* 0x05D754..0x05D760 */
            d2w = (uint16_t)(rd16(m, a0 + 6u) + d4w); /* 0x05D758..0x05D762 */
            d6w = (uint16_t)(rd16(m, a0 + 0x0Eu) + d5w); /* 0x05D75C..0x05D764 */
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            r->d[6] = set_word(r->d[6], d6w);
            r->a[0] = a0;

            push_word(m, r, d6w);                   /* 0x05D766 move.w d6, -(a7) */
            push_word(m, r, rd16(m, a0 + 0x0Cu));   /* 0x05D768 move.w $c(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 0x0Au));   /* 0x05D76C move.w $a(a0), -(a7) */
            push_word(m, r, rd16(m, a0 + 0x08u));   /* 0x05D770 move.w $8(a0), -(a7) */
            push_word(m, r, d2w);                   /* 0x05D774 move.w d2, -(a7) */
            push_word(m, r, d1w);                   /* 0x05D776 move.w d1, -(a7) */
            push_long(m, r, d0);                    /* 0x05D778 move.l d0, -(a7) */
            push_long(m, r, 0x0005D780u);           /* 0x05D77A jsr $12bd1e.l (ROM data table, not code) */
            r->pc = 0x0012BD1Eu;
            return 0;

            r->a[7] += 16u;                         /* 0x05D780 lea.l $10(a7), a7 */
            a0 += 16u;                              /* 0x05D784 lea.l $10(a0), a0 */
            /* 0x05D788 bra.b $5d74e */
        }
    }

    /* 0x05D78A movem.l (a7)+, d0-d5/a0 */
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);

    r->a[6] = rd32(m, a6_frame);                    /* 0x05D78E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x05D790 rts */
    return 0;
}
