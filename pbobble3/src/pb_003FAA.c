/* ROM 0x003FAA: write the low bytes of 4 word stack arguments to sound DPRAM 0xC007F8..0xC007FB. */
#include "pb_auto.h"

int Pb_003FAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t a0 = 0x00C007F8u;

    r->a[7] = save_sp;                                   /* 0x003FAA movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    /* 0x003FAE lea.l $c007f8.l, a0 */
    wr8(m, a0 + 0u, rd8(m, save_sp + 9u));               /* 0x003FB4 move.b $9(a7), (a0) */
    wr8(m, a0 + 1u, rd8(m, save_sp + 11u));              /* 0x003FB8 move.b $b(a7), $1(a0) */
    wr8(m, a0 + 2u, rd8(m, save_sp + 13u));              /* 0x003FBE move.b $d(a7), $2(a0) */
    wr8(m, a0 + 3u, rd8(m, save_sp + 15u));              /* 0x003FC4 move.b $f(a7), $3(a0) */

    r->a[0] = rd32(m, save_sp);                          /* 0x003FCA movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                                   /* 0x003FCE rts */
    return 0;
}
