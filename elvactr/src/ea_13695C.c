/* ROM 0x13695C: turn the 16-bit word at A5+0x3700 into a scaled screen
 * coordinate and poke it once into the 16-bit table at 0x62A430 (walking up)
 * or at 0x62A5D0 (walking down), depending on the flag word at A5-0x7EC2:
 *
 *   13695C  D0.W = (A5+0x3700)
 *   136960  D1 = (A5-0x7EC2) != 0 ? 0x700 : 0x400
 *   136974  D0 = muls.w D1,D0 ; D0 += 0x400 ; asr.l #5,D0 ; eori.w #$3F,D0
 *   13698A  flag == 0:  A0 = 0x62A430 ; D1.W = 0 ; D2.W = D0.W ;
 *                       *A0++ = D2.W   (one dbra pass, D1.W ends -1)
 *   1369A0  flag != 0:  A0 = 0x62A5D0 ; D1.W = 0 ; D2.W = D0.W ;
 *                       *--A0 = D2.W   (one dbra pass, D1.W ends -1)
 *   1369B2  rts
 *
 * Nothing is saved or restored: only D0, D1.W, D2.W and A0 change. */
#include "ea_auto.h"

int Ea_13695C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a0;
    uint32_t dw;
    int32_t  v;

    /* 0x13695C move.w $3700(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 + 0x3700u);

    /* 0x136960 tst.w -$7ec2(a5) ; bne 0x136970 ; move.w #$400,d1 / #$700,d1 */
    if (rd16(m, a5 - 0x7EC2u) != 0u)
        d1 = (d1 & 0xFFFF0000u) | 0x0700u;   /* 0x136970 */
    else
        d1 = (d1 & 0xFFFF0000u) | 0x0400u;   /* 0x136968 */

    /* 0x136974 muls.w d1,d0 : signed 16x16 -> full 32-bit D0 */
    v  = (int32_t)(int16_t)(d0 & 0xFFFFu) * (int32_t)(int16_t)(d1 & 0xFFFFu);
    d0 = (uint32_t)v;

    d0 += 0x400u;                                        /* 0x136976 addi.l #$400 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                   /* 0x13697C asr.l #$5 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 ^ 0x003Fu) & 0xFFFFu); /* 0x13697E eori.w #$3f */

    d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);            /* 0x136994/0x1369AA move.w d0,d2 */

    /* 0x136982 tst.w -$7ec2(a5) selects the table and the walk direction */
    if (rd16(m, a5 - 0x7EC2u) != 0u) {
        /* 0x1369A0 lea $62A5D0,A0 ; D1.W = 0 ; *--A0 = D2.W ; dbra */
        a0 = 0x0062A5D0u;
        d1 = (d1 & 0xFFFF0000u);
        do {
            a0 -= 2u;                                    /* 0x1369AC move.w d2,-(a0) */
            wr16(m, a0, (uint16_t)(d2 & 0xFFFFu));
            dw = ((d1 & 0xFFFFu) - 1u) & 0xFFFFu;         /* 0x1369AE dbra d1 */
            d1 = (d1 & 0xFFFF0000u) | dw;
        } while (dw != 0xFFFFu);
    } else {
        /* 0x13698A lea $62A430,A0 ; D1.W = 0 ; *A0++ = D2.W ; dbra */
        a0 = 0x0062A430u;
        d1 = (d1 & 0xFFFF0000u);
        do {
            wr16(m, a0, (uint16_t)(d2 & 0xFFFFu));        /* 0x136996 move.w d2,(a0)+ */
            a0 += 2u;
            dw = ((d1 & 0xFFFFu) - 1u) & 0xFFFFu;         /* 0x136998 dbra d1 */
            d1 = (d1 & 0xFFFF0000u) | dw;
        } while (dw != 0xFFFFu);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                       /* 0x1369B2 rts pops the return address */
    return 0;
}
