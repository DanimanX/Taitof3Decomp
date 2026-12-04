/* ROM 0x0ECF26: initialize the coin-control bytes and cache the three-bit
 * mode from the settings word at A5-0x7E56. */
#include "bb_auto.h"

/* ROM 0x0ED6A4: set the control flag at A5-0x7D8C. */
static void set_control_flag(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x7D8Cu, 0xFFu);        /* 0x0ED6A4 st.b */
    r->a[7] += 4u;                            /* 0x0ED6A8 rts */
}

int Bb_0ECF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x7DC4u, 0xFFu);              /* 0x0ECF26 */
    wr8(m, a5 - 0x7DBEu, 0x1Eu);              /* 0x0ECF2C */
    wr8(m, a5 - 0x7DBAu, 0x1Eu);              /* 0x0ECF32 */
    wr8(m, a5 - 0x7DB6u, 0x1Eu);              /* 0x0ECF38 */
    wr8(m, a5 - 0x7DB2u, 0x1Eu);              /* 0x0ECF3E */

    uint16_t settings = rd16(m, a5 - 0x7E56u); /* 0x0ECF44 */
    uint16_t mode = (settings & 0x38u) >> 3;   /* 0x0ECF48 andi.w ; 0x0ECF4C lsr.w */
    r->d[3] = set_word(r->d[3], mode);
    wr8(m, a5 - 0x7DC0u, (uint8_t)mode);      /* 0x0ECF4E move.b */
    /* The last shifted bit is zero. MOVE.B sets Z from the mode and clears NVC. */
    r->sr = (r->sr & ~0x1Fu) | (mode == 0u ? 4u : 0u);

    push_long(m, r, 0x000ECF56u);              /* 0x0ECF52 bsr.w */
    set_control_flag(m, r);
    r->a[7] += 4u;                            /* 0x0ECF56 rts */
    return 0;
}
