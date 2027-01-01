/* ROM 0x06637C: unpack EEPROM config at 0x4001F0 to 0x4000CB..0x40013E/0x40CFD8..0x40CFEC after calling Pb_005DC2 (which yields via trap #5). */
#include "pb_auto.h"

int Pb_06637C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x004001F0u;
    uint32_t a3 = 0x0040013Eu;
    uint32_t a4 = 0x0040CFDCu;
    uint32_t d0, d1, sp;
    int rc;

    switch (r->pc) {
    case 0x0006639Au: goto L_06639A;
    default: break;
    }

    r->a[7] -= 12u;                                 /* 0x06637C movem.l a2-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[2]);
    wr32(m, r->a[7] + 4u, r->a[3]);
    wr32(m, r->a[7] + 8u, r->a[4]);

    r->a[2] = a2;                                   /* 0x066380 movea.l #$4001f0, a2 */
    r->a[3] = a3;                                   /* 0x066386 movea.l #$40013e, a3 */
    r->a[4] = a4;                                   /* 0x06638C movea.l #$400cfdc, a4 */

    push_long(m, r, a2);                            /* 0x066392 move.l a2, -(a7) */
    r->sr &= ~0x000Fu;                              /* move.l a2, -(a7) clears N,Z,V,C */
    push_long(m, r, 0x0006639Au);                   /* 0x066394 jsr $5dc2.l */
    if ((rc = Pb_005DC2(m, r)) < 0) return rc;

    /* Pb_005DC2 yields at 0x005D84 (trap #$5) when entered with N=0, Z=0. */
    sp = r->a[7];                                   /* 0x005D84 trap #$5 */
    r->sr = (r->sr & ~0x001Fu) | 0x0004u;           /* Pb_005DC2 subq clears X; Pb_005E24 clr.w -> Z=1 */
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, 0x00005D86u);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;

