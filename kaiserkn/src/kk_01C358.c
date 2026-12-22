/* ROM 0x01C358: moves 45 of the fighter move table 0x01B8C6. */
#include "kk_auto.h"

int Kk_01C358(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C3A4u: goto L_01C3A4;
    default: goto L_01C358;
    }
L_01C358:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x01C358 move.w #$14, $5a(a2) */
    push_long(m, r, 0x01C362u);                                        /* 0x01C35E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01C362 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01C366 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01C36A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01C36E clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01C372 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01C376 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x1C3AEu);                                     /* 0x01C37C move.l #$1c3ae, $b8(a2) */
L_01C384:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01C3A6;                      /* 0x01C384..0x01C388 tst.w $5e(a2) ; bne.b $1c3a6 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01C39C;                  /* 0x01C38A..0x01C38E tst.b $6(a4) ; beq.b $1c39c */
    push_long(m, r, a2);                                               /* 0x01C390 move.l a2, -(a7) */
    push_word(m, r, 0x002Cu);                                          /* 0x01C392 move.w #$2c, -(a7) */
    push_long(m, r, 0x01C39Au);                                        /* 0x01C396 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01C39A addq.l #$6, a7 */
L_01C39C:
    push_long(m, r, 0x01C3A0u);                                        /* 0x01C39C jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x01C3A4u);                                        /* 0x01C3A0 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C3A4:
    goto L_01C384;                                                     /* 0x01C3A4 bra.b $1c384 */
L_01C3A6:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01C3A6..0x01C3AA clr.w $5e(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
}
