/* ROM 0x04E33E: initialize strip object A2 on layer 0x611000 with scroll base A5+0x465C from descriptor -(A2)+8, set clip bounds and offsets, and tail-jump via ([A4]) to 0x04E39A/0x04E3BA/0x04E3DE. */
#include "kk_auto.h"

/* ROM 0x04DAB2: record initial script offset (A0 - A6) into A2+4 and A2+2. */
static int helper_04DAB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a6 = r->a[6];
    uint32_t a1 = a2 + 4u;                                         /* 0x04DAB2 lea.l $4(a2),a1 */
    uint32_t d0 = a0 - a6;                                         /* 0x04DAB6..0x04DAB8 move.l a0,d0 ; sub.l a6,d0 */

    r->a[1] = a1;
    wr16(m, a1, (uint16_t)d0);                                     /* 0x04DABA move.w d0,(a1) */
    a0 += 2u;                                                      /* 0x04DABC addq.l #$2,a0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 2u);                 /* 0x04DABE addq.w #$2,d0 */
    wr16(m, a2 + 2u, (uint16_t)d0);                                /* 0x04DAC0 move.w d0,$2(a2) */
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                                                 /* 0x04DAC4 rts */
    return 0;
}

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

/* ROM 0x04E2BC..0x04E330: clip visible strip column range from A2+0x0E scroll X and enqueue via Kk_00407A. */
static int helper_04E2BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint16_t d0w = rd16(m, rd32(m, a2 + 0x0Eu) + 8u);              /* 0x04E2BC move.w ([$e,a2],$8),d0 */
    uint16_t d1w = (uint16_t)(d0w + 0x013Fu);                      /* 0x04E2C4..0x04E2C6 move.w d0,d1 ; addi.w #$13f,d1 */
    uint16_t d2w, d3w, d4w, d5w;
    uint32_t d4, a3;
    int rc;

    d0w = (uint16_t)((int16_t)d0w >> 5);                           /* 0x04E2CA asr.w #$5,d0 */
    d1w = (uint16_t)((int16_t)d1w >> 5);                           /* 0x04E2CC asr.w #$5,d1 */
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
    a3 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d4w * 4 + 8);  /* 0x04E30E lea.l $8(a6,d4.w*4),a3 */
    a6 = rd32(m, a2 + 0x12u);                                      /* 0x04E312 movea.l $12(a2),a6 */
    r->a[6] = a6;
    d5w = d3w;                                                     /* 0x04E316 move.w d3,d5 */
    d3w = (uint16_t)(d3w - d2w);                                   /* 0x04E318 sub.w d2,d3 */
    r->d[3] = set_word(r->d[3], d3w);                              /* 0x04098 saves it on the stack */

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

int Kk_04E33E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x00611000u;                                     /* 0x04E33E lea.l $611000.l,a1 */
    uint32_t a0 = a5 + 0x465Cu;                                    /* 0x04E344 lea.l $465c(a5),a0 */
    uint32_t a6, a4, tgt;
    uint16_t d0w, d1w;
    int rc;

    wr32(m, a2 + 0x0Eu, a0);                                       /* 0x04E348..0x04E354 bra.b $4e354 ; move.l a0,$e(a2) */
    wr16(m, a2 - 4u, 0x0016u);                                     /* 0x04E358 move.w #$16,-$4(a2) */
    a6 = rd32(m, a2 - 8u);                                         /* 0x04E35E movea.l -$8(a2),a6 */
    d0w = (uint16_t)(rd16(m, a6 + 2u) << 7);                       /* 0x04E362..0x04E366 move.w $2(a6),d0 ; lsl.w #$7,d0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                        /* 0x04E368 adda.w d0,a1 */
    wr32(m, a2 + 0x12u, a1);                                       /* 0x04E36A move.l a1,$12(a2) */

    d0w = rd16(m, a6);                                             /* 0x04E36E move.w (a6),d0 */
    d1w = rd16(m, a6 + 4u);                                        /* 0x04E370 move.w $4(a6),d1 */
    wr16(m, a2 + 0x0Cu, d0w);                                      /* 0x04E374 move.w d0,$c(a2) */
    d0w = (uint16_t)(d0w - d1w + 1u);                              /* 0x04E378..0x04E37A sub.w d1,d0 ; addq.w #$1,d0 */
    wr16(m, a2 + 0x0Au, d0w);                                      /* 0x04E37C move.w d0,$a(a2) */

    a4 = a6 + 6u;                                                  /* 0x04E380 lea.l $6(a6),a4 */
    a4 += (uint32_t)(int32_t)(int16_t)rd16(m, a4);                 /* 0x04E384 adda.w (a4),a4 */
    d0w = (uint16_t)(a4 - a6);                                     /* 0x04E386..0x04E388 move.l a4,d0 ; sub.l a6,d0 */
    wr16(m, a2, d0w);                                              /* 0x04E38A move.w d0,(a2) */
    d0w = (uint16_t)(d0w + 4u);                                    /* 0x04E38C addq.w #$4,d0 */
    wr16(m, a2 + 2u, d0w);                                         /* 0x04E38E move.w d0,$2(a2) */
    a0 = a4 + 4u;                                                  /* 0x04E392 lea.l $4(a4),a0 */

    r->d[0] = ((a4 - a6) & 0xFFFF0000u) | d0w;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->a[6] = a6;

    tgt = rd32(m, a4);                                             /* 0x04E396 jmp ([a4]) */
    switch (tgt) {
    case 0x0004E39Au:
        /* ROM 0x04E39A: static strip init */
        wr32(m, a2 - 0x0Cu, 0x0004E3AAu);                          /* 0x04E39A move.l #$4e3aa,-$c(a2) */
        push_long(m, r, 0x0004E3A6u);                              /* 0x04E3A2 jsr $4dab2(pc) */
        rc = helper_04DAB2(m, r);
        if (rc < 0) {
            return rc;
        }
        return helper_04E2BC(m, r);                                /* 0x04E3A6 bra.w $4e2bc */
    case 0x0004E3BAu:
        return Kk_04E3BA(m, r);
    case 0x0004E3DEu:
        /* ROM 0x04E3DE: cyclic strip init */
        wr32(m, a2 - 0x0Cu, 0x0004E3EEu);                          /* 0x04E3DE move.l #$4e3ee,-$c(a2) */
        push_long(m, r, 0x0004E3EAu);                              /* 0x04E3E6 jsr $4dad0(pc) */
        rc = helper_04DAD0(m, r);
        if (rc < 0) {
            return rc;
        }
        return helper_04E2BC(m, r);                                /* 0x04E3EA bra.w $4e2bc */
    default:
        return -1;
    }
}
