/* ROM 0x0415E0: task that steps bits 11..8 of word A5+0x40DC from 0xB down to 0x7 (one value per frame via 0x000A86), then exits via 0x000CFE. */
#include "kk_auto.h"

int Kk_0415E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d6w, d7w;

    switch (r->pc) {
    case 0x000415E0u:
        break;
    case 0x000415EAu:
        goto L_0415EA;
    default:
        return -1;
    }

    r->d[7] = 0x00000004u;                                         /* 0x0415E0 moveq #$4, d7 */

L_0415E2:
    push_word(m, r, 0x0001u);                                      /* 0x0415E2 move.w #$1, -(a7) */
    push_long(m, r, 0x000415EAu);                                  /* 0x0415E6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0415EA:
    r->a[7] += 2u;                                                 /* 0x0415EA addq.l #$2, a7 */
    d6w = (uint16_t)(rd16(m, a5 + 0x40DCu) & 0xF0FFu);             /* 0x0415EC..0x0415F0 move.w $40dc(a5), d6 ; andi.w #$f0ff, d6 */
    d7w = (uint16_t)r->d[7];
    d0w = (uint16_t)((0x0007u + d7w) << 8);                        /* 0x0415F4..0x0415F8 moveq #$7, d0 ; add.w d7, d0 ; lsl.w #$8, d0 */
    d0w &= 0x0F00u;                                                /* 0x0415FA andi.w #$f00, d0 */
    d6w |= d0w;                                                    /* 0x0415FE or.w d0, d6 */
    r->d[0] = (uint32_t)d0w;
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 + 0x40DCu, d6w);                                    /* 0x041600 move.w d6, $40dc(a5) */

    d7w = (uint16_t)(d7w - 1u);                                    /* 0x041604 dbra d7, $415e2 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_0415E2;
    }

    push_long(m, r, 0x0004160Cu);                                  /* 0x041608 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;
}
