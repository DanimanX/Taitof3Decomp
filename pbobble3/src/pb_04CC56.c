/* ROM 0x04CC56: clear flags A5+0x2F25 and A5+0x2F26 and return when *(int16_t *)A0 >= 0. */
#include "pb_auto.h"

int Pb_04CC56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x2F25u, 0u);                       /* 0x04CC56 sf.b $2f25(a5) */
    wr8(m, a5 + 0x2F26u, 0u);                       /* 0x04CC5A sf.b $2f26(a5) */

    if ((int16_t)rd16(m, r->a[0]) < 0) {            /* 0x04CC5E..0x04CC60 tst.w (a0) ; bpl.b $4cc70 */
        /* 0x04CC62..0x04CC6E (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x04CC70 rts */
    return 0;
}
