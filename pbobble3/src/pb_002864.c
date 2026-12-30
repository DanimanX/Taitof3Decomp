/* ROM 0x002864: initialize sprite RAM headers/terminators (0x600000/0x608000) and call Pb_00291E. */
#include "pb_auto.h"

int Pb_002864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint32_t a0, a1, a2, d1;
    uint16_t d0w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x002864 movem.l d0-d3/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);
    wr32(m, save_sp + 24u, r->a[2]);

    wr16(m, a5 - 0x23F6u, 0u);                      /* 0x002868 clr.w -$23f6(a5) */

    push_long(m, r, 0x00002870u);                   /* 0x00286C bsr.w $291e */
    rc = Pb_00291E(m, r);
    if (rc < 0) {
        return rc;
    }

    a0 = 0x00600000u;                               /* 0x002870 lea.l $600000.l, a0 */
    a1 = 0x00600010u;                               /* 0x002876 lea.l $600010.l, a1 */
    a2 = 0x00600020u;                               /* 0x00287C lea.l $600020.l, a2 */

    d0w = (uint16_t)(rd16(m, a5 - 0x0628u) & 0x0001u); /* 0x002882..0x002886 */
    d1 = rd32(m, 0x00002916u + (uint32_t)d0w * 4u); /* 0x00288A move.l $8a(pc, d0.w*4), d1 */
    d0w = (uint16_t)((d0w >> 3) | (d0w << 13));     /* 0x002892 ror.w #$3, d0 ; 0x002894 ori.w #$0, d0 */
    wr16(m, a5 - 0x2400u, d0w);                     /* 0x002898 move.w d0, -$2400(a5) */

    d1 |= 0xA0000000u;                              /* 0x0028B6 ori.l #$a0000000, d1 */
    d3w = 1u;                                       /* 0x00289C move.w #$1, d3 */
    do {
        wr16(m, a0 + 2u, 0xFFFFu);                  /* 0x0028A0 */
        wr16(m, a0 + 6u, 0x8000u);                  /* 0x0028A6 */
        wr16(m, a0 + 0xAu, d0w);                    /* 0x0028AC */
        wr16(m, a1 + 2u, 0xFFFFu);                  /* 0x0028B0 */
        wr32(m, a1 + 4u, d1);                       /* 0x0028BC */
        wr16(m, a2 + 2u, 0xFFFFu);                  /* 0x0028C0 */
        wr32(m, a2 + 4u, 0x50000000u);              /* 0x0028C6..0x0028CC */
        a0 += 0x8000u;                              /* 0x0028D0 lea.l $8000(a0), a0 */
        a1 += 0x8000u;                              /* 0x0028D8 lea.l $8000(a1), a1 */
        a2 += 0x8000u;                              /* 0x0028E0 lea.l $8000(a2), a2 */
        d3w = (uint16_t)(d3w - 1u);                 /* 0x0028E8 dbra d3, $28a0 */
    } while (d3w != 0xFFFFu);

    a0 = 0x00603FF0u;                               /* 0x0028EC */
    wr32(m, a0 + 0u, 0u);                           /* 0x0028F2 */
    wr32(m, a0 + 4u, 0u);                           /* 0x0028F4 */
    wr32(m, a0 + 8u, 0u);                           /* 0x0028F6 */
    wr16(m, a0 + 12u, 0x83FFu);                     /* 0x0028F8 */
    wr16(m, a0 + 14u, 0u);                          /* 0x0028FC */

    a0 = 0x0060BFF0u;                               /* 0x0028FE */
    wr32(m, a0 + 0u, 0u);                           /* 0x002904 */
    wr32(m, a0 + 4u, 0u);                           /* 0x002906 */
    wr32(m, a0 + 8u, 0u);                           /* 0x002908 */
    wr16(m, a0 + 12u, 0x8BFFu);                     /* 0x00290A */
    wr16(m, a0 + 14u, 0u);                          /* 0x00290E */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x002910 movem.l (a7)+, d0-d3/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[2] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                              /* 0x002914 rts */
    return 0;
}
