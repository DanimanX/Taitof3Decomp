/* ROM 0x00F7A6: initialize throw state 0x53 on attacker A2 / victim A3 with script 0xF82A and tail-jump to 0x005D7A. */
#include "kk_auto.h"

/* ROM 0x005D7A: initialize throw sequence on A2/A3, stop victim sound via Kk_007C2E, and exit via jmp ($78(A2)) when A2+0x5E != 0. */
static int sKk_005D7A(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x005D7Au;                                             /* the throw and its frame loop are in Kk_005D7A */
    return Kk_005D7A(m, r);
}

int Kk_00F7A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x08u));          /* 0x00F7A6 bclr.b #$3, $3(a2) */
    d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);               /* 0x00F7AC..0x00F7B0 move.w $c(a2), d0 ; eori.w #$100, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 0x0Cu, d0w);                                      /* 0x00F7B4 move.w d0, $c(a3) */
    wr16(m, a3 + 0x1Au, 0x0022u);                                  /* 0x00F7B8 move.w #$22, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0053u);                                  /* 0x00F7BE move.w #$53, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x00F7C4 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x00F7C8 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x00F7CE move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                       /* 0x00F7D4 clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0u);                                       /* 0x00F7D8 clr.w $b2(a2) */
    wr32(m, a2 + 0xB8u, 0x0000F82Au);                              /* 0x00F7DC move.l #$f82a, $b8(a2) */
    return sKk_005D7A(m, r);                                       /* 0x00F7E4 jmp $5d7a.w */
}
