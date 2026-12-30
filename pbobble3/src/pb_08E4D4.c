/* ROM 0x08E4D4: wait until A5-0x3F6 >= 1 (re-arming A5-0x3DA to 0x08E4D4), then
 * queue palette transfer from 0x0032FA (base 0x20, count 0x20) via Pb_002E0E,
 * set A5+0x2FD2 = 0x14F, D7 = 3, and advance coroutine pointer to 0x08E506. */
#include "pb_auto.h"

int Pb_08E4D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 1) {      /* 0x08E4D4..0x08E4DA cmpi.w #$1, -$3f6(a5) ; blt.b $8e4ca */
        wr32(m, a5 - 0x03DAu, 0x0008E4D4u);         /* 0x08E4CA move.l #$8e4d4, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E4D2 rts */
        return 0;
    }

    push_word(m, r, 0x0020u);                       /* 0x08E4DC move.w #$20, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x08E4E0 move.w #$20, -(a7) */
    push_long(m, r, 0x000032FAu);                   /* 0x08E4E4 move.l #$32fa, -(a7) */
    push_long(m, r, 0x0008E4F0u);                   /* 0x08E4EA jsr $2e0e.l */
    if (Pb_002E0E(m, r) != 0)
        return -1;
    r->a[7] += 8u;                                  /* 0x08E4F0 lea.l $8(a7), a7 */

    wr16(m, a5 + 0x2FD2u, 0x014Fu);                 /* 0x08E4F4 move.w #$14f, $2fd2(a5) */
    r->d[7] = 0x00000003u;                          /* 0x08E4FA moveq #$3, d7 */
    wr32(m, a5 - 0x03DAu, 0x0008E506u);             /* 0x08E4FC move.l #$8e506, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x08E504 rts */
    return 0;
}
