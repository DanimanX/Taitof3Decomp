/* ROM 0x063362: write 4 byte arguments from stack words SP+4..SP+10 into sound DPRAM 0xC007F8..0xC007FB. */
#include "pb_auto.h"

int Pb_063362(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t a0 = 0x00C007F8u;

    r->a[7] = save_sp;                              /* 0x063362 movem.l a0,-(a7) */
    wr32(m, save_sp, r->a[0]);

    /* 0x063366 lea.l $c007f8.l,a0 */
    wr8(m, a0 + 0u, rd8(m, save_sp + 9u));          /* 0x06336C move.b $9(a7),(a0) */
    wr8(m, a0 + 1u, rd8(m, save_sp + 11u));         /* 0x063370 move.b $b(a7),$1(a0) */
    wr8(m, a0 + 2u, rd8(m, save_sp + 13u));         /* 0x063376 move.b $d(a7),$2(a0) */
    wr8(m, a0 + 3u, rd8(m, save_sp + 15u));         /* 0x06337C move.b $f(a7),$3(a0) */

    r->a[0] = rd32(m, save_sp);                     /* 0x063382 movem.l (a7)+,a0 */
    r->a[7] = sp + 4u;                              /* 0x063386 rts */
    return 0;
}
