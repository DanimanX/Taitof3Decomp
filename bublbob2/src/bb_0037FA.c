/* ROM 0x0037FA: populate object slots starting at A5-0x6BB8 (stride 0x20)
 * from the ROM descriptor table at 0x003838 until a zero word terminator. */
#include "bb_auto.h"

int Bb_0037FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[5] - 0x6BB8u;           /* 0x0037FA lea -$6bb8(a5),a6 */
    uint32_t a0 = 0x00003838u;                 /* 0x0037FE lea $3838(pc),a0 */
    uint16_t d0;

    for (;;) {
        d0 = rd16(m, a0);                      /* 0x003802 move.w (a0)+,d0 */
        a0 += 2u;
        if (d0 == 0u)                          /* 0x003804 beq */
            break;
        wr8(m, a6 + 0x00u, 0x84u);             /* 0x003806 move.b #$84,(a6) */
        wr16(m, a6 + 0x04u, d0);               /* 0x00380A move.w d0,4(a6) */
        wr16(m, a6 + 0x10u, 0u);               /* 0x00380E move.w #0,$10(a6) */
        wr16(m, a6 + 0x12u, 0u);               /* 0x003814 move.w #0,$12(a6) */
        wr8(m, a6 + 0x0Eu, 0u);                /* 0x00381A move.b #0,$e(a6) */
        wr16(m, a6 + 0x06u, rd16(m, a0));      /* 0x003820 move.w (a0)+,6(a6) */
        a0 += 2u;
        wr16(m, a6 + 0x0Au, rd16(m, a0));      /* 0x003824 move.w (a0)+,$a(a6) */
        a0 += 3u;                              /* 0x003828 adda.w #1,a0 */
        wr8(m, a6 + 0x0Eu, rd8(m, a0));        /* 0x00382C move.b (a0)+,$e(a6) */
        a0 += 1u;
        a6 += 0x20u;                           /* 0x003830 adda.w #$20,a6 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[6] = a6;
    r->a[7] += 4u;                             /* 0x003836 rts */
    return 0;
}
