/* ROM 0x06F9E8: loop from (D3>>5) down to D6, calling helper at 0x06F9FE each iteration */
#include "kk_auto.h"

int Kk_06F9E8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x06F9E8  move.w d3, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[3]);

    /* 0x06F9EA  lsr.w #$5, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] >> 5));

    /* 0x06F9EC  bra.b $6F9F8 */
    goto loop_cond;

loop_body:
    /* 0x06F9EE  cmp.w d6, d7 */
    /* 0x06F9F0  bge.b $6F9F6 */
    if ((int16_t)r->d[7] >= (int16_t)r->d[6])
        goto do_subq;

    /* 0x06F9F2  jsr $6F9FE(pc) */
    push_long(m, r, 0x0006F9F6u);
    r->pc = 0x0006F9FEu;
    if (Kk_06F9FE(m, r) < 0) return -1;

do_subq:
    /* 0x06F9F6  subq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));

loop_cond:
    /* 0x06F9F8  cmp.w d4, d7 */
    /* 0x06F9FA  bge.b $6F9EE */
    if ((int16_t)r->d[7] >= (int16_t)r->d[4])
        goto loop_body;

    /* 0x06F9FC  rts */
    r->a[7] += 4u;
    return 0;
}
