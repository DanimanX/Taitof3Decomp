/* ROM 0x0077E4: D0 = 0 if bit 7 of 2(A2) is set, else fall into 0x0077F0 (command sequence match) */
#include "kk_auto.h"

int Kk_0077E4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    uint8_t d1;

    if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                         /* 0x0077E4..0x0077EA btst.b #$7,$2(a2) ; beq.b $77f0 */
        r->d[0] = 0u;                                              /* 0x0077EC moveq #$0,d0 ; 0x0077EE rts */
        goto done;
    }
    r->d[0] = rd32(m, rd32(m, a2 + 0x6Cu) + 4u);                   /* 0x0077F0 move.l ([$6c,a2],$4),d0 */
    if ((int32_t)r->d[0] <= (int32_t)rd32(m, a2 + 4u))             /* 0x0077F8..0x0077FC cmp.l $4(a2),d0 ; bgt.b $780c */
        r->a[1] = r->a[0];                                         /* 0x0077FE movea.l a0,a1 ; 0x007800 bra.b $780c */
    r->d[0] = 7u;                                                  /* 0x00780C moveq #$7,d0 */
    r->a[0] = rd32(m, a2 + 0x70u);                                 /* 0x00780E movea.l $70(a2),a0 */
    if ((rd8(m, a2) & 0x80u) != 0u)                                /* 0x007812..0x007818 btst.b #$7,$0(a2) ; beq.b $781e */
        r->d[0] = 0x000Bu;                                         /* 0x00781A move.w #$b,d0 */
    for (;;) {                                                     /* find the first input of the sequence */
        d1 = (uint8_t)(~rd8(m, r->a[0]) & 0x0Fu);                  /* 0x00781E..0x007822 move.b (a0),d1 ; not.b d1 ; andi.b #$f,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
        if (d1 == rd8(m, r->a[1])) break;                          /* 0x007826..0x007828 cmp.b (a1),d1 ; beq.b $7834 */
        r->a[0] += 1u;                                             /* 0x00782A adda.w #$1,a0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));     /* 0x00782E dbra d0,$781e */
        if ((uint16_t)r->d[0] == 0xFFFFu) goto done;               /* 0x007832 rts */
    }
    r->a[0] += 1u;                                                 /* 0x007834 adda.w #$1,a0 */
    r->a[1] += 1u;                                                 /* 0x007838 adda.w #$1,a1 (its sign is not tested here) */
    r->d[0] = 9u;                                                  /* 0x00783C moveq #$9,d0 */
    for (;;) {                                                     /* the next inputs, each within 10 steps of the last */
        d1 = (uint8_t)(~rd8(m, r->a[0]) & 0x0Fu);                  /* 0x00783E..0x007842 move.b (a0),d1 ; not.b d1 ; andi.b #$f,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
        if (d1 == rd8(m, r->a[1])) {                               /* 0x007846..0x007848 cmp.b (a1),d1 ; beq.b $7854 */
            r->a[0] += 1u;                                         /* 0x007854 adda.w #$1,a0 */
            r->a[1] += 1u;                                         /* 0x007858 adda.w #$1,a1 */
            r->d[0] = 9u;                                          /* 0x00785C moveq #$9,d0 */
            if ((int8_t)rd8(m, r->a[1]) < 0) break;                /* 0x00785E..0x007860 tst.b (a1) ; bpl.b $783e ; 0x007862 rts */
            continue;
        }
        r->a[0] += 1u;                                             /* 0x00784A adda.w #$1,a0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));     /* 0x00784E dbra d0,$783e */
        if ((uint16_t)r->d[0] == 0xFFFFu) break;                   /* 0x007852 rts */
    }
done:
    r->pc = rd32(m, r->a[7]);                                      /* every path ends in rts */
    r->a[7] += 4u;
    return 0;
}
