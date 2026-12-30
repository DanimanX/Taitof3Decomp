/* ROM 0x05E86A: update or clear P1/P2 replay/demo score copy at 0x41F6B0/0x41F6B4 from 0x413488/0x413588 based on 0x41F853 and 0x41F84E. */
#include "pb_auto.h"

int Pb_05E86A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F853u) != 0u) {                    /* 0x05E86A..0x05E870 tst.b $41f853 ; beq $5e886 */
        wr8(m, 0x0041F853u, 0u);                        /* 0x05E872 clr.b $41f853.l */
        wr32(m, 0x0041F6B0u, 0u);                       /* 0x05E878 clr.l $41f6b0.l */
        wr32(m, 0x0041F6B4u, 0u);                       /* 0x05E87E clr.l $41f6b4.l */
        r->a[7] += 4u;                                  /* 0x05E884 rts */
        return 0;
    }

    if (rd8(m, 0x0041F84Eu) == 1u) {                    /* 0x05E886..0x05E88E cmpi.b #1,$41f84e ; bne $5e8a0 */
        r->a[0] = 0x00413410u;                          /* 0x05E890 lea.l $413410.l,a0 */
        wr32(m, 0x0041F6B0u, rd32(m, r->a[0] + 0x78u)); /* 0x05E896 move.l $78(a0),$41f6b0.l */
        r->a[7] += 4u;                                  /* 0x05E89E rts */
        return 0;
    }

    r->a[0] = 0x00413510u;                              /* 0x05E8A0 lea.l $413510.l,a0 */
    wr32(m, 0x0041F6B4u, rd32(m, r->a[0] + 0x78u));     /* 0x05E8A6 move.l $78(a0),$41f6b4.l */
    r->a[7] += 4u;                                      /* 0x05E8AE rts */
    return 0;
}
