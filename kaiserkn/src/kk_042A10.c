/* ROM 0x042A10: spawn 0x041EFC at priority 0x0A, set up 1P HUD/portrait frame (0x042A60), run 0x042AEA, and yield at 0x000A86. */
#include "kk_auto.h"

int Kk_042A10(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x042A10u: break;
    default: return Kk_042AC2(m, r);                                 /* the waits of the rest of the task */
    }

    push_long(m, r, 0x00041EFCu);                                    /* 0x042A10 move.l #$41efc, -(a7) */
    push_word(m, r, 0x000Au);                                        /* 0x042A16 move.w #$a, -(a7) */
    push_long(m, r, 0x00042A1Eu);                                    /* 0x042A1A jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                   /* 0x042A1E addq.l #$6, a7 */

    push_long(m, r, r->a[6]);                                        /* 0x042A20 link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 0x20u;
    wr32(m, r->a[6] - 0x0Cu, 0x00070000u);                           /* 0x042A24 move.l #$70000, -$c(a6) */
    wr8(m, r->a[6] - 0x02u, 0xFFu);                                  /* 0x042A2C st.b -$2(a6) */

    /* 0x042A30 bra.b $42a60 */
    wr16(m, r->a[6] - 0x20u, 0x0000u);                               /* 0x042A60 clr.w -$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x004140E6u);                           /* 0x042A64 move.l #$4140e6, -$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00611650u);                           /* 0x042A6C move.l #$611650, -$18(a6) */
    wr16(m, r->a[6] - 0x14u, 0xC6C2u);                               /* 0x042A74 move.w #$c6c2, -$14(a6) */

    r->pc = 0x00042AEAu;                                             /* the rest of the task is in Kk_042AC2 */
    return Kk_042AC2(m, r);
}
