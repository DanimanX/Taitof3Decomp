/* ROM 0x0ED848: queue a memory copy job (see 0x0ED8F6) from the caller's
 * frame A6 into the first free of the 64 slots that run downward from
 * A5-0x796C (0x10 bytes each): the slot is armed with 0xFF, the step/size
 * bytes A6+0x11/0xF/0xD, hold 1, the frame byte A5-0x7EDD, count A6+0x12,
 * source A6+0x18, destination A6+0x14; A6-8 = 0 on success, -1 when no slot
 * is free or the count is 0. */
#include "bb_auto.h"

int Bb_0ED848(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = a5 - 0x795Cu;                /* 0x0ED848 lea.l -$795c(a5),a0 */
    uint16_t d0 = 0x3Fu;
    int found = 0;

    r->d[0] = 0x3Fu;                           /* 0x0ED84C moveq #$3f,d0 */
    for (;;) {
        a0 -= 0x10u;                           /* 0x0ED84E adda.w #$fff0,a0 */
        if (rd8(m, a0) == 0u) {                /* 0x0ED852 tst.b (a0) ; 0x0ED854 dbeq */
            found = 1;
            break;
        }
        d0 = (uint16_t)(d0 - 1u);              /* 0x0ED854 dbeq d0 */
        if (d0 == 0xFFFFu)                     /* all 64 slots busy: no capture reaches it yet, not counted */
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    if (!found || rd16(m, a6 + 0x12u) == 0u) { /* 0x0ED858 beq / 0x0ED878 tst.w */
        wr32(m, a6 - 8u, 0xFFFFFFFFu);         /* 0x0ED86E move.l #-1,-8(a6) */
        goto out;
    }
    wr8(m, a0, 0xFFu);                         /* 0x0ED87E st.b (a0) */
    wr8(m, a0 + 5u, rd8(m, a6 + 0x0Du));       /* 0x0ED880 move.b $d(a6),$5(a0) */
    wr8(m, a0 + 4u, rd8(m, a6 + 0x0Fu));       /* 0x0ED886 move.b $f(a6),$4(a0) */
    wr8(m, a0 + 3u, rd8(m, a6 + 0x11u));       /* 0x0ED88C move.b $11(a6),$3(a0) */
    wr8(m, a0 + 2u, 1u);                       /* 0x0ED892 move.b #1,$2(a0) */
    wr8(m, a0 + 1u, rd8(m, a5 - 0x7EDDu));     /* 0x0ED898 move.b -$7edd(a5),$1(a0) */
    wr16(m, a0 + 6u, rd16(m, a6 + 0x12u));     /* 0x0ED89E move.w $12(a6),$6(a0) */
    wr32(m, a0 + 0x0Cu, rd32(m, a6 + 0x14u));  /* 0x0ED8A4 move.l $14(a6),$c(a0) */
    wr32(m, a0 + 8u, rd32(m, a6 + 0x18u));     /* 0x0ED8AA move.l $18(a6),$8(a0) */
    wr32(m, a6 - 8u, 0u);                      /* 0x0ED8B0 clr.l -8(a6) */
out:
    r->a[7] += 4u;                             /* 0x0ED8B4 rts */
    return 0;
}
