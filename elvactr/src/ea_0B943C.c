/* ROM 0x0B943C: poll the three "camera/scroll already applied" latches at
 * A5-0x84E/-0x84A/-0x846 against the last latched copies at A5-0xA7C/-0xA78/
 * -0xA74. While the timer at A5-0xA70 is 0 and all three still match, it just
 * re-arms the timer to 0. Otherwise the timer counts up; on reaching 0x78 it
 * resets and re-latches the three longs. */
#include "ea_auto.h"

int Ea_0B943C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];

    if (rd16(m, a5 - 0x0A70u) == 0u) {              /* 0x0B943C tst.w -$a70(a5) */
        d0 = rd32(m, a5 - 0x084Eu);                 /* 0x0B9442 */
        if (d0 == rd32(m, a5 - 0x0A7Cu)) {          /* 0x0B9446 cmp.l -$a7c(a5),d0 */
            d0 = rd32(m, a5 - 0x084Au);             /* 0x0B944C */
            if (d0 == rd32(m, a5 - 0x0A78u)) {      /* 0x0B9450 */
                d0 = rd32(m, a5 - 0x0846u);         /* 0x0B9456 */
                if (d0 == rd32(m, a5 - 0x0A74u)) {  /* 0x0B945A */
                    wr16(m, a5 - 0x0A70u, 0u);      /* 0x0B9460 clr.w -$a70(a5) */
                    r->d[0] = d0;
                    r->a[7] += 4u;                  /* 0x0B9464 rts */
                    return 0;
                }
            }
        }
    }

    wr16(m, a5 - 0x0A70u, (uint16_t)(rd16(m, a5 - 0x0A70u) + 1u)); /* 0x0B9466 addq.w */
    if ((int16_t)rd16(m, a5 - 0x0A70u) >= 0x78) {   /* 0x0B946A cmpi.w #$78 */
        wr16(m, a5 - 0x0A70u, 0u);                  /* 0x0B9472 */
        wr32(m, a5 - 0x0A7Cu, rd32(m, a5 - 0x084Eu)); /* 0x0B9476 */
        wr32(m, a5 - 0x0A78u, rd32(m, a5 - 0x084Au)); /* 0x0B947C */
        wr32(m, a5 - 0x0A74u, rd32(m, a5 - 0x0846u)); /* 0x0B9482 */
    }
    r->d[0] = d0;                                   /* D0 keeps the deciding load */
    r->a[7] += 4u;                                  /* 0x0B9488 rts */
    return 0;
}
