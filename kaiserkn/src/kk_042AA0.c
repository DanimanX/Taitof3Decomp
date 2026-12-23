/* ROM 0x042AA0: P2 character-select portrait task; spawns 0x041F18 at priority 0x0A, allocates frame, initializes slot 1 locals, and runs 0x042AEA portrait/palette setup until yielding via 0x000A86. */
#include "kk_auto.h"

int Kk_042AA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    switch (r->pc) {
    case 0x00042AA0u:
        goto L_042AA0;
    default:
        return Kk_042AC2(m, r);                                    /* the waits of the rest of the task */
    }

L_042AA0:
    push_long(m, r, 0x00041F18u);                                  /* 0x042AA0 move.l #$41f18, -(a7) */
    push_word(m, r, 0x000Au);                                      /* 0x042AA6 move.w #$a, -(a7) */
    push_long(m, r, 0x00042AAEu);                                  /* 0x042AAA jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x042AAE addq.l #$6, a7 */

    push_long(m, r, r->a[6]);                                      /* 0x042AB0 link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x20u;

    wr32(m, a6 - 0x0Cu, 0x00070000u);                              /* 0x042AB4 move.l #$70000, -$c(a6) */
    wr8(m, a6 - 0x02u, 0x00u);                                     /* 0x042ABC sf.b -$2(a6) ; 0x042AC0 bra.b $42ace */

    /* 0x042ACE */
    wr16(m, a6 - 0x20u, 0x0001u);                                  /* 0x042ACE move.w #$1, -$20(a6) */
    wr32(m, a6 - 0x1Cu, 0x004140EAu);                              /* 0x042AD4 move.l #$4140ea, -$1c(a6) */
    wr32(m, a6 - 0x18u, 0x00613620u);                              /* 0x042ADC move.l #$613620, -$18(a6) */
    wr16(m, a6 - 0x14u, 0xC6C4u);                                  /* 0x042AE4 move.w #$c6c4, -$14(a6) */

    r->pc = 0x00042AEAu;                                             /* the rest of the task is in Kk_042AC2 */
    return Kk_042AC2(m, r);
}
