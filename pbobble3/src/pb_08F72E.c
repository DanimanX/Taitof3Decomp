/* ROM 0x08F72E: reset mode/state fields at A5-0x46C, 0x41F76C, and A5+0x2FD6..0x2FE3. */
#include "pb_auto.h"

int Pb_08F72E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x046Cu, 0x0001u);                 /* 0x08F72E move.w #$1, -$46c(a5) */
    wr16(m, 0x0041F76Cu, 0x0001u);                  /* 0x08F734 move.w #$1, $41f76c.l */
    wr16(m, a5 + 0x2FDCu, 0x0000u);                 /* 0x08F73C clr.w $2fdc(a5) */
    wr32(m, a5 + 0x2FD6u, 0x0008F9FCu);             /* 0x08F740 move.l #$8f9fc, $2fd6(a5) */
    wr16(m, a5 + 0x2FDAu, 0x0000u);                 /* 0x08F748 clr.w $2fda(a5) */
    wr8(m, a5 + 0x2FE0u, 0x00u);                    /* 0x08F74C sf.b $2fe0(a5) */
    wr8(m, a5 + 0x2FE3u, 0x00u);                    /* 0x08F750 sf.b $2fe3(a5) */
    wr8(m, a5 + 0x2FE1u, 0x00u);                    /* 0x08F754 clr.b $2fe1(a5) */
    wr8(m, a5 + 0x2FE2u, 0x00u);                    /* 0x08F758 clr.b $2fe2(a5) */

    r->a[7] += 4u;                                  /* 0x08F75C rts */
    return 0;
}
