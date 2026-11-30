/* ROM 0x0CB4E6: detonation latch for the stage actor at A0: with the +2 word
 * negative, the +0x9C timer positive, +0x66 == 0x350 and a positive descriptor
 * pointer at +0xAE whose +0xC long holds bit 17, it latches A5+0x1C62 /
 * A5+0x34FA / A0+0x84A and arms A5+0x1BC2 and the A5+0x1C00 delay.
 *
 *   0CB4E6  tst.w $2(a0) ; bpl.b 0x0CB52A     (+2 word must be negative)
 *   0CB4EC  tst.l $9c(a0) ; ble.b 0x0CB52A
 *   0CB4F2  cmpi.w #$350,$66(a0) ; bne.w 0x0CB52A
 *   0CB4FC  tst.l $ae(a0) ; ble.b 0x0CB52A
 *   0CB502  move.l ([$ae,a0],$c),d0   full-format memory indirect, index
 *                                      suppressed: [A0+0xAE] + 0x0C
 *   0CB50A  andi.l #$20000,d0 ; beq.b 0x0CB52A
 *   0CB512  st.b $84a(a0) ; st.b $34fa(a5) ; st.b $1c62(a5)
 *   0CB51E  move.w #1,$1bc2(a5) ; move.w #$d40,$1c00(a5)
 *   0CB52A  rts
 *
 * Only callers: 0x0CB4D8 / 0x0CB4E0 inside 0x0CB4C6, with A0 = A5-0x842
 * (= 4077BE) and A0 = A5+0x9A (= 40809A), once A5+0x1BAC passes 0xC10 -- a
 * state traced play never reaches.  Capture: elvactr/work/recipes/0CB4E6.env.
 *
 * Every exit path falls through the single rts, so the return address is
 * always popped.  D0 is the only register modified (and only from 0x0CB502
 * on); no stack frame is built. */
#include "ea_auto.h"

int Ea_0CB4E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    /* 0x0CB4E6 tst.w $2(a0) ; bpl.b 0x0CB52A */
    if ((int16_t)rd16(m, a0 + 0x0002u) >= 0)
        goto out;

    /* 0x0CB4EC tst.l $9c(a0) ; ble.b 0x0CB52A */
    if ((int32_t)rd32(m, a0 + 0x009Cu) <= 0)
        goto out;

    /* 0x0CB4F2 cmpi.w #$350,$66(a0) ; bne.w 0x0CB52A */
    if (rd16(m, a0 + 0x0066u) != 0x0350u)
        goto out;

    /* 0x0CB4FC tst.l $ae(a0) ; ble.b 0x0CB52A */
    if ((int32_t)rd32(m, a0 + 0x00AEu) <= 0)
        goto out;

    /* 0x0CB502 move.l ([$ae,a0],$c),d0 -- extension word 0x0162 is full format
     * with the index suppressed and word base/outer displacements: read the
     * long at A0+0xAE, add 0x0C, then read the long there. */
    d0 = rd32(m, rd32(m, a0 + 0x00AEu) + 0x000Cu);

    /* 0x0CB50A andi.l #$20000,d0 */
    d0 &= 0x00020000u;
    r->d[0] = d0;

    /* 0x0CB510 beq.b 0x0CB52A */
    if (d0 == 0u)
        goto out;

    /* 0x0CB512 st.b $84a(a0) */
    wr8(m, a0 + 0x084Au, 0xFFu);
    /* 0x0CB516 st.b $34fa(a5) */
    wr8(m, a5 + 0x34FAu, 0xFFu);
    /* 0x0CB51A st.b $1c62(a5) */
    wr8(m, a5 + 0x1C62u, 0xFFu);
    /* 0x0CB51E move.w #$1,$1bc2(a5) */
    wr16(m, a5 + 0x1BC2u, 0x0001u);
    /* 0x0CB524 move.w #$d40,$1c00(a5) */
    wr16(m, a5 + 0x1C00u, 0x0D40u);

out:
    /* 0x0CB52A rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
