/* ROM 0x02D544: queue 0x32542 sprite entry into list at -0x0F90(A5) */
#include "gl_auto.h"

int Gl_02D544(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x0F90u);                /* 0x02D544 movea.l -$f90(a5), a1 */

    r->a[1] = a1;
    if (a1 >= 0x00407576u) {                            /* 0x02D548 cmpa.l #$407576, a1 ; bcc.b $2d576 */
        /* 0x02D576 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x0F8Cu,
         (uint16_t)(rd16(m, a5 - 0x0F8Cu) + 1u));       /* 0x02D550 addq.w #$1, -$f8c(a5) */
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02D554 sub.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x02D558 asr.l #$8, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);        /* 0x02D55A asr.l #$8, d1 */

    wr16(m, a1, 0u);                                    /* 0x02D55C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                                    /* 0x02D55E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02D560 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02D562 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02D564 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02D566 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02D568 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032542u);                           /* 0x02D56A move.l #$32542, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x0F90u, a1);                          /* 0x02D570 move.l a1, -$f90(a5) */
    r->a[7] += 4u;                                      /* 0x02D574 rts */
    return 0;
}
