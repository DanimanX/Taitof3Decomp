/* ROM 0x0BF4B6: gate for the object at A4. Returns 0 and touches nothing while
 * the A5+0x1BEE / A5+0x1C30 flags are set, and returns -1 after clearing the
 * A4+0x52 / A4+0x56 pair when the A4+0x56 timer has run down or the object is
 * rejected. The reject test is the ROM bound pair at 0xBF4B2 {0, 0xE7} applied
 * to A4+0xE4 + A4+0xA4 - (A5+0x1BCA) — bypassed when the object is "behind"
 * (A4+0xAE pointer > 0, A4 word/long negative) and the 0x100 flag is set in
 * the (*(A4+0xAE) + 0xC). Surviving that, D4 = 0x35/0x6D comes from the sign
 * of A4+0x82A and D0 = max(A4+0xF4, A4+0xEC) + (A4+0xA4 - 0x1BC6 + 0x1BCC +
 * 0x1C10) - A4+0x68; a D0 still below D4 returns 0, otherwise the object is
 * dropped. */
#include "ea_auto.h"

int Ea_0BF4B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w;
    uint32_t acc;

    /* 0x0BF4B6 tst.w $1bee(a5) ; 0x0BF4BA bne.w $bf542 */
    if (rd16(m, a5 + 0x1BEEu) != 0u) goto ret_zero;
    /* 0x0BF4BE tst.w $1c30(a5) ; 0x0BF4C2 bne.w $bf542 */
    if (rd16(m, a5 + 0x1C30u) != 0u) goto ret_zero;
    /* 0x0BF4C6 tst.l $56(a4) ; 0x0BF4CA ble.w $bf55c */
    if ((int32_t)rd32(m, a4 + 0x56u) <= 0) goto expired;

    /* 0x0BF4CE move.w $e4(a4),d0 ; 0x0BF4D2 add.w $a4(a4),d0 ;
     * 0x0BF4D6 sub.w $1bca(a5),d0 — .w ops, D0's high word is untouched. */
    w = (uint16_t)(rd16(m, a4 + 0xE4u) + rd16(m, a4 + 0xA4u));
    w = (uint16_t)(w - rd16(m, a5 + 0x1BCAu));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;

    /* 0x0BF4DA cmp.w $bf4b2(pc),d0 ; 0x0BF4DE bgt.b $bf500 */
    if ((int16_t)w > (int16_t)rd16(m, 0x0BF4B2u)) goto range_check;
    /* 0x0BF4E0 tst.l $ae(a4) ; 0x0BF4E4 ble.b $bf500 */
    if ((int32_t)rd32(m, a4 + 0xAEu) <= 0) goto range_check;
    /* 0x0BF4E6 tst.w $2(a4) ; 0x0BF4EA bpl.b $bf500 */
    if ((int16_t)rd16(m, a4 + 2u) >= 0) goto range_check;
    /* 0x0BF4EC tst.w (a4) ; 0x0BF4EE bpl.b $bf500 */
    if ((int16_t)rd16(m, a4) >= 0) goto range_check;
    /* 0x0BF4F0 move.l ([$ae,a4],$c),d1: load the pointer at A4+0xAE, add 0xC */
    r->d[1] = rd32(m, rd32(m, a4 + 0xAEu) + 0x0Cu);
    /* 0x0BF4F8 andi.l #$100,d1 ; 0x0BF4FE bne.b $bf508 */
    r->d[1] &= 0x100u;
    if (r->d[1] != 0u) goto ready;

range_check:
    /* 0x0BF500 cmp2.w $bf4b2(pc),d0: C set when D0.w is outside the signed
     * bound pair {lo,hi} = words at 0xBF4B2 / 0xBF4B4. The PC base of the
     * (d16,PC) operand is the displacement word at 0xBF504, so the table
     * starts at 0xBF4B2 (capstone prints 0xBF4B0, two bytes short). */
    if ((int16_t)w < (int16_t)rd16(m, 0x0BF4B2u) ||
        (int16_t)w > (int16_t)rd16(m, 0x0BF4B4u)) goto drop_hard;

