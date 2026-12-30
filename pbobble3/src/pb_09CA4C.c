/* ROM 0x09CA4C: initialize an object at A4 with position (D0.w, D1.w), table param D2.w, and animation script 0x9CBE8. */
#include "pb_auto.h"

int Pb_09CA4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x0009CB90u;                      /* 0x09CA54 lea.l $9cb90.l, a0 */
    int32_t idx = (int32_t)(int16_t)(uint16_t)r->d[2] * 2;
    int rc;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x09CA4C move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);         /* 0x09CA50 move.w d1, $c(a4) */
    r->a[0] = a0;
    wr16(m, a4 + 0x10u, rd16(m, a0 + (uint32_t)idx)); /* 0x09CA5A move.w (a0, d2.w * 2), $10(a4) */

    push_long(m, r, a4);                            /* 0x09CA60 move.l a4, -(a7) */
    push_long(m, r, 0x0009CBE8u);                   /* 0x09CA62 move.l #$9cbe8, -(a7) */
    push_long(m, r, 0x0009CA6Eu);                   /* 0x09CA68 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x09CA6E addq.w #$8, a7 */

    wr32(m, r->a[6], 0x0009CA78u);                  /* 0x09CA70 move.l #$9ca78, (a6) */
    r->a[7] += 4u;                                  /* 0x09CA76 rts */
    return 0;
}
