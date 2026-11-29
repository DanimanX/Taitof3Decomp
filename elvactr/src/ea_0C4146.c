/* ROM 0x0C4146: probe two object lists for a neighbour of A2. The probe point
 * is A2+0x08/A2+0x0C into D4/D5; then, for each of the two lists whose head
 * word at A5-0x6F6 / A5+0x1E6 is non-negative, sweep it with 0x0C416C using
 * the list base A5-0x6F2 / A5+0x1EA.
 *
 *   0C4146  move.w $8(a2),d4 ; move.w $c(a2),d5
 *   0C414E  move.w -$6f6(a5),d0 ; bmi.b c415c
 *   0C4154  lea.l -$6f2(a5),a1 ; bsr.w c416c
 *   0C415C  move.w $1e6(a5),d0 ; bmi.b c416a
 *   0C4162  lea.l $1ea(a5),a1 ; bsr.w c416c ; rts */
#include "ea_auto.h"

int Ea_0C4146(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x0008u)); /* 0x0C4146 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x000Cu)); /* 0x0C414A */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x06F6u));      /* 0x0C414E */
    if ((int16_t)(uint16_t)r->d[0] < 0)                      /* 0x0C4152 bmi.b */
        goto L_0C415C;
    r->a[1] = a5 - 0x06F2u;                                  /* 0x0C4154 lea */
    push_long(m, r, 0x0C415Cu);                              /* 0x0C4158 bsr.w */
    (void)Ea_0C416C(m, r);

L_0C415C:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x01E6u));      /* 0x0C415C */
    if ((int16_t)(uint16_t)r->d[0] < 0)                      /* 0x0C4160 bmi.b */
        goto L_0C416A;
    r->a[1] = a5 + 0x01EAu;                                  /* 0x0C4162 lea */
    push_long(m, r, 0x0C416Au);                              /* 0x0C4166 bsr.w */
    (void)Ea_0C416C(m, r);

L_0C416A:
    r->a[7] += 4u;                                           /* 0x0C416A rts */
    return 0;
}
