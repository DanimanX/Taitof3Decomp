/* ROM 0x01ADFE: fighter code reached from 0x01A2E8. */
#include "kk_auto.h"

int Kk_01ADFE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr16(m, r->a[3] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x01ADFE move.w $c(a2), $c(a3) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x01AE04 eori.w #$100, $c(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x0022u);                                 /* 0x01AE0A move.w #$22, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0049u);                                      /* 0x01AE10 move.w #$49, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x01AE16 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01AE1A move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0x000Au);                                 /* 0x01AE20 move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                           /* 0x01AE26 clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                           /* 0x01AE2A clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01AE2E clr.l $b8(a2) */
    push_long(m, r, 0x20000u);                                         /* 0x01AE32 move.l #$20000, -(a7) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01AE38..0x01AE3C clr.l $b8(a2) ; bra.w $1af26 */
    r->pc = 0x01AF26u; return 0;
}
