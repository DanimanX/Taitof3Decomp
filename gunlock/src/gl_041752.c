/* ROM 0x041752: object wait-timer tick.  While A4+0x78 counts down it fires the
 * flash/spark effect (D1 = A4+0x82, D2 = A4+0x38 + A4+0x84) through 0x03A9AE and
 * integrates the A4+0x18/+0x1C velocities into the A4+0x08/+0x0C position at 1/8
 * + 1/16 damping, then hands over to the shared tick 0x04192C.  When the timer
 * has expired it runs 0x041B78 and switches the object state to 0x0417B4. */
#include "gl_auto.h"

int Gl_041752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    if ((int16_t)rd16(m, a4 + 0x78u) < 0) {             /* 0x041752, 0x041756 bmi.b $417a8 */
        push_long(m, r, 0x000417ACu);                   /* 0x0417A8 jsr $41b78(pc) */
        if (Gl_041B78(m, r) < 0) return -1;
        wr32(m, a4 + 0x04u, 0x000417B4u);               /* 0x0417AC move.l #$417b4,$4(a4) */
        r->a[7] += 4u;                                  /* rts */
        return 0;
    }

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x82u); /* 0x041758 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);  /* 0x04175C */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[2] + rd8(m, a4 + 0x84u)); /* 0x041760 */
    push_long(m, r, 0x0004176Au);                       /* 0x041764 jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0) return -1;

    d0 = rd32(m, a4 + 0x18u);                           /* 0x04176A */
    d0 = (uint32_t)((int32_t)d0 >> 5);                  /* 0x04176E asr.l #5 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                  /* 0x041772 asr.l #1 */
    d0 += d1;                                           /* 0x041774 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0);      /* 0x041776 sub.l d0,$18(a4) */
    d0 = rd32(m, a4 + 0x18u);                           /* 0x04177A */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);      /* 0x04177E add.l d0,$8(a4) */

    d0 = rd32(m, a4 + 0x1Cu);                           /* 0x041782 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                  /* 0x041786 */
    d1 = (uint32_t)((int32_t)d0 >> 1);                  /* 0x04178A */
    d0 += d1;                                           /* 0x04178C */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d0);      /* 0x04178E sub.l d0,$1c(a4) */
    d0 = rd32(m, a4 + 0x1Cu);                           /* 0x041792 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);      /* 0x041796 add.l d0,$c(a4) */

    wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) - 1u)); /* 0x04179A subq.w #1,$78(a4) */
    wr16(m, a4 + 0x82u, (uint16_t)(rd16(m, a4 + 0x82u) - 0x00E8u)); /* 0x04179E subi.w #$e8 */

    r->d[0] = d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
    return Gl_04192C(m, r);                             /* 0x0417A4 bra.w $4192c (tail-jump) */
}
