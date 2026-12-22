/* ROM 0x04E3EE: tick scrolling tile-strip layer object (A2); advance strip script and enqueue visible tile columns via Kk_00407A. */
#include "kk_auto.h"

/* ROM 0x04DAF6: step strip frame delay/counter at A2+4; return non-zero z_clear if no new frame fired. */
static int helper_04DAF6(const f3mem_t *m, f3regs_t *r, int *out_nonzero)
{
    uint32_t a1 = r->a[2] + 4u;                                    /* 0x04DAF6 lea.l $4(a2),a1 */
    uint32_t a6 = r->a[6];
    uint16_t d0w, d1w;
    uint8_t b;

    r->a[1] = a1;
    if (rd16(m, a1 + 2u) != 0u) {                                  /* 0x04DAFA..0x04DAFE tst.w $2(a1) ; bne.b $4db24 */
        /* 0x04DB24 (no capture reaches it yet, not counted) */
        wr16(m, a1 + 2u, (uint16_t)(rd16(m, a1 + 2u) - 1u));
        r->d[0] = 0xFFFFFFFFu;
        *out_nonzero = 1;
        r->a[7] += 4u;
        return 0;
    }

    b = (uint8_t)(rd8(m, a1 + 4u) - 1u);                           /* 0x04DB00 subq.b #1,$4(a1) */
    wr8(m, a1 + 4u, b);
    if (b != 0u) {                                                 /* 0x04DB04 bne.b $4db22 */
        *out_nonzero = 1;
        r->a[7] += 4u;                                             /* 0x04DB22 rts */
        return 0;
    }

    d0w = rd16(m, a1);                                             /* 0x04DB06 move.w (a1),d0 */
    d1w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d0w + 2)); /* 0x04DB08 move.w $2(a6,d0.w),d1 */
    if ((d1w & 0x8000u) != 0u) {                                   /* 0x04DB0C bpl.b $4db16 */
        d1w = (uint16_t)(d1w + d1w);                               /* 0x04DB0E add.w d1,d1 */
        d0w = (uint16_t)(d0w + d1w);                               /* 0x04DB10 add.w d1,d0 */
        d1w = rd16(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d0w + 2)); /* 0x04DB12 move.w $2(a6,d0.w),d1 */
    }
    d1w = (uint16_t)(int16_t)(int8_t)(d1w & 0xFFu);                /* 0x04DB16 ext.w d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, a1 + 4u, (uint8_t)d1w);                                 /* 0x04DB18 move.b d1,$4(a1) */
    d0w = (uint16_t)(d0w + 2u);                                    /* 0x04DB1C addq.w #2,d0 */
    wr16(m, a1, d0w);                                              /* 0x04DB1E move.w d0,(a1) */
    r->d[0] = 0u;                                                  /* 0x04DB20 moveq #0,d0 */
    *out_nonzero = 0;
    r->a[7] += 4u;                                                 /* 0x04DB22 rts */
    return 0;
}

