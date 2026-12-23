/* ROM 0x042A32: P1 character-select portrait task; spawns 0x041EF2 at priority 0x0A, allocates frame, initializes slot 0 locals, runs 0x042AEA setup and 0x042B7E per-frame animation/palette loop until yielding via 0x000A86. */
#include "kk_auto.h"

int Kk_042A32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    switch (r->pc) {
    case 0x00042A32u:
        goto L_042A32;
    default:
        return Kk_042AC2(m, r);                                    /* the waits of the rest of the task */
    }

L_042A32:
    push_long(m, r, 0x00041EF2u);                                  /* 0x042A32 move.l #$41ef2, -(a7) */
    push_word(m, r, 0x000Au);                                      /* 0x042A38 move.w #$a, -(a7) */
    push_long(m, r, 0x00042A40u);                                  /* 0x042A3C jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x042A40 addq.l #$6, a7 */

    push_long(m, r, r->a[6]);                                      /* 0x042A42 link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x20u;

    wr32(m, a6 - 0x0Cu, 0x00070000u);                              /* 0x042A46 move.l #$70000, -$c(a6) */
    wr8(m, a6 - 0x02u, 0x00u);                                     /* 0x042A4E sf.b -$2(a6) ; 0x042A52 bra.b $42a60 */

    /* 0x042A60 */
    wr16(m, a6 - 0x20u, 0x0000u);                                  /* 0x042A60 clr.w -$20(a6) */
    wr32(m, a6 - 0x1Cu, 0x004140E6u);                              /* 0x042A64 move.l #$4140e6, -$1c(a6) */
    wr32(m, a6 - 0x18u, 0x00611650u);                              /* 0x042A6C move.l #$611650, -$18(a6) */
    wr16(m, a6 - 0x14u, 0xC6C2u);                                  /* 0x042A74 move.w #$c6c2, -$14(a6) */

    r->pc = 0x00042AEAu;                                             /* the rest of the task is in Kk_042AC2 */
    return Kk_042AC2(m, r);
}
