/* ROM 0x0E94D4: unlink the allocated block whose payload pointer is at A6+0xC. */
#include "bb_auto.h"

int Bb_0E94D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], previous;

    wr32(m, sp - 8u, r->a[1]);                    /* 0x0E94D4 movem.l */
    wr32(m, sp - 4u, r->a[2]);
    r->a[0] = rd32(m, r->a[6] + 12u) - 16u;      /* 0x0E94D8-0x0E94DC */
    previous = rd32(m, r->a[0]);                   /* 0x0E94E0 */
    r->d[0] = rd32(m, r->a[0] + 8u);              /* 0x0E94E2 */
    if (r->d[0] != 0u) {                           /* 0x0E94E6 */
        wr32(m, previous + 8u, r->d[0]);           /* 0x0E94E8-0x0E94EA */
        wr32(m, r->d[0], previous);               /* 0x0E94EE */
    } else {
        wr32(m, previous + 8u, 0u);                /* 0x0E94F6-0x0E94FA */
    }
    r->a[1] = rd32(m, sp - 8u);                   /* 0x0E94F0 movem.l */
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                            /* 0x0E94F4 rts */
    return 0;
}
