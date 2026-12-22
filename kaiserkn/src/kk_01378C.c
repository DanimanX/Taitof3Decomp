/* ROM 0x01378C: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x01378C
 * (animation 0x64), 0x013796 (animation 0x65), 0x0137A0 (animation 0x66), 0x0137AA (animation 0x67). */
#include "kk_auto.h"

int Kk_01378C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x013796u: goto L_013796;
    case 0x0137A0u: goto L_0137A0;
    case 0x0137AAu: goto L_0137AA;
    default: goto L_01378C;
    }
L_01378C:
    wr16(m, a2 + 0x5Au, 0x0064u);                                      /* 0x01378C move.w #$64, $5a(a2) */
    r->d[7] = 0x1u;                                                    /* 0x013792..0x013794 moveq #$1, d7 ; bra.b $137bc */
    r->pc = 0x0137BCu; return 0;
L_013796:
    wr16(m, a2 + 0x5Au, 0x0065u);                                      /* 0x013796 move.w #$65, $5a(a2) */
    r->d[7] = 0x2u;                                                    /* 0x01379C..0x01379E moveq #$2, d7 ; bra.b $137bc */
    r->pc = 0x0137BCu; return 0;
L_0137A0:
    wr16(m, a2 + 0x5Au, 0x0066u);                                      /* 0x0137A0 move.w #$66, $5a(a2) */
    r->d[7] = 0x3u;                                                    /* 0x0137A6..0x0137A8 moveq #$3, d7 ; bra.b $137bc */
    r->pc = 0x0137BCu; return 0;
L_0137AA:
    wr16(m, a2 + 0x5Au, 0x0067u);                                      /* 0x0137AA move.w #$67, $5a(a2) */
    r->d[7] = 0x4u;                                                    /* 0x0137B0..0x0137B2 moveq #$4, d7 ; bra.b $137bc */
    r->pc = 0x0137BCu; return 0;
}
