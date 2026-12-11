/* ROM 0x0A670A: advance -$10(A2) particle slots at 0x413008 (0x20-byte stride), integrating velocity and gravity while slot+0x10 != 0xFF. */
#include "gl_auto.h"

int Gl_0A670A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d7;

    r->a[7] = sp - 20u;                                 /* 0x0A670A movem.l d5-d7/a2-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    wr32(m, r->a[7] + 16u, r->a[3]);

    d7 = rd16(m, r->a[2] - 0x10u);                      /* 0x0A670E move.w -$10(a2), d7 */
    if (d7 != 0u) {                                     /* 0x0A6712 beq.b $a675e */
        uint32_t a3 = 0x00413008u;                      /* 0x0A6716 lea.l $413008.l, a3 */
        uint16_t d6 = 0u;                               /* 0x0A671C moveq #$0, d6 */
        d7--;                                           /* 0x0A6714 subq.w #$1, d7 */
        for (;;) {
            uint32_t slot = a3 + (uint32_t)(int32_t)(int16_t)d6;
            if (rd16(m, slot + 0x10u) != 0x00FFu) {     /* 0x0A671E cmpi.w #$ff, $10(a3, d6.w) */
                uint32_t vx = rd32(m, slot + 0x18u) + 1u; /* 0x0A6726 addq.l #$1, $18(a3, d6.w) */
                wr32(m, slot + 0x18u, vx);
                uint32_t dx = rd32(m, slot + 0x08u) + vx; /* 0x0A672A..0x0A672E */
                wr32(m, slot + 0x08u, dx);
                wr32(m, slot + 0x00u, rd32(m, slot + 0x00u) + dx); /* 0x0A6732..0x0A6736 */

                uint32_t vy = rd32(m, slot + 0x1Cu) - 3u; /* 0x0A673A addi.l #$fffffffd, $1c(a3, d6.w) */
                wr32(m, slot + 0x1Cu, vy);
                uint32_t dy = rd32(m, slot + 0x0Cu) + vy; /* 0x0A6742..0x0A6746 */
                wr32(m, slot + 0x0Cu, dy);
                wr32(m, slot + 0x04u, rd32(m, slot + 0x04u) + dy); /* 0x0A674A..0x0A674E */

                wr16(m, slot + 0x10u, (uint16_t)(rd16(m, slot + 0x10u) + 3u)); /* 0x0A6752 addq.w #$3, $10(a3, d6.w) */
            }
            d6 = (uint16_t)(d6 + 0x20u);                /* 0x0A6756 addi.w #$20, d6 */
            if (d7 == 0u)                               /* 0x0A675A dbra d7, $a671e */
                break;
            d7--;
        }
    }

    r->d[5] = rd32(m, r->a[7] + 0u);                    /* 0x0A675E movem.l (a7)+, d5-d7/a2-a3 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[3] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x0A6762 rts */
    return 0;
}
