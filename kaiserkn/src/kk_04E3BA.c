/* ROM 0x04E3BA: init cyclic strip layer object (A2), toggle A5+0x5E98 and halve signed byte A2+8 when bit 7 clears, tick strip and draw via 0x04E2BC. */
#include "kk_auto.h"

/* ROM 0x04DAD0: init script cursor at A2+4 from A0 and scan forward to end-of-table negative word. */
static int helper_04DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAD0 lea.l $4(a2),a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAD4..0x04DAD6 move.l a0,d0 ; sub.l a6,d0 */
    int16_t w;

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DAD8 move.w d0,(a1) */
    wr8(m, a1 + 4u, rd8(m, a0 + 1u));                              /* 0x04DADA move.b $1(a0),$4(a1) */
    wr8(m, a1 + 5u, 0u);                                           /* 0x04DAE0 clr.b $5(a1) */
    wr16(m, a1 + 2u, 0u);                                          /* 0x04DAE4 clr.w $2(a1) */
    do {
        w = (int16_t)rd16(m, a0);                                  /* 0x04DAE8 tst.w (a0)+ */
        a0 += 2u;
    } while (w >= 0);                                              /* 0x04DAEA bpl.b $4dae8 */
    r->a[0] = a0;
    d0 = a0 - a6;                                                  /* 0x04DAEC..0x04DAEE move.l a0,d0 ; sub.l a6,d0 */
    r->d[0] = d0;
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAF0 move.w d0,$2(a2) */
    r->a[7] += 4u;                                                 /* 0x04DAF4 rts */
    return 0;
}

/* ROM 0x04DAF6: step strip frame delay/counter at A2+4. */
static int helper_04DAF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[2] + 4u;                                    /* 0x04DAF6 lea.l $4(a2),a1 */
    uint32_t a6 = r->a[6];
    uint16_t w, d0w, d1w;
    uint8_t b;

    r->a[1] = a1;
    w = rd16(m, a1 + 2u);                                          /* 0x04DAFA tst.w $2(a1) */
    if (w != 0u) {                                                 /* 0x04DAFE bne.b $4db24 */
        /* 0x04DB24 (not run in this copy, not counted here: validated in another file) */
        wr16(m, a1 + 2u, (uint16_t)(w - 1u));
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    b = (uint8_t)(rd8(m, a1 + 4u) - 1u);                           /* 0x04DB00 subq.b #$1,$4(a1) */
    wr8(m, a1 + 4u, b);
    if (b != 0u) {                                                 /* 0x04DB04 bne.b $4db22 */
        r->a[7] += 4u;                                             /* 0x04DB22 rts */
        return 0;
    }
    /* 0x04DB06 (not run in this copy, not counted here: validated in another file) */
    d0w = rd16(m, a1);
    d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
    if ((d1w & 0x8000u) != 0u) {
        d1w = (uint16_t)(d1w + d1w);
        d0w = (uint16_t)(d0w + d1w);
        d1w = rd16(m, a6 + (int32_t)(int16_t)d0w + 2);
    }
    d1w = (uint16_t)(int16_t)(int8_t)(d1w & 0xFFu);
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, a1 + 4u, (uint8_t)(d1w & 0xFFu));
    d0w = (uint16_t)(d0w + 2u);
    wr16(m, a1, d0w);
    r->d[0] = 0u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x04E2DC: clip visible strip column range [d0..d1] against [A2+0x0A..A2+0x0C] and enqueue via Kk_00407A. */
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
        /* 0x04E330 */
        r->a[7] += 4u;
        return 0;
    }

    d3w = rd16(m, a2 + 0x0Cu);                                     /* 0x04E2E6 move.w $c(a2),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    if ((int16_t)d3w < (int16_t)d0w) {                             /* 0x04E2EA..0x04E2EC cmp.w d0,d3 ; blt.w $4e330 */
        /* 0x04E330 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }

    d5w = rd16(m, a2 + 4u);                                        /* 0x04E2F0 move.w $4(a2),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    d4 = (uint32_t)rd8(m, (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d5w)); /* 0x04E2F4..0x04E2F6 moveq #0,d4 ; move.b (a6,d5.w),d4 */
    d4 *= (uint32_t)rd16(m, a6 + 4u);                              /* 0x04E2FA mulu.w $4(a6),d4 */
    d4w = (uint16_t)((d4 & 0xFFFFu) + d3w);                        /* 0x04E2FE add.w d3,d4 */
    if ((int16_t)d3w > (int16_t)d1w) {                             /* 0x04E300..0x04E302 cmp.w d1,d3 ; ble.b $4e306 */
        /* 0x04E304 */
        d3w = d1w;
    }
    if ((int16_t)d2w < (int16_t)d0w) {                             /* 0x04E306..0x04E308 cmp.w d0,d2 ; bge.b $4e30c */
        /* 0x04E30A (not run in this copy, not counted here: validated in another file) */
        d2w = d0w;
    }
    d4w = (uint16_t)(d4w - d3w);                                   /* 0x04E30C sub.w d3,d4 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[4] = (d4 & 0xFFFF0000u) | d4w;
    a3 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 4 + 8);  /* 0x04E30E lea.l $8(a6,d4.w*4),a3 */
    a6 = rd32(m, a2 + 0x12u);                                      /* 0x04E312 movea.l $12(a2),a6 */
    r->a[6] = a6;
    d5w = d3w;                                                     /* 0x04E316 move.w d3,d5 */
    d3w = (uint16_t)(d3w - d2w);                                   /* 0x04E318 sub.w d2,d3 */
    /* No capture tells this from the version without it: same instructions as in kk_04E3AA.c, where one does (gap_04E3AA_gt) */
    r->d[3] = set_word(r->d[3], d3w);                              /* 0x004098 saves it on the stack */

    for (;;) {
        uint32_t a0, a1;
        d5w &= 0x000Fu;                                            /* 0x04E31A andi.w #$f,d5 */
        r->d[5] = set_word(r->d[5], d5w);
        a0 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d5w * 8 + 8); /* 0x04E31E lea.l $8(a6,d5.w*8),a0 */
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

