/* ROM 0x080B94: decode input direction bits from *(A5-0x460) when *(A5-0x45C) is zero and store direction pair into A5-0x444/A5-0x446. */
#include "pb_auto.h"

int Pb_080B94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x0460u);                /* 0x080B94 movea.l -$460(a5), a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);                /* 0x080B98 movea.l -$45c(a5), a1 */
    uint8_t d0b;
    uint16_t d0w;

    r->a[0] = a0;
    r->a[1] = a1;

    d0b = rd8(m, a1);                                   /* 0x080B9C move.b (a1), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                    /* 0x080B9E bne.w $80c04 */
        r->a[7] += 4u;                                  /* 0x080C04 rts */
        return 0;
    }

    d0b = rd8(m, a0);                                   /* 0x080BA2 move.b (a0), d0 */
    d0w = (uint16_t)(d0b & 0x0Fu);                      /* 0x080BA4 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                    /* 0x080BA8 beq.w $80c04 */
        r->a[7] += 4u;                                  /* 0x080C04 rts */
        return 0;
    }

    if ((d0w & 0x0008u) != 0u) {                        /* 0x080BAC..0x080BB0 btst #3, d0 ; beq.b $80bc2 */
        wr16(m, a5 - 0x0444u, 8u);                      /* 0x080BB2 move.w #$8, -$444(a5) */
        wr16(m, a5 - 0x0446u, 2u);                      /* 0x080BB8 move.w #$2, -$446(a5) */
        wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080BBE bra.w $80b2a */
        r->a[7] += 4u;                                  /* 0x080B2E rts */
        return 0;
    }

    if ((d0w & 0x0004u) != 0u) {                        /* 0x080BC2..0x080BC6 btst #2, d0 ; beq.b $80bd8 */
        wr16(m, a5 - 0x0444u, 4u);                      /* 0x080BC8 move.w #$4, -$444(a5) */
        wr16(m, a5 - 0x0446u, 1u);                      /* 0x080BCE move.w #$1, -$446(a5) */
        wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080BD4 bra.w $80b2a */
        r->a[7] += 4u;                                  /* 0x080B2E rts */
        return 0;
    }

    if ((d0w & 0x0001u) != 0u) {                        /* 0x080BD8..0x080BDC btst #0, d0 ; beq.b $80bee */
        wr16(m, a5 - 0x0444u, 1u);                      /* 0x080BDE move.w #$1, -$444(a5) */
        wr16(m, a5 - 0x0446u, 8u);                      /* 0x080BE4 move.w #$8, -$446(a5) */
        wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080BEA bra.w $80b2a */
        r->a[7] += 4u;                                  /* 0x080B2E rts */
        return 0;
    }

    if ((d0w & 0x0002u) != 0u) {                        /* 0x080BEE..0x080BF2 btst #1, d0 ; beq.b $80c04 */
        wr16(m, a5 - 0x0444u, 2u);                      /* 0x080BF4 move.w #$2, -$444(a5) */
        wr16(m, a5 - 0x0446u, 4u);                      /* 0x080BFA move.w #$4, -$446(a5) */
        wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080C00 bra.w $80b2a */
        r->a[7] += 4u;                                  /* 0x080B2E rts */
        return 0;
    }

    r->a[7] += 4u;                                      /* 0x080C04 rts */
    return 0;
}
