/* ROM 0x048A8A: unused: put -2 * |D7 - D6| in the byte 2 of D4 (zoom). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_048A8A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[7]));                   /* 0x048A8A move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[6]));         /* 0x048A8C sub.w d6, d0 */
    if ((r->d[0] & 0x8000u) != 0u) goto L_048A92;                       /* 0x048A8E bmi.b $48a92 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - r->d[0]));              /* 0x048A90 neg.w d0 */
L_048A92:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));         /* 0x048A92 add.w d0, d0 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x048A94 swap d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);              /* 0x048A96 move.b d0, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x048A98 swap d4 */
    return rts(m, r);                                                   /* 0x048A9A rts */
}
