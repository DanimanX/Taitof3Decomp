/* ROM 0x046330: secret-code action 1: if title/demo flags permit, queue
 * command 4 via Bb_0F42E6; always sets A5+0x207 = 0xFF. */
#include "bb_auto.h"

int Bb_046330(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) == 0u &&          /* 0x046330 tst.b -$7e62(a5) */
        rd8(m, a5 + 0x021Cu) != 0u &&          /* 0x046336 tst.b $21c(a5) */
        rd8(m, a5 - 0x326Bu) != 2u) {          /* 0x04633C cmpi.b #2,-$326b(a5) */
        /* 0x046344-0x046350: push #4, cmpi.w #$8b,(a7), pop, bne $46364 (always taken) */
        goto done;
    }
    wr16(m, a5 - 0x32B4u, 4u);                 /* 0x046352 */
    push_word(m, r, 4u);                       /* 0x046358 */
    push_long(m, r, 0x00046362u);              /* 0x04635C jsr 0x0F42E6 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x046362 addq.l #2,a7 */
done:
    wr8(m, a5 + 0x0207u, 0xFFu);               /* 0x046364 st.b $207(a5) */
    r->a[7] += 4u;                             /* 0x046368 rts */
    return 0;
}
