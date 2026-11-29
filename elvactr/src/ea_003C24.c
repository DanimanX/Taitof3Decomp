/* ROM 0x003C24: script-opcode handler that copies the next three words of the
 * object's A3 script stream into obj+0x70, +0x72 and +0x74, then tail-jumps to
 * the shared epilogue at 0x3DBE, which stores the advanced stream pointer in
 * obj+0x1C and returns:
 *
 *   003C24  395B0070  move.w (a3)+,$70(a4)
 *   003C28  395B0072  move.w (a3)+,$72(a4)
 *   003C2C  395B0074  move.w (a3)+,$74(a4)
 *   003C30  6000018C  bra.w  $3DBE
 *   003DBE  294B001C  move.l a3,$1c(a4)      <- shared tail
 *   003DC2  4E75      rts
 *
 * No flags are read; every register but A3 (advanced by 6) is untouched. */
#include "ea_auto.h"

int Ea_003C24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = rd16(m, a3);                               /* 0x003C24 move.w (a3)+,$70(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x0070u, w);

    w = rd16(m, a3);                               /* 0x003C28 move.w (a3)+,$72(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x0072u, w);

    w = rd16(m, a3);                               /* 0x003C2C move.w (a3)+,$74(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x0074u, w);

    wr32(m, a4 + 0x001Cu, a3);                     /* 0x003C30 bra.w 0x003DBE -> move.l a3,$1c(a4) */

    r->a[3] = a3;
    r->a[7] += 4u;                                 /* 0x003DC2 rts pops the return address */
    return 0;
}
