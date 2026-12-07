/* ROM 0x0B0078: elevator-assist tail of the object handler at 0x0B0062.
 *
 * It is entered by fallthrough after `cmpi.w #7,D1`, so the entry flags decide
 * everything: `blt` (N^V) returns at once. Otherwise it probes the map grid at
 * the AI object's position through 0x45B2(A4), and when that returns a
 * positive result (1 or 2) it commands the elevator record that 0x45B2 left in
 * A0 toward direction D2:
 *
 *   0B0078  blt.b   0x0B0090           ; from cmpi.w #7,D1
 *   0B007A  jsr     0x45B2             ; D0 = grid/box probe at (A4+0x46,A4+0x4A+1)
 *   0B007E  tst.w   D0 ; ble.b 0x0B0090
 *   0B0082  move.w  D2,-(SP)           ; arg 2 = direction
 *   0B0084  move.w  #0xFFFF,-(SP)      ; arg 1 = command "set direction"
 *   0B0088  jsr     0x0CEDF6           ; A0 = record selected by 0x45B2
 *   0B008E  addq.w  #4,SP              ; callee popped only its return address
 *   0B0090  rts
 *
 * `blt` is the only consumer of the entry CCR; the capture forces SR so both
 * sides of it are exercised. */
#include "ea_auto.h"

int Ea_0B0078(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B0078 blt.b 0x0B0090: N and V left by the caller's cmpi.w #7,D1 */
    if (((r->sr >> 3) & 1u) != ((r->sr >> 1) & 1u))
        goto done;

    push_long(m, r, 0x0B007Eu);                    /* 0x0B007A jsr 0x45B2 */
    if (Ea_0045B2(m, r) != 0) return -1;

    /* 0x0B007E tst.w D0 ; 0x0B0080 ble.b 0x0B0090 */
    if ((int16_t)(uint16_t)r->d[0] <= 0)
        goto done;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0B0082 move.w D2,-(SP) */
    push_word(m, r, 0xFFFFu);                      /* 0x0B0084 move.w #$FFFF,-(SP) */
    push_long(m, r, 0x0B008Eu);                    /* 0x0B0088 jsr 0x0CEDF6 */
    Ea_0CEDF6(m, r);
    r->a[7] += 4u;                                 /* 0x0B008E addq.w #4,SP */

done:
    r->a[7] += 4u;                                 /* 0x0B0090 rts */
    return 0;
}
