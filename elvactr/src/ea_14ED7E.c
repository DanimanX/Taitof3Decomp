/* ROM 0x14ED7E: fade/blit tick driven by the A5-0x6105 gate word. When bit
 * (D2 & 7) of that byte is set it decrements the wait word at (A1); on expiry
 * it bumps the phase counter (A2), takes the phase bit, and fires the kernel
 * blit 0x0E0E -> 0x0D54/0x0D9C with the ROM colour-ramp pair picked from the
 * tables at 0x14EE00/0x14EE04 (when the word at (A0) is 0, wait 0x20, 5
 * sub-steps, tag D0) or 0x14EE0C/0x14EE10 (wait 4, 2 sub-steps, tag D1). */
#include "ea_auto.h"

/* 0x0D9C: interpolate C entries: read a long from each source, split it into
 * the three 0x00FF0000 bytes, and write 6 longs (byte, delta, byte, delta,
 * byte, delta) with the deltas arithmetic-shifted by the shift count. */
static void s_d9c(const f3mem_t *m, uint32_t a2, uint32_t src0, uint32_t src1,
                  uint16_t shift, uint16_t count)
{
    uint32_t d6 = (uint32_t)(shift & 63u);
    uint16_t d7 = (uint16_t)(count - 1u);
    uint32_t d0, d1, d2, d3, d4, d5, x;

    for (;;) {
        d0 = rd32(m, src0);                        /* 0xdAA move.l (a0)+,d0 */
        src0 += 4u;
        d1 = d0; d2 = d0;                          /* 0xdAC/0xdAE */
        d3 = rd32(m, src1);                        /* 0xdb0 move.l (a1)+,d3 */
        src1 += 4u;
        d4 = d3; d5 = d3;                          /* 0xdb2/0xdb4 */
        x = d0 & 0x00FF0000u;                      /* 0xdb6 andi.l #$ff0000,d0 */
        wr32(m, a2 + 0x00u, x);                    /* 0xdbc move.l d0,(a2) */
        d3 &= 0x00FF0000u;                         /* 0xdbe */
        d3 -= x;                                   /* 0xdc4 sub.l d0,d3 */
        d3 = (uint32_t)((int32_t)d3 >> d6);        /* 0xdc6 asr.l d6,d3 */
        wr32(m, a2 + 0x0Cu, d3);                   /* 0xdc8 */
        d1 &= 0x0000FF00u;                         /* 0xdcc andi.l #$ff00,d1 */
        d1 <<= 8;                                  /* 0xdd2 lsl.l #$8,d1 */
        wr32(m, a2 + 0x04u, d1);                   /* 0xdd4 */
        d4 &= 0x0000FF00u;                         /* 0xdd8 */
        d4 <<= 8;                                  /* 0xdde */
        d4 -= d1;                                  /* 0xde0 */
        d4 = (uint32_t)((int32_t)d4 >> d6);        /* 0xde2 */
        wr32(m, a2 + 0x10u, d4);                   /* 0xde4 */
        d2 &= 0x000000FFu;                         /* 0xde8 andi.l #$ff,d2 */
        d2 = (d2 << 16) | (d2 >> 16);              /* 0xdee swap d2 */
        wr32(m, a2 + 0x08u, d2);                   /* 0xdf0 */
        d5 &= 0x000000FFu;                         /* 0xdf4 */
        d5 = (d5 << 16) | (d5 >> 16);              /* 0xdfa swap d5 */
        d5 -= d2;                                  /* 0xdfc */
        d5 = (uint32_t)((int32_t)d5 >> d6);        /* 0xdfe */
        wr32(m, a2 + 0x14u, d5);                   /* 0xe00 */
        a2 += 0x18u;                               /* 0xe04 lea.l $18(a2),a2 */
        if (d7 == 0u)                              /* 0xe08 dbra d7,$daa */
            break;
        d7--;
    }
}

/* 0x0D54: claim the first free 6-byte descriptor of the 32-entry table at
 * 0x416180 (count at +0, mask 1<<shift at +2, tag at +4) and run the blit into
 * 0x410000 + 0x300*index. A0 = source A, A1 = source B, D0 = tag, D1 = shift,
 * D2 = entry count. Returns the descriptor in D0, or -1 when nothing was free
 * (or the count was zero). D1-D7/A1-A3 are restored by its own movem. */
