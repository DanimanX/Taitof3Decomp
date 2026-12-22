/* ROM 0x030306: idle loop of an AI task: when the object is alive (bit 7 of (A2) clear) and A5+0x139A is set, clear A2+0x58
 * and yield for ever; else return. The entry address is the last word of 0x030304 subq.w #$1,$11e(a2) (the real code
 * starts at 0x030308); run from there the CPU executes that word as btst.b d0,(a6)+, whose flags nobody uses. */
#include "kk_auto.h"

int Kk_030306(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x030320u) goto L_030320;

    r->a[6] += 1u;                                                 /* 0x030306 btst.b d0, (a6)+ */
    if ((int8_t)rd8(m, r->a[2]) < 0                                /* 0x030308 tst.b $0(a2) ; 0x03030C bmi.b $30324 */
        || rd8(m, r->a[5] + 0x139Au) == 0u) {                      /* 0x03030E tst.b $139a(a5) ; 0x030312 beq.b $30324 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x030324 rts */
        return 0;
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x030314 clr.w $58(a2) */
L_030318:
    push_word(m, r, 1u);                                           /* 0x030318 move.w #$1, -(a7) */
    push_long(m, r, 0x00030320u);                                  /* 0x03031C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_030320:
    r->a[7] += 2u;                                                 /* 0x030320 addq.l #$2, a7 */
    goto L_030318;                                                 /* 0x030322 bra.b $30318 */
}
