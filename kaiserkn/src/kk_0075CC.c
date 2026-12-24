/* ROM 0x0075CC: queue sprite element via 0x003E34 with tile code 0x12AE + table[d0.w]. */
#include "kk_auto.h"

int Kk_0075CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w;
    uint16_t d5_w;

    if ((rd8(m, a5 + 0x45B4u) & 0x80u) != 0u) {                    /* 0x0075CC tst.b $45b4(a5) ; 0x0075D0 bmi.b $75ea ; 0x0075EA rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }

    d0_w = (uint16_t)(int16_t)(int8_t)rd8(
        m, (uint32_t)(0x000075EC + (int32_t)(int16_t)r->d[0]));    /* 0x0075D2 move.b $75ec(pc,d0.w),d0 */
    d0_w &= 0x00FFu;                                               /* 0x0075D6 andi.w #$ff,d0 */
    d0_w = (uint16_t)(d0_w + 0x12AEu);                             /* 0x0075DA addi.w #$12ae,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;

    r->d[3] = 0u;                                                  /* 0x0075DE moveq #$0,d3 */
    r->d[4] = 7u;                                                  /* 0x0075E0 moveq #$7,d4 */
    d5_w = (uint16_t)(0x000Au | (uint16_t)r->d[1]);                /* 0x0075E2..0x0075E4 moveq #$a,d5 ; or.w d1,d5 */
    r->d[5] = d5_w;

    push_long(m, r, 0x000075EAu);                                  /* 0x0075E6 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0)
        return -1;

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x0075EA rts */
    return 0;
}
