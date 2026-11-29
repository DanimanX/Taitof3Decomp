/* ROM 0x000B1E: consume one frame/credit from the 16-bit counter at A5-0x7F70
 * (Work RAM 0x400090, the credit count) and return:
 *
 *   000B1E  subq.w #$1,-$7F70(a5)   ; word at A5-0x7F70 wraps 0 -> 0xFFFF
 *   000B22  rts
 *
 * Both static callers (0x0A3DD8, 0x0A44D6) reach it only after testing the
 * "credit/insert-coin suppressed" byte A5-0x7F2D. No other register or byte
 * changes; condition codes follow subq.w (X set if borrow). */
#include "ea_auto.h"

int Ea_000B1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v = rd16(m, a5 - 0x7F70u);

    wr16(m, a5 - 0x7F70u, (uint16_t)(v - 1u)); /* 0x000B1E subq.w #$1,-$7f70(a5) */

    r->a[7] = r->a[7] + 4u;                    /* 0x000B22 rts */
    return 0;
}
