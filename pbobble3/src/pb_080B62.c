/* ROM 0x080B62: assign 2P-swapped input pointers at A5-0x0460..A5-0x044C and increment A5-0x0448. */
#include "pb_auto.h"

int Pb_080B62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0460u, 0x00407958u);             /* 0x080B62 move.l #$407958, -$460(a5) */
    wr32(m, a5 - 0x045Cu, 0x00407954u);             /* 0x080B6A move.l #$407954, -$45c(a5) */
    wr32(m, a5 - 0x0458u, 0x00407959u);             /* 0x080B72 move.l #$407959, -$458(a5) */
    wr32(m, a5 - 0x0454u, 0x00407955u);             /* 0x080B7A move.l #$407955, -$454(a5) */
    wr32(m, a5 - 0x0450u, 0x0040795Bu);             /* 0x080B82 move.l #$40795b, -$450(a5) */
    wr32(m, a5 - 0x044Cu, 0x00407957u);             /* 0x080B8A move.l #$407957, -$44c(a5) */
    wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080B92..0x080B2A bra.b $80b2a ; addq.w #$1, -$448(a5) */
    r->a[7] += 4u;                                  /* 0x080B2E rts */
    return 0;
}
