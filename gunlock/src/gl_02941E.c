/* ROM 0x02941E: append an unsorted sprite/object entry to the render queue if count < 0x7F */
#include "gl_auto.h"

int Gl_02941E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w = rd16(m, a5 - 0x291Au);              /* 0x02941E move.w -$291a(a5), d1 */
    uint32_t a1;

    r->d[1] = set_word(r->d[1], d1w);
    /* 0x029422 cmpi.w #$7f, d1 ; bge.b $29452 */
    if ((int16_t)d1w >= 0x7F) {
        r->a[7] += 4u;                                  /* 0x029452 rts */
        return 0;
    }

    d1w = (uint16_t)(d1w + 1u);                         /* 0x029428 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 - 0x291Au, d1w);                         /* 0x02942A move.w d1, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                         /* 0x02942E movea.l -$2918(a5), a1 */
    wr16(m, a1, d1w);                                   /* 0x029432 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x029434 move.w d0, (a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                          /* 0x029436 move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x02943A movea.l -$2914(a5), a1 */
    wr16(m, a1, 0xFFFFu);                               /* 0x02943E move.w #$ffff, (a1) */
    wr32(m, a1 + 0x0Cu, r->a[0]);                       /* 0x029442 move.l a0, $c(a1) */
    wr32(m, a1 + 0x06u, r->a[4]);                       /* 0x029446 move.l a4, $6(a1) */
    a1 += 0x14u;                                        /* 0x02944A lea.l $14(a1), a1 */
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x02944E move.l a1, -$2914(a5) */

    r->a[7] += 4u;                                      /* 0x029452 rts */
    return 0;
}
