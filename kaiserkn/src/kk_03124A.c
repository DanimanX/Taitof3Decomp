/* ROM 0x03124A: return D0.b = 0 if fighter state A2+0x138 is 4, 8, 10, or 15, else 0xFF. */
#include "kk_auto.h"

int Kk_03124A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, r->a[2] + 0x138u);
    uint8_t res = 0xFFu;                                           /* 0x03124A move.b #$ff,d0 */

    if (st == 4u || st == 8u || st == 0x0Au || st == 0x0Fu) {      /* 0x03124E..0x03126C cmpi.w #{4,8,$a,$f},$138(a2) ; beq.b $31270 */
        res = 0x00u;                                               /* 0x031270 move.b #$0,d0 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | res;
    r->a[7] += 4u;                                                 /* 0x03126E rts */
    return 0;
}
