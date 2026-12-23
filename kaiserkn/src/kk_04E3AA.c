/* ROM 0x04E3AA: advance stage strip object (A2) via Kk_04DC7C and enqueue visible tile columns from A2+0x0E range via Kk_00407A. */
#include "kk_auto.h"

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
        r->a[7] += 4u;                                             /* 0x04E330 rts */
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
        d3w = d1w;                                                 /* 0x04E304 move.w d1,d3 */
    }
    if ((int16_t)d2w < (int16_t)d0w) {                             /* 0x04E306..0x04E308 cmp.w d0,d2 ; bge.b $4e30c */
        d2w = d0w;                                                 /* 0x04E30A move.w d0,d2 */
    }
    d4w = (uint16_t)(d4w - d3w);                                   /* 0x04E30C sub.w d3,d4 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[4] = (d4 & 0xFFFF0000u) | d4w;
    a3 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 4 + 8);  /* 0x04E30E lea.l $8(a6,d4.w*4),a3 (ext 0x4408) */
    a6 = rd32(m, a2 + 0x12u);                                      /* 0x04E312 movea.l $12(a2),a6 */
    r->a[6] = a6;
    d5w = d3w;                                                     /* 0x04E316 move.w d3,d5 */
    d3w = (uint16_t)(d3w - d2w);                                   /* 0x04E318 sub.w d2,d3 */
    r->d[3] = set_word(r->d[3], d3w);                              /* 0x04098 saves it on the stack */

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

int Kk_04E3AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04E3AA movea.l -$8(a2),a6 */
    uint32_t a4 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2)); /* 0x04E3AE..0x04E3B0 movea.l a6,a4 ; adda.w (a2),a4 */
    uint32_t a0;
    int rc;

    r->a[6] = a6;
    r->a[4] = a4;

    push_long(m, r, 0x0004E3B6u);                                  /* 0x04E3B2 jsr $4dc7c(pc) */
    rc = Kk_04DC7C(m, r);
    if (rc != 0) return rc < 0 ? rc : 0;                           /* 1: the script went to a new handler, which has returned to our caller */

    a0 = rd32(m, a2 + 0x0Eu);                                      /* 0x04E3B6 bra.w $4e2d0 ; 0x04E2D0 movea.l $e(a2),a0 */
    r->a[0] = a0;
    {     /* 0x04E2D4..0x04E2DA */
        const uint32_t ret = rd32(m, r->a[7]);
        if (helper_04E2DC(m, r, rd16(m, a0), rd16(m, a0 + 2u)) < 0) return -1;
        r->pc = ret;
        return 0;
    }
}
