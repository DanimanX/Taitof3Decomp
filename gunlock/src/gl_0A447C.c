/* ROM 0x0A447C: compare the larger of the two 32-bit counters at 0x4022F2 /
 * 0x4022F6 against the threshold at 0x40F02C+4; D0 = -1 when it is below the
 * threshold, 0 otherwise. A0 is saved and restored. */
#include "gl_auto.h"

int Gl_0A447C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t a0;

    push_long(m, r, r->a[0]);                          /* 0x0A447C movem.l a0,-(a7) */

    d0 = rd32(m, 0x004022F2u);                         /* 0x0A4480 move.l $4022f2.l,d0 */
    if (d0 < rd32(m, 0x004022F6u)) {                   /* 0x0A4486 cmp.l $4022f6.l,d0 */
        d0 = rd32(m, 0x004022F6u);                     /* 0x0A4490 move.l $4022f6.l,d0 */
    }
    a0 = 0x0040F02Cu;                                  /* 0x0A4496 lea.l $40f02c.l,a0 */
    r->a[0] = a0;
    if (d0 < rd32(m, a0 + 4u)) {                       /* 0x0A449C cmp.l $4(a0),d0 */
        d0 = 0xFFFFFFFFu;                              /* 0x0A44A4 moveq #$ff,d0 */
    } else {
        d0 = 0u;                                       /* 0x0A44AA moveq #$0,d0 */
    }
    r->d[0] = d0;

    r->a[0] = rd32(m, r->a[7]);                        /* 0x0A44AC movem.l (a7)+,a0 */
    r->a[7] = sp + 4u;                                 /* 0x0A44B0 rts */
    return 0;
}
