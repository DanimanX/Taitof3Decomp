/* ROM 0x002AC4: decrement palette fade timer A2+6 by 0x10 if positive, else branch to 0x002A0A to advance fade step. */
#include "kk_auto.h"

int Kk_002AC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t timer = (int16_t)rd16(m, a2 + 6u);                     /* 0x002AC4 tst.w $6(a2) */

    if (timer <= 0) {                                              /* 0x002AC8 ble.w $2a0a */
        uint16_t d0w = rd16(m, a2 + 0xCu);                         /* 0x002A0A move.w $c(a2),d0 */
        uint16_t d2w;
        wr16(m, a2 + 6u, (uint16_t)((uint16_t)timer + d0w));       /* 0x002A0E add.w d0,$6(a2) */
        r->a[3] = a2 + 0x1Au;                                      /* 0x002A12 lea.l $1a(a2),a3 */
        d2w = rd16(m, a2 + 8u);                                    /* 0x002A16 move.w $8(a2),d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[0] = set_word(r->d[0], d2w);                          /* 0x002A1A move.w d2,d0 */
        return Kk_002A1C(m, r);                                    /* 0x002A1C..0x002A98 */
    }

    /* 0x002ACC (no capture reaches it yet, not counted) */
    wr16(m, a2 + 6u, (uint16_t)(timer - 0x10));                    /* 0x002ACC subi.w #$10,$6(a2) */
    r->a[7] += 4u;                                                 /* 0x002AD2 rts */
    return 0;
}
