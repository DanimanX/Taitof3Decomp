/* ROM 0x013B38: thunk to the walk state at 0x005690 (speed $44(a2)); leaves through jmp ($78(A2)). */
#include "kk_auto.h"

/* jsr to a routine that may wait for the next frame (jsr $a86 inside): the task then resumes at `ret`, so leave at once. */
#define CALLPC_Kk_0076F0 0x0076F0u
#define CALLPC_Kk_0066D0 0x0066D0u
#define CALLPC_Kk_0066DE 0x0066DEu
#define CALL(fn, ret) do { push_long(m, r, (ret)); r->pc = CALLPC_##fn; \
    if (fn(m, r) < 0) return -1; \
    if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_013B38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x013B38 jmp $5690.w */
    if (r->pc == 0x005690u) goto L_005690;
L_005690:
    wr16(m, a2 + 0x5Au, 0x0001u);                       /* 0x005690 */
    r->d[0] = rd32(m, a2 + 0x44u);                      /* 0x005696 ; bra $5708 */

    push_long(m, r, r->d[0]);                           /* 0x005708 movem.l d0,-(a7) */
    CALL(Kk_0076F0, 0x00005710u);
    r->d[0] = rd32(m, r->a[7]);                         /* 0x005710 */
    r->a[7] += 4u;
    if (rd8(m, a2 + 0x0Cu) & 0x01u)                     /* 0x005714 */
        r->d[0] = 0u - r->d[0];
    wr32(m, a2 + 0x34u, r->d[0]);                       /* 0x00571E */
    CALL(Kk_0066D0, 0x00005726u);
    wr32(m, a2 + 0x38u, 0u);                            /* 0x005726 */
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
    wr16(m, a2 + 0x96u, 0u);
    wr16(m, a2 + 0x9Au, 0u);
    wr16(m, a2 + 0x9Cu, 0u);
    wr16(m, a2 + 0xA0u, 0u);
    wr16(m, a2 + 0xA2u, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);                       /* 0x005746 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x98u));
    CALL(Kk_0066DE, 0x0000575Cu);                       /* 0x005758 */
    wr16(m, a2 + 0x98u, rd16(m, a2 + 0x62u));
    r->a[0] = rd32(m, a2 + 0x78u);                      /* 0x005762 ; jmp (a0) */
    r->pc = r->a[0];
    return 0;
}
