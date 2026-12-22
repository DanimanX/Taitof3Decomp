/* ROM 0x0110F0: fighter move code reached through the jump table at 0x0103E2: 0x0110F0 (animation 0x14). */
#include "kk_auto.h"

int Kk_0110F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01112Au: goto L_01112A;
    default: goto L_0110F0;
    }
L_0110F0:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x0110F0 move.w #$14, $5a(a2) */
    push_long(m, r, 0x0110FAu);                                        /* 0x0110F6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0110FA clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0110FE clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x011102 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x011106 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01110A clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01110E move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0x11134u);                                     /* 0x011114 move.l #$11134, $b8(a2) */
L_01111C:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01112C;                      /* 0x01111C..0x011120 tst.w $5e(a2) ; bne.b $1112c */
    push_long(m, r, 0x011126u);                                        /* 0x011122 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x01112Au);                                        /* 0x011126 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01112A:
    goto L_01111C;                                                     /* 0x01112A bra.b $1111c */
L_01112C:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01112C..0x011130 clr.w $5e(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
}
