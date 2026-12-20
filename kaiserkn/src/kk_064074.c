/* ROM 0x064074: set bits 6 and 5 of A5+0x67C2, yield 1 frame, then call Kk_064098 (fade layer RAM words by +0x0100 per 2-frame step until 0x0F00); when it finishes, clear bit 5 of A5+0x67C2 and exit task via 0x000CFE (0x000A92). */
#include "kk_auto.h"

int Kk_064074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00064074u:
        goto L_064074;
    case 0x00064088u:
        goto L_064088;
    case 0x0006408Eu:
        goto L_06408E;
    default:
        return -1;
    }

L_064074:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u)); /* 0x064074 bset.b #$6, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x06407A bset.b #$5, $67c2(a5) */
    push_word(m, r, 0x0001u);                                      /* 0x064080 move.w #$1, -(a7) */
    push_long(m, r, 0x00064088u);                                  /* 0x064084 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_064088:
    r->a[7] += 2u;                                                 /* 0x064088 addq.l #$2, a7 */
    push_long(m, r, 0x0006408Eu);                                  /* 0x06408A jsr $64098(pc) */
    r->pc = 0x00064098u;
    if (Kk_064098(m, r) < 0) {
        return -1;
    }
    if (r->pc != 0x000640CCu) {                                    /* yielded inside 0x064098 */
        return 0;
    }
    r->a[7] += 4u;                                                 /* 0x0640CC rts */

L_06408E:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u));/* 0x06408E bclr.b #$5, $67c2(a5) */
    push_long(m, r, 0x00064098u);                                  /* 0x064094 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;
}
