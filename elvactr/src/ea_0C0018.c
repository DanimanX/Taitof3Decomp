/* ROM 0x0C0018: guard stub of the "$B2(A4)" wrapper family -- returns D0 = 0
 * unless the object's mode word $B2(A4) is the expected value, the $B4(A4)
 * counter is positive and the 0x0C290E helper leaves a non-zero low byte, in
 * which case it tail-jumps into 0x0C2A16.
 *
 *   0C0012  cmpi.w #1,$B2(A4)        (belongs to the caller/previous entry)
 *   0C0018  bne.b 0x0C0032
 *   0C001E  tst.w $B4(A4) ; ble.b 0x0C0032
 *   0C0020  jsr 0x0C290E             (tst.w $30(A4) ; subq.w #5,D0 ; ext.w D0)
 *   0C0026  beq.b 0x0C0032
 *   0C0028  jmp 0x0C2A16             (tst.w $38(A4) ; addq.w #5,D0 ; ext.w D0 ; rts)
 *   0C0032  moveq #0,D0 ; rts        (the moveq #-1 at 0x0C002E is dead: after a jmp)
 *
 * Everything is in D0; A4 is only read, no memory is written. */
#include "ea_auto.h"

int Ea_0C0018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int16_t w;

    /* 0x0C0018 bne.b 0x0C0032: Z is the flag the caller's
     * cmpi.w #1,$B2(A4) at 0x0C0012 left in the SR (r->sr carries the entry
     * SR). Z clear -> not the expected mode -> D0 = 0. */
    if (!(r->sr & 4u))
        goto ret_zero;

    /* 0x0C001A/0x0C001E tst.w $B4(A4) ; ble.b 0x0C0032 */
    w = (int16_t)rd16(m, a4 + 0x00B4u);
    if (w <= 0)
        goto ret_zero;

    /* 0x0C0020 jsr 0x0C290E: tst.w $30(A4) ; subq.w #5,D0 ; ext.w D0 */
    push_long(m, r, 0x0C0026u);
    if (Ea_0C290E(m, r) < 0)
        return -1;

    /* 0x0C0026 beq.b 0x0C0032: Z from the callee's ext.w D0 */
    if ((uint16_t)r->d[0] == 0u)
        goto ret_zero;

    /* 0x0C0028 jmp.l 0x0C2A16 (tail jump, it ends in its own rts):
     * tst.w $38(A4) ; addq.w #5,D0 ; ext.w D0 */
    (void)rd16(m, r->a[4] + 0x0038u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)((uint16_t)r->d[0] + 5u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu);
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;

ret_zero:
    /* 0x0C0032 moveq #0,D0 ; 0x0C0034 rts */
    r->d[0] = 0u;
    r->a[7] = sp + 4u;
    return 0;
}
