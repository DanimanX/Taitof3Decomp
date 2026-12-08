/* ROM 0x028116: one step of the slot's homing move: D2 = (speed $C >> 8) +
 * 0x100, then A4+4 = (A4+4 - 0x405698) / D2 * 0x100 + 0x405698 and
 * A4+8 = A4+8 / D2 * 0x100.  A negative/zero speed kills the slot. */
#include "gl_auto.h"

/* divs.w: 32-bit dividend / 16-bit divisor -> quotient in the low word,
 * remainder in the high word; the register is untouched on overflow. */
static void divs_w(uint32_t *reg, uint16_t den)
{
    int32_t n = (int32_t)*reg;
    int16_t dd = (int16_t)den;
    int32_t q;

    if (dd == 0) {
        return;
    }
    q = n / (int32_t)dd;
    if (q < -32768 || q > 32767) {
        return;
    }
    *reg = ((uint32_t)(n % (int32_t)dd) << 16) | (uint16_t)q;
}

int Gl_028116(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t w;

    r->d[2] = rd32(m, a4 + 0x0Cu);                 /* 0x028116 move.l $c(a4),d2 */
    if (r->d[2] == 0u) {                           /* 0x02811A bne $2811e */
        r->a[7] = sp + 4u;                         /* 0x02811C rts */
        return 0;
    }
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);   /* 0x02811E asr.l #$8,d2 */
    w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x100u);  /* 0x028120 addi.w #$100,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | w;
    if ((w & 0x8000u) != 0u || w == 0u) {          /* 0x028124 bmi / 0x028126 beq $2814e */
        r->a[7] = sp + 8u;                         /* 0x02814E addq.l #$4,a7 ; rts */
        wr32(m, a4, 0xFFFFFFFFu);                  /* 0x028150 move.l #$ffffffff,(a4) */
        return 0;
    }

    d0 = rd32(m, a4 + 4u);                         /* 0x028128 move.l $4(a4),d0 */
    d0 -= rd32(m, a5 - 0x2968u);                   /* 0x02812C sub.l -$2968(a5),d0 */
    divs_w(&d0, (uint16_t)r->d[2]);                /* 0x028130 divs.w d2,d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x028132 ext.l d0 */
    d0 = d0 << 8;                                  /* 0x028134 asl.l #$8,d0 */
    d0 += rd32(m, a5 - 0x2968u);                   /* 0x028136 add.l -$2968(a5),d0 */
    r->d[0] = d0;
    wr32(m, a4 + 4u, d0);                          /* 0x02813A move.l d0,$4(a4) */

    d0 = rd32(m, a4 + 8u);                         /* 0x02813E move.l $8(a4),d0 */
    divs_w(&d0, (uint16_t)r->d[2]);                /* 0x028142 divs.w d2,d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x028144 ext.l d0 */
    d0 = d0 << 8;                                  /* 0x028146 asl.l #$8,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 8u, d0);                          /* 0x028148 move.l d0,$8(a4) */

    r->a[7] = sp + 4u;                             /* 0x02814C rts */
    return 0;
}
