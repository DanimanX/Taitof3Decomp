/* ROM 0x03E890: decelerate velocity (+0x18/+0x1C) toward 0 by 1/64 per frame,
 * integrate into position (+0x08/+0x0C), and run sprite/collision tail 0x03F4EA;
 * if 0x03F2E8 signals D7 != 0, switch state (+0x04) to 0x03E8D2 and clear +0x6A. */
#include "gl_auto.h"

int Gl_03E890(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0, d1;

    push_long(m, r, 0x0003E894u);                       /* 0x03E890 jsr $3f2e8(pc) */
    if (Gl_03F2E8(m, r) < 0)
        return -1;

    if ((uint16_t)r->d[7] != 0u) {                      /* 0x03E894 tst.w d7 ; 0x03E896 beq.w $3e8a6 */
        wr32(m, a4 + 0x04u, 0x0003E8D2u);               /* 0x03E89A move.l #$3e8d2, $4(a4) */
        wr16(m, a4 + 0x6Au, 0u);                        /* 0x03E8A2 clr.w $6a(a4) */
    }

    d0 = -(int32_t)rd32(m, a4 + 0x18u);                 /* 0x03E8A6 moveq #$0, d0 ; 0x03E8AA sub.l $18(a4), d0 */
    d1 = -(int32_t)rd32(m, a4 + 0x1Cu);                 /* 0x03E8A8 moveq #$0, d1 ; 0x03E8AE sub.l $1c(a4), d1 */
    d0 >>= 6;                                           /* 0x03E8B2 asr.l #$6, d0 */
    d1 >>= 6;                                           /* 0x03E8B4 asr.l #$6, d1 */
    wr32(m, a4 + 0x18u, (uint32_t)((int32_t)rd32(m, a4 + 0x18u) + d0)); /* 0x03E8B6 add.l d0, $18(a4) */
    wr32(m, a4 + 0x1Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) + d1)); /* 0x03E8BA add.l d1, $1c(a4) */

    d0 = (int32_t)rd32(m, a4 + 0x18u);                  /* 0x03E8BE move.l $18(a4), d0 */
    d1 = (int32_t)rd32(m, a4 + 0x1Cu);                  /* 0x03E8C2 move.l $1c(a4), d1 */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    wr32(m, a4 + 0x08u, (uint32_t)((int32_t)rd32(m, a4 + 0x08u) + d0)); /* 0x03E8C6 add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x0Cu) + d1)); /* 0x03E8CA add.l d1, $c(a4) */

    return Gl_03F4EA(m, r);                             /* 0x03E8CE jmp $3f4ea(pc) */
}
