/* ROM 0x0E94FC: free every block whose 16-bit id (word at +0xC) matches D0.w.
 * Start at the list head 0x410000 and follow the +8 "next" pointers; when the
 * id matches, queue the Line-A 0xA051 release of the payload at +0x10 and
 * restart the walk. The walk ends (rts) at a block whose +8 pointer is null.
 *
 *   0E94FC  lea.l $410000.l,a0
 *   0E9502  cmp.w $c(a0),d0 ; beq 0E9514
 *   0E9508  move.l $8(a0),d1 ; beq 0E9512 (rts)
 *   0E950E  movea.l d1,a0 ; bra 0E9502
 *   0E9514  pea.l $10(a0) ; dc.w $a051 ; addq.l #4,a7 ; bra 0E94FC
 *
 * Only the not-found walk is captured (the captured chain 0x410000 ->
 * 0x410040 -> 0x410080 -> 0 never matches D0, so the loop ends with rts);
 * the 0xA051 release path at 0x0E9514 has no capture yet. */
#include "bb_auto.h"

int Bb_0E94FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00410000u;                 /* 0x0E94FC lea $410000.l,a0 */
    uint16_t d0 = (uint16_t)r->d[0];

    for (;;) {
        if (rd16(m, a0 + 0x0Cu) == d0) {       /* 0x0E9502 cmp.w $c(a0),d0 */
            /* 0x0E9506 beq 0x0E9514: match. 0x0E9514 pea.l $10(a0) ;
             * 0x0E9518 dc.w $a051 (free the payload) ; 0x0E951C addq.l #4,a7 ;
             * 0x0E951E bra 0x0E94FC. 0x0E9514 (no capture reaches it yet,
             * not counted): the 0xA051 Line-A release and the restart. */
            return -1;
        }
        r->d[1] = rd32(m, a0 + 8u);            /* 0x0E9508 move.l $8(a0),d1 */
        if (r->d[1] == 0u) {                   /* 0x0E950C beq 0x0E9512 */
            r->a[7] += 4u;                     /* 0x0E9512 rts */
            return 0;
        }
        a0 = r->d[1];                          /* 0x0E950E movea.l d1,a0 */
        /* 0x0E9510 bra 0x0E9502: A0 advances (compared in the capture). */
        r->a[0] = a0;
    }
}
