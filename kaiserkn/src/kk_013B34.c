/* ROM 0x013B34: thunk to the fighter stand/idle state at 0x005606; leaves through jmp ($78(A2)). */
#include "kk_auto.h"

/* jsr to a routine that may wait for the next frame (jsr $a86 inside): the task then resumes at `ret`, so leave at once. */
#define CALLPC_Kk_0066D0 0x0066D0u
#define CALLPC_Kk_0066DE 0x0066DEu
#define CALLPC_Kk_00765C 0x00765Cu
#define CALL(fn, ret) do { push_long(m, r, (ret)); r->pc = CALLPC_##fn; \
    if (fn(m, r) < 0) return -1; \
    if (r->pc == 0x000A86u) return 0; } while (0)

static int s_exit(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[2] + 0x78u);                 /* movea.l $78(a2),a0 ; jmp (a0) */
    r->pc = r->a[0];
    return 0;
}

static void s_clr_vel(const f3mem_t *m, uint32_t a2)
{
    wr32(m, a2 + 0x34u, 0u);
    wr32(m, a2 + 0x38u, 0u);
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
}

int Kk_013B34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    /* 0x013B34 jmp $5606.w */
    if (r->pc == 0x005606u) goto L_005606;
L_005606:
    if (rd8(m, a2) & 0x10u)                             /* 0x005606 */
        return (r->pc = 0x006008u, Kk_006008(m, r));
    if (rd8(m, a2) & 0x08u)                             /* 0x005610 */
        return (r->pc = 0x005A0Eu, Kk_005A0E(m, r));
    if (rd16(m, a2 + 0xA4u) != 0u || rd16(m, a2 + 0x9Au) != 0u) /* 0x00561A..0x005626 */
        return (r->pc = 0x005854u, Kk_005854(m, r));

    wr16(m, a2 + 0x5Au, 0u);                            /* 0x00562A */
    CALL(Kk_0066D0, 0x00005632u);
    s_clr_vel(m, a2);                                   /* 0x005632 */
    wr16(m, a2 + 0x98u, 0u);
    wr16(m, a2 + 0x9Au, 0u);
    wr16(m, a2 + 0x9Cu, 0u);
    wr16(m, a2 + 0xA0u, 0u);
    wr16(m, a2 + 0xA2u, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);                       /* 0x005656 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));

    if (rd8(m, a5 + 0x139Au) != 0u) {                   /* 0x005662 */
        wr16(m, a2 + 0x62u, 0u);
        CALL(Kk_0066DE, 0x00005670u);                   /* 0x00566C */
        return s_exit(m, r);
    }
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x96u));           /* 0x005676 */
    CALL(Kk_0066DE, 0x00005680u);
    wr16(m, a2 + 0x96u, rd16(m, a2 + 0x62u));
    CALL(Kk_00765C, 0x0000568Au);                       /* 0x005686 */
    return s_exit(m, r);
}
