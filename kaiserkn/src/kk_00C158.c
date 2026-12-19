/* ROM 0x00C158: sum 16 words starting at A5+0x314C into D6 (post-increment pointer) */
#include "kk_auto.h"

int Kk_00C158(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[6] = 0;                                    /* 0x00C158 moveq #$0, d6 */
    r->d[7] = 0x0000000F;                           /* 0x00C15A moveq #$f, d7 */

    /* 0x00C15C lea.l $314c(a5), a0 */
    r->a[0] = a5 + 0x314C;

    /* Loop: 0x00C160 add.w (a0)+, d6 ; 0x00C162 dbra d7, $c160 */
    do {
        uint16_t val = rd16(m, r->a[0]);
        r->a[0] += 2;
        r->d[6] = (r->d[6] & 0xFFFF0000u) | ((uint16_t)(r->d[6] + val));
        
        /* dbra Dn, label: Decrement Dn, branch if Dn != -1 */
        r->d[7] = (uint16_t)(r->d[7] - 1);
    } while ((int16_t)r->d[7] != -1);

    /* 0x00C166 rts */
    r->a[7] = r->a[7] + 4;
    return 0;
}
