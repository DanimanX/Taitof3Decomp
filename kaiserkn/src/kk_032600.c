/* ROM 0x032600: check projectile counter/range via Kk_032042/Kk_02ACB4/Kk_02AE04 and clear A2+0x138 before exiting to 0x030FBC (or 0x03285C). */
#include "kk_auto.h"

int Kk_032600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a0;

    if ((uint16_t)r->d[2] < 0x00D0u) {                             /* 0x032600..0x032604 cmpi.w #$d0,d2 ; bcs.w $3285c */
        goto L_03285C;
    }

    push_long(m, r, 0x0003260Eu);                                  /* 0x032608 jsr $32042.l */
    if (Kk_032042(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x03260E bpl.b $32636 */
        goto L_032636;
    }

    push_long(m, r, 0x00032616u);                                  /* 0x032610 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[1] < 0) {                          /* 0x032616 bmi.w $3264a (N flag from D1.w = Y delta in Kk_02ACB4) */
        goto L_03264A;
    }

    if ((uint16_t)r->d[0] < 0x00F0u) {                             /* 0x03261A..0x03261E cmpi.w #$f0,d0 ; bcs.w $3285c */
        goto L_03285C;
    }

    if (rd16(m, a3 + 0x56u) != 3u) {                               /* 0x032622..0x032628 cmpi.w #$3,$56(a3) ; bne.w $32880 */
        /* 0x032880 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x00032632u);                                  /* 0x03262C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] == 0) {                         /* 0x032632 beq.w $32880 */
        /* 0x032880 (no capture reaches it yet, not counted) */
        return -1;
    }

L_032636:
    a0 = rd32(m, a2 + 0x2Cu);                                      /* 0x032636 movea.l $2c(a2),a0 */
    r->a[0] = a0;
    if ((int8_t)rd8(m, a0 + 1u) >= 0) {                            /* 0x03263A..0x03263E tst.b $1(a0) ; bmi.b $3264a */
        /* 0x032640..0x032644 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

L_03264A:
    wr16(m, a2 + 0x138u, 0u);                                      /* 0x03264A clr.w $138(a2) */
    return 0;                                                      /* 0x03264E bra.w $30fbc (stack untouched) */

L_03285C:
    if ((int16_t)rd16(m, rd32(m, a3 + 0x2Cu) + 1u) < 0 ||          /* 0x03285C..0x032864 tst.w ([$2c,a3],$1) ; bmi.b $32872 */
        (int16_t)rd16(m, rd32(m, a3 + 0x30u) + 1u) < 0) {          /* 0x032866..0x03286E tst.w ([$30,a3],$1) ; bpl.w $30fbc */
        /* 0x032872..0x03287E (no capture reaches it yet, not counted) -> 0x02A770 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }
    return 0;                                                      /* exits to 0x030FBC (stack untouched) */
}
