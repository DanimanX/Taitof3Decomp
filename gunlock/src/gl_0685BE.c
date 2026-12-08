/* ROM 0x0685BE: count how many of the six 16-bit fields at A4+0x80 + i*0x20 (i = 0..5)
 * are non-zero, leaving the count in D1 (A3 ends past the last field, D0 = -1 in its
 * low word with the high word untouched, as DBRA only works on the low 16 bits). */
#include "gl_auto.h"

int Gl_0685BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3, d1;
    uint16_t d0;

    a3 = r->a[4] + 0x0080u;                        /* 0x0685BE lea.l $80(a4),a3 */
    d0 = 5u;                                       /* 0x0685C2 move.w #$5,d0    */
    d1 = 0u;                                       /* 0x0685C6 moveq #$0,d1     */

    do {                                           /* 0x0685C8 loop body        */
        if (rd16(m, a3) != 0) {                    /* 0x0685C8 tst.w (a3)       */
            /* 0x0685CA bne.b $685CE -> taken, skip the increment */
        } else {
            d1 = (d1 + 1u) & 0xFFFFu;              /* 0x0685CC addq.w #$1,d1    */
        }
        a3 = (a3 + 0x0020u) & 0xFFFFFFFFu;         /* 0x0685CE adda.w #$20,a3   */
        d0 = (uint16_t)(d0 - 1u);                  /* 0x0685D2 dbra d0,$685C8   */
    } while (d0 != 0xFFFFu);

    r->a[3] = a3;
    /* DBRA only touches the low word: the high word of D0 keeps its entry value */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0;
    r->d[1] = d1;

    /* 0x0685D6 cmpi.w #$6,d1 : flags only, no register change */
    r->a[7] = r->a[7] + 4u;                        /* 0x0685DA rts              */
    return 0;
}
