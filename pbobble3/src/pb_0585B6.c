/* ROM 0x0585B6: enqueue palette fade descriptor (0x336A, 0, 1) via unrelocated kernel entry 0x002E7E, clear A5-0x670..0x638 slots, and arm handler 0x139F88 at A5+0x3062 (dead/unrelocated code captured segment-by-segment). */
#include "pb_auto.h"

int Pb_0585B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int seg = 1;
    int rc;

    switch (r->pc) {
    case 0x000585B6u: goto L_0585B6;
    case 0x000585CAu: goto L_0585CA;
    default: seg = 0; break;
    }

L_0585B6:
    push_word(m, r, 0x0001u);                       /* 0x0585B6 move.w #$1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0585BA move.w #$0, -(a7) */
    push_long(m, r, 0x0000336Au);                   /* 0x0585BE move.l #$336a, -(a7) */
    push_long(m, r, 0x000585CAu);                   /* 0x0585C4 jsr $2e7e.l */
    if (seg) {
        r->pc = 0x00002E7Eu;
        return 0;
    }
    if ((rc = Pb_002E7E(m, r)) < 0) {
        return rc;
    }

L_0585CA:
    r->a[7] += 8u;                                  /* 0x0585CA lea.l $8(a7), a7 */
    wr32(m, a5 - 0x0670u, 0u);                      /* 0x0585CE clr.l -$670(a5) */
    wr32(m, a5 - 0x0660u, 0u);                      /* 0x0585D2 clr.l -$660(a5) */
    wr32(m, a5 - 0x0650u, 0u);                      /* 0x0585D6 clr.l -$650(a5) */
    wr32(m, a5 - 0x0640u, 0u);                      /* 0x0585DA clr.l -$640(a5) */
    wr32(m, a5 - 0x0668u, 0u);                      /* 0x0585DE clr.l -$668(a5) */
    wr32(m, a5 - 0x0658u, 0u);                      /* 0x0585E2 clr.l -$658(a5) */
    wr32(m, a5 - 0x0648u, 0u);                      /* 0x0585E6 clr.l -$648(a5) */
    wr32(m, a5 - 0x0638u, 0u);                      /* 0x0585EA clr.l -$638(a5) */
    wr32(m, a5 + 0x3062u, 0x00139F88u);             /* 0x0585EE move.l #$139f88, $3062(a5) */
    if (seg) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x0585F6 rts */
    return 0;
}
