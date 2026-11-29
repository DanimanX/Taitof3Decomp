/* ROM 0x0069BA: clear a rectangle of zero words with a fixed 0x80-byte row
 * pitch.  arg0 = 8(A6) points at a {rows, cols} word pair, arg1 = 0xC(A6) is
 * the word destination.  For each of `rows` rows it stores `cols` zero words
 * at (A1)+ and then advances A1 by 0x80 - 2*cols, so consecutive rows start
 * exactly 0x80 bytes apart (the skip is negative, and adda.w sign-extends it,
 * when cols > 0x40).
 *
 *   0069BA  link.w  A6,#0 ; movem.l {D1-D5 D7 A0 A1},-(SP)     (mask 7DC0)
 *   0069C2  A0 = 8(A6) ; A1 = 0xC(A6) ; D3 = 0                 (moveq)
 *   0069CC  D2.w = (A0)+  rows ; D7.w = (A0)+  cols
 *   0069D0  D5.w = 0x80 - 2*cols
 *   0069DA  bra 0x69E8                     row dbra runs before the first row
 *   0069DC  D1.w = cols ; bra 0x69E2
 *   0069E0  (A1)+ = D3.w (0)               post-increment by 2
 *   0069E2  dbra D1,0x69E0                 cols words per row
 *   0069E6  adda.w D5,A1                   sign-extended row gap
 *   0069E8  dbra D2,0x69DC                 rows rows
 *   0069EC  movem.l (SP)+ (mask 03BE) ; unlk A6 ; rts
 *
 * No jsr/bsr and no TRAP in the routine, so it never yields: it is a single
 * segment, entry -> rts.  Both loops are top-tested dbra, so a counter of N
 * loops N times and 0 loops not at all (0xFFFF loops 65535 times, as dbra
 * skips the -1 exit value).  Every register the routine touches is saved and
 * restored by the movem, so the observable effect is the destination words
 * plus the popped return PC. */
#include "ea_auto.h"

int Ea_0069BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];                 /* entry SP: [SP0] = return PC */
    uint32_t a6 = sp0 - 4u;
    uint32_t a0, a1;
    uint16_t d1, d2, d7, skip;

    /* 0x0069BA link.w a6,#0 : save the caller's A6, A6 = entry SP - 4 */
    r->a[7] = a6;
    wr32(m, a6 + 0u, r->a[6]);

    /* 0x0069BE movem.l d1-d5/d7/a0-a1,-(a7) : 8 longwords = 32 bytes, the
     * lowest-numbered register at the lowest address. */
    r->a[7] = a6 - 32u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->d[5]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[1]);

    /* 0x0069C2 movea.l 8(a6),a0 ; 0x0069C6 movea.l 0xc(a6),a1
     * 0x0069CA moveq #0,d3 : the word written into every slot */
    a0 = rd32(m, a6 + 8u);
    a1 = rd32(m, a6 + 12u);

    /* 0x0069CC / 0x0069CE : post-increment word loads; .w leaves the high
     * halves of D2/D7 alone (the movem restores them whole on the way out) */
    d2 = rd16(m, a0);                       /* rows */
    a0 += 2u;
    d7 = rd16(m, a0);                       /* cols */
    a0 += 2u;

    /* 0x0069D0 move.w d7,d5 ; 0x0069D2 add.w d5,d5 ;
     * 0x0069D4 neg.w d5     ; 0x0069D6 addi.w #$80,d5 */
    skip = (uint16_t)(d7 + d7);
    skip = (uint16_t)(0u - skip);
    skip = (uint16_t)(skip + 0x0080u);

    /* 0x0069DA bra 0x69E8 : the row dbra is tested before the first row */
    for (;;) {
        d2 = (uint16_t)(d2 - 1u);           /* 0x0069E8 dbra d2,0x69DC */
        if (d2 == 0xFFFFu) break;
        d1 = d7;                            /* 0x0069DC move.w d7,d1 */
        for (;;) {
            d1 = (uint16_t)(d1 - 1u);       /* 0x0069E2 dbra d1,0x69E0 */
            if (d1 == 0xFFFFu) break;
            wr16(m, a1, 0u);                /* 0x0069E0 move.w d3,(a1)+ */
            a1 += 2u;
        }
        a1 += (uint32_t)(int32_t)(int16_t)skip; /* 0x0069E6 adda.w d5,a1 */
    }

    /* 0x0069EC movem.l (a7)+,d1-d5/d7/a0-a1 : same 32 bytes, same order */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[4] = rd32(m, r->a[7] + 12u);
    r->d[5] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);

    /* 0x0069F0 unlk a6 : A6 = (SP), SP = A6 + 4 */
    r->a[6] = rd32(m, a6 + 0u);
    r->a[7] = a6 + 4u;

    /* 0x0069F2 rts : pop the return address (the segment's exit PC) */
    r->pc = rd32(m, sp0);
    r->a[7] = sp0 + 4u;
    return 0;
}
