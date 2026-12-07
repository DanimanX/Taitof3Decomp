/* ROM 0x0C97FC: one frame of the stage-2 intro/timer script. Runs eleven
 * sub-steps in ROM order: the countdown clamp (0x0C982A), the elevator-lock
 * window (0x0C993A), the 0x1C5E message triggers (0x0C999C), the 0x1C62
 * trigger (0x0C9A04), the 0x63F000 wipe (0x0C9A9A), the camera scroll copy
 * (0x0C9A24/0x0C9A4A), the 0x1C70 sprite flush (0x0C9BFC), the 0x0C997E
 * clamp and the 0x0C900 corridor fade (0x0C98CC), then the 0x0C989A state
 * kill. */
#include "ea_auto.h"

int Ea_0C97FC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0C9800u);                    /* 0x0C97FC bsr.w $c982a */
    Ea_0C982A(m, r);
    push_long(m, r, 0x0C9804u);                    /* 0x0C9800 bsr.w $c993a */
    Ea_0C993A(m, r);
    push_long(m, r, 0x0C9808u);                    /* 0x0C9804 bsr.w $c999c */
    Ea_0C999C(m, r);
    push_long(m, r, 0x0C980Cu);                    /* 0x0C9808 bsr.w $c9a04 */
    Ea_0C9A04(m, r);
    push_long(m, r, 0x0C9810u);                    /* 0x0C980C bsr.w $c9a9a */
    Ea_0C9A9A(m, r);
    push_long(m, r, 0x0C9814u);                    /* 0x0C9810 bsr.w $c9a24 */
    Ea_0C9A24(m, r);
    push_long(m, r, 0x0C9818u);                    /* 0x0C9814 bsr.w $c9a4a */
    Ea_0C9A4A(m, r);
    push_long(m, r, 0x0C981Cu);                    /* 0x0C9818 bsr.w $c9bfc */
    Ea_0C9BFC(m, r);
    push_long(m, r, 0x0C9820u);                    /* 0x0C981C bsr.w $c997e */
    Ea_0C997E(m, r);
    push_long(m, r, 0x0C9824u);                    /* 0x0C9820 bsr.w $c98cc */
    Ea_0C98CC(m, r);
    push_long(m, r, 0x0C9828u);                    /* 0x0C9824 bsr.w $c989a */
    Ea_0C989A(m, r);

    r->a[7] += 4u;                                 /* 0x0C9828 rts */
    return 0;
}