/* ROM 0x04E2BC / 0x04E2D0: clip visible strip column range [d0..d1] against [A2+0x0A..A2+0x0C] and enqueue via Kk_00407A. */
static int helper_04E2DC(const f3mem_t *m, f3regs_t *r, uint16_t d0w, uint16_t d1w)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint16_t d2w, d3w, d4w, d5w;
    uint32_t d4, a3;
    int rc;

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    d2w = rd16(m, a2 + 0x0Au);                                     /* 0x04E2DC move.w $a(a2),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((int16_t)d2w > (int16_t)d1w) {                             /* 0x04E2E0..0x04E2E2 cmp.w d1,d2 ; bgt.w $4e330 */
        /* 0x04E330 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    d3w = rd16(m, a2 + 0x0Cu);                                     /* 0x04E2E6 move.w $c(a2),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    if ((int16_t)d3w < (int16_t)d0w) {                             /* 0x04E2EA..0x04E2EC cmp.w d0,d3 ; blt.w $4e330 */
        /* 0x04E330 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    d5w = rd16(m, a2 + 4u);                                        /* 0x04E2F0 move.w $4(a2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    d4 = (uint32_t)rd8(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d5w)); /* 0x04E2F4..0x04E2F6 moveq #0,d4 ; move.b (a6,d5.w),d4 */
    d4 *= (uint32_t)rd16(m, a6 + 4u);                              /* 0x04E2FA mulu.w $4(a6),d4 */
    d4w = (uint16_t)((d4 & 0xFFFFu) + d3w);                        /* 0x04E2FE add.w d3,d4 */
    if ((int16_t)d3w > (int16_t)d1w) {                             /* 0x04E300..0x04E302 cmp.w d1,d3 ; ble.b $4e306 */
        /* 0x04E304 (no capture reaches it yet, not counted) */
        d3w = d1w;
    }
    if ((int16_t)d2w < (int16_t)d0w) {                             /* 0x04E306..0x04E308 cmp.w d0,d2 ; bge.b $4e30c */
        /* 0x04E30A (no capture reaches it yet, not counted) */
        d2w = d0w;
    }
    d4w = (uint16_t)(d4w - d3w);                                   /* 0x04E30C sub.w d3,d4 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[4] = (d4 & 0xFFFF0000u) | d4w;
    a3 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 4 + 8);  /* 0x04E30E lea.l $8(a6,d4.w*4),a3 (ext 0x4408) */
    a6 = rd32(m, a2 + 0x12u);                                      /* 0x04E312 movea.l $12(a2),a6 */
    r->a[6] = a6;
    d5w = d3w;                                                     /* 0x04E316 move.w d3,d5 */
    d3w = (uint16_t)(d3w - d2w);                                   /* 0x04E318 sub.w d2,d3 */

    for (;;) {
        uint32_t a0, a1;
        d5w &= 0x000Fu;                                            /* 0x04E31A andi.w #$f,d5 */
        r->d[5] = set_word(r->d[5], d5w);
        a0 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d5w * 8 + 8); /* 0x04E31E lea.l $8(a6,d5.w*8),a0 (ext 0x5608) */
        a1 = rd32(m, a3);                                          /* 0x04E322 movea.l (a3)+,a1 */
        a3 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[3] = a3;
        push_long(m, r, 0x0004E32Au);                              /* 0x04E324 jsr $407a.l */
        rc = Kk_00407A(m, r);
        if (rc < 0) {
            return rc;
        }
        d5w = (uint16_t)(d5w - 1u);                                /* 0x04E32A subq.w #1,d5 */
        r->d[5] = set_word(r->d[5], d5w);
        d3w = (uint16_t)(d3w - 1u);                                /* 0x04E32C dbra d3,$4e31a */
        r->d[3] = set_word(r->d[3], d3w);
        if (d3w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x04E330 rts */
    return 0;
}

int Kk_04E3EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6, a4;
    int nonzero = 0;
    int rc;

    a6 = rd32(m, a2 - 8u);                                         /* 0x04E3EE movea.l -$8(a2),a6 */
    a4 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2));  /* 0x04E3F2..0x04E3F4 movea.l a6,a4 ; adda.w (a2),a4 */
    r->a[6] = a6;
    r->a[4] = a4;

    push_long(m, r, 0x0004E3FAu);                                  /* 0x04E3F6 jsr $4dc7c(pc) */
    rc = Kk_04DC7C(m, r);
    if (rc < 0) {
        return rc;
    }

    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04E3FA..0x04E400 btst.b #0,$13a9(a5) ; bne.w $4e2d0 */
        push_long(m, r, 0x0004E408u);                              /* 0x04E404 jsr $4daf6(pc) */
        rc = helper_04DAF6(m, r, &nonzero);
        if (rc < 0) {
            return rc;
        }
        if (nonzero == 0) {                                        /* 0x04E408 bne.w $4e2d0 */
            uint16_t d0w = rd16(m, rd32(m, a2 + 0x0Eu) + 8u);      /* 0x04E40C bra.w $4e2bc ; 0x04E2BC move.w ([$e,a2],$8),d0 */
            uint16_t d1w = (uint16_t)(d0w + 0x013Fu);              /* 0x04E2C4..0x04E2C6 move.w d0,d1 ; addi.w #$13f,d1 */
            d0w = (uint16_t)((int16_t)d0w >> 5);                   /* 0x04E2CA asr.w #5,d0 */
            d1w = (uint16_t)((int16_t)d1w >> 5);                   /* 0x04E2CC asr.w #5,d1 */
            return helper_04E2DC(m, r, d0w, d1w);                  /* 0x04E2CE bra.b $4e2dc */
        }
    }

    {
        uint32_t a0 = rd32(m, a2 + 0x0Eu);                         /* 0x04E2D0 movea.l $e(a2),a0 */
        r->a[0] = a0;
        return helper_04E2DC(m, r, rd16(m, a0), rd16(m, a0 + 2u)); /* 0x04E2D4..0x04E2D8 */
    }
}
