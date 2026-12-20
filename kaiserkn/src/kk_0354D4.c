/* ROM 0x0354D4: set action A2+0x58 to 0x1C and yield 1 frame via 0x02A8A2 -> 0x000A86. */
#include "kk_auto.h"

int Kk_0354D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x58u, 0x001Cu);                                  /* 0x0354D4 move.w #$1c, $58(a2) */
    push_long(m, r, 0x000354E0u);                                  /* 0x0354DA jsr $2a8a2.l */

    /* ROM 0x02A8A2: yield 1 frame via jsr $A86. */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

    /* 0x0354E0..0x0354F0 (no capture reaches it yet, not counted):
     *   btst #$1d, d6 ; beq.w $337c8
     *   btst #$1e, d6 ; beq.w $337c8
     *   bra.w $354d4 */
}
