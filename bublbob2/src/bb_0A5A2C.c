/* ROM 0x0A5A2C: begin the "stage clear" banner sequence. When the intro-attract
 * flag A5-0x7E62 is clear and A5+0x21C is set and the mode byte A5-0x326B is
 * not 2, it queues sound id 0x9F through A5-0x32B4 / 0x0F42E6 and then runs the
 * banner setup (0x0A5BC4: upload the banner tile strip, latch the script at
 * 0x0A614A and arm A5+0x699A..0x69A0). The rest of the sequence yields once
 * per script step through Line-A $A010 (0x0A5F0E / 0x0A5C3A), so the capture
 * is taken at 0x0A5A64 (bsr 0x0A5C3A) and the translation stops there. */
#include "bb_auto.h"

int Bb_0A5A2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    int play = 0;

    if (rd8(m, a5 - 0x7E62u) != 0u)                /* 0x0A5A2C tst.b */
        play = 1;                                  /* 0x0A5A30 bne -> 0x0A5A4E */
    else if (rd8(m, a5 + 0x021Cu) == 0u)           /* 0x0A5A32 */
        play = 1;                                  /* 0x0A5A36 beq -> 0x0A5A4E */
    else if (rd8(m, a5 - 0x326Bu) == 2u)           /* 0x0A5A38 */
        play = 1;                                  /* 0x0A5A3E beq -> 0x0A5A4E */

    if (!play) {
        r->a[7] -= 2u;                             /* 0x0A5A40 move.w #$9f,-(a7) */
        wr16(m, r->a[7], 0x009Fu);
        /* 0x0A5A44 cmpi.w #$8b,(a7): 0x9F != 0x8B, so 0x0A5A4C bne skips ahead */
        r->a[7] += 2u;                             /* 0x0A5A48 adda.w #$2,a7 */
    } else {
        wr16(m, a5 - 0x32B4u, 0x009Fu);            /* 0x0A5A4E */
        r->a[7] -= 2u;                             /* 0x0A5A54 move.w #$9f,-(a7) */
        wr16(m, r->a[7], 0x009Fu);
        push_long(m, r, 0x0000A5A60u);             /* 0x0A5A58 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x0A5A5E addq.l #$2,a7 */
    }

    push_long(m, r, 0x0000A5A64u);                 /* 0x0A5A60 bsr 0x0A5BC4 */
    if (Bb_0A5BC4(m, r) < 0)
        return -1;
    r->a[7] = sp;                                  /* back to the entry SP */
    return 0;                                      /* stop at 0x0A5A64 (captured exit) */
}
