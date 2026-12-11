/* ROM 0x008E7C: advance blink phase D7.b mod 12 and write cursor tile (0x205F/0x405F/0) to (A4). */
#include "gl_auto.h"

int Gl_008E7C(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d7b = (uint8_t)((r->d[7] & 0xFFu) + 1u);    /* 0x008E7C addq.b #$1, d7 */
    uint32_t d7 = (r->d[7] & 0xFFFFFF00u) | d7b;

    if (d7b >= 0x0Cu) {                                 /* 0x008E7E..0x008E82 cmpi.b #$c, d7 ; bcs */
        d7 = 0u;                                        /* 0x008E84 moveq #$0, d7 */
        d7b = 0u;
    }
    r->d[7] = d7;

    if (d7b < 0x06u) {                                  /* 0x008E86..0x008E8A cmpi.b #$6, d7 ; bcc */
        if ((int16_t)rd16(m, r->a[6] - 0x82u) >= 0)     /* 0x008E8C..0x008E90 tst.w -$82(a6) ; bmi */
            wr16(m, r->a[4], 0x205Fu);                  /* 0x008E92 move.w #$205f, (a4) */
        else
            wr16(m, r->a[4], 0x405Fu);                  /* 0x008E98 move.w #$405f, (a4) */
    } else {
        wr16(m, r->a[4], 0u);                           /* 0x008E9E clr.w (a4) */
    }

    r->a[7] += 4u;                                      /* 0x008EA0 rts */
    return 0;
}