L_06639A:
    a2 = r->a[2];
    a3 = r->a[3];
    a4 = r->a[4];
    r->a[7] += 4u;                                  /* 0x06639A addq.l #$4, a7 */

    d0 = ((rd8(m, a2 + 0x0Au) & 0x80u) != 0u) ? 0x0000FFFFu : 0u; /* 0x06639C..0x0663A8 */
    wr16(m, a3, (uint16_t)d0);                      /* 0x0663B0 move.w d0, (a3) */
    d0 = ~(uint32_t)rd16(m, a3);                    /* 0x0663B2..0x0663B6 */
    wr16(m, a3, (uint16_t)d0);                      /* 0x0663B8 move.w d0, (a3) */

    d0 = (rd8(m, a2 + 0x0Bu) >> 2) & 0x07u;         /* 0x0663BA bfextu $a(a2){11:3}, d0 */
    wr8(m, 0x004000CEu, (uint8_t)d0);               /* 0x0663C0 move.b d0, $4000ce.l */

    d0 = ((rd8(m, a2 + 0x18u) & 0x40u) != 0u) ? 1u : 0u; /* 0x0663C6..0x0663CE */
    wr8(m, 0x004000D1u, (uint8_t)d0);               /* 0x0663D0 move.b d0, $4000d1.l */

    d0 = rd8(m, a2 + 0x0Bu) & 0x03u;                /* 0x0663D6 bfextu $a(a2){14:2}, d0 */
    wr8(m, 0x004000D0u, (uint8_t)d0);               /* 0x0663DC move.b d0, $4000d0.l */

    d0 = ((rd8(m, a2 + 0x18u) & 0x80u) != 0u) ? 1u : 0u; /* 0x0663E2..0x0663EA */
    wr8(m, 0x004000D3u, (uint8_t)d0);               /* 0x0663EC move.b d0, $4000d3.l */

    d0 = ((rd8(m, a2 + 0x0Au) & 0x20u) != 0u) ? 1u : 0u; /* 0x0663F2..0x0663FA */
    wr8(m, 0x004000D2u, (uint8_t)d0);               /* 0x0663FC move.b d0, $4000d2.l */

    d0 = (rd8(m, a2 + 0x0Cu) >> 4) & 0x0Fu;         /* 0x066402 bfextu $c(a2){0:4}, d0 */
    d0 <<= 4;                                       /* 0x066408 lsl.l #$4, d0 */
    d1 = rd8(m, a2 + 0x0Cu) & 0x0Fu;                /* 0x06640A bfextu $c(a2){4:4}, d1 */
    d0 |= d1;                                       /* 0x066410 or.l d1, d0 */
    wr8(m, 0x004000CBu, (uint8_t)d0);               /* 0x066412 move.b d0, $4000cb.l */

    d0 = (rd8(m, a2 + 0x0Du) >> 4) & 0x0Fu;         /* 0x066418 bfextu $c(a2){8:4}, d0 */
    d0 <<= 4;                                       /* 0x06641E lsl.l #$4, d0 */
    d1 = rd8(m, a2 + 0x0Du) & 0x0Fu;                /* 0x066420 bfextu $c(a2){12:4}, d1 */
    d0 |= d1;                                       /* 0x066426 or.l d1, d0 */
    wr8(m, 0x004000CCu, (uint8_t)d0);               /* 0x066428 move.b d0, $4000cc.l */

    d0 = (uint32_t)rd8(m, a2 + 0x0Eu);              /* 0x06642E..0x066430 */
    wr16(m, 0x004000D4u, (uint16_t)d0);             /* 0x066434 move.w d0, $4000d4.l */

    d0 = (uint32_t)rd8(m, a2 + 0x0Fu);              /* 0x06643A..0x06643C */
    wr16(m, 0x004000D6u, (uint16_t)d0);             /* 0x066440 move.w d0, $4000d6.l */

    d0 = (uint32_t)((rd8(m, a2 + 0x18u) >> 3) & 0x07u); /* 0x066446 bfextu $18(a2){2:3}, d0 */
    wr16(m, 0x0040CFD8u, (uint16_t)d0);             /* 0x06644C move.w d0, $40cfd8.l */

    d0 = (uint32_t)((rd16(m, a2 + 0x18u) >> 5) & 0x3Fu); /* 0x066452 bfextu $18(a2){5:6}, d0 */
    wr16(m, 0x0040CFDAu, (uint16_t)d0);             /* 0x066458 move.w d0, $40cfda.l */

    d0 = ((rd8(m, a2 + 0x19u) & 0x10u) != 0u) ? 0x0000FFFFu : 0u; /* 0x06645E..0x06646A */
    wr16(m, a4, (uint16_t)d0);                      /* 0x066472 move.w d0, (a4) */
    d0 = ~(uint32_t)rd16(m, a4);                    /* 0x066474..0x066478 */
    wr16(m, a4, (uint16_t)d0);                      /* 0x06647A move.w d0, (a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00066480u);                   /* 0x06647C jsr $662ee(pc) */
    if ((rc = Pb_0662EE(m, r)) < 0) return rc;

    push_long(m, r, 0x00066484u);                   /* 0x066480 jsr $66288(pc) */
    if ((rc = Pb_066288(m, r)) < 0) return rc;

    if ((rd8(m, a2 + 0x0Au) & 0x40u) == 0u) {       /* 0x066484..0x06648A */
        wr8(m, 0x004000CFu, 1u);                    /* 0x06648C move.b #$1, $4000cf.l */
        goto L_06649C;                              /* 0x066494 bra.b $6649c */
    }
    wr8(m, 0x004000CFu, 0u);                        /* 0x066496 clr.b $4000cf.l */

L_06649C:
    r->a[2] = rd32(m, r->a[7] + 0u);                /* 0x06649C movea.l (a7)+, a2 */
    r->a[3] = rd32(m, r->a[7] + 4u);                /* 0x06649E movea.l (a7)+, a3 */
    r->a[4] = rd32(m, r->a[7] + 8u);                /* 0x0664A0 movea.l (a7)+, a4 */
    r->a[7] += 12u;
    r->pc = rd32(m, r->a[7]);                       /* 0x0664A2 rts */
    r->a[7] += 4u;
    return 0;
}
