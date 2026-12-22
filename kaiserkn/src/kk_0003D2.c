/* ROM 0x0003D2: clear playfield/tilemap RAM at 0x624000 and 0x620000 using ROM table 0x000488 via Kk_000478 and set 0x626000. */
#include "kk_auto.h"

int Kk_0003D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00000488u;                                     /* 0x0003D2 lea.l $488(pc),a0 */
    uint32_t a1 = 0x00624000u;                                     /* 0x0003D6 movea.l #$624000,a1 */
    uint16_t d3w = 0x0007u;                                        /* 0x0003DC move.w #$7,d3 */
    uint32_t d0 = 2u;                                              /* 0x0003E0 moveq #$2,d0 */
    uint16_t d0w;
    uint16_t d1w;
    uint32_t d2 = r->d[2];

    if (rd8(m, a5 - 0x7EFAu) == 0u) {                              /* 0x0003E2..0x0003E6 tst.b -$7efa(a5) ; bne.b $3ea */
        d0 = 0x3Eu;                                                /* 0x0003E8 moveq #$3e,d0 */
    }
    a1 += (uint32_t)(int32_t)d0;                                   /* 0x0003EA adda.l d0,a1 */
    wr16(m, a5 - 0x7EF8u, (uint16_t)d0);                           /* 0x0003EC move.w d0,-$7ef8(a5) */

    r->a[1] = a1;
    r->d[0] = d0;
    do {
        r->d[0] = set_word(r->d[0], rd16(m, a0));                  /* 0x0003F0 move.w (a0)+,d0 */
        a0 += 2u;
        push_long(m, r, 0x000003F6u);                              /* 0x0003F2 jsr $478(pc) */
        if (Kk_000478(m, r) < 0) {
            return -1;
        }

        r->d[0] = set_word(r->d[0], rd16(m, a0));                  /* 0x0003F6 move.w (a0)+,d0 */
        a0 += 2u;
        if (d3w == 5u) {                                           /* 0x0003F8..0x0003FC cmpi.w #$5,d3 ; bne.b $404 */
            r->a[1] += 0x0200u;                                    /* 0x0003FE lea.l $200(a1),a1 ; 0x000402 bra.b $406 */
        } else {
            push_long(m, r, 0x00000406u);                          /* 0x000404 bsr.b $478 */
            if (Kk_000478(m, r) < 0) {
                return -1;
            }
        }

        r->d[0] = set_word(r->d[0], rd16(m, a0));                  /* 0x000406 move.w (a0)+,d0 */
        a0 += 2u;
        push_long(m, r, 0x0000040Au);                              /* 0x000408 bsr.b $478 */
        if (Kk_000478(m, r) < 0) {
            return -1;
        }

        r->d[0] = set_word(r->d[0], rd16(m, a0));                  /* 0x00040A move.w (a0)+,d0 */
        a0 += 2u;
        push_long(m, r, 0x0000040Eu);                              /* 0x00040C bsr.b $478 */
        if (Kk_000478(m, r) < 0) {
            return -1;
        }

        r->a[1] += 0x0800u;                                        /* 0x00040E lea.l $800(a1),a1 */
        d3w = (uint16_t)(d3w - 1u);                                /* 0x000412 dbra d3,$3f0 */
    } while (d3w != 0xFFFFu);

    a1 = 0x00620000u;                                              /* 0x000416 bra.w $44e ; 0x00044E movea.l #$620000,a1 */
    d3w = 7u;                                                      /* 0x000454 moveq #$7,d3 */
    d0w = 0x100Fu;                                                 /* 0x000456 move.w #$100f,d0 */
    do {
        d1w = 0x00FFu;                                             /* 0x00045A move.w #$ff,d1 */
        do {
            wr16(m, a1, d0w);                                      /* 0x00045E move.w d0,(a1)+ */
            a1 += 2u;
            d1w = (uint16_t)(d1w - 1u);                            /* 0x000460 dbra d1,$45e */
        } while (d1w != 0xFFFFu);
        d2 = (d2 >> 4) | (d2 << 28);                               /* 0x000464 ror.l #$4,d2 */
        d0w = (uint16_t)(d0w + 0x0400u);                           /* 0x000466 addi.w #$400,d0 */
        d3w = (uint16_t)(d3w - 1u);                                /* 0x00046A dbra d3,$45a */
    } while (d3w != 0xFFFFu);

    wr16(m, 0x00626000u, 0x0800u);                                 /* 0x00046E move.w #$800,$626000.l */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    r->d[3] = d3w;                                                 /* moveq at 0x000454 cleared the high word */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x000476 rts */
    return 0;
}
