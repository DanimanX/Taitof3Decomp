/* ROM 0x03595E: task segment; set D0.w to 0x1F and call 0x02A96A (which writes A2+0x58, sets D1=7, and yields 1 frame via jsr $A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03595E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035968u: goto L_035968;
    case 0x03597Au: goto L_03597A;
    default: goto L_03595E;
    }

L_03595E:
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x03595E move.w #$1f, d0 */
    push_long(m, r, 0x035968u);                                        /* 0x035962 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035968:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x035968 btst.b #$1d, d6; 0x03596C beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x10u);                                /* 0x035970 move.w #$10, d0 */
    push_long(m, r, 0x03597Au);                                        /* 0x035974 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03597A:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x03597A btst.b #$1d, d6; 0x03597E beq.w $337c8 */
    goto L_03595E;                                                     /* 0x035982 bra.w $3595e */
}
