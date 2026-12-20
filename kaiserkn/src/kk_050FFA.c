/* ROM 0x050FFA: initialize debug viewer task frame (local flag at A6, mode 5 at A5+0x45AC) and yield 2 frames via 0x000A86 (later task segments not yet captured). */
#include "kk_auto.h"

int Kk_050FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc != 0x00050FFAu) {
        /* 0x051010..0x0512EA (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] -= 2u;                                                 /* 0x050FFA lea.l -$2(a7), a7 */
    r->a[6] = r->a[7];                                             /* 0x050FFE movea.l a7, a6 */
    wr8(m, r->a[6], 0xFFu);                                        /* 0x051000 st.b (a6) */
    wr16(m, a5 + 0x45ACu, 0x0005u);                                /* 0x051002 move.w #$5, $45ac(a5) */
    push_word(m, r, 0x0002u);                                      /* 0x051008 move.w #$2, -(a7) */
    push_long(m, r, 0x00051010u);                                  /* 0x05100C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
