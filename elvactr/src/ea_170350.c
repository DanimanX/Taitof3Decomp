/* ROM 0x170350: pick the HUD text row for the object at A0 -- scan the
 * 0x12-byte rows at 0x1703D2 while (A0) exceeds the row's key, take the
 * word at row+4+2*(word at A0+6) as an index, scale it by 0x11 and use
 * 0x170451 + that as the source string. The destination is
 * 0x61C000 + word(2*D3.w + (D2.w<<7)), and the attribute passed to
 * 0x0069F4 in its third stack slot is D4.w, which the routine pushes
 * itself two instructions before the two real arguments. */
#include "ea_auto.h"

int Ea_170350(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0], a1;

    /* 0x170350 lea.l $1703d2(pc),a1 */
    a1 = 0x001703D2u;

    /* 0x170356..0x170362: skip rows whose key is below (A0) */
    for (;;) {
        d0 = rd32(m, a0);
        if ((int32_t)d0 <= (int32_t)rd32(m, a1)) /* 0x170358 ble.w $170364 */
            break;
        a1 += 0x12u;                             /* 0x17035E lea $12(a1),a1 */
    }

    /* 0x170364 move.w $6(a0),d0 ; 0x170368 move.w $4(a1,d0.w),d0 */
    d0 = set_word(d0, rd16(m, a0 + 0x6u));
    d0 = set_word(d0, rd16(m, a1 + 0x4u +
                           (uint32_t)(int32_t)(int16_t)d0 * 2u));

    /* 0x17036C lea.l $170451(pc),a1 ; 0x170372 mulu.w #$11,d0 ;
     * 0x170376 adda.w d0,a1 */
    a1 = 0x00170451u;
    d0 = (uint32_t)(uint16_t)d0 * 0x11u;
    a1 += (uint32_t)(int32_t)(int16_t)d0;

    /* 0x170378 movem.l d2-d3,-(a7) */
    push_long(m, r, d3);
    push_long(m, r, d2);
    /* 0x17037C move.w d4,-(a7): the attribute slot 0x10(a6) of 0x0069F4 */
    push_word(m, r, (uint16_t)d4);

    /* 0x17037E lsl.w #$7,d2 ; 0x170380 add.w d3,d3 ; 0x170382 add.w d2,d3 ;
     * 0x170384 ext.l d3 ; 0x170386 addi.l #$61c000,d3 */
    d2 = (uint16_t)((uint16_t)d2 << 7);
    d3 = (uint16_t)((uint16_t)d3 + (uint16_t)d3);
    d3 = (uint16_t)((uint16_t)d3 + (uint16_t)d2);
    d3 = (uint32_t)(int32_t)(int16_t)d3;
    d3 += 0x0061C000u;

    /* 0x17038C..0x170390: 0x0069F4(row, dest, attr) */
    r->a[1] = a1;
    push_long(m, r, d3);
    push_long(m, r, a1);
    push_long(m, r, 0x00170396u);
    Ea_0069F4(m, r);

    /* 0x170396 lea.l $a(a7),a7 */
    r->a[7] = sp - 8u;
    /* 0x17039A movem.l (a7)+,d2-d3 */
    d2 = rd32(m, r->a[7]);
    d3 = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                           /* 0x17039E rts */

    r->d[2] = d2;
    r->d[3] = d3;
    return 0;
}
