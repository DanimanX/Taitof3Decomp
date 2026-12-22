/* ROM 0x02FF36: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02FF36(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002FF5Au: goto L_02FF5A;
    default: goto L_02FF36;
    }

L_02FF36:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x02FF36 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x02FF3A andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) return leave(r, 0x0002FDDEu);            /* 0x02FF3E bne.w $2fdde */
    push_long(m, r, 0x0002FF46u);                                        /* 0x02FF42 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02FF46 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02FF36;                        /* 0x02FF4A beq.b $2ff36 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x02FF4C lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02FF4E swap d0 */
    r->d[0] = set_word(r->d[0], 0xD0u);                                /* 0x02FF50 move.w #$d0, d0 */
    push_long(m, r, 0x0002FF5Au);                                        /* 0x02FF54 jsr $2ac20.l */
    return leave(r, 0x0002AC20u);
L_02FF5A:
    return leave(r, 0x0002FDDEu);                                        /* 0x02FF5A bra.w $2fdde */
}
