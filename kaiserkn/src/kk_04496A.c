/* ROM 0x04496A: unused countdown $16a(a2) through the steps of the table $ca(a2) (index $16c(a2)). No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_04496A(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x16Au) < 1) {                       /* 0x04496E blt.b $44948 */
        wr16(m, r->a[2] + 0x16Au, (uint16_t)(rd16(m, r->a[2] + 0x16Au) - 1u));
        return leave(r, 0x044948u);
    }
    wr16(m, r->a[2] + 0x16Au, (uint16_t)(rd16(m, r->a[2] + 0x16Au) - 1u));/* 0x04496A subq.w #$1, $16a(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x16Au));             /* 0x044970 move.w $16a(a2), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x16Cu));             /* 0x044974 move.w $16c(a2), d1 */
    if ((uint16_t)r->d[0] > rd16(m, r->a[2] + 0xCAu + (uint32_t)((int32_t)(int16_t)r->d[1] * 2))) return leave(r, 0x044786u);/* 0x044978 cmp.w $ca(a2, d1.w * 2), d0 ; 0x04497E bhi.w $44786 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x044982 subq.w #$1, d1 */
    if ((r->d[1] & 0x8000u) != 0u) return leave(r, 0x044948u);          /* 0x044984 bmi.b $44948 */
    wr16(m, r->a[2] + 0x16Cu, (uint16_t)r->d[1]);                       /* 0x044986 move.w d1, $16c(a2) */
    return rts(m, r);                                                   /* 0x04498A rts */
}
