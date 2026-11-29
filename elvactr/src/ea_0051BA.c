/* ROM 0x0051BA: 0x0051BA is the pass-counter label of queue 0 (the 0x1D1C /
 * 0x1CFE / capacity 0x30 queue) of the sprite-list flush at 0x005190, so
 * entering it means entering that queue's record loop with the pass counter as
 * the top word of the stack:
 *
 *   0051BA  subq.w #1,(a7)          pass counter (word at A7)
 *   0051BC  bpl.b  $51aa            another pass: encode one more record
 *   0051BE  addq.w #$2,a7           drop the counter
 *   0051C0  d7 = 0x20 - w[A5+0x1CFC]        queue 1 (0x1D18) capacity check
 *   0051C8  beq.b  $51e8            empty -> go on with queue 2
 *   0051CA  d7 -= 1 ; a4 = long[A5+0x1D18] ; push d7
 *   0051D2  pea.l $51e2(pc)         loop return address of queue 1
 *   0051D6  a0 = (a4)+ ; d7 = (a0)+ ; beq $52e2 ; bra $531a
 *
 * The 0x51AA body (queue 0's loop head, which the bpl jumps back into) and the
 * 0x52E2 plain-sprite encoder are shared with 0x005190, whose C is already in
 * ea_auto.h; they are inlined here.  A record whose first long is non-zero goes
 * to the 0x531A block encoders: not translated (return -1), and the captures
 * only ever feed zero-count records.
 *
 * From queue 1 the chain continues into 0x0051E2, then queues 2..7
 * (0x00520A/0x005232/0x00525A/0x005282/0x0052AA/0x0052D2) and the 0x52D8
 * epilogue: long[A5+0x1CE2] = a6, movem.l (a7)+,d0-d7/a0-a4/a6, rts.  All of
 * that is reproduced below so the capture (exit at the 0x0052E0 rts) matches
 * from this entry to the real end of the flush. */
#include "ea_auto.h"

/* 0x0052E2: one plain record - A0 points at the count long, the record stream
 * follows the pointer in A4.  Writes five words, A6 += 0x10. */
static void enc_small(const f3mem_t *m, uint32_t *a6, uint32_t *a4, uint32_t a0,
                      uint32_t *d0, uint32_t *d1)
{
    *d1 = rd32(m, a0);                               /* 0x0052E2 move.l (a0),d1 */
    wr16(m, *a6, (uint16_t)*d1); *a6 += 2u;          /* 0x0052E4 */
    *d0 = rd32(m, *a4); *a4 += 4u;                   /* 0x0052E6 */
    *d0 = (*d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)*d0 << 8u); /* 0x0052E8 lsl.w #8 */
    *d0 >>= 8;                                       /* 0x0052EA lsr.l #8 */
    wr16(m, *a6, (uint16_t)*d0); *a6 += 2u;          /* 0x0052EC */
    *d0 = (*d0 & 0xFFFF0000u) | rd16(m, *a4); *a4 += 2u;  /* 0x0052EE */
    *d0 = (*d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)*d0 & 0x0FFFu);
    wr16(m, *a6, (uint16_t)*d0); *a6 += 2u;          /* 0x0052F4 */
    *d0 = (*d0 & 0xFFFF0000u) | rd16(m, *a4); *a4 += 2u;  /* 0x0052F6 */
    *d0 = (*d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)*d0 & 0x0FFFu);
    wr16(m, *a6, (uint16_t)*d0); *a6 += 2u;          /* 0x0052FC */
    *d0 = (*d0 & 0xFFFF0000u) | rd16(m, *a4); *a4 += 2u;  /* 0x0052FE */
    *d0 = (*d0 >> 8) | (*d0 << 24);                  /* 0x005300 ror.l #8 */
    *d0 = (*d0 & 0xFFFF0000u) | rd16(m, *a4); *a4 += 2u;  /* 0x005302 */
    *d0 = (*d0 >> 1) | (*d0 << 31);                  /* 0x005304 ror.l #1 */
    *d0 = (*d0 & 0xFFFF0000u) | rd16(m, *a4); *a4 += 2u;  /* 0x005306 */
    *d0 = (*d0 << 1) | (*d0 >> 31);                  /* 0x005308 rol.l #1 */
    *d0 = (*d0 << 8) | (*d0 >> 24);                  /* 0x00530A rol.l #8 */
    *d0 = (*d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)*d0 & 0x03FFu); /* 0x00530C */
    *d1 = (*d1 << 16) | (*d1 >> 16);                 /* 0x005310 swap d1 */
    *d0 = (*d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)*d0 ^ (uint16_t)*d1);
    wr16(m, *a6, (uint16_t)*d0); *a6 += 2u;          /* 0x005314 */
    *a6 += 6u;                                       /* 0x005316 addq.w #6,a6 */
}

/* 0x0051AA-style dispatch: pea the loop return address, then walk one record
 * (0x51AE..0x51B6).  The caller's rts is folded in (SP += 4). */
static int one_record(const f3mem_t *m, uint32_t pea, uint32_t *sp, uint32_t *a4,
                      uint32_t *a6, uint32_t *d0, uint32_t *d1, uint32_t *d7,
                      uint32_t *a0)
{
    *sp -= 4u;
    wr32(m, *sp, pea);                               /* pea.l <loop label> */
    *a0 = rd32(m, *a4); *a4 += 4u;                    /* movea.l (a4)+,a0 */
    *d7 = rd32(m, *a0); *a0 += 4u;                    /* move.l (a0)+,d7 */
    if (*d7 != 0u)
        return -1;                                   /* 0x531A: not translated */
    enc_small(m, a6, a4, *a0, d0, d1);               /* 0x52E2 */
    *sp += 4u;                                       /* 0x5318 rts */
    return 0;
}

