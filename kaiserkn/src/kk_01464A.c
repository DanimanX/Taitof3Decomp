/* ROM 0x01464A: fighter move code reached through the jump table at 0x013AA6: 0x01464A (animation 0x14). */
#include "kk_auto.h"

int Kk_01464A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0146A8u: goto L_0146A8;
    default: goto L_01464A;
    }
L_01464A:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x01464A move.w #$14, $5a(a2) */
    push_long(m, r, 0x014654u);                                        /* 0x014650 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x014654 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x014658 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01465C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x014660 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x014664 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x014668 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x146B2u);                                     /* 0x01466E move.l #$146b2, $b8(a2) */
    if (rd16(m, 0x1FFFFEu) == 0x0001u) goto L_014688;                  /* 0x014676..0x01467E cmpi.w #$1, $1ffffe.l ; beq.b $14688 */
    wr32(m, a2 + 0xB8u, 0x146BCu);                                     /* 0x014680 move.l #$146bc, $b8(a2) */
L_014688:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_0146AA;                      /* 0x014688..0x01468C tst.w $5e(a2) ; bne.b $146aa */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_0146A0;                  /* 0x01468E..0x014692 tst.b $6(a4) ; beq.b $146a0 */
    push_long(m, r, a2);                                               /* 0x014694 move.l a2, -(a7) */
    push_word(m, r, 0x002Cu);                                          /* 0x014696 move.w #$2c, -(a7) */
    push_long(m, r, 0x01469Eu);                                        /* 0x01469A jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01469E addq.l #$6, a7 */
L_0146A0:
    push_long(m, r, 0x0146A4u);                                        /* 0x0146A0 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x0146A8u);                                        /* 0x0146A4 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0146A8:
    goto L_014688;                                                     /* 0x0146A8 bra.b $14688 */
L_0146AA:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0146AA..0x0146AE clr.w $5e(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
}
