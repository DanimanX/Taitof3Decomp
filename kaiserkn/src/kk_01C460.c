/* ROM 0x01C460: throw 0x58: the opponent A3 looks the same way and takes animation 0x38; the throw script is 0x005D7A. */
#include "kk_auto.h"

int Kk_01C460(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01C460 move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x0038u);                                 /* 0x01C466 move.w #$38, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0058u);                                      /* 0x01C46C move.w #$58, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01C472 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01C476 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01C47C move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                           /* 0x01C482 clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                           /* 0x01C486 clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x1C496u);                                     /* 0x01C48A..0x01C492 move.l #$1c496, $b8(a2) ; jmp $5d7a.w */
    r->pc = 0x005D7Au; return 0;
}
