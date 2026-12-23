/* ROM 0x064248: spawn task id 0x002B (handler 0x064104) via Kk_000C56, then yield 1 frame per tick while bit 5 of A5+0x67C2 remains set; return at 0x06426A once cleared. */
#include "kk_auto.h"

int Kk_064248(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x06426Au) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x06426A rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00064248u:
        goto L_064248;
    case 0x00064260u:
        goto L_064260;
    case 0x00064262u:
        goto L_064262;
    default:
        return -1;
    }

L_064248:
    push_long(m, r, 0x00064104u);                                  /* 0x064248 move.l #$64104, -(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06424E move.w #$2b, -(a7) */
    push_long(m, r, 0x00064256u);                                  /* 0x064252 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x064256 addq.l #$6, a7 */
    goto L_064258;

L_064260:
    r->a[7] += 2u;                                                 /* 0x064260 addq.l #$2, a7 */
L_064262:
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) == 0u) {                    /* 0x064262..0x064268 btst.b #$5, $67c2(a5) ; bne.b $64258 */
        r->pc = 0x0006426Au;                                       /* Stop before the return instruction. */
        return 0;
    }

L_064258:
    push_word(m, r, 0x0001u);                                      /* 0x064258 move.w #$1, -(a7) */
    push_long(m, r, 0x00064260u);                                  /* 0x06425C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
