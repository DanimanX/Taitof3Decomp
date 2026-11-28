/* ROM 0x003E1E: clear the 0x800-word staging block at 0x401F90 and reset the
 * counters/flags at A5-0x60D6..A5-0x60B4 (0x401F2A..0x401F4C). */
#include "ea_auto.h"

int Ea_003E1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x401F90u;   /* 0x003E2A lea.l $401f90.l,a0 */
    uint32_t i;

    wr16(m, a5 - 0x60D6u, 0u);                     /* 0x003E1E clr.w */
    wr16(m, a5 - 0x60D4u, 0u);                     /* 0x003E22 clr.w */
    wr32(m, a5 - 0x60D2u, 0u);                     /* 0x003E26 clr.l */

    /* 0x003E30 move.w #$7ff,d0 ; 0x003E34 moveq #0,d1 ;
     * 0x003E36 move.w d1,(a0)+ ; 0x003E38 dbra d0,$3e36
     * dbra runs 0x800 times (0x7FF down to -1) and leaves D0.W = 0xFFFF. */
    for (i = 0; i < 0x800u; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[1] = 0u;                                  /* moveq #0,d1 */

    wr32(m, a5 - 0x60BEu, 0u);                     /* 0x003E3C */
    wr32(m, a5 - 0x60BAu, 0u);                     /* 0x003E44 */
    wr16(m, a5 - 0x60B6u, 0u);                     /* 0x003E4C */
    wr16(m, a5 - 0x60B4u, 0u);                     /* 0x003E52 */
    wr16(m, a5 - 0x60CEu, 0u);                     /* 0x003E58 */
    wr16(m, a5 - 0x60CCu, 0u);                     /* 0x003E5E */
    wr16(m, a5 - 0x60CAu, 0u);                     /* 0x003E64 */
    wr16(m, a5 - 0x60C8u, 0u);                     /* 0x003E6A */

    r->a[0] = a0;                                  /* post-increment leaves it past the block */
    r->a[7] = r->a[7] + 4u;                        /* 0x003E70 rts */
    return 0;
}
