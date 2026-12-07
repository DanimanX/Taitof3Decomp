/* ROM 0x028C7C: save camera/scroll state (A5-0x2968..A5-0x2950) to A5-0x2948..A5-0x2932 */
#include "gl_auto.h"

int Gl_028C7C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x028C7C move.l -$2968(a5),-$2948(a5) */
    wr32(m, r->a[5] - 0x2948u, rd32(m, r->a[5] - 0x2968u));
    /* 0x028C82 move.l -$2964(a5),-$2944(a5) */
    wr32(m, r->a[5] - 0x2944u, rd32(m, r->a[5] - 0x2964u));
    /* 0x028C88 move.l -$2960(a5),-$2940(a5) */
    wr32(m, r->a[5] - 0x2940u, rd32(m, r->a[5] - 0x2960u));
    /* 0x028C8E move.w -$295c(a5),-$293c(a5) */
    wr16(m, r->a[5] - 0x293Cu, rd16(m, r->a[5] - 0x295Cu));
    /* 0x028C94 move.l -$2958(a5),-$293a(a5) */
    wr32(m, r->a[5] - 0x293Au, rd32(m, r->a[5] - 0x2958u));
    /* 0x028C9A move.l -$2954(a5),-$2936(a5) */
    wr32(m, r->a[5] - 0x2936u, rd32(m, r->a[5] - 0x2954u));
    /* 0x028CA0 move.l -$2950(a5),-$2932(a5) */
    wr32(m, r->a[5] - 0x2932u, rd32(m, r->a[5] - 0x2950u));
    /* 0x028CA6 rts */
    r->a[7] += 4u;
    return 0;
}
