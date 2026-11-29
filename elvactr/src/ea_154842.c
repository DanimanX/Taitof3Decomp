/* ROM 0x154842: reload the two words at A4+0x46 / A4+0x4A into D0/D1 and
 * re-dispatch the object at A0 through 0x14F494 with a 5-argument stack
 * frame, choosing the 0xFF80/0x0000 pair when A4+0xBA is zero and the
 * 0x0080/0x0000 pair otherwise:
 *
 *   154842  move.w $46(a4),D0 ; move.w $4a(a4),D1
 *   15484A  tst.w $ba(a4) ; bne.w 0x15486C
 *   154852  push #0 ; push #FF80 ; push A0 ; push D1.w ; push D0.w
 *   154860  jsr 0x14F494 ; lea 0xC(A7),A7 ; bra 0x154884
 *   15486C  push #80 ; push #0 ; push A0 ; push D1.w ; push D0.w
 *   15487A  jsr 0x14F494 ; lea 0xC(A7),A7
 *   154884  rts
 *
 * Only D0/D1 (low words) are set here; 0x14F494 owns the rest of the register
 * effects. Both branches push 12 bytes of args and leave A7 exactly as found. */
#include "ea_auto.h"

int Ea_154842(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;

    d0w = rd16(m, a4 + 0x0046u);                    /* 0x154842 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, a4 + 0x004Au);                    /* 0x154846 */
    r->d[1] = set_word(r->d[1], d1w);

    if (rd16(m, a4 + 0x00BAu) == 0u) {              /* 0x15484A tst.w / bne */
        push_word(m, r, 0x0000u);                   /* 0x154852 move.w #0 */
        push_word(m, r, 0xFF80u);                   /* 0x154856 move.w #FF80 */
        push_long(m, r, r->a[0]);                   /* 0x15485A move.l A0 */
        push_word(m, r, d1w);                       /* 0x15485C move.w D1 */
        push_word(m, r, d0w);                       /* 0x15485E move.w D0 */
        push_long(m, r, 0x00154866u);               /* 0x154860 jsr 0x14F494 */
        Ea_14F494(m, r);
        r->a[7] += 12u;                             /* 0x154866 lea 0xC(A7) */
    } else {
        push_word(m, r, 0x0080u);                   /* 0x15486C move.w #80 */
        push_word(m, r, 0x0000u);                   /* 0x154870 move.w #0 */
        push_long(m, r, r->a[0]);                   /* 0x154874 move.l A0 */
        push_word(m, r, d1w);                       /* 0x154876 move.w D1 */
        push_word(m, r, d0w);                       /* 0x154878 move.w D0 */
        push_long(m, r, 0x00154880u);               /* 0x15487A jsr 0x14F494 */
        Ea_14F494(m, r);
        r->a[7] += 12u;                             /* 0x154880 lea 0xC(A7) */
    }

    r->a[7] += 4u;                                  /* 0x154884 rts */
    return 0;
}