static uint32_t s_d54(const f3mem_t *m, uint32_t src0, uint32_t src1,
                      uint16_t tag, uint16_t shift, uint16_t count)
{
    uint32_t a3 = 0x00416180u;
    uint32_t d6 = 0u;

    for (uint32_t i = 0; i < 0x20u; i++) {         /* 0xd62 moveq #$1f,d7 */
        if (rd16(m, a3) == 0u) {                   /* 0xd66 tst.w (a3) */
            wr16(m, a3 + 0x00u, count);            /* 0xd6a move.w d2,(a3) */
            if (count == 0u)                       /* 0xd6c beq.b $d8e */
                return 0xFFFFFFFFu;
            wr16(m, a3 + 0x02u, (uint16_t)(1u << (shift & 15u))); /* 0xd6e..0xd72 */
            wr16(m, a3 + 0x04u, tag);              /* 0xd76 move.w d0,$4(a3) */
            s_d9c(m, 0x00410000u + d6, src0, src1, shift, count); /* 0xd7a jsr $d9c(pc) */
            return a3;                             /* 0xd7e movea.l a3,a0 */
        }
        d6 += 0x0300u;                             /* 0xd82 addi.w #$300,d6 */
        a3 += 6u;                                  /* 0xd86 lea.l $6(a3),a3 */
    }
    return 0xFFFFFFFFu;                            /* 0xd8e/0xd90 moveq #-1 */
}

/* 0x0E0E: the (a0, a1, tag, count, shift) wrapper used by 0x14ED7E. It saves
 * D1/D2/A0/A1, runs 0x0D54 and leaves D0 = the descriptor it produced. */
static uint32_t s_e0e(const f3mem_t *m, uint32_t src0, uint32_t src1,
                      uint32_t tag, uint16_t count, uint16_t shift)
{
    return s_d54(m, src0, src1, (uint16_t)tag, shift, count);
}

int Ea_14ED7E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t phase;

    /* 0x14ED7E btst.b d2,-$6105(a5) ; 0x14ED82 beq.w $14edfe */
    if ((rd8(m, a5 - 0x6105u) & (1u << (r->d[2] & 7u))) != 0u) {
        /* 0x14ED86 subq.w #$1,(a1) ; 0x14ED88 bgt.w $14edfe */
        wr16(m, a1, (uint16_t)(rd16(m, a1) - 1u));
        if ((int16_t)rd16(m, a1) <= 0) {
            /* 0x14ED8C addq.w #$1,(a2) ; 0x14ED8E/0x14ED90 d2 = (a2)&1 */
            wr16(m, a2, (uint16_t)(rd16(m, a2) + 1u));
            phase = (uint16_t)(rd16(m, a2) & 1u);
            r->d[2] = set_word(r->d[2], phase);
            if (rd16(m, a0) == 0u) {               /* 0x14ED94 tst.w (a0) */
                /* 0x14ED9A move.w #$20,(a1) */
                wr16(m, a1, 0x0020u);
                /* 0x14ED9E move.l $14ee00(pc,d2.w),d3 ; 0x14EDA6 ...04(pc,d2.w) */
                r->d[3] = rd32(m, 0x0014EE00u + 4u * phase);
                r->d[4] = rd32(m, 0x0014EE04u + 4u * phase);
                /* 0x14EDAE..0x14EDC6 jsr $e0e.l, then lea.l $14(a7),a7 */
                r->d[0] = s_e0e(m, r->d[3], r->d[4], r->d[0], 0x10u, 5u);
            } else {
                /* 0x14EDCE move.w #$4,(a1) */
                wr16(m, a1, 0x0004u);
                /* 0x14EDD2 move.l $14ee0c(pc,d2.w),d3 ; 0x14EDDA ...10(pc,d2.w) */
                r->d[3] = rd32(m, 0x0014EE0Cu + 4u * phase);
                r->d[4] = rd32(m, 0x0014EE10u + 4u * phase);
                /* 0x14EDE2..0x14EDFA jsr $e0e.l, then lea.l $14(a7),a7 */
                r->d[0] = s_e0e(m, r->d[3], r->d[4], r->d[1], 0x10u, 2u);
            }
        }
    }
    r->a[7] += 4u;                                 /* 0x14EDFE rts */
    return 0;
}
