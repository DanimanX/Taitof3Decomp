/* ROM 0x067D7C: set horizontal/vertical velocity and facing state from object byte A4+0x42. */
#include "gl_auto.h"

int Gl_067D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d0 = (uint8_t)(rd8(m, a4 + 0x42u) + 0x3Fu); /* 0x067D7C..0x067D80 */
    uint32_t d1 = 0x00008900u;                  /* 0x067D8A move.l #$8900, d1 */
    uint32_t d2 = 0x0000C000u;                  /* 0x067D9C move.l #$c000, d2 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    wr16(m, a4 + 0x80u, 1u);                    /* 0x067D84 move.w #$1, $80(a4) */
    if ((d0 & 0x80u) != 0u) {                   /* 0x067D90..0x067D92 tst.b d0 ; bpl.b $67d9c */
        /* 0x067D94..0x067D9A (no capture reaches it yet, not counted) */
        d1 = (uint32_t)(-(int32_t)d1);
        wr16(m, a4 + 0x80u, 2u);
    }
    r->d[1] = d1;
    r->d[2] = d2;
    wr32(m, a4 + 0x78u, d1);                    /* 0x067DA2 move.l d1, $78(a4) */
    wr32(m, a4 + 0x7Cu, d2);                    /* 0x067DA6 move.l d2, $7c(a4) */
    r->a[7] += 4u;                              /* 0x067DAA rts */
    return 0;
}
