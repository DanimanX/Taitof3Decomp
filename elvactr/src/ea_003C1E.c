/* ROM 0x003C1E: load the longword pointed to by A3, keep it in A3 and store it
 * into the object field at 0x1C(A4). A pure tail-branch into a shared exit:
 *
 *   003C1E  movea.l (a3),a3        ; A3 = long at A3
 *   003C20  bra.w   $3DBE          ; base = extension word at 0x003C22
 *   003DBE  move.l  a3,($1C,a4)    ; write it to A4+0x1C
 *   003DC2  rts
 *
 * Only A3 and the long at 0x1C(a4) change; the rts pops the return address. */
#include "ea_auto.h"

int Ea_003C1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = rd32(m, r->a[3]);                /* 0x003C1E movea.l (a3),a3 */
    uint32_t a4 = r->a[4];

    r->a[3] = a3;                                  /* 0x003C1E */
    wr32(m, a4 + 0x001Cu, a3);                     /* 0x003DBE move.l a3,($1C,a4) */
    r->a[7] = r->a[7] + 4u;                        /* 0x003DC2 rts */
    return 0;
}
