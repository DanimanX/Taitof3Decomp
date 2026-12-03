/* ROM 0x0ABB7A: initialize item state 7 and set its movement and display fields. */
#include "bb_auto.h"

/* ROM 0x0ABB86: move the item down by five pixels, set its timer, and
 * choose a static sprite or initialize the animation. */
static int finish_item_init(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    int32_t kind = (int16_t)r->d[0];

    wr16(m, item + 0x0Au, (uint16_t)(rd16(m, item + 0x0Au) + 5u)); /* 0x0ABB86 addq.w */
    /* 0x0ABB8A bra.b 0x0ABBA0 */
    wr16(m, item + 0x26u, 0x0258u);           /* 0x0ABBA0 move.w */
    if (rd16(m, r->a[3] + (uint32_t)(kind * 8)) != 0u) { /* 0x0ABBA6 tst.w ; 0x0ABBAA beq.b */
        push_long(m, r, 0x000ABBB0u);         /* 0x0ABBAC bsr.w 0x0ABE70 */
        if (Bb_0ABE70(m, r) < 0)
            return -1;
        /* 0x0ABBB0 bra.b 0x0ABBB6 */
    } else {
        wr16(m, item + 4u, (uint16_t)r->d[2]); /* 0x0ABBB2 move.w */
    }
    r->a[7] += 4u;                            /* 0x0ABBB6 rts */
    return 0;
}

int Bb_0ABB7A(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[4] + 0x24u, 7u);              /* 0x0ABB7A move.b */
    wr16(m, r->a[4] + 0x10u, 0x8080u);        /* 0x0ABB80 move.w */
    return finish_item_init(m, r);            /* fall through to 0x0ABB86 */
}
