/* ROM 0x022000: Injected entry inside TST displacement, allocate task and update scroll. */
#include "gl_auto.h"

int Gl_022000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t dst = r->a[0] + 0x2F3Cu;
    wr16(m, dst, rd16(m, dst) | 0x6B16u); /* 0x022000 */
    r->d[2] |= 0x66u; /* 0x022006 */
    push_word(m, r, 1u); /* 0x02200A */
    push_long(m, r, 0x22014u); /* 0x02200E */
    if (Gl_0016AA(m, r) < 0) return -1;
    r->a[7] += 6u; /* 0x022014 includes caller-supplied long */
    uint32_t a4 = r->a[4], a5 = r->a[5];
    wr8(m, a4 + 0x68u, 0xFFu); /* 0x022016 */
    wr32(m, a4 + 0x44u, 0x70000u); /* 0x02201A */
    wr32(m, a4 + 0x64u, 0); /* 0x022022 */
    r->d[0] = 0; /* 0x022026 */
    wr16(m, a5 + 0x42u, rd16(m, a5 - 0x46E2u)); /* 0x022028 */
    wr32(m, a4 + 0x60u, 0); /* 0x02202E */
    /* 0x022032, 0x022034 shift and subtract zero */
    r->a[2] = a5 - 0x7F1Cu; /* 0x022038 */
    return Gl_02190E(m, r); /* 0x02203C */
}
