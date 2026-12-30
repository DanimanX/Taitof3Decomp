/* ROM 0x0A7C3C: select secondary pointer table into A1 from flags at 0x40AFD0 and mode word at 0x40B05C. */
#include "pb_auto.h"

int Pb_0A7C3C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0040B05Cu);

    if (rd8(m, 0x0040AFD0u) == 0u) {            /* 0x0A7C3C..0x0A7C42 tst.b $40afd0.l ; bne.b $a7c70 */
        if (mode == 0u) {                       /* 0x0A7C44..0x0A7C4C cmpi.w #$0, $40b05c.l ; bne.b $a7c56 */
            r->a[1] = 0x000CF270u;              /* 0x0A7C4E lea.l $cf270.l, a1 */
        } else if (mode == 1u) {                /* 0x0A7C56..0x0A7C5E cmpi.w #$1, $40b05c.l ; bne.b $a7c68 */
            r->a[1] = 0x000CF270u;              /* 0x0A7C60 lea.l $cf270.l, a1 */
        } else {
            r->a[1] = 0x000CF2E8u;              /* 0x0A7C68 lea.l $cf2e8.l, a1 */
        }
        r->a[7] += 4u;                          /* 0x0A7C6E rts */
        return 0;
    }

    if (mode == 0u) {                           /* 0x0A7C70..0x0A7C78 cmpi.w #$0, $40b05c.l ; bne.b $a7c82 */
        r->a[1] = 0x000CF270u;                  /* 0x0A7C7A lea.l $cf270.l, a1 */
    } else if (mode == 1u) {                    /* 0x0A7C82..0x0A7C8A cmpi.w #$1, $40b05c.l ; bne.b $a7c94 */
        r->a[1] = 0x000CF270u;                  /* 0x0A7C8C lea.l $cf270.l, a1 */
    } else {
        r->a[1] = 0x000CF73Cu;                  /* 0x0A7C94 lea.l $cf73c.l, a1 */
    }
    r->a[7] += 4u;                              /* 0x0A7C9A rts */
    return 0;
}
