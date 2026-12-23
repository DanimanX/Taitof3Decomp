/* ROM 0x047E66: initialize scrolling background layer descriptor A4 from ROM 0x047DCA and script A2-8 with unit scale, populate rows via Kk_047FDE, and tail-call Kk_047F2A. */
#include "kk_auto.h"

int Kk_047E66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0, a4;
    uint32_t a1;
    uint16_t d0w, d1w;
    const uint32_t ret = r->pc == 0x00047E56u || r->pc == 0x00047E5Eu ? rd32(m, r->a[7]) : 0u;   /* where the dead entries return */

    /* two more entries like 0x047E66, for the layers of the tables 0x047DAA and 0x047DBA: nothing in the ROM points or
     * branches to them (dead code, the capture enters there by injection) */
    switch (r->pc) {
    case 0x00047E56u:
        a0 = 0x00047DAAu;                                          /* 0x047E56 lea.l $47daa(pc), a0 */
        break;                                                     /* 0x047E5A bra.w $47e6a */
    case 0x00047E5Eu:
        a0 = 0x00047DBAu;                                          /* 0x047E5E lea.l $47dba(pc), a0 */
        break;                                                     /* 0x047E62 bra.w $47e6a */
    default:
        a0 = 0x00047DCAu;                                          /* 0x047E66 lea.l $47dca(pc), a0 */
        break;
    }
    a4 = rd32(m, a0);                                              /* 0x047E6A movea.l (a0)+, a4 */
    a0 += 4u;
    wr32(m, a4 + 0x0Au, rd32(m, a0));                              /* 0x047E6C move.l (a0)+, $a(a4) */
    a0 += 4u;
    wr32(m, a4 + 0x0Eu, rd32(m, a0));                              /* 0x047E70 move.l (a0)+, $e(a4) */
    a0 += 4u;
    wr32(m, a4 + 0x12u, rd32(m, a0));                              /* 0x047E74 move.l (a0)+, $12(a4) */
    a0 += 4u;

    a1 = rd32(m, a2 - 8u);                                         /* 0x047E78 movea.l -$8(a2), a1 */
    wr16(m, a4 + 0x16u, 0x1000u);                                  /* 0x047E7C move.w #$1000, $16(a4) */
    wr16(m, a4 + 0x18u, 0x1000u);                                  /* 0x047E82 move.w #$1000, $18(a4) */
    wr16(m, a4 + 0x1Au, 0u);                                       /* 0x047E88 clr.w $1a(a4) */
    wr16(m, a4 + 4u, rd16(m, a1));                                 /* 0x047E8C move.w (a1)+, $4(a4) */
    a1 += 2u;
    wr16(m, a4 + 6u, rd16(m, a1));                                 /* 0x047E90 move.w (a1)+, $6(a4) */
    a1 += 2u;

    wr32(m, a2 - 8u, a1);                                          /* 0x047E94 move.l a1, -$8(a2) */
    wr32(m, a2, a4);                                               /* 0x047E98 move.l a4, (a2) */
    wr32(m, a2 - 0x0Cu, 0x00047ECEu);                              /* 0x047E9A move.l #$47ece, -$c(a2) */
    wr16(m, a2 - 4u, 4u);                                          /* 0x047EA2 move.w #$4, -$4(a2) */

    d0w = (uint16_t)rd8(m, a5 + 0x5EA1u);                          /* 0x047EA8..0x047EAA clr.w d0 ; move.b $5ea1(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, a4 + 0x0Au);                                 /* 0x047EAE movea.l $a(a4), a0 */
    r->a[1] = a1;                                                  /* 0x047EB2 movea.l -$8(a2), a1 */
    r->a[4] = a4;

    push_long(m, r, 0x00047EBAu);                                  /* 0x047EB6 jsr $47fde(pc) */
    if (Kk_047FDE(m, r) < 0) {
        return -1;
    }

    d0w = rd16(m, rd32(m, a4 + 0x0Eu));                            /* 0x047EBA move.w ([$e, a4]), d0 */
    d1w = rd16(m, rd32(m, a4 + 0x12u));                            /* 0x047EC0 move.w ([$12, a4]), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = rd32(m, a4 + 0x0Au);                                 /* 0x047EC6 movea.l $a(a4), a0 */
    if (Kk_047F2A(m, r) < 0) {                                     /* 0x047ECA bra.w $47f2a */
        return -1;
    }
    if (ret != 0u) {
        r->pc = ret;
    }
    return 0;
}
