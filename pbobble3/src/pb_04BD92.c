/* ROM 0x04BD92: write accelerated line-table entries (0x800000 / val) into plane A0 from row A6+10 to A6+12. */
#include "pb_auto.h"

/* ROM 0x04B9A4: compute unsigned 0x00800000 / D0.l in D0.l. */
static int sub_04B9A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t divisor = r->d[0];

    r->a[7] = save_sp;                              /* 0x04B9A4 movem.l d1, -(a7) */
    wr32(m, save_sp, r->d[1]);

    if (divisor == 0u) {
        return -1;
    }
    r->d[0] = 0x00800000u / divisor;                /* 0x04B9A8..0x04B9B0 move.l #$800000, d1 ; exg d0, d1 ; divu.l d1, d0 */

    r->d[1] = rd32(m, save_sp);                     /* 0x04B9B4 movem.l (a7)+, d1 */
    r->a[7] = sp + 4u;                              /* 0x04B9B8 rts */
    return 0;
}

int Pb_04BD92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 36u;
    uint16_t d6w, d7w, d1w;
    uint32_t d2, d3, d4;
    int rc;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04BD92 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x04BD96 movem.l d0-d4/d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[6]);
    wr32(m, save_sp + 24u, r->d[7]);
    wr32(m, save_sp + 28u, r->a[0]);
    wr32(m, save_sp + 32u, r->a[1]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u));  /* 0x04BD9A move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 10u)); /* 0x04BD9E move.w $a(a6), d1 */
    push_long(m, r, 0x0004BDA6u);                   /* 0x04BDA2 bsr.w $4b7e6 */
    rc = Pb_04B7E6(m, r);
    if (rc < 0) {
        return rc;
    }

    d6w = 0x0002u;                                  /* 0x04BDA6 move.w #$2, d6 */
    d7w = rd16(m, a6_frame + 12u);                  /* 0x04BDAA move.w $c(a6), d7 */
    d7w = (uint16_t)(d7w - (uint16_t)r->d[1]);      /* 0x04BDAE sub.w d1, d7 */
    if ((d7w & 0x8000u) != 0u) {                    /* 0x04BDB0 bpl.b $4bdb6 */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x04BDB2 neg.w d6 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x04BDB4 neg.w d7 */
    }

    d2 = rd32(m, a6_frame + 14u);                   /* 0x04BDB6 move.l $e(a6), d2 */
    d3 = rd32(m, a6_frame + 18u);                   /* 0x04BDBA move.l $12(a6), d3 */
    d4 = rd32(m, a6_frame + 22u);                   /* 0x04BDBE move.l $16(a6), d4 */

    for (;;) {
        r->d[0] = d2;                               /* 0x04BDC2 move.l d2, d0 */
        push_long(m, r, 0x0004BDC8u);               /* 0x04BDC4 bsr.w $4b9a4 */
        rc = sub_04B9A4(m, r);
        if (rc < 0) {
            return rc;
        }
        d1w = rd16(m, r->a[0]);                     /* 0x04BDC8 move.w (a0), d1 */
        d1w = (uint16_t)((d1w & 0xFF00u) | (r->d[0] & 0x00FFu)); /* 0x04BDCA move.b d0, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, r->a[0], d1w);                      /* 0x04BDCC move.w d1, (a0) */
        d2 += d3;                                   /* 0x04BDCE add.l d3, d2 */
        d3 += d4;                                   /* 0x04BDD0 add.l d4, d3 */
        r->a[0] += (uint32_t)(int32_t)(int16_t)d6w; /* 0x04BDD2 adda.w d6, a0 */
        if (d7w == 0u) {                            /* 0x04BDD4 dbra d7, $4bdc2 */
            break;
        }
        d7w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BDD8 movem.l (a7)+, d0-d4/d6-d7/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[6] = rd32(m, save_sp + 20u);
    r->d[7] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04BDDC unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BDDE rts */
    return 0;
}
