/* ROM 0x06F3B6: replace leading zero bytes in upper 3 bytes of D0.l with 0xFF (space/blank padding). */
#include "kk_auto.h"

int Kk_06F3B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = (d0 << 16) | (d0 >> 16);                         /* 0x06F3B6..0x06F3B8 move.l d0, d1 ; swap d1 */

    (void)m;
    if ((uint8_t)d1 != 0u) {                                       /* 0x06F3BA..0x06F3BC tst.b d1 ; bne.b $6f3e2 */
        d0 = (d0 & 0x00FFFFFFu) + 0xFF000000u;                     /* 0x06F3E2..0x06F3E8 andi.l #$ffffff, d0 ; addi.l #$ff000000, d0 */
    } else {
        d1 = (d0 >> 8) | (d0 << 24);                               /* 0x06F3BE..0x06F3C0 move.l d0, d1 ; ror.l #$8, d1 */
        if ((uint8_t)d1 != 0u) {                                   /* 0x06F3C2..0x06F3C4 tst.b d1 ; bne.b $6f3d4 */
            d0 = (d0 & 0x0000FFFFu) + 0xFFFF0000u;                 /* 0x06F3D4..0x06F3DA andi.l #$ffff, d0 ; addi.l #$ffff0000, d0 ; 0x06F3E0 bra.b $6f3ee */
        } else {
            d0 = (d0 & 0x000000FFu) + 0xFFFFFF00u;                 /* 0x06F3C6..0x06F3CC andi.l #$ff, d0 ; addi.l #$ffffff00, d0 ; 0x06F3D2 bra.b $6f3ee */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                                 /* 0x06F3EE rts */
    return 0;
}
