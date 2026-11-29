/* ROM 0x001768: per-task "slot status" handler (a TRAP-style exception that
 * ends in rte). It rewrites one 4-byte entry of the 32-slot table at
 * A5-0x7CFC-4, keeping the entry's bit 13 and replacing its low byte with the
 * running slot index from A5-0x7D0E; it then stores a long from the caller's
 * frame into the same slot's +0x3C field:
 *
 *   001768  ori.w #$700,sr ; movem.l {D0 D1 D2 A4},-(A7)
 *   001770  D0 = long $18(A7)          (the argument above the frame)
 *   001774  D0.w &= 0x1F ; D0.w <<= 2  (slot table index * 4)
 *   00177A  A4 = A5-0x7CFC
 *   00177E  D1 = long -4(A4,D0.w)      (the slot entry)
 *   001782  clr.w D1 ; swap D1
 *   001786  D1.w &= 0x2000             (keep the entry's flag bit)
 *   00178A  D2.w = word A5-0x7D0E      (the running slot index)
 *   00178E  move.b D2,D1               (its low byte into the entry)
 *   001790  swap D1
 *   001792  long D1 -> -4(A4,D0.w)
 *   001796  long $1C(A7) -> $3C(A4,D0.w)
 *   00179C  movem.l (A7)+ {D0 D1 D2 A4} ; rte
 *
 * Captured as a real exception (F3_INJECT_EXC, vector 0x2B) so the arguments
 * sit right above the format-0 frame: $18(A7) and $1C(A7) are the two longs
 * F3_INJECT_STACK pushes. Only D0-D2/A4 and A7 are touched. */
#include "ea_auto.h"

int Ea_001768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, a4, ea;

    r->a[7] = sp - 16u;                          /* 0x00176C movem.l (4 longs) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[4]);

    d0 = rd32(m, r->a[7] + 0x18u);               /* 0x001770 move.l $18(a7),d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x001Fu)); /* 0x001774 andi.w #$1f,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 2)); /* 0x001778 asl.w #2,d0 */
    r->d[0] = d0;

    a4 = a5 - 0x7CFCu;                           /* 0x00177A lea -$7cfc(a5),a4 */
    r->a[4] = a4;
    ea = a4 - 4u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

    d1 = rd32(m, ea);                            /* 0x00177E move.l -4(a4,d0.w),d1 */
    d1 = set_word(d1, 0u);                       /* 0x001782 clr.w d1 */
    d1 = (d1 << 16) | (d1 >> 16);                /* 0x001784 swap d1 */
    d1 = set_word(d1, (uint16_t)(d1 & 0x2000u)); /* 0x001786 andi.w #$2000,d1 */

    d2 = set_word(r->d[2], rd16(m, a5 - 0x7D0Eu)); /* 0x00178A move.w -$7d0e(a5),d2 */
    r->d[2] = d2;
    d1 = (d1 & 0xFFFFFF00u) | (d2 & 0x000000FFu);  /* 0x00178E move.b d2,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                /* 0x001790 swap d1 */
    r->d[1] = d1;
    wr32(m, ea, d1);                             /* 0x001792 move.l d1,-4(a4,d0.w) */

    wr32(m, a4 + 0x3Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0,
         rd32(m, r->a[7] + 0x1Cu));              /* 0x001796 move.l $1c(a7),$3c(a4,d0.w) */

    r->d[0] = rd32(m, r->a[7] + 0u);             /* 0x00179C movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[4] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 8u;                           /* 0x0017A0 rte pops SR+PC */
    return 0;
}
