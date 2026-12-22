/* ROM 0x063F10: three looping display tasks. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_063F10(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x063F10u: goto L_063F10;
    case 0x063F20u: goto L_063F20;
    case 0x063F26u: goto L_063F26;
    case 0x063F2Eu: goto L_063F2E;
    case 0x063F34u: goto L_063F34;
    case 0x063F44u: goto L_063F44;
    default: return -1;
    }
L_063F10:
    push_long(m, r, 0x00063F14u);                                /* 0x063F10 jsr $63f4a(pc) */
    if (Kk_063F4A(m, r) < 0) return -1;
    push_long(m, r, 0x00063F18u);                                /* 0x063F14 jsr $63f5e(pc) */
    if (Kk_063F5E(m, r) < 0) return -1;
    push_word(m, r, 0x00000001u);                                /* 0x063F18 move.w #$1, -(a7) */
    push_long(m, r, 0x00063F20u);                                /* 0x063F1C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_063F20:
    r->a[7] += 2u;                                               /* 0x063F20 addq.l #$2, a7 */
    goto L_063F10;                                               /* 0x063F22 bra.w $63f10 */
L_063F26:
    push_word(m, r, 0x00000001u);                                /* 0x063F26 move.w #$1, -(a7) */
    push_long(m, r, 0x00063F2Eu);                                /* 0x063F2A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_063F2E:
    r->a[7] += 2u;                                               /* 0x063F2E addq.l #$2, a7 */
    goto L_063F26;                                               /* 0x063F30 bra.w $63f26 */
L_063F34:
    push_long(m, r, 0x00063F38u);                                /* 0x063F34 jsr $63f4a(pc) */
    if (Kk_063F4A(m, r) < 0) return -1;
    push_long(m, r, 0x00063F3Cu);                                /* 0x063F38 jsr $63f72(pc) */
    if (Kk_063F72(m, r) < 0) return -1;
    push_word(m, r, 0x00000001u);                                /* 0x063F3C move.w #$1, -(a7) */
    push_long(m, r, 0x00063F44u);                                /* 0x063F40 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_063F44:
    r->a[7] += 2u;                                               /* 0x063F44 addq.l #$2, a7 */
    goto L_063F34;                                               /* 0x063F46 bra.w $63f34 */
}