ready:
    /* 0x0BF508 moveq #$35,d4 ; 0x0BF50A tst.w $82a(a4) ;
     * 0x0BF50E bmi.b $bf512 ; 0x0BF510 moveq #$6d,d4 */
    r->d[4] = 0x35u;
    if ((int16_t)rd16(m, a4 + 0x82Au) >= 0) r->d[4] = 0x6Du;

    /* 0x0BF512 move.w $f4(a4),d0 ; 0x0BF516 cmp.w $ec(a4),d0 ;
     * 0x0BF51A bge.b $bf520 ; 0x0BF51C move.w $ec(a4),d0 */
    w = rd16(m, a4 + 0xF4u);
    if ((int16_t)w < (int16_t)rd16(m, a4 + 0xECu)) w = rd16(m, a4 + 0xECu);
    /* 0x0BF520 ext.l d0 */
    acc = (uint32_t)(int32_t)(int16_t)w;
    r->d[0] = acc;

    /* 0x0BF522 move.w $a4(a4),d1 ; 0x0BF526 sub.w $1bc6(a5),d1 ;
     * 0x0BF52A add.w $1bcc(a5),d1 ; 0x0BF52E add.w $1c10(a5),d1 ;
     * 0x0BF532 ext.l d1 */
    w = rd16(m, a4 + 0xA4u);
    w = (uint16_t)(w - rd16(m, a5 + 0x1BC6u));
    w = (uint16_t)(w + rd16(m, a5 + 0x1BCCu));
    w = (uint16_t)(w + rd16(m, a5 + 0x1C10u));
    r->d[1] = (uint32_t)(int32_t)(int16_t)w;

    /* 0x0BF534 add.l d1,d0 */
    acc += r->d[1];
    /* 0x0BF536 move.w $68(a4),d1 ; 0x0BF53A ext.l d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x68u);
    /* 0x0BF53C sub.l d1,d0 */
    acc -= r->d[1];
    r->d[0] = acc;

    /* 0x0BF53E cmp.l d4,d0 ; 0x0BF540 bge.b $bf546 */
    if ((int32_t)acc >= (int32_t)r->d[4]) goto drop_hard;

ret_zero:
    /* 0x0BF542 moveq #$0,d0 ; 0x0BF544 rts */
    r->d[0] = 0u;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);   /* N=0 Z=1 V=0 C=0 */
    r->a[7] = sp + 4u;
    return 0;

drop_hard:
    /* 0x0BF546 clr.l $52(a4) ; 0x0BF54A clr.l $56(a4) */
    wr32(m, a4 + 0x52u, 0u);
    wr32(m, a4 + 0x56u, 0u);
    /* 0x0BF54E bsr.w $bee60 */
    push_long(m, r, 0x0BF552u);
    Ea_0BEE60(m, r);
    /* 0x0BF552 jsr $c38f0.l */
    push_long(m, r, 0x0BF558u);
    Ea_0C38F0(m, r);
    /* 0x0BF558 moveq #$ff,d0 ; 0x0BF55A rts */
    r->d[0] = 0xFFFFFFFFu;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);   /* N=1 Z=0 V=0 C=0 */
    r->a[7] = sp + 4u;
    return 0;

expired:
    /* 0x0BF55C clr.l $52(a4) ; 0x0BF560 clr.l $56(a4) */
    wr32(m, a4 + 0x52u, 0u);
    wr32(m, a4 + 0x56u, 0u);
    /* 0x0BF564 moveq #$ff,d0 ; 0x0BF566 rts */
    r->d[0] = 0xFFFFFFFFu;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);   /* N=1 Z=0 V=0 C=0 */
    r->a[7] = sp + 4u;
    return 0;
}
