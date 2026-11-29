/* ROM 0x15AC34: claim one of the eight A5+0x4DCA long slots for A4 (D1 = 0),
 * or, when all eight are taken, latch the 0x15B44A handler into A4+0x1C and
 * seed A4+0x20/+0x44 (D1 = 1). */
#include "ea_auto.h"

int Ea_15AC34(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a2 = a5 + 0x4DCAu;                     /* 0x15AC34 lea 0x4DCA(a5) */
    uint16_t d1 = 7u;                               /* 0x15AC38 move.w #7,d1 */
    uint32_t d1out;

    for (;;) {
        if (rd32(m, a2) == 0u) {                    /* 0x15AC3C tst.l (a2) ; bne */
            wr32(m, a2, a4);                        /* 0x15AC42 move.l a4,(a2) */
            d1out = 0u;                             /* 0x15AC44 moveq #0,d1 */
            r->d[1] = d1out;
            r->a[2] = a2;
            r->a[7] += 4u;                          /* 0x15AC66 rts */
            return 0;
        }
        a2 += 4u;                                   /* 0x15AC48 lea 4(a2),a2 */
        d1 = (uint16_t)(d1 - 1u);                   /* 0x15AC4C dbra d1 */
        if (d1 == 0xFFFFu)
            break;
    }

    /* 0x15AC50: no free slot */
    wr32(m, a4 + 0x001Cu, 0x0015B44Au);
    r->a[0] = a4 + 0x0034u;                         /* 0x15AC58 lea 0x34(a4) */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x15AC5C */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x15AC60 clr.w */
    r->d[1] = 1u;                                   /* 0x15AC64 moveq #1,d1 */
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x15AC66 rts */
    return 0;
}
