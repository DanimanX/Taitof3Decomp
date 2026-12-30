/* ROM 0x002F36: find the first free palette fade slot in 0x413000 (32 slots, 6 bytes each), returning slot pointer in A3 (-1 if full) and 0x180-byte buffer offset in D6.w. */
#include "pb_auto.h"

int Pb_002F36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = 0x00413000u;                      /* 0x002F36 lea $413000,a3 */
    uint16_t d7 = 0x001Fu;                          /* 0x002F3C moveq #$1f,d7 */
    uint32_t d6 = 0u;                               /* 0x002F3E moveq #$0,d6 */

    for (;;) {
        if (rd16(m, a3) == 0u)                      /* 0x002F40-0x002F42 tst.w (a3) ; beq.b $2f54 */
            break;
        d6 = set_word(d6, (uint16_t)(d6 + 0x0180u)); /* 0x002F44 addi.w #$180,d6 */
        a3 += 6u;                                   /* 0x002F48 lea $6(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                   /* 0x002F4C dbra d7,$2f40 */
        if (d7 == 0xFFFFu) {
            a3 = 0xFFFFFFFFu;                       /* 0x002F50 (no capture reaches it yet, not counted) */
            break;
        }
    }

    r->a[3] = a3;
    r->d[6] = d6;
    r->d[7] = (uint32_t)d7;
    r->a[7] += 4u;                                  /* 0x002F54 rts */
    return 0;
}
