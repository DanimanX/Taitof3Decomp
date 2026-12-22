/* ROM 0x00F892: second throw of this character (action 0x5A): place, sound and damage point of the effect, then the common throw 0x006150. */
#include "kk_auto.h"

int Kk_00F892(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00F8E0u: goto L_00F8E0;          /* throw table entries */
    case 0x00F8E4u: goto L_00F8E4;          /* throw table entries */
    default: break;
    }
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x08u);              /* 0x00F892 bset.b #$3, $3(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xCu));            /* 0x00F898 move.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ 0x100u));       /* 0x00F89C eori.w #$100, d0 */
    wr16(m, r->a[3] + 0xCu, (uint16_t)r->d[0]);                      /* 0x00F8A0 move.w d0, $c(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x10u);                                 /* 0x00F8A4 move.w #$10, $1a(a3) */
    wr16(m, r->a[2] + 0x5Au, 0x5Au);                                 /* 0x00F8AA move.w #$5a, $5a(a2) */
    wr16(m, r->a[3] + 0x5Au, 0u);                                    /* 0x00F8B0 clr.w $5a(a3) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                  /* 0x00F8B4 move.w #$b, $10(a2) */
    wr16(m, r->a[3] + 0x10u, 0xAu);                                  /* 0x00F8BA move.w #$a, $10(a3) */
    wr16(m, r->a[2] + 0xB0u, 0xFFF4u);                               /* 0x00F8C0 move.w #$fff4, $b0(a2) */
    wr16(m, r->a[2] + 0xB2u, 0x60u);                                 /* 0x00F8C6 move.w #$60, $b2(a2) */
    wr16(m, r->a[2] + 0xB4u, 0xAu);                                  /* 0x00F8CC move.w #$a, $b4(a2) */
    wr32(m, r->a[2] + 0xB8u, 0u);                                    /* 0x00F8D2 clr.l $b8(a2) */
    wr16(m, r->a[2] + 0xBEu, 0xA2u);                                 /* 0x00F8D6 move.w #$a2, $be(a2) */
    r->pc = 0x006150u; return 0;                                     /* 0x00F8DC jmp $6150.w */
L_00F8E0:
    r->pc = 0x005FA4u; return 0;                                     /* 0x00F8E0 jmp $5fa4.w */
L_00F8E4:
    r->pc = 0x005FA4u; return 0;                                     /* 0x00F8E4 jmp $5fa4.w */
}
