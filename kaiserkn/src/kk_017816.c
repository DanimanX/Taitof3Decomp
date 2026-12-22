/* ROM 0x017816: fighter move code reached through the jump table at 0x016B4C: 0x017816 (animation 0x14). */
#include "kk_auto.h"

int Kk_017816(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x017850u: goto L_017850;
    default: goto L_017816;
    }
L_017816:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x017816 move.w #$14, $5a(a2) */
    push_long(m, r, 0x017820u);                                        /* 0x01781C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x017820 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x017824 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x017828 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01782C clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x017830 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x017834 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x1785Au);                                     /* 0x01783A move.l #$1785a, $b8(a2) */
L_017842:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_017852;                      /* 0x017842..0x017846 tst.w $5e(a2) ; bne.b $17852 */
    push_long(m, r, 0x01784Cu);                                        /* 0x017848 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x017850u);                                        /* 0x01784C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_017850:
    goto L_017842;                                                     /* 0x017850 bra.b $17842 */
L_017852:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x017852..0x017856 clr.w $5e(a2) ; bra.w $16b3e */
    r->pc = 0x016B3Eu; return 0;
}
