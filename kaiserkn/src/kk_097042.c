/* ROM 0x097042: write the low bytes of four 16-bit stack arguments (SP+5, +7, +9, +11) to sound DPRAM 0xC007F8..0xC007FB. */
#include "kk_auto.h"

int Kk_097042(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x00C007F8u;                                     /* 0x097046 lea.l $c007f8.l,a0 */

    r->a[7] = sp - 4u;                                             /* 0x097042 movem.l a0,-(a7) */
    wr32(m, r->a[7], r->a[0]);

    wr8(m, a0 + 0u, rd8(m, r->a[7] + 9u));                         /* 0x09704C move.b $9(a7),(a0) */
    wr8(m, a0 + 1u, rd8(m, r->a[7] + 0xBu));                       /* 0x097050 move.b $b(a7),$1(a0) */
    wr8(m, a0 + 2u, rd8(m, r->a[7] + 0xDu));                       /* 0x097056 move.b $d(a7),$2(a0) */
    wr8(m, a0 + 3u, rd8(m, r->a[7] + 0xFu));                       /* 0x09705C move.b $f(a7),$3(a0) */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x097062 movem.l (a7)+,a0 */
    r->a[7] = sp + 4u;                                             /* 0x097066 rts */
    return 0;
}
