/* ROM 0x0258DA: map timer D0.w (>0x3C -> 0, >0x1E -> 1, else 2) + 3*D1.w + 0x1382 to sprite tile code D0.w with prio D4.w=0xFF and insert via Kk_003E3C. */
#include "kk_auto.h"

int Kk_0258DA(const f3mem_t *m, f3regs_t *r)
{
    int16_t timer = (int16_t)(r->d[0] & 0xFFFFu);
    uint16_t d0w, d1w, d4w;

    if (timer > 0x003C) {                                          /* 0x0258DA..0x0258DE cmpi.w #$3c,d0 ; ble.b $258e4 */
        r->d[0] = 0u;                                              /* 0x0258E0..0x0258E2 moveq #$0,d0 ; bra.b $258f0 */
    } else if (timer > 0x001E) {                                   /* 0x0258E4..0x0258E8 cmpi.w #$1e,d0 ; ble.b $258ee */
        r->d[0] = 1u;                                              /* 0x0258EA..0x0258EC moveq #$1,d0 ; bra.b $258f0 */
    } else {
        r->d[0] = 2u;                                              /* 0x0258EE moveq #$2,d0 */
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d4w = d1w;                                                     /* 0x0258F0 move.w d1,d4 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x0258F2 add.w d1,d1 */
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x0258F4 add.w d4,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    d0w = (uint16_t)((r->d[0] & 0xFFFFu) + d1w);                   /* 0x0258F6 add.w d1,d0 */
    d0w = (uint16_t)(d0w + 0x1382u);                               /* 0x0258F8 addi.w #$1382,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[4] = set_word(r->d[4], 0x00FFu);                          /* 0x0258FC move.w #$ff,d4 */

    push_long(m, r, 0x00025904u);                                  /* 0x025900 jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x025904 rts */
    return 0;
}
