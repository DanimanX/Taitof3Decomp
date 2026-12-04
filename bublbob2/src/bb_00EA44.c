/* ROM 0x00EA44: task body resumed after a Line-A 0xA015 delay (so it first
 * discards the argument word the caller left on the stack): seed the effect
 * object at A5-0x6EB8 (0x401148) - state 0x84, tile from the caller's list
 * (A1)+, x = 0xA0, y = 0x120, priority 0xF800, display word 0 - and unless the
 * game is in the demo/versus mode that silences it, start sound 0x93 through
 * 0x045B5C.  Then yields one frame via Line-A 0xA010. */
#include "bb_auto.h"

int Bb_00EA44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1 = r->a[1], a6;

    r->a[7] += 2u;                                    /* 0x00EA44 addq.l #2,a7 */
    if (rd8(m, a5 + 0x0209u) != 0u)                   /* 0x00EA46 tst.b ; beq */
        wr8(m, a5 + 0x0208u, 0xFFu);                  /* 0x00EA4C st.b */
    a6 = a5 - 0x6EB8u;                                /* 0x00EA50 lea -$6eb8(a5),a6 */
    r->a[6] = a6;
    wr8(m, a6, 0x84u);                                /* 0x00EA54 */
    wr16(m, a6 + 0x10u, 0u);                          /* 0x00EA58 */
    wr16(m, a6 + 6u, 0x00A0u);                        /* 0x00EA5E */
    wr16(m, a6 + 0x0Au, 0x0120u);                     /* 0x00EA64 */
    wr16(m, a6 + 4u, rd16(m, a1));                    /* 0x00EA6A move.w (a1)+,$4(a6) */
    a1 += 2u;
    r->a[1] = a1;
    wr8(m, a6 + 0x0Eu, 0u);                           /* 0x00EA6E */
    wr16(m, a6 + 0x12u, (uint16_t)(0u + 0xF800u));    /* 0x00EA74-0x00EA7A */
    wr16(m, a6 + 4u, 0u);                             /* 0x00EA80 */
    if (rd8(m, a5 + 0x021Cu) == 0u ||                 /* 0x00EA86 tst.b ; beq */
        rd8(m, a5 - 0x326Bu) == 2u) {                 /* 0x00EA8C cmpi.b #2 ; bne */
        wr16(m, a5 + 0x20C8u, 0x0093u);               /* 0x00EA94 */
        push_long(m, r, 0x0000EAA0u);                 /* 0x00EA9A jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }
    push_word(m, r, 1u);                              /* 0x00EAA0 move.w #1,-(a7) */
    /* 0x00EAA4 dc.w $a010: Line-A 0x0E9716 frame yield; the capture stops
     * here (captured exit), so the RTE side effects are not modelled. */
    return 0;
}
