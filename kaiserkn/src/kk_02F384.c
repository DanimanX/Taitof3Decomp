/* ROM 0x02F384: check projectile delta via Kk_02ACB4; if D0.w <= 0x80 or D2.w < 0xA8, run 0x02F280 range setup via 0x02ADD8 and exit to 0x02E88C when no projectile is active. */
#include "kk_auto.h"

/* ROM 0x02ADD8: compute projectile speed-based range in D0.w from active A3+0x2C or A3+0x30 slot, else 0x7FFF. */
static void helper_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0 = rd32(m, a3 + 0x2Cu);                             /* 0x02ADD8 movea.l $2c(a3),a0 */

    if (rd8(m, a0 + 1u) == 0u) {                                   /* 0x02ADDC..0x02ADE0 tst.b $1(a0) ; bne.b $2adf2 */
        a0 = rd32(m, a3 + 0x30u);                                  /* 0x02ADE2 movea.l $30(a3),a0 */
        if (rd8(m, a0 + 1u) == 0u) {                               /* 0x02ADE6..0x02ADEA tst.b $1(a0) ; bne.b $2adf2 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], 0x7FFFu);                  /* 0x02ADEC move.w #$7fff,d0 */
            r->a[7] += 4u;                                         /* 0x02ADF0 rts */
            return;
        }
    }

    r->a[0] = a0;
    {
        int32_t d0l = (int32_t)rd32(m, a0 + 0x34u);                /* 0x02ADF2 move.l $34(a0),d0 */
        uint32_t u0;
        uint16_t d0w;

        if (d0l < 0) {                                             /* 0x02ADF6 bpl.b $2adfa */
            d0l = -d0l;                                            /* 0x02ADF8 neg.l d0 */
        }
        u0 = (uint32_t)d0l << 4;                                   /* 0x02ADFA lsl.l #$4,d0 */
        u0 = (u0 >> 16) | (u0 << 16);                              /* 0x02ADFC swap d0 */
        d0w = (uint16_t)((u0 & 0xFFFFu) + 0x10u);                  /* 0x02ADFE addi.w #$10,d0 */
        r->d[0] = (u0 & 0xFFFF0000u) | d0w;
    }
    r->a[7] += 4u;                                                 /* 0x02AE02 rts */
}

int Kk_02F384(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d4w, d5w;

    push_long(m, r, 0x0002F38Au);                                  /* 0x02F384 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0080 &&                     /* 0x02F38A..0x02F38E cmpi.w #$80,d0 ; ble.w $2f280 */
        (uint16_t)r->d[2] >= 0x00A8u) {                            /* 0x02F392..0x02F396 cmpi.w #$a8,d2 ; bcs.w $2f280 */
        /* 0x02F39A (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x02AA22 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    /* ROM 0x02F280 */
    push_long(m, r, 0x0002F286u);                                  /* 0x02F280 jsr $2add8.l */
    helper_02ADD8(m, r);
    d4w = (uint16_t)r->d[0];                                       /* 0x02F286 move.w d0,d4 */
    d5w = (uint16_t)(d4w - 4u);                                    /* 0x02F288..0x02F28A move.w d4,d5 ; subq.w #4,d5 */
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);

    if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {            /* 0x02F28C..0x02F294 tst.b ([$2c,a3],$1) ; bmi.b $2f2a2 */
        /* 0x02F2A2 (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) >= 0) {           /* 0x02F296..0x02F29E tst.b ([$30,a3],$1) ; bpl.w $2e88c */
        return 0;                                                  /* exits to 0x02E88C (stack untouched) */
    }
    return -1;
}
