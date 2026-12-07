/* ROM 0x0C6548: publish the camera offset pair (+0x1C, +0x1E) of the layer
 * block at (A4) selected by D7 (0..3) through the 14-byte-stride PC-relative
 * jump table at 0x0C6552. */
#include "ea_auto.h"

int Ea_0C6548(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    /* 0x0C6548 move.w d7, d0 ; 0x0C654A mulu.w #$e, d0 */
    uint16_t d7w = (uint16_t)r->d[7];
    r->d[0] = (uint32_t)d7w * 0x0Eu;

    /* 0x0C654E jmp $c6552(pc, d0.w) */
    switch (d7w) {
    case 0u:                                            /* 0x0C6552 */
        wr16(m, a5 + 0x1CA0u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7F0Eu, rd16(m, a4 + 0x1Eu));
        break;
    case 1u:                                            /* 0x0C6560 */
        wr16(m, a5 + 0x1CA2u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7F06u, rd16(m, a4 + 0x1Eu));
        break;
    case 2u:                                            /* 0x0C656E */
        wr16(m, a5 + 0x1CA4u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7EFEu, rd16(m, a4 + 0x1Eu));
        break;
    default:                                            /* 0x0C657C */
        wr16(m, a5 + 0x1CA6u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7EF6u, rd16(m, a4 + 0x1Eu));
        break;
    }

    r->a[7] += 4u;                                      /* rts */
    return 0;
}
