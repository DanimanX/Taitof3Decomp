/* ROM 0x04BD42: fill row-scroll base and scale byte across plane (8(A6)) columns A(A6)..C(A6) using Pb_04B7E6, Pb_04B9BA, and 0x04B9A4. */
#include "pb_auto.h"

/* ROM 0x04B9A4: compute unsigned 32-bit reciprocal 0x00800000 / D0 into D0. */
static int sPb_04B9A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = 0x00800000u;

    push_long(m, r, r->d[1]);                       /* 0x04B9A4 movem.l d1, -(a7) */
    if (d0 != 0u) {                                 /* 0x04B9A8..0x04B9B0 move.l #$800000, d1 ; exg.l d0, d1 ; divu.l d1, d0 */
        d0 = d1 / d0;
    } else {
        d0 = d1;
    }
    r->d[0] = d0;
    r->d[1] = rd32(m, r->a[7]);                     /* 0x04B9B4 movem.l (a7)+, d1 */
    r->a[7] += 8u;                                  /* pop saved d1 and return address (0x04B9B8 rts) */
    return 0;
}

int Pb_04BD42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint16_t d0w;
    uint16_t d1w;
    uint16_t d6w;
    uint16_t d7w;
    uint32_t a0;
    uint32_t a1;
    uint8_t scale_byte;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x04BD42 link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 24u;
    r->a[7] = save_sp;                              /* 0x04BD46 movem.l d0-d1/d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);

    d0w = rd16(m, a6 + 8u);                         /* 0x04BD4A move.w $8(a6), d0 */
    d1w = rd16(m, a6 + 0xAu);                       /* 0x04BD4E move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0004BD56u);                   /* 0x04BD52 bsr.w $4b7e6 */
    rc = Pb_04B7E6(m, r);
    if (rc < 0) {
        return rc;
    }
    a0 = r->a[0];
    a1 = r->a[1];

    d6w = 2u;                                       /* 0x04BD56 move.w #$2, d6 */
    d7w = rd16(m, a6 + 0xCu);                       /* 0x04BD5A move.w $c(a6), d7 */
    d7w = (uint16_t)(d7w - d1w);                    /* 0x04BD5E sub.w d1, d7 */
    if ((d7w & 0x8000u) != 0u) {                    /* 0x04BD60 bpl.b $4bd66 */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x04BD62 neg.w d6 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x04BD64 neg.w d7 */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 0xEu)); /* 0x04BD66..0x04BD68 move.w d7, d0 ; move.w $e(a6), d0 */
    r->d[1] = rd32(m, a6 + 0x10u);                  /* 0x04BD6C move.l $10(a6), d1 */
    push_long(m, r, 0x0004BD74u);                   /* 0x04BD70 bsr.w $4b9ba */
    rc = Pb_04B9BA(m, r);
    if (rc < 0) {
        return rc;
    }
    wr16(m, a1, (uint16_t)r->d[0]);                 /* 0x04BD74 move.w d0, (a1) */

    r->d[0] = rd32(m, a6 + 0x10u);                  /* 0x04BD76 move.l $10(a6), d0 */
    push_long(m, r, 0x0004BD7Eu);                   /* 0x04BD7A bsr.w $4b9a4 */
    rc = sPb_04B9A4(m, r);
    if (rc < 0) {
        return rc;
    }
    scale_byte = (uint8_t)r->d[0];

    for (;;) {
        uint16_t w = rd16(m, a0);                   /* 0x04BD7E move.w (a0), d1 */
        w = (uint16_t)((w & 0xFF00u) | scale_byte); /* 0x04BD80 move.b d0, d1 */
        wr16(m, a0, w);                             /* 0x04BD82 move.w d1, (a0) */
        a0 += (uint32_t)(int32_t)(int16_t)d6w;      /* 0x04BD84 adda.w d6, a0 */
        d7w = (uint16_t)(d7w - 1u);                 /* 0x04BD86 dbra d7, $4bd7e */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BD8A movem.l (a7)+, d0-d1/d6-d7/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6);                          /* 0x04BD8E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BD90 rts */
    return 0;
}
