/* ROM 0x01A224: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A224 (move 4). */
#include "kk_auto.h"

int Kk_01A224(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x01A230u) goto L_01A230;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01A23C;                     /* 0x01A224..0x01A22A btst.b #$7, $0(a2) ; bne.b $1a23c */
    push_long(m, r, 0x01A230u);                                        /* 0x01A22C jsr $1a196(pc) */
    if (Kk_01A196(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_01A230:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01A0EAu; return 0; } /* 0x01A230..0x01A232 tst.w d0 ; bpl.w $1a0ea */
    wr16(m, a2 + 0x58u, 0x0004u);                                      /* 0x01A236 move.w #$4, $58(a2) */
L_01A23C:
    r->pc = 0x0058A2u; return 0;                                       /* 0x01A23C jmp $58a2.w */
}
