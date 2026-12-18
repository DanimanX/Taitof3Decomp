/* ROM 0x02AFEC: check distance >= 0xE0 via Kk_02AC20, roll AI trigger via Kk_02AE04, check A3+0x2C[1] and A3+0x5C, and exit to 0x02AE64. */
#include "kk_auto.h"

int Kk_02AFEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    int rc;

    r->d[0] = 0x007800E0u;                                         /* 0x02AFEC..0x02AFF2 move.w #$78,d0 ; swap d0 ; move.w #$e0,d0 */
    push_long(m, r, 0x0002AFFCu);                                  /* 0x02AFF6 jsr $2ac20.l */
    rc = Kk_02AC20(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x0002B002u);                                  /* 0x02AFFC jsr $2ae04.l */
    rc = Kk_02AE04(m, r);
    if (rc < 0) {
        return rc;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02B002 beq.w $2ae64 */
        return 0;                                                  /* exits to 0x02AE64 (stack untouched) */
    }

    if (rd8(m, rd32(m, a3 + 0x2Cu) + 1u) != 0u) {                  /* 0x02B006..0x02B00E tst.b ([$2c,a3],$1) ; bne.w $2ae64 */
        return 0;                                                  /* exits to 0x02AE64 (stack untouched) */
    }

    if (rd16(m, a3 + 0x5Cu) == 0x0001u) {                          /* 0x02B012..0x02B018 cmpi.w #$1,$5c(a3) ; beq.w $2ae64 */
        return 0;                                                  /* exits to 0x02AE64 (stack untouched) */
    }

    /* 0x02B01C..0x02B03A (no capture reaches it yet, not counted) -> 0x02B174 -> 0x02A96A -> 0x000A86 */
    return -1;
}
