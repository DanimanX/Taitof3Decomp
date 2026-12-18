/* ROM 0x055C0A: copy 4 KiB (0x400 longs) from 0x610000..0x610FFC to 0x613000..0x613FFC. */
#include "kk_auto.h"

int Kk_055C0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00610000u;                                     /* 0x055C0A lea.l $610000.l,a0 */
    uint32_t a1 = 0x00613000u;                                     /* 0x055C10 lea.l $613000.l,a1 */

    do {
        wr32(m, a1, rd32(m, a0));                                  /* 0x055C16 move.l (a0)+,(a1)+ */
        a0 += 4u;
        a1 += 4u;
    } while ((int32_t)a0 < (int32_t)0x00611000u);                  /* 0x055C18..0x055C1E cmpa.l #$611000,a0 ; blt.w $55c16 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x055C22 rts */
    return 0;
}
