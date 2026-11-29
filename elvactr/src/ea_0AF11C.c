/* ROM 0x0AF11C: "step down / land" state of an AI object (A4). It asks
 * 0x0AEF0C whether the probe box under the object is still clear; if it is
 * (D0.w == 0) the state just tails out at 0x0AF118 (`jmp $3FDE.w`). Otherwise
 * it asks 0x00471A for the followed player's column (D1.w) and compares it
 * with A4+0x4A:
 *
 *   0AF11C  bsr.w $aef0c ; tst.w d0 ; beq 0AF118 (jmp $3fde.w)
 *   0AF124  jsr $471a.w ; d1.w -= $4a(a4) ; if negative neg.w d1
 *   0AF130  cmpi.w #$10,d1 ; ble 0AF140
 *   0AF136  long 0x0AF5CC -> +0x1C ; bra 0AF150
 *   0AF140  long 0x1C000 -> +0x64 ; long 0x0AF674 -> +0x1C
 *   0AF150  A0 = A4+0x34 ; +0x20 = A0 ; word 0 -> +0x44 ; jmp $3fde.w
 *
 * Both paths end in the tail jump, which is where the capture stops; the
 * return address pushed by the caller is never popped (jmp, not rts). */
#include "ea_auto.h"

int Ea_0AF11C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d1;

    push_long(m, r, 0x000AF120u);                      /* 0x0AF11C bsr.w $aef0c */
    Ea_0AEF0C(m, r);
    if ((uint16_t)r->d[0] == 0u)                       /* 0x0AF120 tst.w d0 ; beq */
        return 0;                                      /* 0x0AF118 jmp $3fde.w */

    push_long(m, r, 0x000AF128u);                      /* 0x0AF124 jsr $471a.w */
    Ea_00471A(m, r);

    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x4Au))); /* 0x0AF128 */
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d1 < 0) {                   /* 0x0AF12C bge */
        d1 = set_word(d1, (uint16_t)(0u - (uint16_t)d1)); /* 0x0AF12E neg.w d1 */
        r->d[1] = d1;
    }
    if ((int16_t)(uint16_t)d1 > 0x0010) {              /* 0x0AF130 cmpi.w #$10 ; bgt */
        wr32(m, a4 + 0x1Cu, 0x000AF5CCu);              /* 0x0AF136 */
    } else {
        wr32(m, a4 + 0x64u, 0x0001C000u);              /* 0x0AF140 move.l #$1c000,$64(a4) */
        wr32(m, a4 + 0x1Cu, 0x000AF674u);              /* 0x0AF148 */
    }

    r->a[0] = a4 + 0x34u;                              /* 0x0AF150 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                       /* 0x0AF154 */
    wr16(m, a4 + 0x44u, 0u);                            /* 0x0AF158 clr.w $44(a4) */
    return 0;                                           /* 0x0AF15C jmp $3fde.w */
}
