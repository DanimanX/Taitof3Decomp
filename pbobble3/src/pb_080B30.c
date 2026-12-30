/* ROM 0x080B30: initialize the 6 input/state pointers at A5-0x460..A5-0x44C
 * and increment the step counter at A5-0x448 via 0x080B2A. */
#include "pb_auto.h"

int Pb_080B30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr32(m, a5 - 0x0460u, 0x00407954u);         /* 0x080B30 move.l #$407954,-$460(a5) */
    wr32(m, a5 - 0x045Cu, 0x00407958u);         /* 0x080B38 move.l #$407958,-$45c(a5) */
    wr32(m, a5 - 0x0458u, 0x00407955u);         /* 0x080B40 move.l #$407955,-$458(a5) */
    wr32(m, a5 - 0x0454u, 0x00407959u);         /* 0x080B48 move.l #$407959,-$454(a5) */
    wr32(m, a5 - 0x0450u, 0x00407957u);         /* 0x080B50 move.l #$407957,-$450(a5) */
    wr32(m, a5 - 0x044Cu, 0x0040795Bu);         /* 0x080B58 move.l #$40795b,-$44c(a5) */
    /* 0x080B60 bra.b $80b2a */
    wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080B2A addq.w #1,-$448(a5) */
    r->a[7] = sp + 4u;                          /* 0x080B2E rts */
    return 0;
}
