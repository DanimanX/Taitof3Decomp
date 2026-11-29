/* ROM 0x003C80: script-opcode handler (object field setter). It copies the two
 * words that follow the opcode in the A3 stream into obj+0x88 and obj+0x8A,
 * then tail-jumps to the shared epilogue at 0x3DBE, which stores the advanced
 * stream pointer in obj+0x1C and returns:
 *
 *   003C80  395B0088   move.w (a3)+,$88(a4)
 *   003C84  395B008A   move.w (a3)+,$8a(a4)
 *   003C88  60000134   bra.w  $3dbe
 *   003DBE  294B001C   move.l a3,$1c(a4)      <- shared tail
 *   003DC2  4E75       rts
 *
 * No flags are read; every other register is untouched. */
#include "ea_auto.h"

int Ea_003C80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = rd16(m, a3);                               /* 0x003C80 move.w (a3)+,$88(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x0088u, w);

    w = rd16(m, a3);                               /* 0x003C84 move.w (a3)+,$8a(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x008Au, w);

    wr32(m, a4 + 0x001Cu, a3);                     /* 0x003C88 bra.w 0x003DBE -> 0x003DBE move.l a3,$1c(a4) */

    r->a[3] = a3;
    r->a[7] += 4u;                                 /* 0x003DC2 rts pops the return address */
    return 0;
}
