/* ROM 0x045632: init entry of the A4+0x280 sub-block (the third weapon block).
 * While byte A4+0x70 == 0 it parks the block at A4+0x28C/+0x290 =
 * A4+0x8/+0xC shifted by -0x2800/+0xE00 and returns. Otherwise it installs the
 * 0x4567C handler, seeds the $298/$29C velocity (-0x1F0/+0x380) and reloads the
 * A4+0x282 animation counter with 0x20 - (rand & 0x3), then falls into 0x4567C.
 */
#include "gl_auto.h"

int Gl_045632(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if (rd8(m, a4 + 0x70u) == 0u) {                /* 0x045632 tst.b $70(a4) ; bne.b $45652 */
        r->d[0] = rd32(m, a4 + 0x08u);             /* 0x045638 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[0] -= 0x2800u;                        /* 0x04563E subi.l #$2800,d0 */
        r->d[1] += 0x0E00u;                        /* 0x045644 addi.l #$e00,d1 */
        wr32(m, a4 + 0x28Cu, r->d[0]);             /* 0x04564A movem.l d0-d1,$28c(a4) */
        wr32(m, a4 + 0x290u, r->d[1]);
        r->a[7] += 4u;                             /* 0x045650 rts */
        return 0;
    }

    wr32(m, a4 + 0x288u, 0x0004567Cu);             /* 0x045652 move.l #$4567c,$288(a4) */
    wr32(m, a4 + 0x298u, 0xFFFFFE10u);             /* 0x04565A move.l #$fffffe10,$298(a4) */
    wr32(m, a4 + 0x29Cu, 0x00000380u);             /* 0x045662 move.l #$380,$29c(a4) */
    d0w = (uint16_t)((r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F08u)); /* 0x04566A */
    d0w = (uint16_t)(d0w & 0x0003u);               /* 0x04566E andi.w #$3,d0 */
    d0w = (uint16_t)(0u - d0w);                    /* 0x045672 neg.w d0 */
    d0w = (uint16_t)(d0w + 0x20u);                 /* 0x045674 addi.w #$20,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr16(m, a4 + 0x282u, d0w);                     /* 0x045678 move.w d0,$282(a4) */

    /* 0x04567C falls into the next handler, which is not translated yet. */
    return -1;                                     /* 0x4567C (no draft, not counted) */
}
