/* ROM 0x010F22: fighter move code reached through the jump table at 0x0103E2: 0x010F22. */
#include "kk_auto.h"

int Kk_010F22(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x010C4Cu; return 0; }      /* 0x010F22..0x010F24 tst.b (a2) ; bpl.w $10c4c */
    push_long(m, r, 0x010F2Cu);                                        /* 0x010F28 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_010F3E;             /* 0x010F2C..0x010F32 btst.b #$5, $1(a2) ; beq.b $10f3e */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x010F34..0x010F3A bclr.b #$5, $1(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
L_010F3E:
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x4C0000) { r->pc = 0x010F6Cu; return 0; } /* 0x010F3E..0x010F46 cmpi.l #$4c0000, $8(a2) ; blt.b $10f6c */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) { r->pc = 0x010F6Cu; return 0; } /* 0x010F48..0x010F4E btst.b #$1, $3(a2) ; bne.b $10f6c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x010F50 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) { r->pc = 0x010F6Cu; return 0; }      /* 0x010F54..0x010F58 btst.b #$0, d0 ; bne.b $10f6c */
    r->pc = 0x010F5Au; return 0;
}
