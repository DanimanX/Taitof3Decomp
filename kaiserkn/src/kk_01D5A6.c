/* ROM 0x01D5A6: moves 45 of the fighter move table 0x01CC20. */
#include "kk_auto.h"

int Kk_01D5A6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01D5F2u: goto L_01D5F2;
    default: goto L_01D5A6;
    }
L_01D5A6:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x01D5A6 move.w #$14, $5a(a2) */
    push_long(m, r, 0x01D5B0u);                                        /* 0x01D5AC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01D5B0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01D5B4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01D5B8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01D5BC clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01D5C0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01D5C4 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x1D5FCu);                                     /* 0x01D5CA move.l #$1d5fc, $b8(a2) */
L_01D5D2:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01D5F4;                      /* 0x01D5D2..0x01D5D6 tst.w $5e(a2) ; bne.b $1d5f4 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01D5EA;                  /* 0x01D5D8..0x01D5DC tst.b $6(a4) ; beq.b $1d5ea */
    push_long(m, r, a2);                                               /* 0x01D5DE move.l a2, -(a7) */
    push_word(m, r, 0x002Cu);                                          /* 0x01D5E0 move.w #$2c, -(a7) */
    push_long(m, r, 0x01D5E8u);                                        /* 0x01D5E4 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01D5E8 addq.l #$6, a7 */
L_01D5EA:
    push_long(m, r, 0x01D5EEu);                                        /* 0x01D5EA jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x01D5F2u);                                        /* 0x01D5EE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01D5F2:
    goto L_01D5D2;                                                     /* 0x01D5F2 bra.b $1d5d2 */
L_01D5F4:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01D5F4..0x01D5F8 clr.w $5e(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
}
