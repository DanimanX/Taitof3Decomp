/* ROM 0x062902: advance the cutscene callbacks and clear the two sprite offsets. */
#include "kk_auto.h"

static int advance(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000627C4u); /* 0x0627C2 jsr (a2) */
    switch (r->a[2]) {
    case 0x000627CCu:
        if (Kk_0627CC(m, r) < 0) return -1;
        break;
    case 0x000627FCu:
        if (Kk_0627FC(m, r) < 0) return -1;
        break;
    default: return -1;
    }
    push_long(m, r, 0x000627CAu); /* 0x0627C4 */
    if (Kk_062800(m, r) < 0) return -1;
    r->a[7] += 4u; /* 0x0627CA */
    return 0;
}

int Kk_062902(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00062906u); /* 0x062902 */
    if (advance(m, r) < 0) return -1;
    wr32(m, r->a[5] + 0x6782u, 0u); /* 0x062906 */
    wr32(m, r->a[5] + 0x677Eu, 0u); /* 0x06290E */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; /* 0x062916 */
    return 0;
}
