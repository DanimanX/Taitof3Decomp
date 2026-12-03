/* ROM 0x00099A: latch each player's start request when starts are enabled,
 * credits are available, and the player is outside state 2. */
#include "bb_auto.h"

int Bb_00099A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x3263u) != 0u &&       /* 0x00099A tst.b; 0x00099E beq */
        rd16(m, a5 - 0x7DDEu) != 0u) {     /* 0x0009A0 tst.w; 0x0009A4 beq */
        if (rd8(m, a5 - 0x3280u) != 2u &&  /* 0x0009A6 cmpi.b; 0x0009AC beq */
            (rd8(m, a5 - 0x791Au) & 0x80u)) /* 0x0009AE btst; 0x0009B4 beq */
            wr8(m, a5 - 0x3294u, 0xFFu);   /* 0x0009B6 st.b */

        if (rd8(m, a5 - 0x327Fu) != 2u &&  /* 0x0009BA cmpi.b; 0x0009C0 beq */
            (rd8(m, a5 - 0x7906u) & 0x80u)) /* 0x0009C2 btst; 0x0009C8 beq */
            wr8(m, a5 - 0x3293u, 0xFFu);   /* 0x0009CA st.b */
    }

    r->a[7] += 4u;                           /* 0x0009CE rts */
    return 0;
}
