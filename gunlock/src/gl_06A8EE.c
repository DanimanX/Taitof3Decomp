/* ROM 0x06A8EE: for each of the four 0x30-byte slots at A4+0x140 with a
 * non-zero state word, write the slot's 0x20 word from one of four sub-tables
 * of the 0x06A71C table (offset +0x20 when A3+0x22 is set, +0x10 when A3+0x24
 * is set), indexed by state-1. */
#include "gl_auto.h"

int Gl_06A8EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d7 = r->d[7];
    uint32_t a0;
    uint32_t a3 = a4 + 0x140u;                          /* 0x06A8EE lea.l $140(a4),a3 */

    d7 = 0u;                                            /* 0x06A8F2 moveq #$0,d7 */
    for (;;) {
        a0 = 0x0006A71Cu;                               /* 0x06A8F4 lea.l $6a71c(pc),a0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a3);          /* 0x06A8F8 move.w (a3),d0 */
        if ((d0 & 0xFFFFu) != 0u) {                     /* 0x06A8FA beq.b $6a918 */
            d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) - 1u) & 0xFFFFu); /* 0x06A8FC subq.w #$1,d0 */
            if (rd16(m, a3 + 0x22u) != 0u)              /* 0x06A8FE tst.w $22(a3) ; 0x06A902 beq */
                a0 += 0x20u;                            /* 0x06A904 adda.w #$20,a0 */
            if (rd16(m, a3 + 0x24u) != 0u)              /* 0x06A908 tst.w $24(a3) ; 0x06A90C beq */
                a0 += 0x10u;                            /* 0x06A90E adda.w #$10,a0 */
            wr16(m, a3 + 0x20u,
                 rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 2u)); /* 0x06A912 */
        }
        a3 += 0x30u;                                    /* 0x06A918 adda.w #$30,a3 */
        d7 = (d7 & 0xFFFF0000u) | (((d7 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x06A91C addq.w #$1,d7 */
        if ((d7 & 0xFFFFu) == 4u)                       /* 0x06A91E cmpi.w #$4,d7 ; 0x06A922 bne.w */
            break;
    }

    r->d[0] = d0;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                  /* 0x06A926 rts */
    return 0;
}
