/* ROM 0x0E93FC: allocate from the heap at 0x410000. Take the first gap
 * large enough for the requested bytes and header, or append at the end.
 * The Line-A frame holds the request at A6+0xC and the result at A6-8. */
#include "bb_auto.h"

int Bb_0E93FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], frame = r->a[6];
    uint32_t previous = 0x00410000u;          /* 0x0E9400 lea */
    uint32_t size, next, block;

    wr32(m, sp - 12u, r->d[1]);              /* 0x0E93FC movem.l */
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, r->a[2]);

    for (;;) {
        size = rd32(m, previous + 4u);       /* 0x0E9406 */
        next = rd32(m, previous + 8u);       /* 0x0E940A */
        if (next == 0u) {                    /* 0x0E940E */
            r->d[0] = size + rd32(m, frame + 12u); /* 0x0E946A-0x0E946E */
            if ((int32_t)(previous + r->d[0] + 16u) >= 0x00414000) { /* 0x0E9472-0x0E947E */
                wr32(m, frame - 8u, UINT32_MAX); /* 0x0E94C0 */
                goto restore;
            }
            break;
        }
        if ((int32_t)(next - (previous + size) - 16u) >=
            (int32_t)rd32(m, frame + 12u))   /* 0x0E9410-0x0E9420 */
            break;
        previous = next;                    /* 0x0E9464-0x0E9468 */
    }

    block = previous + size;                /* 0x0E9422-0x0E9426 / 0x0E9482-0x0E9486 */
    wr32(m, previous + 8u, block);          /* 0x0E942E / 0x0E948A */
    if (next != 0u)
        wr32(m, next, block);               /* 0x0E9432 */
    wr32(m, block, previous);               /* 0x0E9434 / 0x0E948E */
    if (next != 0u)
        wr32(m, block + 8u, next);           /* 0x0E9436 */
    r->d[0] = (rd32(m, frame + 12u) & 0x00FFFFF0u) + 0x20u; /* 0x0E943A-0x0E944A / 0x0E9490-0x0E94A0 */
    wr32(m, block + 4u, r->d[0]);            /* 0x0E9450 / 0x0E94A6 */
    if (next == 0u)
        wr32(m, block + 8u, 0u);              /* 0x0E94AA */
    wr16(m, block + 12u, rd16(m, r->a[5] - 0x7EDEu)); /* 0x0E9454 / 0x0E94AE */
    wr32(m, frame - 8u, block + 16u);        /* 0x0E945A-0x0E9462 / 0x0E94B4-0x0E94BC */

restore:
    r->a[0] = previous;
    r->d[1] = rd32(m, sp - 12u);             /* 0x0E94C8 / 0x0E94CE movem.l */
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                      /* 0x0E94CC / 0x0E94D2 rts */
    return 0;
}
