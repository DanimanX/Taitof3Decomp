/* ROM 0x08C058: write accelerated line-table entries (0x800000 / val) into plane A0 from row A6+10 to A6+12. */
#include "pb_auto.h"

/* ROM 0x08BC6A: compute unsigned 0x00800000 / D0.l in D0.l. */
static int sub_08BC6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t divisor = r->d[0];

    r->a[7] = save_sp;                              /* 0x08BC6A movem.l d1, -(a7) */
    wr32(m, save_sp, r->d[1]);

    if (divisor == 0u) {
        return -1;
    }
    r->d[0] = 0x00800000u / divisor;                /* 0x08BC6E..0x08BC76 move.l #$800000, d1 ; exg d0, d1 ; divu.l d1, d0 */

    r->d[1] = rd32(m, save_sp);                     /* 0x08BC7A movem.l (a7)+, d1 */
    r->a[7] = sp + 4u;                              /* 0x08BC7E rts */
    return 0;
}

int Pb_08C058(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 36u;
    uint16_t d6w, d7w, d1w;
    uint32_t d2, d3, d4;
    int rc;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08C058 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08C05C movem.l d0-d4/d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[6]);
    wr32(m, save_sp + 24u, r->d[7]);
    wr32(m, save_sp + 28u, r->a[0]);
    wr32(m, save_sp + 32u, r->a[1]);

    r->d[0] = set_word(r->d[0], rd16(m, a6_frame + 8u));  /* 0x08C060 move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 10u)); /* 0x08C064 move.w $a(a6), d1 */
    push_long(m, r, 0x0008C06Cu);                   /* 0x08C068 bsr.w $8baac */
    rc = Pb_08BAAC(m, r);
    if (rc < 0) {
        return rc;
    }

    d6w = 0x0002u;                                  /* 0x08C06C move.w #$2, d6 */
    d7w = rd16(m, a6_frame + 12u);                  /* 0x08C070 move.w $c(a6), d7 */
    d7w = (uint16_t)(d7w - (uint16_t)r->d[1]);      /* 0x08C074 sub.w d1, d7 */
    if ((d7w & 0x8000u) != 0u) {                    /* 0x08C076 bpl.b $8c07c */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x08C078 neg.w d6 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x08C07A neg.w d7 */
    }

    d2 = rd32(m, a6_frame + 14u);                   /* 0x08C07C move.l $e(a6), d2 */
    d3 = rd32(m, a6_frame + 18u);                   /* 0x08C080 move.l $12(a6), d3 */
    d4 = rd32(m, a6_frame + 22u);                   /* 0x08C084 move.l $16(a6), d4 */

    for (;;) {
        r->d[0] = d2;                               /* 0x08C088 move.l d2, d0 */
        push_long(m, r, 0x0008C08Eu);               /* 0x08C08A bsr.w $8bc6a */
        rc = sub_08BC6A(m, r);
        if (rc < 0) {
            return rc;
        }
        d1w = rd16(m, r->a[0]);                     /* 0x08C08E move.w (a0), d1 */
        d1w = (uint16_t)((d1w & 0xFF00u) | (r->d[0] & 0x00FFu)); /* 0x08C090 move.b d0, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, r->a[0], d1w);                      /* 0x08C092 move.w d1, (a0) */
        d2 += d3;                                   /* 0x08C094 add.l d3, d2 */
        d3 += d4;                                   /* 0x08C096 add.l d4, d3 */
        r->a[0] += (uint32_t)(int32_t)(int16_t)d6w; /* 0x08C098 adda.w d6, a0 */
        if (d7w == 0u) {                            /* 0x08C09A dbra d7, $8c088 */
            break;
        }
        d7w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C09E movem.l (a7)+, d0-d4/d6-d7/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[6] = rd32(m, save_sp + 20u);
    r->d[7] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C0A2 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C0A4 rts */
    return 0;
}
