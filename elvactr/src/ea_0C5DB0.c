/* ROM 0x0C5DB0: clear 0x100 longs at 0x61EC00 (text RAM tail) then stamp six
 * 0xFFFF fields near A5+0x1C8A from D0 = -1. */
#include "ea_auto.h"

int Ea_0C5DB0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, d0;

    d0 = set_word(r->d[0], 0x00FFu);                /* 0x0C5DB0 move.w #$FF,d0 */
    a0 = 0x0061EC00u;                               /* 0x0C5DB4 lea.l $61EC00.l,a0 */
    do {                                            /* 0x0C5DBA clr.l (a0)+ ; dbra */
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
    } while ((uint16_t)d0 != 0xFFFFu);

    d0 = 0xFFFFFFFFu;                               /* 0x0C5DC0 moveq #$FF,d0 */
    wr16(m, a5 + 0x1C8Au, (uint16_t)d0);            /* 0x0C5DC2 */
    wr32(m, a5 + 0x1C8Cu, d0);                      /* 0x0C5DC6 */
    wr32(m, a5 + 0x1C90u, d0);                      /* 0x0C5DCA */
    wr16(m, a5 + 0x1C94u, (uint16_t)d0);            /* 0x0C5DCE */
    wr32(m, a5 + 0x1C96u, d0);                      /* 0x0C5DD2 */
    wr32(m, a5 + 0x1C9Au, d0);                      /* 0x0C5DD6 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0C5DDA rts */
    return 0;
}
