/* ROM 0x042A7E: spawn 0x041F22 at priority 0x0A, set up 2P HUD/portrait frame (0x042ACE), run 0x042AEA, and yield at 0x000A86. */
#include "kk_auto.h"

int Kk_042A7E(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x042A7Eu: break;
    default: return Kk_042AC2(m, r);                                 /* the waits of the rest of the task */
    }

    push_long(m, r, 0x00041F22u);                                    /* 0x042A7E move.l #$41f22, -(a7) */
    push_word(m, r, 0x000Au);                                        /* 0x042A84 move.w #$a, -(a7) */
    push_long(m, r, 0x00042A8Cu);                                    /* 0x042A88 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                   /* 0x042A8C addq.l #$6, a7 */

    push_long(m, r, r->a[6]);                                        /* 0x042A8E link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 0x20u;
    wr32(m, r->a[6] - 0x0Cu, 0x00070000u);                           /* 0x042A92 move.l #$70000, -$c(a6) */
    wr8(m, r->a[6] - 0x02u, 0xFFu);                                  /* 0x042A9A st.b -$2(a6) */

    /* 0x042A9E bra.b $42ace */
    wr16(m, r->a[6] - 0x20u, 0x0001u);                               /* 0x042ACE move.w #$1, -$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x004140EAu);                           /* 0x042AD4 move.l #$4140ea, -$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00613620u);                           /* 0x042ADC move.l #$613620, -$18(a6) */
    wr16(m, r->a[6] - 0x14u, 0xC6C4u);                               /* 0x042AE4 move.w #$c6c4, -$14(a6) */

    r->pc = 0x00042AEAu;                                             /* the rest of the task is in Kk_042AC2 */
    return Kk_042AC2(m, r);
}
