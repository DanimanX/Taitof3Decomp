/* ROM 0x01C8CE: task continuation after the Line-A 0xA010 yield at 0x01C8C6 —
 * read a count word and a colour word from the table A2, then for 0xE0
 * entries write the count word to (A0)+ and rebuild the attribute word (A1)
 * as (A1) | 0x10F with the colour nibble inserted at bits 7-4 (bfins {24:4});
 * a zero count word instead calls 0x01C98A and clears A5+0x344.  When the
 * loop is done the task pushes the one-frame delay word and yields again at
 * the $A010 at 0x01C8CA (the capture's post state is taken there). */
#include "bb_auto.h"

int Bb_01C8CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a3, a4;
    uint16_t d1, d6, d7;

    r->a[7] += 2u;                             /* 0x01C8CE addq.l #$2,a7 */
    d7 = rd16(m, r->a[2]);                     /* 0x01C8D0 move.w (a2)+,d7 */
    r->a[2] += 2u;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (d7 == 0u) {                            /* 0x01C8D2 beq 0x01C8F0 */
        /* 0x01C8F0 bsr 0x01C98A: Line-A 0xA038 (not translated); 0x01C8F4
         * clr.b $344(a5) ; 0x01C8F8 rts. No capture reaches this path. */
        return -1;
    }
    d6 = rd16(m, r->a[2]);                     /* 0x01C8D4 move.w (a2)+,d6 */
    r->a[2] += 2u;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    d1 = 0x00DFu;                              /* 0x01C8D6 move.w #$df,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    a3 = r->a[0];                              /* 0x01C8DA movea.l a0,a3 */
    a4 = r->a[1];                              /* 0x01C8DC movea.l a1,a4 */
    do {
        uint16_t d0;

        wr16(m, a3, d7);                       /* 0x01C8DE move.w d7,(a3)+ */
        a3 += 2u;
        d0 = rd16(m, a4);                      /* 0x01C8E0 move.w (a4),d0 */
        d0 = (uint16_t)(d0 | 0x010Fu);         /* 0x01C8E2 ori.w #$10f,d0 */
        d0 = (uint16_t)((d0 & (uint16_t)~0x00F0u) | ((d6 & 0x000Fu) << 4));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; /* 0x01C8E6 bfins d6,d0{24:4} */
        d1 = (uint16_t)(d1 - 1u);              /* 0x01C8EA dbra d1,0x01c8de */
    } while (d1 != 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[3] = a3;
    r->a[4] = a4;
    (void)a5;

    /* 0x01C8EE bra 0x01C8C6 ; 0x01C8C6 move.w #$1,-(a7) ; 0x01C8CA $a010:
     * the task yields one frame; the capture's post state is taken at the
     * trap (post SP equals the entry SP). */
    push_word(m, r, 1u);
    r->pc = 0x0001C8CAu;
    return 0;
}