int Kk_04E3BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint8_t b;
    uint16_t d0w, d1w;
    int rc;

    wr32(m, a2 - 0x0Cu, 0x0004E3EEu);                              /* 0x04E3BA move.l #$4e3ee,-$c(a2) */
    push_long(m, r, 0x0004E3C6u);                                  /* 0x04E3C2 jsr $4dad0(pc) */
    rc = helper_04DAD0(m, r);
    if (rc < 0) {
        return rc;
    }

    b = (uint8_t)~rd8(m, a5 + 0x5E98u);                            /* 0x04E3C6 not.b $5e98(a5) */
    wr8(m, a5 + 0x5E98u, b);
    if ((b & 0x80u) == 0u) {                                       /* 0x04E3CA bmi.b $4e3d6 */
        int8_t s = (int8_t)rd8(m, a2 + 8u);                        /* 0x04E3CC move.b $8(a2),d0 */
        s = (int8_t)(s >> 1);                                      /* 0x04E3D0 asr.b #$1,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)s;
        wr8(m, a2 + 8u, (uint8_t)s);                               /* 0x04E3D2 move.b d0,$8(a2) */
    }

    push_long(m, r, 0x0004E3DAu);                                  /* 0x04E3D6 jsr $4daf6(pc) */
    rc = helper_04DAF6(m, r);
    if (rc < 0) {
        return rc;
    }

    d0w = rd16(m, rd32(m, a2 + 0x0Eu) + 8u);                       /* 0x04E3DA bra.w $4e2bc ; 0x04E2BC move.w ([$e,a2],$8),d0 */
    d1w = (uint16_t)(d0w + 0x013Fu);                               /* 0x04E2C4..0x04E2C6 move.w d0,d1 ; addi.w #$13f,d1 */
    d0w = (uint16_t)((int16_t)d0w >> 5);                           /* 0x04E2CA asr.w #$5,d0 */
    d1w = (uint16_t)((int16_t)d1w >> 5);                           /* 0x04E2CC asr.w #$5,d1 */
    return helper_04E2DC(m, r, d0w, d1w);                          /* 0x04E2CE bra.b $4e2dc */
}