/* One queue of the chain: d7 = capacity - used (non-zero), push it, encode
 * `remaining` records, then drop the counter (the next label's addq.w #2,a7). */
static int run_queue(const f3mem_t *m, uint32_t a5, uint32_t pea, uint16_t lim,
                     uint16_t cnt_off, uint16_t ptr_off, uint32_t *sp, uint32_t *a4,
                     uint32_t *a6, uint32_t *d0, uint32_t *d1, uint32_t *d7,
                     uint32_t *a0)
{
    uint16_t cnt;

    *d7 = (uint16_t)(lim - rd16(m, a5 + cnt_off));
    if (*d7 == 0u)
        return 0;                                    /* beq: queue empty */
    *d7 = (uint16_t)(*d7 - 1u);                      /* subq.w #1,d7 */
    *a4 = rd32(m, a5 + ptr_off);                     /* movea.l <list>,a4 */
    *sp -= 2u;
    wr16(m, *sp, (uint16_t)*d7);                     /* move.w d7,-(a7) */
    if (one_record(m, pea, sp, a4, a6, d0, d1, d7, a0) < 0)
        return -1;
    for (;;) {                                       /* subq.w #1,(a7) ; bpl */
        cnt = (uint16_t)(rd16(m, *sp) - 1u);
        wr16(m, *sp, cnt);
        if ((int16_t)cnt < 0)
            break;
        if (one_record(m, pea, sp, a4, a6, d0, d1, d7, a0) < 0)
            return -1;
    }
    *sp += 2u;                                       /* addq.w #$2,a7 */
    return 0;
}

int Ea_0051BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d7 = r->d[7];
    uint32_t a0 = r->a[0];
    uint16_t cnt;

    /* 0x0051BA subq.w #1,(a7) ; 0x0051BC bpl.b $51aa */
    cnt = (uint16_t)(rd16(m, sp) - 1u);
    wr16(m, sp, cnt);
    while ((int16_t)cnt >= 0) {
        if (one_record(m, 0x0051BAu, &sp, &a4, &a6, &d0, &d1, &d7, &a0) < 0)
            goto wide;
        cnt = (uint16_t)(rd16(m, sp) - 1u);
        wr16(m, sp, cnt);
    }
    /* 0x0051BE addq.w #$2,a7 */
    sp += 2u;

    /* 0x0051C0..0x0051D2: queue 1 (0x1D18, capacity 0x20, loop label 0x51E2) */
    if (run_queue(m, a5, 0x0051E2u, 0x20u, 0x1CFCu, 0x1D18u, &sp, &a4, &a6,
                  &d0, &d1, &d7, &a0) < 0)
        goto wide;
    /* 0x0051E8: queue 2 (0x1D14, 0x20, 0x1CFA, label 0x520A) */
    if (run_queue(m, a5, 0x00520Au, 0x20u, 0x1CFAu, 0x1D14u, &sp, &a4, &a6,
                  &d0, &d1, &d7, &a0) < 0)
        goto wide;
    /* 0x005210: queue 3 (0x1D10, 0x20, 0x1CF8, label 0x5232) */
    if (run_queue(m, a5, 0x005232u, 0x20u, 0x1CF8u, 0x1D10u, &sp, &a4, &a6,
                  &d0, &d1, &d7, &a0) < 0)
        goto wide;
    /* 0x005238: queue 4 (0x1D0C, 0x40, 0x1CF6, label 0x525A) */
    if (run_queue(m, a5, 0x00525Au, 0x40u, 0x1CF6u, 0x1D0Cu, &sp, &a4, &a6,
                  &d0, &d1, &d7, &a0) < 0)
        goto wide;
    /* 0x005260: queue 5 (0x1D08, 0x40, 0x1CF4, label 0x5282) */
    if (run_queue(m, a5, 0x005282u, 0x40u, 0x1CF4u, 0x1D08u, &sp, &a4, &a6,
                  &d0, &d1, &d7, &a0) < 0)
        goto wide;
    /* 0x005288: queue 6 (0x1D04, 0x20, 0x1CF2, label 0x52AA) */
    if (run_queue(m, a5, 0x0052AAu, 0x20u, 0x1CF2u, 0x1D04u, &sp, &a4, &a6,
                  &d0, &d1, &d7, &a0) < 0)
        goto wide;
    /* 0x0052B0: queue 7 (0x1D00, 0x20, 0x1CF0, label 0x52D2) */
    if (run_queue(m, a5, 0x0052D2u, 0x20u, 0x1CF0u, 0x1D00u, &sp, &a4, &a6,
                  &d0, &d1, &d7, &a0) < 0)
        goto wide;

    /* 0x0052D8 move.l a6,$1ce2(a5) ; 0x0052DC movem.l (a7)+,d0-d7/a0-a4/a6 */
    wr32(m, a5 + 0x1CE2u, a6);
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[6] = rd32(m, sp + 52u);
    r->a[7] = sp + 56u;                              /* 0x0052E0 rts */
    return 0;

wide:
    r->d[0] = d0; r->d[1] = d1; r->d[7] = d7;
    r->a[0] = a0; r->a[4] = a4; r->a[6] = a6; r->a[7] = sp;
    return -1;                                       /* 0x00531A: not translated */
}
