/* ROM 0x02E680: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02E680(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002E69Eu: goto L_02E69E;
    case 0x0002E6A6u: goto L_02E6A6;
    default: goto L_02E680;
    }

L_02E680:
    push_long(m, r, 0x0002E684u);                                        /* 0x02E680 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02E684 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02E6A2;                        /* 0x02E688 beq.b $2e6a2 */
    if ((uint16_t)r->d[0] == 3u) goto L_02E6A2;                        /* 0x02E68A cmpi.w #$3, d0; 0x02E68E beq.b $2e6a2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x02E690 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));          /* 0x02E694 addi.w #$1c, d0 */
    push_long(m, r, 0x0002E69Eu);                                        /* 0x02E698 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02E69E:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E69E bra.w $2d4d8 */
L_02E6A2:
    push_long(m, r, 0x0002E6A6u);                                        /* 0x02E6A2 jsr $2d894(pc) */
    return leave(r, 0x0002D894u);
L_02E6A6:
    return leave(r, 0x0002D4D8u);                                        /* 0x02E6A6 bra.w $2d4d8 */
}
