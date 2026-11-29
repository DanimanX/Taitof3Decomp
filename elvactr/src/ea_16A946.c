/* ROM 0x16A946: point the object's sprite-descriptor field A4+0xF2 at the
 * descriptor record at ROM 0x0003731E. Two instructions, no register touched:
 *
 *   16A946  move.l #$3731E,$f2(a4)   (29 7C 0003731E 00F2)
 *   16A94E  rts                      (4E 75)
 *
 * The per-frame draw helper at 0x16A19C does
 *   movea.l $f2(a4),a0 ; tst.l a0 ; beq.w $16A234
 * then sizes the box from the record's two leading words — ($2(a0)+1)<<3 wide,
 * ((a0)+1)<<4 high — and queues the record into the display list (0x16A1DE..
 * 0x16A230). So A4+0xF2 is the object's current sprite/box descriptor pointer
 * and this stub swaps it to the 3x4-tile record at 0x3731E. Sibling stubs in
 * the same family write the same field: 0x16A90A -> 0x372CA, 0x16A982 -> 0. */
#include "ea_auto.h"

int Ea_16A946(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr32(m, a4 + 0x00F2u, 0x0003731Eu);            /* 0x16A946 move.l #$3731E,$f2(a4) */
    r->a[7] = sp + 4u;                             /* 0x16A94E rts */
    return 0;
}
