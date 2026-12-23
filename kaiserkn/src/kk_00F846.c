/* ROM 0x00F846: initialize throw state 0x59 on attacker A2 / victim A3 and tail-jump to 0x006150.
 * 0x00F892 does the same for the throw 0x5A; 0x00F8E0 and 0x00F8E4 are two slots that only go to 0x005FA4. */
#include "kk_auto.h"

/* ROM 0x006150: initialize paired throw on A2/A3, loop until cancelled/done, and exit via jmp ($78(A2)). */
static int sKk_006150(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x006150u;                                             /* the throw and its frame loop are in Kk_006150 */
    return Kk_006150(m, r);
}

int Kk_00F846(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    switch (r->pc) {                                               /* the other three slots of this handler group */
    case 0x00F892u: goto L_00F892;
    case 0x00F8E0u: goto L_00F8E0;
    case 0x00F8E4u: goto L_00F8E4;
    default: break;
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x08u));          /* 0x00F846 bclr.b #$3, $3(a2) */
    d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);               /* 0x00F84C..0x00F850 move.w $c(a2), d0 ; eori.w #$100, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 0x0Cu, d0w);                                      /* 0x00F854 move.w d0, $c(a3) */
    wr16(m, a3 + 0x1Au, 0x0010u);                                  /* 0x00F858 move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x0059u);                                  /* 0x00F85E move.w #$59, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x00F864 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x00F868 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x00F86E move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0u);                                       /* 0x00F874 clr.w $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0050u);                                  /* 0x00F878 move.w #$50, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Eu);                                  /* 0x00F87E move.w #$e, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x00F884 clr.l $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00CFu);                                  /* 0x00F888 move.w #$cf, $be(a2) */
    return sKk_006150(m, r);                                       /* 0x00F88E jmp $6150.w */

L_00F892:                                                          /* same throw, mirrored: action 0x5A, bit 3 of A2+3 set */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x08u));           /* 0x00F892 bset.b #$3, $3(a2) */
    d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);               /* 0x00F898 move.w $c(a2), d0 ; 0x00F89C eori.w #$100, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 0x0Cu, d0w);                                      /* 0x00F8A0 move.w d0, $c(a3) */
    wr16(m, a3 + 0x1Au, 0x0010u);                                  /* 0x00F8A4 move.w #$10, $1a(a3) */
    wr16(m, a2 + 0x5Au, 0x005Au);                                  /* 0x00F8AA move.w #$5a, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x00F8B0 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x00F8B4 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x00F8BA move.w #$a, $10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFF4u);                                  /* 0x00F8C0 move.w #$fff4, $b0(a2) */
    wr16(m, a2 + 0xB2u, 0x0060u);                                  /* 0x00F8C6 move.w #$60, $b2(a2) */
    wr16(m, a2 + 0xB4u, 0x000Au);                                  /* 0x00F8CC move.w #$a, $b4(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x00F8D2 clr.l $b8(a2) */
    wr16(m, a2 + 0xBEu, 0x00A2u);                                  /* 0x00F8D6 move.w #$a2, $be(a2) */
    r->pc = 0x006150u; return 0;                                   /* 0x00F8DC jmp $6150.w */
L_00F8E0:
    r->pc = 0x005FA4u; return 0;                                   /* 0x00F8E0 jmp $5fa4.w */
L_00F8E4:
    r->pc = 0x005FA4u; return 0;                                   /* 0x00F8E4 jmp $5fa4.w */
}
