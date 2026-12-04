/* ROM 0x00BA46: the "round over" branch of the stage-flow script (the entry is
 * the `beq.b 0x00BA50` at 0x00BA46, whose Z flag comes from the `tst.b
 * $21c(a5)` at 0x00BA42, the only way the ROM reaches it): when A5+0x21C is
 * zero (or A5-0x326B == 2) it queues message 0x97 through 0x0045B5C, then
 * clears the round/score/bonus state (A5+0x104, 0x203..0x20B, 0x206, 0x6CED,
 * 0x282/0x28A/0x28E/0x29A, A5-0x3272, A5-0x326E, A5-0x3652, A5-0x35D2) and
 * yields with argument 1 through the Line-A opcode $A010 at 0x00BAAA. */
#include "bb_auto.h"

int Bb_00BA46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x00BA46 beq.b $ba50: Z left by 0x00BA42 tst.b $21c(a5) */
    if (rd8(m, a5 + 0x021Cu) == 0u) {
        wr16(m, a5 + 0x20C8u, 0x0097u);         /* 0x00BA50 */
        push_long(m, r, 0x0000BA5Cu);           /* 0x00BA56 jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    } else if (rd8(m, a5 - 0x326Bu) == 2u) {    /* 0x00BA48-0x00BA4E */
        wr16(m, a5 + 0x20C8u, 0x0097u);         /* 0x00BA50 */
        push_long(m, r, 0x0000BA5Cu);           /* 0x00BA56 jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }

    wr16(m, a5 - 0x3652u, 0u);                  /* 0x00BA5C */
    wr16(m, a5 - 0x35D2u, 0u);                  /* 0x00BA62 */
    wr16(m, a5 - 0x3272u, 0u);                  /* 0x00BA68 */
    wr8(m, a5 + 0x0206u, 0u);                   /* 0x00BA6E clr.b */
    wr8(m, a5 + 0x6CEDu, 0u);                   /* 0x00BA72 clr.b */
    wr8(m, a5 + 0x0203u, 0u);                   /* 0x00BA76 clr.b */
    wr8(m, a5 - 0x326Eu, 0u);                   /* 0x00BA7A clr.b */
    wr16(m, a5 + 0x0104u, 0u);                  /* 0x00BA7E clr.w */
    wr8(m, a5 + 0x0207u, 0u);                   /* 0x00BA82 clr.b */
    wr8(m, a5 + 0x020Bu, 0u);                   /* 0x00BA86 clr.b */
    wr32(m, a5 + 0x029Au, 0u);                  /* 0x00BA8A clr.l */
    wr32(m, a5 + 0x0282u, 0u);                  /* 0x00BA8E clr.l */
    wr8(m, a5 + 0x0209u, 0u);                   /* 0x00BA92 clr.b */
    wr8(m, a5 + 0x0208u, 0u);                   /* 0x00BA96 clr.b */
    wr8(m, a5 + 0x020Au, 0u);                   /* 0x00BA9A clr.b */
    wr32(m, a5 + 0x028Au, 0u);                  /* 0x00BA9E clr.l */
    wr32(m, a5 + 0x028Eu, 0u);                  /* 0x00BAA2 clr.l */

    push_word(m, r, 0x0001u);                   /* 0x00BAA6 move.w #1,-(a7) */
    /* 0x00BAAA dc.w $a010: task yield, the captured segment ends here */
    return 0;
}
