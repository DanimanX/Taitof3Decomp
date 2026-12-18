/* ROM 0x096E9E: pop two pointers from stack, store A0+5 byte to first and A0+6 scaled duration (negative raw, 0->60, else n*60) word to second. */
#include "kk_auto.h"

int Kk_096E9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2;
    int16_t d0w;
    uint32_t d0;

    a2 = rd32(m, r->a[7]);                                         /* 0x096E9E movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, a2, rd8(m, a0 + 5u));                                   /* 0x096EA0 move.b $5(a0),(a2) */

    a2 = rd32(m, r->a[7]);                                         /* 0x096EA4 movea.l (a7)+,a2 */
    r->a[7] += 4u;

    d0w = (int16_t)(int8_t)rd8(m, a0 + 6u);                        /* 0x096EA6..0x096EAC moveq #$0,d0 ; move.b $6(a0),d0 ; ext.w d0 */
    d0 = (uint16_t)d0w;
    if (d0w >= 0) {                                                /* 0x096EAE bmi.b $96eb8 */
        if (d0w == 0) {                                            /* 0x096EB0 bne.b $96eb4 */
            d0w = 1;                                               /* 0x096EB2 moveq #$1,d0 */
        }
        d0 = (uint32_t)((int32_t)d0w * 0x003C);                    /* 0x096EB4 muls.w #$3c,d0 */
    }

    wr16(m, a2, (uint16_t)d0);                                     /* 0x096EB8 move.w d0,(a2) */
    r->d[0] = d0;
    r->a[2] = a2;
    r->a[7] += 4u;                                                 /* 0x096EBA rts */
    return 0;
}
