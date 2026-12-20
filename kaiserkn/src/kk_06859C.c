/* ROM 0x06859C: task body that initializes UI sprite animation slot 6 (id 0x0075), then loops scrolling A5+0x6A48 by 0x8000 per 2-frame tick via Kk_068868 and yielding via jsr $A86. */
#include "kk_auto.h"

int Kk_06859C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0006859Cu:
        goto L_06859C;
    case 0x000685D0u:
        goto L_0685D0;
    default:
        return -1;
    }

L_06859C:
    /* 0x06859C  move.l #$60075, d0 */
    r->d[0] = 0x00060075u;
    /* 0x0685A2  jsr $5fb48.l */
    push_long(m, r, 0x000685A8u);
    if (Kk_05FB48(m, r) < 0) {
        return -1;
    }
    /* 0x0685A8  move.l #$0, $6a48(a5) */
    wr32(m, a5 + 0x6A48u, 0u);

L_0685B0:
    /* 0x0685B0  addi.l #$8000, $6a48(a5) */
    wr32(m, a5 + 0x6A48u, rd32(m, a5 + 0x6A48u) + 0x00008000u);
    /* 0x0685B8  move.w $6a48(a5), $677e(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));
    /* 0x0685BE  jsr $68868(pc) */
    push_long(m, r, 0x000685C2u);
    if (Kk_068868(m, r) < 0) {
        return -1;
    }
    /* 0x0685C2  move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x677Eu, 0u);
    /* 0x0685C8  move.w #$2, -(a7) */
    push_word(m, r, 2u);
    /* 0x0685CC  jsr $a86.w */
    push_long(m, r, 0x000685D0u);
    r->pc = 0x000A86u;
    return 0;

L_0685D0:
    /* 0x0685D0  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x0685D2  bra.w $685b0 */
    goto L_0685B0;
}
