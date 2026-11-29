/* ROM 0x1567E6: scripted banner/label state step of object A4. Unless the
 * global pause word A5+0x4DC8 is set, it counts the script timer at A4+0xD4
 * down; when it expires it draws the current script word pair through
 * 0x150D78 (text upload to 0x626200), advances the script pointer A4+0xD6 by
 * one 4-byte pair and either re-arms the timer with the next pair's duration
 * or, when that word is negative, switches the object to the handler 0x156772
 * (sprite ptr A4+0x20 = A4+0x34, flags +0x44 = 0, wait +0x56 = 0x258).
 * Both paths end in the tail jump `jmp $3AA6.w` (jmp (A4+0x18)), where the
 * capture stops.
 *
 *   1567E6  if word A5+0x4DC8 != 0 -> 0x156820
 *   1567EE  --word A4+0xD4 ; if >= 0 -> 0x156820
 *   1567F6  A1 = long A4+0xD6 ; D0.w = word 2(A1) ; push D0, 0x626200
 *   156806  jsr 0x150D78 ; SP += 6 ; A1 += 4
 *   156812  if word (A1) < 0 -> 0x156826 switch state
 *   156818  long A1 -> A4+0xD6 ; word (A1) -> A4+0xD4 -> 0x156820
 *   156826  long 0x156772 -> A4+0x1C ; A0 = A4+0x34 ; A4+0x20 = A0
 *           word 0 -> A4+0x44 ; word 0x258 -> A4+0x56
 *   156820  jmp $3AA6.w */
#include "ea_auto.h"

int Ea_1567E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint16_t d0, v;

    if (rd16(m, r->a[5] + 0x4DC8u) != 0u)              /* 0x1567E6 tst.w ; bne */
        return 0;                                      /* 0x156820 jmp $3aa6.w */

    v = (uint16_t)(rd16(m, a4 + 0xD4u) - 1u);          /* 0x1567EE subq.w #$1,$d4(a4) */
    wr16(m, a4 + 0xD4u, v);
    if ((int16_t)v >= 0)                               /* 0x1567F2 bge.w */
        return 0;                                      /* 0x156820 jmp $3aa6.w */

    a1 = rd32(m, a4 + 0xD6u);                          /* 0x1567F6 movea.l $d6(a4),a1 */
    r->a[1] = a1;
    d0 = rd16(m, a1 + 0x02u);                          /* 0x1567FA move.w 2(a1),d0 */
    r->d[0] = set_word(r->d[0], d0);
    push_word(m, r, d0);                               /* 0x1567FE move.w d0,-(a7) */
    push_long(m, r, 0x00626200u);                      /* 0x156800 pea.l $626200.l */
    push_long(m, r, 0x0015680Cu);                      /* 0x156806 jsr $150d78.l */
    Ea_150D78(m, r);
    r->a[7] += 6u;                                     /* 0x15680C lea.l 6(a7),a7 */
    a1 += 4u;                                          /* 0x156810 addq.w #$4,a1 */
    r->a[1] = a1;
    if ((int16_t)rd16(m, a1) < 0) {                    /* 0x156812 tst.w (a1) ; bmi */
        wr32(m, a4 + 0x1Cu, 0x00156772u);              /* 0x156826 */
        r->a[0] = a4 + 0x34u;                          /* 0x15682E lea $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x156832 */
        wr16(m, a4 + 0x44u, 0u);                       /* 0x156836 clr.w $44(a4) */
        wr16(m, a4 + 0x56u, 0x0258u);                  /* 0x15683A */
        return 0;                                      /* 0x156840 jmp $3aa6.l */
    }
    wr32(m, a4 + 0xD6u, a1);                           /* 0x156818 */
    wr16(m, a4 + 0xD4u, rd16(m, a1));                  /* 0x15681C */
    return 0;                                          /* 0x156820 jmp $3aa6.l */
}
