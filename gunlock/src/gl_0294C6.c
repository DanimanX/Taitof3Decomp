/* ROM 0x0294C6: bump the object-pool write cursor at A5+0x986 and stamp a new
 * free-object header (word -1, A4 back-link, A0 owner) at the cursor, then
 * advance the cursor by 0x14 (skipped when the pool is exhausted). */
#include "gl_auto.h"

int Gl_0294C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x0982u);           /* 0x0294C6 movea.l $982(a5),a1 */
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t cnt;

    if ((uint32_t)a1 < 0x00408E88u) {              /* 0x0294CA cmpa.l #$408e88,a1 */
        cnt = (uint16_t)rd16(m, a5 + 0x0986u);     /* 0x0294D2 addq.w #1,$986(a5) */
        wr16(m, a5 + 0x0986u, (uint16_t)(cnt + 1u));

        wr16(m, a1 + 0u, 0xFFFFu);                 /* 0x0294D6 move.w #$ffff,(a1) */
        wr32(m, a1 + 0x0Cu, a0);                   /* 0x0294DA move.l a0,$c(a1) */
        wr32(m, a1 + 0x06u, a4);                   /* 0x0294DE move.l a4,$6(a1) */

        a1 = a1 + 0x14u;                           /* 0x0294E2 lea.l $14(a1),a1 */
        wr32(m, a5 + 0x0982u, a1);                 /* 0x0294E6 move.l a1,$982(a5) */
    }

    r->a[1] = a1;                                  /* 0x0294EA rts */
    r->a[7] = r->a[7] + 4u;                        /* rts pops the caller's PC */
    return 0;
}
