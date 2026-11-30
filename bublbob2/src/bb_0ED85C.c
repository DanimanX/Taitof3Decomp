/* ROM 0x0ED85C: queue a memory copy job (see 0x0ED8F6) from the caller's
 * frame A6: the first free of the 64 slots at A5-0x7D5C gets armed (0xFF),
 * hold 1, the steps/size bytes A6+0x11/0xF/0xD, the frame byte A5-0x7EDD,
 * count A6+0x12, source A6+0x18, destination A6+0x14; A6-8 = 0 on success,
 * -1 when no slot is free or the count is 0. */
#include "bb_auto.h"

int Bb_0ED85C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[5] - 0x7D6Cu;
    uint16_t d0 = 0x3Fu;
    int found = 0;

    r->d[0] = 0x3Fu;                           /* 0x0ED860 moveq #$3f,d0 */
    for (;;) {
        a0 += 0x10u;                           /* 0x0ED862 */
        if (rd8(m, a0) == 0u) {                /* 0x0ED866 tst.b (a0) ; dbeq */
            found = 1;
            break;
        }
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    if (!found || rd16(m, a6 + 0x12u) == 0u) { /* 0x0ED86C / 0x0ED878 */
        wr32(m, a6 - 8u, 0xFFFFFFFFu);         /* 0x0ED86E */
        goto out;
    }
    wr8(m, a0, 0xFFu);                         /* 0x0ED87E st.b (a0) */
    wr8(m, a0 + 5u, rd8(m, a6 + 0x0Du));       /* 0x0ED880 */
    wr8(m, a0 + 4u, rd8(m, a6 + 0x0Fu));       /* 0x0ED886 */
    wr8(m, a0 + 3u, rd8(m, a6 + 0x11u));       /* 0x0ED88C */
    wr8(m, a0 + 2u, 1u);                       /* 0x0ED892 */
    wr8(m, a0 + 1u, rd8(m, r->a[5] - 0x7EDDu)); /* 0x0ED898 */
    wr16(m, a0 + 6u, rd16(m, a6 + 0x12u));     /* 0x0ED89E */
    wr32(m, a0 + 0x0Cu, rd32(m, a6 + 0x14u));  /* 0x0ED8A4 */
    wr32(m, a0 + 8u, rd32(m, a6 + 0x18u));     /* 0x0ED8AA */
    wr32(m, a6 - 8u, 0u);                      /* 0x0ED8B0 */
out:
    r->a[7] += 4u;                             /* rts */
    return 0;
}
