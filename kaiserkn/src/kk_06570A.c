/* ROM 0x06570A: start background animation: D0 = slot (low word >> 6, pointer table 0x0656CA), script set (high word, offsets at 0x06516C)
 * and script number (low byte). */
#include "kk_auto.h"

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

int Kk_06570A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x06570Au: goto L_06570A;
    default: return -1;
    }

L_06570A:
    push_long(m, r, r->a[1]);                                       /* 0x06570A movem.l d0-d2/a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[1] = r->d[0];                                              /* 0x06570E move.l d0, d1 */
    r->d[2] = r->d[0];                                              /* 0x065710 move.l d0, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6)); /* 0x065712 lsr.w #$6, d0 */
    r->a[0] = rd32(m, 0x000656CAu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x065714 movea.l $656ca(pc, d0.w), a0 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x065718 swap d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x06571A add.w d1, d1 */
    r->a[1] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x0006516Cu + (uint32_t)(int32_t)(int16_t)r->d[1]); /* 0x06571C movea.w $fa4e(a16, d1.w), a1 */
    r->a[1] += 0x0006516Cu;                                         /* 0x065722 adda.l #$6516c, a1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x00FFu)); /* 0x065728 andi.w #$ff, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 3)); /* 0x06572C lsl.w #$3, d2 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2];       /* 0x06572E adda.w d2, a1 */
    wr32(m, r->a[0], r->a[1]);                                      /* 0x065730 move.l a1, (a0) */
    wr16(m, r->a[0] + 0x0004u, 0x0000u);                            /* 0x065732 move.w #$0, $4(a0) */
    r->a[2] = 0x00000000u;                                          /* 0x065738 movea.l #$0, a2 */
    r->a[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 0x0002u); /* 0x06573E movea.w $2(a1), a2 */
    r->a[2] += 0x0006516Eu;                                         /* 0x065742 adda.l #$6516e, a2 */
    wr32(m, r->a[0] + 0x0006u, r->a[2]);                            /* 0x065748 move.l a2, $6(a0) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06574C movem.l (a7)+, d0-d2/a0-a1 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->a[0]);
    pop_long(m, r, &r->a[1]);
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x065750 rts */
}
