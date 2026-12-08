/* ROM 0x02DE44: bump-allocate a 20-byte entry at A5+0x982, storing D3, shifted D0/D1, D5, A0 and tag 0x32542; clamp D0/D1/D2 when the pointer reaches 0x408E88. */
#include "gl_auto.h"

int Gl_02DE44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1 = rd32(m, a5 + 0x0982u);           /* 0x02DE44 movea.l $982(a5),a1 */

    if (a1 >= 0x00408E88u) {                       /* 0x02DE48 cmpa.l #$408e88,a1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu; /* 0x02DE76 move.w #$7ff,d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu; /* 0x02DE7A move.w #$7ff,d1 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu; /* 0x02DE7E move.w #$ffff,d2 */
        r->a[7] = sp + 4u;                         /* 0x02DE82 rts */
        return 0;
    }

    wr16(m, a5 + 0x0986u, (uint16_t)(rd16(m, a5 + 0x0986u) + 1u)); /* 0x02DE50 addq.w #1,$986(a5) */

    {                                              /* 0x02DE54 sub.l -$2968(a5),d0 */
        uint32_t d0 = r->d[0] - rd32(m, a5 - 0x2968u); /* 0x408000-0x2968 = 0x405698 */
        uint32_t d1 = r->d[1];
        d0 = (uint32_t)((int32_t)d0 >> 8);         /* 0x02DE58 asr.l #8,d0 */
        d1 = (uint32_t)((int32_t)d1 >> 8);         /* 0x02DE5A asr.l #8,d1 */
        r->d[0] = d0;
        r->d[1] = d1;
    }

    wr16(m, a1 + 0u, 0u);                          /* 0x02DE5C clr.w (a1)+ */
    wr16(m, a1 + 2u, 0u);                          /* 0x02DE5E clr.w (a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);           /* 0x02DE60 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);           /* 0x02DE62 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);           /* 0x02DE64 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);          /* 0x02DE66 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, r->a[0]);                    /* 0x02DE68 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x00032542u);                /* 0x02DE6A move.l #$32542,(a1)+ */

    r->a[1] = a1 + 20u;                            /* 0x02DE70 move.l a1,$982(a5) */
    wr32(m, a5 + 0x0982u, r->a[1]);
    r->a[7] = sp + 4u;                             /* 0x02DE74 rts */
    return 0;
}
