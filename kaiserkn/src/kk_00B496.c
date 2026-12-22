/* ROM 0x00B496: format 32-bit unsigned D0 as 6 big-endian 16-bit sprite/tile digits (0x133B+'0', leading zeros as 0) at (A0)+. */
#include "kk_auto.h"

int Kk_00B496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t entry = r->pc;
    uint32_t d7 = r->d[0];                                         /* 0x00B49A move.l d0,d7 */
    uint32_t a0 = r->a[0];
    uint16_t d6_w = 5u;                                            /* 0x00B49C moveq #$5,d6 */
    uint16_t d5_w = 0xFFFFu;                                       /* 0x00B49E moveq #$ff,d5 ; 0x00B4A0 bra.b $b4bc */
    uint16_t d0_w;

    if (entry == 0x00B4A2u) {                                      /* 5 digits */
        d7 = (uint16_t)r->d[0];                                    /* 0x00B4A6 moveq #$0,d7 ; 0x00B4A8 move.w d0,d7 */
        d6_w = 4u;                                                 /* 0x00B4AA moveq #$4,d6 ; 0x00B4AC moveq #$ff,d5 ; 0x00B4AE bra.b $b4bc */
    }
    if (entry == 0x00B4B0u) {                                      /* 3 digits */
        d7 = (uint16_t)r->d[0];                                    /* 0x00B4B4 moveq #$0,d7 ; 0x00B4B6 move.w d0,d7 */
        d6_w = 2u;                                                 /* 0x00B4B8 moveq #$2,d6 ; 0x00B4BA moveq #$ff,d5 */
    }
    r->a[7] = sp - 16u;                                            /* 0x00B496, 0x00B4A2, 0x00B4B0 movem.l d4-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);

    do {
        uint32_t divisor = rd32(m, 0x0000B47Eu + (uint32_t)(int32_t)(int16_t)d6_w * 4u); /* 0x00B4BC divu.l $b47c(pc,d6.w*4),d7 */
        uint32_t q = d7 / divisor;
        uint32_t rem = d7 % divisor;

        d7 = q;
        d0_w = (uint16_t)d7;                                       /* 0x00B4C2 move.w d7,d0 */
        if (d0_w == 0u && d5_w != 0u) {                            /* 0x00B4C4..0x00B4C8 */
            wr16(m, a0, 0u);                                       /* 0x00B4CA clr.w (a0)+ */
            a0 += 2u;                                              /* 0x00B4CC bra.b $b4d6 */
        } else {
            d5_w = 0u;                                             /* 0x00B4CE moveq #$0,d5 */
            d0_w = (uint16_t)(d0_w + 0x133Bu);                     /* 0x00B4D0 addi.w #$133b,d0 */
            wr16(m, a0, d0_w);                                     /* 0x00B4D4 move.w d0,(a0)+ */
            a0 += 2u;
        }
        d7 = rem;                                                  /* 0x00B4D6 move.l d4,d7 */
        d6_w = (uint16_t)(d6_w - 1u);                              /* 0x00B4D8 subq.w #$1,d6 */
    } while (d6_w != 0u);                                          /* 0x00B4DA bne.b $b4bc */

    d0_w = (uint16_t)((uint16_t)d7 + 0x133Bu);                     /* 0x00B4DC..0x00B4DE */
    wr16(m, a0, d0_w);                                             /* 0x00B4E2 move.w d0,(a0)+ */
    a0 += 2u;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    r->a[0] = a0;

    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x00B4E4 movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->pc = rd32(m, sp);
    r->a[7] = sp + 4u;                                             /* 0x00B4E8 rts */
    return 0;
}
