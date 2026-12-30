/* ROM 0x0A7BDC: select sprite/tile pointer table into A1 from flags at 0x40AFD0 and mode word at 0x40B05C. */
#include "pb_auto.h"

int Pb_0A7BDC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0040B05Cu);

    if (rd8(m, 0x0040AFD0u) == 0u) {            /* 0x0A7BDC..0x0A7BE2 tst.b $40afd0.l ; bne.b $a7c10 */
        if (mode == 0u) {                       /* 0x0A7BE4..0x0A7BEC cmpi.w #$0, $40b05c.l ; bne.b $a7bf6 */
            r->a[1] = 0x000D0724u;              /* 0x0A7BEE lea.l $d0724.l, a1 */
        } else if (mode == 1u) {                /* 0x0A7BF6..0x0A7BFE cmpi.w #$1, $40b05c.l ; bne.b $a7c08 */
            r->a[1] = 0x000D0C0Cu;              /* 0x0A7C00 lea.l $d0c0c.l, a1 */
        } else {
            r->a[1] = 0x000D81D8u;              /* 0x0A7C08 lea.l $d81d8.l, a1 */
        }
        r->a[7] += 4u;                          /* 0x0A7C0E rts */
        return 0;
    }

    if (mode == 0u) {                           /* 0x0A7C10..0x0A7C18 cmpi.w #$0, $40b05c.l ; bne.b $a7c22 */
        r->a[1] = 0x000D0964u;                  /* 0x0A7C1A lea.l $d0964.l, a1 */
    } else if (mode == 1u) {                    /* 0x0A7C22..0x0A7C2A cmpi.w #$1, $40b05c.l ; bne.b $a7c34 */
        r->a[1] = 0x000D4614u;                  /* 0x0A7C2C lea.l $d4614.l, a1 */
    } else {
        r->a[1] = 0x000DC070u;                  /* 0x0A7C34 lea.l $dc070.l, a1 */
    }
    r->a[7] += 4u;                              /* 0x0A7C3A rts */
    return 0;
}
