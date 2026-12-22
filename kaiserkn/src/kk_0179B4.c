/* ROM 0x0179B4: prepare throw and victim facing. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0179B4(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 3u, (uint8_t)(rd8(m, r->a[2] + 3u) & ~ 8u));      /* 0x0179B4 bclr.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0xCu, rd16(m, r->a[2] + 0xCu));                  /* 0x0179BA move.w $c(a2), $c(a3) */
    wr16(m, r->a[2] + 0xCu, (uint16_t)(rd16(m, r->a[2] + 0xCu) ^ 0x100u)); /* 0x0179C0 eori.w #$100, $c(a2) */
    wr16(m, r->a[3] + 0x1Au, 0x25u);                                   /* 0x0179C6 move.w #$25, $1a(a3) */
    wr16(m, r->a[2] + 0x5Au, 0x49u);                                   /* 0x0179CC move.w #$49, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x0179D2 clr.w $5a(a3) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                    /* 0x0179D6 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0xAu);                                    /* 0x0179DC move.w #$a, $10(a3) */
    wr16(m, r->a[2] + 0xB0u, 0u);                                      /* 0x0179E2 clr.w $b0(a2) */
    wr16(m, r->a[2] + 0xB2u, 0u);                                      /* 0x0179E6 clr.w $b2(a2) */
    wr32(m, r->a[2] + 0xB8u, 0x179F6u);                                /* 0x0179EA move.l #$179f6, $b8(a2) */
    return leave(r, 0x005D7Au);                                        /* 0x0179F2 jmp $5d7a.w */
}
