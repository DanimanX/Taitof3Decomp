/* ROM 0x012EF8: fighter move code reached through the jump table at 0x012392: 0x012EF8 (animation 0x14). */
#include "kk_auto.h"

int Kk_012EF8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012F32u: goto L_012F32;
    default: goto L_012EF8;
    }
L_012EF8:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x012EF8 move.w #$14, $5a(a2) */
    push_long(m, r, 0x012F02u);                                        /* 0x012EFE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x012F02 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x012F06 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x012F0A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x012F0E clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x012F12 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x012F16 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x12F3Cu);                                     /* 0x012F1C move.l #$12f3c, $b8(a2) */
L_012F24:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_012F34;                      /* 0x012F24..0x012F28 tst.w $5e(a2) ; bne.b $12f34 */
    push_long(m, r, 0x012F2Eu);                                        /* 0x012F2A jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x012F32u);                                        /* 0x012F2E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_012F32:
    goto L_012F24;                                                     /* 0x012F32 bra.b $12f24 */
L_012F34:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x012F34..0x012F38 clr.w $5e(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
}
