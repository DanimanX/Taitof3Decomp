/* ROM 0x047DDA: init background layer descriptor from ROM table 0x047DAA and script A2-8 (bra into the body of 0x047DE6 at 0x047DEA). */
/* DATA 0x047DAA-0x047DD9: 3 records of 4 pointers (layer, map, x and y variables), read through lea $47daa(pc),a0 at 0x047DDA, 0x047DE0 and 0x047DE6 */
#include "kk_auto.h"

int Kk_047DDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00047DAAu;                                     /* 0x047DDA lea.l $47daa(pc), a0 ; 0x047DDE bra.b $47dea */
    uint32_t a4 = rd32(m, a0);                                     /* 0x047DEA movea.l (a0)+, a4 */
    uint32_t a1;
    uint16_t w;

    a0 += 4u;
    wr32(m, a4 + 0x0Au, rd32(m, a0));                              /* 0x047DEC move.l (a0)+, $a(a4) */
    a0 += 4u;
    wr32(m, a4 + 0x0Eu, rd32(m, a0));                              /* 0x047DF0 move.l (a0)+, $e(a4) */
    a0 += 4u;
    wr32(m, a4 + 0x12u, rd32(m, a0));                              /* 0x047DF4 move.l (a0)+, $12(a4) */

    a1 = rd32(m, a2 - 8u);                                         /* 0x047DF8 movea.l -$8(a2), a1 */
    wr16(m, a4 + 0x16u, rd16(m, a1));                              /* 0x047DFC */
    wr16(m, a4 + 0x18u, rd16(m, a1 + 2u));                         /* 0x047E00 */
    wr16(m, a4 + 0x1Au, rd16(m, a1 + 4u));                         /* 0x047E04 */
    wr16(m, a4 + 4u, rd16(m, a1 + 6u));                            /* 0x047E08 */
    wr16(m, a4 + 6u, rd16(m, a1 + 8u));                            /* 0x047E0C */
    a1 += 10u;

    wr32(m, a2 - 8u, a1);                                          /* 0x047E10 move.l a1, -$8(a2) */
    wr32(m, a2, a4);                                               /* 0x047E14 move.l a4, (a2) */
    wr32(m, a2 - 0x0Cu, 0x00047E42u);                              /* 0x047E16 move.l #$47e42, -$c(a2) */
    wr16(m, a2 - 4u, 4u);                                          /* 0x047E1E move.w #$4, -$4(a2) */

    w = (uint16_t)rd8(m, a5 + 0x5EA1u);                            /* 0x047E24 clr.w d0 ; move.b $5ea1(a5), d0 */
    r->d[0] = set_word(r->d[0], w);
    r->a[0] = rd32(m, a4 + 0x0Au);                                 /* 0x047E2A movea.l $a(a4), a0 */
    r->a[1] = a1;                                                  /* 0x047E2E movea.l -$8(a2), a1 */
    r->a[4] = a4;

    push_long(m, r, 0x00047E36u);                                  /* 0x047E32 jsr $47fde(pc) */
    if (Kk_047FDE(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00047E3Au);                                  /* 0x047E36 jsr $47ef2(pc) */
    if (Kk_047EF2(m, r) < 0) {
        return -1;
    }

    r->a[0] = rd32(m, a4 + 0x0Au);                                 /* 0x047E3A movea.l $a(a4), a0 */
    return Kk_047F2A(m, r);                                        /* 0x047E3E bra.w $47f2a */
}
