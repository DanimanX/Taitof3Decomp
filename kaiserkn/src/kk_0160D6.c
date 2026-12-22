/* ROM 0x0160D6: fighter move code reached through the jump table at 0x0153B2: 0x0160D6 (animation 0x14). */
#include "kk_auto.h"

int Kk_0160D6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x016110u: goto L_016110;
    default: goto L_0160D6;
    }
L_0160D6:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x0160D6 move.w #$14, $5a(a2) */
    push_long(m, r, 0x0160E0u);                                        /* 0x0160DC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0160E0 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0160E4 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0160E8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0160EC clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0160F0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x0160F4 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x1611Au);                                     /* 0x0160FA move.l #$1611a, $b8(a2) */
L_016102:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_016112;                      /* 0x016102..0x016106 tst.w $5e(a2) ; bne.b $16112 */
    push_long(m, r, 0x01610Cu);                                        /* 0x016108 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x016110u);                                        /* 0x01610C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_016110:
    goto L_016102;                                                     /* 0x016110 bra.b $16102 */
L_016112:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x016112..0x016116 clr.w $5e(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
}
