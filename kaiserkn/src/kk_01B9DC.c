/* ROM 0x01B9DC: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01B9DC (move 4). */
#include "kk_auto.h"

int Kk_01B9DC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x01B9E8u) goto L_01B9E8;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01B9F4;                     /* 0x01B9DC..0x01B9E2 btst.b #$7, $0(a2) ; bne.b $1b9f4 */
    push_long(m, r, 0x01B9E8u);                                        /* 0x01B9E4 jsr $1b962(pc) */
    if (Kk_01B962(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_01B9E8:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01B8B8u; return 0; } /* 0x01B9E8..0x01B9EA tst.w d0 ; bpl.w $1b8b8 */
    wr16(m, a2 + 0x58u, 0x0004u);                                      /* 0x01B9EE move.w #$4, $58(a2) */
L_01B9F4:
    r->pc = 0x0058A2u; return 0;                                       /* 0x01B9F4 jmp $58a2.w */
}
