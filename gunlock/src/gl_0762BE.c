/* ROM 0x0762BE: steer the speed A4+0x64 toward 8*(A4+0x80)+0x8000 (clamped to
 * ±0x28000, then to ±0x8000 after scaling by 1/32) and the vertical rate
 * A4+0x68 toward it by 1/8 of the remaining difference, snapping to the target
 * rate whenever the step does not point at it. */
#include "gl_auto.h"

int Gl_0762BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d3, d5;

    /* 0x0762BE move.l $80(a4),d0 ; 0x0762C2 asl.l #$8,d0 ; 0x0762C4 addi.l #$8000,d0 */
    d0 = (rd32(m, a4 + 0x0080u) << 8) + 0x00008000u;
    /* 0x0762CA cmpi.l #$28000,d0 ; 0x0762D0 ble.b $762d8 ; 0x0762D2 move.l #$28000,d0 */
    if ((int32_t)d0 > (int32_t)0x00028000u)
        d0 = 0x00028000u;
    /* 0x0762D8 cmpi.l #$fffe8000,d0 ; 0x0762DE bge.b $762e6 ; 0x0762E0 move.l #$fffe8000,d0 */
    if ((int32_t)d0 < (int32_t)0xFFFE8000u)
        d0 = 0xFFFE8000u;
    /* 0x0762E6 move.l $64(a4),d5 ; 0x0762EA sub.l d5,d0 ; 0x0762EC asr.l #$5,d0 */
    d5 = rd32(m, a4 + 0x0064u);
    d0 = (uint32_t)((int32_t)(d0 - d5) >> 5);
    /* 0x0762EE cmpi.l #$8000,d0 ; 0x0762F4 ble.b $762fc ; 0x0762F6 move.l #$8000,d0 */
    if ((int32_t)d0 > (int32_t)0x00008000u)
        d0 = 0x00008000u;
    /* 0x0762FC cmpi.l #$ffff8000,d0 ; 0x076302 bge.b $7630a ; 0x076304 move.l #$ffff8000,d0 */
    if ((int32_t)d0 < (int32_t)0xFFFF8000u)
        d0 = 0xFFFF8000u;
    /* 0x07630A move.l d0,d3 ; 0x07630C move.l $68(a4),d1 ; 0x076310 sub.l d1,d0 ;
     * 0x076312 asr.l #$3,d0 ; 0x076314 add.l d0,d1 */
    d3 = d0;
    d1 = rd32(m, a4 + 0x0068u);
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 3);
    d1 = d1 + d0;
    /* 0x076316 bmi.b $7631e ; 0x076318 cmp.l d3,d0 ; 0x07631A ble.b $76324 ;
     * 0x07631C bra.b $76322 / 0x07631E cmp.l d3,d0 ; 0x076320 bge.b $76324 ;
     * 0x076322 move.l d3,d1 */
    if ((int32_t)d1 < 0) {
        if ((int32_t)d0 < (int32_t)d3)
            d1 = d3;                               /* 0x076322 */
    } else {
        if ((int32_t)d0 > (int32_t)d3)
            d1 = d3;                               /* 0x076322 */
    }
    /* 0x076324 move.l d1,$68(a4) ; 0x076328 add.l d1,d5 ; 0x07632A move.l d5,$64(a4) */
    wr32(m, a4 + 0x0068u, d1);
    d5 = d5 + d1;
    wr32(m, a4 + 0x0064u, d5);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = d3;
    r->d[5] = d5;
    r->a[7] = sp + 4u;                             /* 0x07632E rts */
    return 0;
}
