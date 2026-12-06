/* ROM 0x00C28C: entry of this Ghidra function is 12 bytes of data
 * (0x00400FC8 00200006 00000000, the record template passed to 0x017578 as
 * "$c28c(pc)" from 0x00C1F0); the code proper starts at 0x00C298: it spreads
 * six 0x20-byte records (A0, A0+0x20 ... A0+0xA0) sideways, giving each the
 * base X D2 plus a per-record offset from the 16-word table at 0x00C3DC
 * indexed by the 4-bit counter (A5-0x8000){26:4}, which advances by 3 per
 * record; the X is written to record +0xA and its sprite copy +0xCA. Records
 * whose +0x1F byte is set are skipped (their X is still D2).
 *
 * Capture note: the routine can only be entered at 0x00C298 (the 0x00C28C
 * bytes are never executed), so the capture in work/ram/fn_00C28C was made
 * with F3_ENTRY/F3_INJECT=00C298 and injected A0/D2/D3; the register and RAM
 * state at 0x00C298 is the same state 0x00C28C would have had.
 * Fix: the dbra counter D5 is inside the movem.l d3-d6/a0 save, so the epilogue
 * must restore D5 (it was left at 0xFFFF); the movem pop is the entry value. */
#include "bb_auto.h"

int Bb_00C28C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t sv_d3 = r->d[3], sv_d4 = r->d[4], sv_d5 = r->d[5], sv_d6 = r->d[6];
    uint32_t d3 = sv_d3, d4, d6 = sv_d6;
    int i;

    /* 0x00C28C-0x00C296: data word 0x0040, 0x0FC8, 0x0020, 0x0006, 0x0000,
     * 0x0000 (not executed) */

    r->a[7] = sp - 20u;                        /* 0x00C298 movem.l d3-d6/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d3);
    wr32(m, r->a[7] + 4u, sv_d4);
    wr32(m, r->a[7] + 8u, sv_d5);
    wr32(m, r->a[7] + 12u, sv_d6);
    wr32(m, r->a[7] + 16u, a0);

    /* 0x00C29C moveq #$5,d5 is the dbra counter (6 iterations) */
    /* 0x00C29E bfextu -$8000(a5){26:4},d4 */
    d4 = (uint32_t)((rd32(m, a5 - 0x8000u) >> 2) & 0x000Fu); /* bits 5..2 of the long */

    for (i = 0; i < 6; i++) {                  /* 0x00C2A4 .. 0x00C2C8 dbra */
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(r->d[2] & 0xFFFFu); /* 0x00C2A4 move.w d2,d6 */
        if (rd8(m, a0 + 0x1Fu) == 0u) {        /* 0x00C2A6 tst.b $1f(a0) ; 0x00C2AA bne */
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d4 & 0xFu); /* 0x00C2AC-0x00C2AE */
            d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0000C3DCu + (uint32_t)(uint16_t)d3 * 2u); /* 0x00C2B2 */
            d6 = (d6 & 0xFFFF0000u) | (uint16_t)((d6 & 0xFFFFu) + (d3 & 0xFFFFu)); /* 0x00C2B8 add.w d3,d6 */
        }
        wr16(m, a0 + 0x00Au, (uint16_t)d6);    /* 0x00C2BA */
        wr16(m, a0 + 0x0CAu, (uint16_t)d6);    /* 0x00C2BE */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + 3u); /* 0x00C2C2 addq.w #3,d4 */
        a0 += 0x20u;                           /* 0x00C2C4 lea $20(a0),a0 */
    }
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d3;
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)d6;

    r->d[3] = sv_d3;                           /* 0x00C2CC movem.l (a7)+,d3-d6/a0 */
    r->d[4] = sv_d4;
    r->d[5] = sv_d5;
    r->d[6] = sv_d6;
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp;
    r->a[7] += 4u;                             /* 0x00C2D0 rts */
    return 0;
}
