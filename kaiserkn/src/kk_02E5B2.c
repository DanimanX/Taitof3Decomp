/* ROM 0x02E5B2: roll aggressiveness via Kk_02AE04 (exit 0x02E83E on miss), then check range D2.w, opponent state A3+0x62, and projectile distance/flags via Kk_02ACB4 (exiting to 0x02E66C when guarded/out of range). */
#include "kk_auto.h"

int Kk_02E5B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t ptr;

    push_long(m, r, 0x0002E5B8u);                                  /* 0x02E5B2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02E5B8 beq.w $2e83e */
        return 0;                                                  /* exits to 0x02E83E (stack untouched) */
    }

    if ((uint16_t)r->d[2] <= 0x00A8u) {                            /* 0x02E5BC..0x02E5C0 cmpi.w #$a8, d2 ; bhi.b $2e616 */
        if ((int16_t)rd16(m, a3 + 0x62u) > 6) {                    /* 0x02E5C2..0x02E5C8 cmpi.w #$6, $62(a3) ; bgt.w $2e66c */
            return 0;                                              /* exits to 0x02E66C (stack untouched) */
        }
        /* 0x02E5CC..0x02E612 (no capture reaches it yet, not counted) -> 0x02AAB8 / 0x02A96A / 0x02D894 -> 0x02D4D8 */
        return -1;
    }

    push_long(m, r, 0x0002E61Cu);                                  /* 0x02E616 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] <= 0x00A0u) {                            /* 0x02E61C..0x02E620 cmpi.w #$a0, d0 ; bls.w $2e66c */
        return 0;                                                  /* exits to 0x02E66C (stack untouched) */
    }

    ptr = rd32(m, a2 + 0x30u);                                     /* 0x02E624..0x02E62C tst.w ([$30, a2], $5a) ; bne.w $2e63a */
    if (rd16(m, ptr + 0x5Au) == 0u) {
        /* 0x02E630..0x02E634 (no capture reaches it yet, not counted) -> 0x02A96A */
        return -1;
    }

    push_long(m, r, 0x0002E640u);                                  /* 0x02E63A jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] <= 0x00A0u) {                            /* 0x02E640..0x02E644 cmpi.w #$a0, d0 ; bls.w $2e66c */
        return 0;                                                  /* exits to 0x02E66C (stack untouched) */
    }

    ptr = rd32(m, a2 + 0x2Cu);                                     /* 0x02E648..0x02E650 tst.w ([$2c, a2], $58) ; bne.w $2e66c */
    if (rd16(m, ptr + 0x58u) != 0u) {
        return 0;                                                  /* exits to 0x02E66C (stack untouched) */
    }

    push_long(m, r, 0x0002E65Au);                                  /* 0x02E654 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02E65A beq.w $2e66c */
        return 0;                                                  /* exits to 0x02E66C (stack untouched) */
    }

    /* 0x02E65E..0x02E668 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02D4D8 */
    return -1;
}
