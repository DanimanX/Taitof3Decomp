/* ROM 0x018ECE: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x0183E2: 0x018ECE (move 29), 0x018ED2 (move 2A), 0x018ED6 (move 26), 0x018F08 (move 27), 0x018F34 (move 28). */
#include "kk_auto.h"

int Kk_018ECE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x018ED2u: goto L_018ED2;
    case 0x018ED6u: goto L_018ED6;
    case 0x018F08u: goto L_018F08;
    case 0x018F34u: goto L_018F34;
    default: goto L_018ECE;
    }
L_018ECE:
    r->pc = 0x005FA4u; return 0;                                       /* 0x018ECE jmp $5fa4.w */
L_018ED2:
    r->pc = 0x005FA4u; return 0;                                       /* 0x018ED2 jmp $5fa4.w */
L_018ED6:
    r->a[3] = rd32(m, a2 + 0x2Cu);                                     /* 0x018ED6 movea.l $2c(a2), a3 */
    wr32(m, r->a[3] + 0x2Cu, a2);                                      /* 0x018EDA move.l a2, $2c(a3) */
    wr16(m, r->a[3] + 0x56u, 0x0001u);                                 /* 0x018EDE move.w #$1, $56(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x018EE4 move.l a3, -(a7) */
    push_word(m, r, 0x004Au);                                          /* 0x018EE6 move.w #$4a, -(a7) */
    push_long(m, r, 0x018EEEu);                                        /* 0x018EEA jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x018EEE addq.l #$6, a7 */
    wr32(m, a2 + 0xB8u, 0x18F4Eu);                                     /* 0x018EF0 move.l #$18f4e, $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x018EF8 move.w #$11, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x018EFE..0x018F04 move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_018F08:
    r->a[3] = rd32(m, a2 + 0x2Cu);                                     /* 0x018F08 movea.l $2c(a2), a3 */
    wr32(m, r->a[3] + 0x2Cu, a2);                                      /* 0x018F0C move.l a2, $2c(a3) */
    wr16(m, r->a[3] + 0x56u, 0u);                                      /* 0x018F10 clr.w $56(a3) */
    push_long(m, r, r->a[3]);                                          /* 0x018F14 move.l a3, -(a7) */
    push_word(m, r, 0x006Au);                                          /* 0x018F16 move.w #$6a, -(a7) */
    push_long(m, r, 0x018F1Eu);                                        /* 0x018F1A jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x018F1E addq.l #$6, a7 */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x018F20 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x018F24 move.w #$12, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x018F2A..0x018F30 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_018F34:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x018F34 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x018F38 move.w #$13, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x018F3E..0x018F44 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
