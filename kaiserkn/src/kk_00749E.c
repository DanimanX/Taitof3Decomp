/* ROM 0x00749E: check if fighter A2+0x68 has bits 1..2 both set and A2+0x69 has both clear (returns 6 in D0.w, else 0). */
#include "kk_auto.h"

int Kk_00749E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)((r->d[0] & 0xFF00u) | rd8(m, a2 + 0x68u)); /* 0x00749E move.b $68(a2),d0 */
    uint16_t d1w = (uint16_t)((r->d[1] & 0xFF00u) | rd8(m, a2 + 0x69u)); /* 0x0074A2 move.b $69(a2),d1 */

    d0w &= 0x0006u;                                                /* 0x0074A6 andi.w #$6,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    if (d0w != 0x0006u) {                                          /* 0x0074AA..0x0074AE cmpi.w #$6,d0 ; bne.b $74ba */
        r->d[0] = 0u;                                              /* 0x0074BA moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x0074BC rts */
        return 0;
    }

    d1w &= 0x0006u;                                                /* 0x0074B0 andi.w #$6,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w != 0u) {                                               /* 0x0074B4 bne.b $74ba */
        r->d[0] = 0u;                                              /* 0x0074BA moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x0074BC rts */
        return 0;
    }

    d0w ^= d1w;                                                    /* 0x0074B6 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x0074B8 rts */
    return 0;
}
