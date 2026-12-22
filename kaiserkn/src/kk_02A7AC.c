/* ROM 0x02A7AC: Wait while status bit 28 or 18 persists, then stack the corresponding fighter continuation. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02A7AC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02A7C4u: goto L_02A7C4;   /* other entry of this span */
    case 0x02A7D6u: goto L_02A7D6;   /* other entry of this span */
    case 0x02A7EEu: goto L_02A7EE;   /* other entry of this span */
    case 0x02A7B4u: goto L_02A7B4;
    case 0x02A7BCu: goto L_02A7BC;
    case 0x02A7DEu: goto L_02A7DE;
    case 0x02A7E6u: goto L_02A7E6;
    default: goto L_02A7AC;
    }

L_02A7AC:
    push_word(m, r, 1u);                                               /* 0x02A7AC move.w #$1, -(a7) */
    push_long(m, r, 0x02A7B4u);                                        /* 0x02A7B0 jsr $a86.w */
    return leave(r, 0x000A86u);
L_02A7B4:
    r->a[7] += 2u;                                                     /* 0x02A7B4 addq.l #$2, a7 */
    push_long(m, r, 0x02A7BCu);                                        /* 0x02A7B6 jsr ([$104, a2]) */
    return leave(r, rd32(m, r->a[2] + 0x104u));
L_02A7BC:
    r->d[7] = rd32(m, r->a[2]);                                        /* 0x02A7BC move.l $0(a2), d7 */
    r->d[6] = rd32(m, r->a[3]);                                        /* 0x02A7C0 move.l $0(a3), d6 */
L_02A7C4:
    push_long(m, r, 0x02A7C8u);                                        /* 0x02A7C4 jsr $2a770(pc) */
    if (Kk_02A770(m, r) < 0) return -1;
    if ((r->d[7] & 0x10000000u) != 0u) goto L_02A7AC;                  /* 0x02A7C8 btst.b #$1c, d7; 0x02A7CC bne.b $2a7ac */
    push_long(m, r, rd32(m, r->a[2] + 0x108u));                        /* 0x02A7CE move.l $108(a2), -(a7) */
    return leave(r, 0x02A8BEu);                                        /* 0x02A7D2 bra.w $2a8be */
L_02A7D6:
    push_word(m, r, 1u);                                               /* 0x02A7D6 move.w #$1, -(a7) */
    push_long(m, r, 0x02A7DEu);                                        /* 0x02A7DA jsr $a86.w */
    return leave(r, 0x000A86u);
L_02A7DE:
    r->a[7] += 2u;                                                     /* 0x02A7DE addq.l #$2, a7 */
    push_long(m, r, 0x02A7E6u);                                        /* 0x02A7E0 jsr ([$104, a2]) */
    return leave(r, rd32(m, r->a[2] + 0x104u));
L_02A7E6:
    r->d[7] = rd32(m, r->a[2]);                                        /* 0x02A7E6 move.l $0(a2), d7 */
    r->d[6] = rd32(m, r->a[3]);                                        /* 0x02A7EA move.l $0(a3), d6 */
L_02A7EE:
    push_long(m, r, 0x02A7F2u);                                        /* 0x02A7EE jsr $2a770(pc) */
    if (Kk_02A770(m, r) < 0) return -1;
    if ((r->d[7] & 0x40000u) != 0u) goto L_02A7D6;                     /* 0x02A7F2 btst.b #$12, d7; 0x02A7F6 bne.b $2a7d6 */
    push_long(m, r, rd32(m, r->a[2] + 0x10Cu));                        /* 0x02A7F8 move.l $10c(a2), -(a7) */
    return leave(r, 0x02A8BEu);                                        /* 0x02A7FC bra.w $2a8be */
}
