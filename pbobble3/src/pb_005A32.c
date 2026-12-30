/* ROM 0x005A32: copy NUL-terminated string from A1 to A0 (unbounded tail of
 * 0x005A16), incrementing D0.w per byte copied, then unlk A6 and rts. */
#include "pb_auto.h"

int Pb_005A32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint8_t ch;

    r->d[6] = 0u;                                       /* 0x005A32 moveq #0,d6 */
    r->d[7] = 0u;                                       /* 0x005A34 moveq #0,d7 */

    for (;;) {                                          /* 0x005A36..0x005A40 */
        ch = rd8(m, a1++);                              /* 0x005A36 move.b (a1)+,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                 /* 0x005A38 beq.b $5a42 */
            break;
        }
        wr8(m, a0++, ch);                               /* 0x005A3A move.b d1,(a0)+ */
        d0 = (uint16_t)(d0 + 1u);                       /* 0x005A3C addq.w #1,d0 */
        /* 0x005A3E sub.w d6,d7 (d6==0, d7==0 -> d7 stays 0, N==0) */
        /* 0x005A40 bpl.b $5a36 (always taken) */
    }

    wr8(m, a0, 0u);                                     /* 0x005A42 clr.b (a0) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x005A44 movem.l (a7)+,d1/d6-d7/a1 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);

    r->a[7] = r->a[6];                                  /* 0x005A48 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                      /* 0x005A4A rts */
    return 0;
}
