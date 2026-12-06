/* ROM 0x0E9A48: per-frame pad/credit poll: latch the inputs and run the
 * Fixed: SP - Bb_0ECF58 leaks 8 bytes (Bb_0ED4D6 -1 Line-A path), SP reset before the epilogue.
 * player-join logic (0x0ECF58), bump the frame word A5-0x7ED0, and when the
 * request byte A5-0x7EC9 is set (and the busy byte A5-0x7ECB is clear) take
 * it over: raise A5-0x7ECB, clear A5-0x7EC9 and A5-0x7ECA, bump A5-0x7ED8 and
 * latch A5-0x7ECE once; finally clear A5-0x7EDC. This is the consumer of the
 * handshake that 0x0E9A18 spins on. */
#include "bb_auto.h"

int Bb_0E9A48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    push_long(m, r, 0x0E9A4Eu);               /* 0x0E9A48 jsr $ecf58.l */
    if (Bb_0ECF58(m, r) < 0)
        return -1;
    /* Bb_0ECF58 leaves the stack 8 bytes low: Bb_0ED4D6 returns -1 (Line-A
     * 0x0ED516, untranslated) without popping its return address for the two
     * records whose counter byte is > 0x1E (0x400242/0x400246 here). */
    r->a[7] = sp;

    wr16(m, a5 - 0x7ED0u, (uint16_t)(rd16(m, a5 - 0x7ED0u) + 1u)); /* 0x0E9A4E */
    if (rd8(m, a5 - 0x7ECBu) == 0u            /* 0x0E9A52 tst.b ; bne 0x0E9A78 */
        && rd8(m, a5 - 0x7EC9u) != 0u) {      /* 0x0E9A58 tst.b ; beq 0x0E9A78 */
        wr16(m, a5 - 0x7ED8u, (uint16_t)(rd16(m, a5 - 0x7ED8u) + 1u)); /* 0x0E9A5E addq.w */
        wr8(m, a5 - 0x7ECAu, 0u);             /* 0x0E9A62 clr.b */
        wr8(m, a5 - 0x7ECBu, 0xFFu);          /* 0x0E9A66 st.b */
        wr8(m, a5 - 0x7EC9u, 0u);             /* 0x0E9A6A clr.b */
        if (rd8(m, a5 - 0x7ECEu) == 0u)       /* 0x0E9A6E tst.b ; bne 0x0E9A78 */
            wr8(m, a5 - 0x7ECEu, 0xFFu);      /* 0x0E9A74 st.b */
    }
    wr16(m, a5 - 0x7EDCu, 0u);                /* 0x0E9A78 clr.w */
    r->a[7] += 4u;                            /* 0x0E9A7C rts */
    return 0;
}
