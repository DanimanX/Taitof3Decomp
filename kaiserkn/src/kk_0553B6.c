/* ROM 0x0553B6: reset the scroll of the 4 layers and the palettes, then wait a frame (yields) */
#include "kk_auto.h"

int Kk_0553B6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000553B6u: goto L_0553B6;
    case 0x000553F2u: goto L_0553F2;
    case 0x000553E4u: goto L_0553E4;
    case 0x000553EAu: goto L_0553EA;
    default: goto L_0553B6;
    }

L_0553B6:
    wr32(m, a5 - 0x7ED4u, 0x00000000u);                                /* 0x0553B6 move.l #$0, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0x00000000u);                                /* 0x0553BE move.l #$0, -$7edc(a5) */
    wr32(m, a5 - 0x7EC4u, 0x00000000u);                                /* 0x0553C6 move.l #$0, -$7ec4(a5) */
    wr32(m, a5 - 0x7ECCu, 0x00000000u);                                /* 0x0553CE move.l #$0, -$7ecc(a5) */
    wr32(m, a5 - 0x7EB4u, 0x00000000u);                                /* 0x0553D6 move.l #$0, -$7eb4(a5) */
    push_long(m, r, 0x000553E4u);                                      /* 0x0553DE jsr $55382.l */
    if (Kk_055382(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0553E4:
    push_long(m, r, 0x000553EAu);                                      /* 0x0553E4 jsr $3d2.l */
    if (Kk_0003D2(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0553EA:
    push_word(m, r, 0x0001u);                                          /* 0x0553EA move.w #$1, -(a7) */
    push_long(m, r, 0x000553F2u);                                      /* 0x0553EE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0553F2:
    r->a[7] += 2u;                                                     /* 0x0553F2 addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0553F4 rts  */
    return 0;
}
