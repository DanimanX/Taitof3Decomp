/* ROM 0x08A93C: draw a 0-terminated list of 14-byte sprite entries at 8(A6) offset by (C(A6), E(A6)) via Pb_002A70. */
#include "pb_auto.h"

int Pb_08A93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 24u;
    uint32_t a0;
    uint16_t d3w, d4w;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08A93C link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08A940 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x08A944 movea.l $8(a6), a0 */
    d3w = rd16(m, a6_frame + 0x0Cu);                /* 0x08A948 move.w $c(a6), d3 */
    d4w = rd16(m, a6_frame + 0x0Eu);                /* 0x08A94C move.w $e(a6), d4 */

    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        uint32_t d0 = rd32(m, a0);                  /* 0x08A950 move.l (a0), d0 */
        uint16_t d1w, d2w;
        r->d[0] = d0;
        r->a[0] = a0;
        if (d0 == 0u) {                             /* 0x08A952 beq.w $8a984 */
            break;
        }
        d1w = (uint16_t)(rd16(m, a0 + 4u) + d3w);   /* 0x08A956..0x08A95E */
        d2w = (uint16_t)(rd16(m, a0 + 6u) + d4w);   /* 0x08A95A..0x08A960 */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);

        push_word(m, r, rd16(m, a0 + 0x0Au));       /* 0x08A962 move.w $a(a0), -(a7) */
        push_word(m, r, rd16(m, a0 + 0x0Cu));       /* 0x08A966 move.w $c(a0), -(a7) */
        push_word(m, r, d2w);                       /* 0x08A96A move.w d2, -(a7) */
        push_word(m, r, d1w);                       /* 0x08A96C move.w d1, -(a7) */
        push_word(m, r, rd16(m, a0 + 8u));          /* 0x08A96E move.w $8(a0), -(a7) */
        push_long(m, r, d0);                        /* 0x08A972 move.l d0, -(a7) */
        push_long(m, r, 0x0008A97Au);               /* 0x08A974 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) {
            return -1;
        }
        r->a[7] += 0x0Eu;                           /* 0x08A97A lea $e(a7), a7 */
        a0 += 0x0Eu;                                /* 0x08A97E lea $e(a0), a0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08A984 movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08A988 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08A98A rts */
    return 0;
}
