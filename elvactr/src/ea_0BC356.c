/* ROM 0x0BC356: arm the elevator-car controller on object A4 while the
 * "attract/idle" flag at A5+0x4EB8 is set: state 3, timer 0x10, sound 0x53,
 * step vector 0x0BC482 and a cleared word at +0x44. With the flag clear it
 * falls through to the bare rts at 0x0BC354 and changes nothing.
 *
 *   0BC356  tst.w $4eb8(a5) ; beq $0bc354 (bare rts)
 *   0BC35C  move.w #$3,$4e(a4) ; move.w #$10,$54(a4)
 *   0BC368  move.w #$53,-(a7) ; jsr $2f3a.l ; lea $2(a7),a7
 *   0BC376  move.l #$0bc482,$1c(a4)
 *   0BC37E  lea $34(a4),a0 ; move.l a0,$20(a4) ; clr.w $44(a4) ; rts
 */
#include "ea_auto.h"

int Ea_0BC356(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if (rd16(m, a5 + 0x4EB8u) == 0u) {             /* 0x0BC356 tst.w ; beq -> rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    wr16(m, a4 + 0x4Eu, 0x0003u);                  /* 0x0BC35C */
    wr16(m, a4 + 0x54u, 0x0010u);                  /* 0x0BC362 */

    push_word(m, r, 0x0053u);                      /* 0x0BC368 move.w #$53,-(a7) */
    push_long(m, r, 0x0BC372u);                    /* 0x0BC36C jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0BC372 lea.l $2(a7), a7 */

    wr32(m, a4 + 0x1Cu, 0x000BC482u);              /* 0x0BC376 */
    r->a[0] = a4 + 0x34u;                          /* 0x0BC37E lea.l $34(a4), a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0BC382 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                       /* 0x0BC386 clr.w $44(a4) */

    r->a[7] = sp + 4u;                             /* 0x0BC38A rts */
    return 0;
}
