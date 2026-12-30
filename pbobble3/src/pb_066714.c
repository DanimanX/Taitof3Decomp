/* ROM 0x066714: copy 5x12-byte entries from ROM 0x175338 into 0x400210, fill 0x11 words at 0x40024C with 0xFFFF, and call Pb_066248. */
#include "pb_auto.h"

int Pb_066714(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = 0x004001F0u;
    uint32_t a0 = 0u;
    uint32_t a1 = 0u;
    uint32_t d1;

    push_long(m, r, r->a[2]);                       /* 0x066714 move.l a2, -(a7) */
    r->a[2] = a2;                                   /* 0x066716 movea.l #$4001f0, a2 */

    for (d1 = 0u; (int32_t)d1 < 5; d1 += 1u) {      /* 0x06671C..0x06673E */
        uint32_t off = d1 * 12u;                    /* 0x06671E..0x066724 d0 = d1 * 12 */
        a0 = a2 + 0x20u + off;                      /* 0x066726 lea $20(a2, d0.l), a0 */
        a1 = 0x00175338u + off;                     /* 0x06672A..0x066730 */
        wr32(m, a0 + 0u, rd32(m, a1 + 0u));         /* 0x066732 move.l (a1)+, (a0)+ */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));         /* 0x066734 move.l (a1)+, (a0)+ */
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));         /* 0x066736 move.l (a1)+, (a0)+ */
        a0 += 12u;
        a1 += 12u;
    }

    for (d1 = 0u; d1 < 0x11u; d1 += 1u) {           /* 0x066740..0x066750 */
        wr16(m, a2 + 0x5Cu + d1 * 2u, 0xFFFFu);     /* 0x066744 move.w #$ffff, $5c(a2, d1.l*2) */
    }

    r->d[0] = 0x00000011u;                          /* 0x06674C moveq #$11, d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00000060u);                   /* 0x066752 pea.l $60.w */
    push_long(m, r, a2 + 0x20u);                    /* 0x066756 pea.l $20(a2) */
    push_long(m, r, 0x0006675Eu);                   /* 0x06675A jsr $66248(pc) */
    if (Pb_066248(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x06675E addq.l #$8, a7 */

    r->a[2] = rd32(m, r->a[7]);                     /* 0x066760 movea.l (a7)+, a2 */
    r->a[7] = sp + 4u;                              /* 0x066762 rts */
    return 0;
}
