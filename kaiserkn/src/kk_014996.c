/* ROM 0x014996: set up throw state and victim facing. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_014996(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[2] + 3u, (uint8_t)(rd8(m, r->a[2] + 3u) | 8u));        /* 0x014996 bset.b #$3, $3(a2) */
    wr16(m, r->a[3] + 0xCu, rd16(m, r->a[2] + 0xCu));                  /* 0x01499C move.w $c(a2), $c(a3) */
    wr16(m, r->a[3] + 0xCu, (uint16_t)(rd16(m, r->a[3] + 0xCu) ^ 0x100u)); /* 0x0149A2 eori.w #$100, $c(a3) */
    wr16(m, r->a[3] + 0x84u, (uint16_t)(rd16(m, r->a[3] + 0x84u) ^ 0x100u)); /* 0x0149A8 eori.w #$100, $84(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x24u);                                   /* 0x0149AE move.w #$24, $1a(a3) */
    wr16(m, r->a[2] + 0x5Au, 0x54u);                                   /* 0x0149B4 move.w #$54, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                      /* 0x0149BA clr.w $5a(a3) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                    /* 0x0149BE move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0xCu);                                    /* 0x0149C4 move.w #$c, $10(a3) */
    wr16(m, r->a[2] + 0xB0u, 1u);                                      /* 0x0149CA move.w #$1, $b0(a2) */
    wr16(m, r->a[2] + 0xB2u, 0x20u);                                   /* 0x0149D0 move.w #$20, $b2(a2) */
    wr32(m, r->a[2] + 0xB8u, 0x149E2u);                                /* 0x0149D6 move.l #$149e2, $b8(a2) */
    return leave(r, 0x005D7Au);                                        /* 0x0149DE jmp $5d7a.w */
}
