/* ROM 0x0077F0: shared routine (was private in 8 files) */
#include "kk_auto.h"

/* ROM 0x0077F0 */
int Kk_0077F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[0] = rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u);                    /* 0x0077F0 move.l ([$6c, a2], $4), d0 */
    if ((int32_t)r->d[0] > (int32_t)rd32(m, a2 + 0x04u)) goto L_00780C; /* 0x0077F8..0x0077FC cmp.l $4(a2), d0 ; bgt.b $780c */
    r->a[1] = r->a[0];                                                 /* 0x0077FE..0x007800 movea.l a0, a1 ; bra.b $780c */
    goto L_00780C;
L_00780C:
    r->d[0] = 0x7u;                                                    /* 0x00780C moveq #$7, d0 */
    r->a[0] = rd32(m, a2 + 0x70u);                                     /* 0x00780E movea.l $70(a2), a0 */
    if ((rd8(m, a2) & 0x80u) == 0u) goto L_00781E;                     /* 0x007812..0x007818 btst.b #$7, $0(a2) ; beq.b $781e */
    r->d[0] = set_word(r->d[0], 0x000Bu);                              /* 0x00781A move.w #$b, d0 */
L_00781E:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x00781E move.b (a0), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[1];    /* 0x007820 not.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x0Fu); /* 0x007822 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_007834;            /* 0x007826..0x007828 cmp.b (a1), d1 ; beq.b $7834 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x00782A adda.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x00782E dbra d0, $781e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00781E;
    r->pc = rd32(m, r->a[7]);                                          /* 0x007832 rts */
    r->a[7] += 4u;
    return 0;
L_007834:
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007834 adda.w #$1, a0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007838 adda.w #$1, a1 */
    r->d[0] = 0x9u;                                                    /* 0x00783C moveq #$9, d0 */
L_00783E:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x00783E move.b (a0), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[1];    /* 0x007840 not.b d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x0Fu); /* 0x007842 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_007854;            /* 0x007846..0x007848 cmp.b (a1), d1 ; beq.b $7854 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x00784A adda.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x00784E dbra d0, $783e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00783E;
    r->pc = rd32(m, r->a[7]);                                          /* 0x007852 rts */
    r->a[7] += 4u;
    return 0;
L_007854:
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007854 adda.w #$1, a0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)0x0001u;                    /* 0x007858 adda.w #$1, a1 */
    r->d[0] = 0x9u;                                                    /* 0x00785C moveq #$9, d0 */
    if ((int8_t)rd8(m, r->a[1]) >= 0) goto L_00783E;                   /* 0x00785E..0x007860 tst.b (a1) ; bpl.b $783e */
    r->pc = rd32(m, r->a[7]);                                          /* 0x007862 rts */
    r->a[7] += 4u;
    return 0;
}
