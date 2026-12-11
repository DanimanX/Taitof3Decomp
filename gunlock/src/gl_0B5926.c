/* ROM 0x0B5926: write 4 stack-argument bytes (at SP+5,+7,+9,+11) into sound DPRAM 0xC007F8..0xC007FB. */
#include "gl_auto.h"

int Gl_0B5926(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;

    push_movem(m, r, 0x0100u);                          /* 0x0B5926 movem.l a0, -(a7) */
    a0 = 0x00C007F8u;                                   /* 0x0B592A lea.l $c007f8.l, a0 */
    wr8(m, a0 + 0u, rd8(m, r->a[7] + 0x09u));           /* 0x0B5930 move.b $9(a7), (a0) */
    wr8(m, a0 + 1u, rd8(m, r->a[7] + 0x0Bu));           /* 0x0B5934 move.b $b(a7), $1(a0) */
    wr8(m, a0 + 2u, rd8(m, r->a[7] + 0x0Du));           /* 0x0B593A move.b $d(a7), $2(a0) */
    wr8(m, a0 + 3u, rd8(m, r->a[7] + 0x0Fu));           /* 0x0B5940 move.b $f(a7), $3(a0) */
    r->a[0] = rd32(m, r->a[7]);                         /* 0x0B5946 movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                                  /* 0x0B594A rts */
    return 0;
}
