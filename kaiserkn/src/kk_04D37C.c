/* ROM 0x04D37C: initialize particle X direction from scroll threshold (A5+0x615E + 0xA0) vs D2, set handler A6+4 = 0x04D340, and tail-branch to Kk_04D340. */
#include "kk_auto.h"

int Kk_04D37C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d5 = (r->d[5] >> 16) | (r->d[5] << 16);               /* 0x04D37C swap d5 */
    uint16_t d5w = (uint16_t)(d5 & 0xFEFFu);                       /* 0x04D37E andi.w #$feff,d5 */
    uint16_t d6w;
    uint32_t d6;

    d5 = set_word(d5, d5w);
    r->d[1] = 0x00010000u;                                         /* 0x04D382 move.l #$10000,d1 */
    r->d[3] = 0u;                                                  /* 0x04D388 moveq #$0,d3 */

    d6w = (uint16_t)(rd16(m, r->a[5] + 0x615Eu) + 0x00A0u);        /* 0x04D38A..0x04D38E move.w $615e(a5),d6 ; addi.w #$a0,d6 */
    d6 = (uint32_t)d6w << 16;                                      /* 0x04D392..0x04D394 swap d6 ; clr.w d6 */
    r->d[6] = d6;

    if ((int32_t)d6 <= (int32_t)r->d[2]) {                         /* 0x04D396..0x04D398 cmp.l d2,d6 ; bgt.b $4d3a0 */
        d5w = (uint16_t)(d5w + 0x0100u);                           /* 0x04D39A addi.w #$100,d5 */
        d5 = set_word(d5, d5w);
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                   /* 0x04D39E neg.l d0 */
    }

    r->d[5] = (d5 >> 16) | (d5 << 16);                             /* 0x04D3A0 swap d5 */
    wr32(m, r->a[6] + 4u, 0x0004D340u);                            /* 0x04D3A2 move.l #$4d340,$4(a6) */
    return Kk_04D340(m, r);                                        /* 0x04D3AA bra.b $4d340 */
}
