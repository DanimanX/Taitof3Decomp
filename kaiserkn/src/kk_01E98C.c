/* ROM 0x01E98C: position thrown defender A3 relative to attacker A2 using offset entry A1 (+4/+6) and facing bit A2+0x0C. */
#include "kk_auto.h"

int Kk_01E98C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    d0w = rd16(m, a1 + 4u);                                        /* 0x01E98C move.w $4(a1),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                      /* 0x01E990..0x01E996 btst #$0,$c(a2) ; bne.b $1e99a */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x01E998 neg.w d0 */
    }
    d0w = (uint16_t)(d0w + rd16(m, a2 + 4u));                      /* 0x01E99A add.w $4(a2),d0 */
    wr16(m, a3 + 4u, d0w);                                         /* 0x01E99E move.w d0,$4(a3) */

    d0w = (uint16_t)(rd16(m, a2 + 8u) + rd16(m, a1 + 6u));         /* 0x01E9A2..0x01E9A6 move.w $8(a2),d0 ; add.w $6(a1),d0 */
    wr16(m, a3 + 8u, d0w);                                         /* 0x01E9AA move.w d0,$8(a3) */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x01E9AE rts */
    return 0;
}
