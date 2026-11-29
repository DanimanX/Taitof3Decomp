/* ROM 0x0AEDFA: roll 0x001338 and, unless its low two bits came up zero, arm
 * the object's script: routine $0AF572 at $1C(a4), cursor $34(a4) at $20(a4),
 * counter $44(a4) = 0.
 *
 *   0AEDFA  jsr $1338
 *   0AEE00  andi.w #$3,d0 ; beq rts
 *   0AEE06  move.l #$af572,$1c(a4)
 *   0AEE0E  lea $34(a4),a0 ; move.l a0,$20(a4)
 *   0AEE16  clr.w $44(a4)
 *   0AEE1A  rts */
#include "ea_auto.h"

int Ea_0AEDFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;

    push_long(m, r, 0x0AEE00u);                      /* 0x0AEDFA jsr $1338 */
    Ea_001338(m, r);

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x0AEE00 andi.w #$3,d0 */
    if ((r->d[0] & 3u) == 0u) {                      /* 0x0AEE04 beq rts */
        r->a[7] = sp + 4u;
        return 0;
    }
    a4 = r->a[4];
    wr32(m, a4 + 0x1Cu, 0x000AF572u);                /* 0x0AEE06 */
    a0 = a4 + 0x34u;                                 /* 0x0AEE0E lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, a0);                         /* 0x0AEE12 */
    wr16(m, a4 + 0x44u, 0u);                         /* 0x0AEE16 clr.w $44(a4) */
    r->a[0] = a0;

    r->a[7] = sp + 4u;                               /* 0x0AEE1A rts */
    return 0;
}
