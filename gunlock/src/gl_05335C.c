/* ROM 0x05335C: initialise the object/actor block at A3 (handler 0x53588, flags cleared,
 * D0/D1 saved at $14/$18, $C = 0xFFFFFC00, $10 cleared) and return. */
#include "gl_auto.h"

int Gl_05335C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t sp = r->a[7];

    wr32(m, a3 + 0x00u, 0x00053588u);              /* 0x05335C move.l #$53588,(a3) */
    wr16(m, a3 + 0x04u, 0u);                       /* 0x053362 clr.w  $4(a3) */
    wr16(m, a3 + 0x06u, 0u);                       /* 0x053366 clr.w  $6(a3) */
    wr32(m, a3 + 0x14u, r->d[0]);                  /* 0x05336A move.l d0,$14(a3) */
    wr32(m, a3 + 0x18u, r->d[1]);                  /* 0x05336E move.l d1,$18(a3) */
    wr32(m, a3 + 0x0Cu, 0xFFFFFC00u);              /* 0x053372 move.l #$fffffc00,$c(a3) */
    wr32(m, a3 + 0x10u, 0u);                       /* 0x05337A clr.l  $10(a3) */

    r->a[7] = sp + 4u;                             /* 0x05337E rts */
    return 0;
}
