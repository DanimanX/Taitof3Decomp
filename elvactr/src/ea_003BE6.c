/* ROM 0x003BE6: read one script longword (opcode) from the stream at A3 into D0,
 * hand it to the 0x003DC4 command check, store it in the field at A4+0x0C, then
 * commit the advanced stream pointer A3 to A4+0x1C and return:
 *
 *   003BE6  move.l (a3)+,d0      ; opcode = *A3++ (post-increment)
 *   003BE8  bsr.w  0x003DC4      ; if D0 == 0x3B96 -> word 1 at A4+0x44
 *   003BEC  move.l d0,0xC(a4)    ; keep the opcode
 *   003BF0  bra.w  0x003DBE
 *   003DBE  move.l a3,0x1C(a4)   ; save the advanced stream pointer
 *   003DC2  rts
 *
 * D0 and A3 are the only registers that change (A3 += 4, A4 untouched). */
#include "ea_auto.h"

int Ea_003BE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0;

    /* 0x003BE6 move.l (a3)+, d0 */
    d0 = rd32(m, r->a[3]);
    r->a[3] = r->a[3] + 4u;
    r->d[0] = d0;

    /* 0x003BE8 bsr.w 0x003DC4 (callee pops its own return address) */
    push_long(m, r, 0x003BECu);
    Ea_003DC4(m, r);

    /* 0x003BEC move.l d0, 0xC(a4) */
    wr32(m, r->a[4] + 0x0Cu, r->d[0]);

    /* 0x003BF0 bra.w 0x003DBE -> 0x003DBE move.l a3, 0x1C(a4) */
    wr32(m, r->a[4] + 0x1Cu, r->a[3]);

    /* 0x003DC2 rts */
    r->a[7] = sp + 4u;
    return 0;
}
