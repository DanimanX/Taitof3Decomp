/* ROM 0x008498: if Z=1 on entry, poll input via 0x0093AC, step/wrap D3.b within [1..D2.b] via bits 2/3 of D0, then emit tile (0x8530 + D3.b) to -(A0) and set D6.w = 0x8300. */
#include "kk_auto.h"

/* ROM 0x0093AC: poll and debounce service/test-mode input at A5+0x138B against A5+0x138A using repeat timer A5+0x27D8. */
static int sKk_0093AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b = rd8(m, a5 + 0x138Bu);                            /* 0x0093AC move.b $138b(a5),d0 */
    uint16_t cnt;

    if ((d0b & 0x01u) == 0u || (d0b & 0x02u) == 0u) {              /* 0x0093B0..0x0093BA */
        d0b |= 0x0Cu;                                              /* 0x0093BC ori.b #$c,d0 */
    }

    if (d0b != rd8(m, a5 + 0x138Au) || d0b == 0xFFu) {             /* 0x0093C0..0x0093D0 */
        wr16(m, a5 + 0x27D8u, 0u);                                 /* 0x0093C6 clr.w $27d8(a5) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->a[7] += 4u;                                             /* 0x0093CA rts */
        return 0;
    }

    cnt = (uint16_t)(rd16(m, a5 + 0x27D8u) + 1u);                  /* 0x0093D2 addq.w #$1,$27d8(a5) */
    wr16(m, a5 + 0x27D8u, cnt);
    if (cnt < 0x0019u) {                                           /* 0x0093D6..0x0093DC */
        /* 0x0093E0 (no capture reaches it yet, not counted) */
        d0b = 0xFFu;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] += 4u;                                                 /* 0x0093DE rts */
    return 0;
}

int Kk_008498(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->d[1];
    uint32_t d3 = r->d[3];
    uint8_t d1b;
    uint16_t tile;

    if ((r->sr & 0x0004u) != 0u) {                                 /* 0x008498 bne.b $84bc */
        uint8_t d0b;
        uint8_t d2b;

        push_long(m, r, 0x0000849Eu);                              /* 0x00849A jsr $93ac(pc) */
        sKk_0093AC(m, r);
        d0b = (uint8_t)r->d[0];

        if ((d0b & 0x04u) == 0u) {                                 /* 0x00849E..0x0084A2 btst.b #$2,d0 ; bne.b $84a6 */
            d3 = set_word(d3, (uint16_t)(d3 + 1u));                /* 0x0084A4 addq.w #$1,d3 */
        }
        if ((d0b & 0x08u) == 0u) {                                 /* 0x0084A6..0x0084AA btst.b #$3,d0 ; bne.b $84ae */
            d3 = set_word(d3, (uint16_t)(d3 - 1u));                /* 0x0084AC subq.w #$1,d3 */
        }

        d2b = (uint8_t)r->d[2];
        if ((int8_t)(uint8_t)d3 <= 0) {                            /* 0x0084AE..0x0084B0 tst.b d3 ; ble.b $84ba */
            d3 = set_word(d3, (uint16_t)r->d[2]);                  /* 0x0084BA move.w d2,d3 */
        } else if ((uint8_t)d3 > d2b) {                            /* 0x0084B2..0x0084B4 cmp.b d2,d3 ; bls.b $84bc */
            d3 = 1u;                                               /* 0x0084B6 moveq #$1,d3 */
        }
    }

    d1b = (uint8_t)((uint8_t)d3 + 0x30u);                          /* 0x0084BC..0x0084BE move.b d3,d1 ; addi.b #$30,d1 */
    d1 = (d1 & 0xFFFFFF00u) | d1b;
    tile = (uint16_t)(0x8500u | d1b);                              /* 0x0084C2..0x0084C6 move.w #$8500,d6 ; move.b d1,d6 */
    r->a[0] -= 2u;                                                 /* 0x0084C8 move.w d6,-(a0) */
    wr16(m, r->a[0], tile);

    r->d[1] = d1;
    r->d[3] = d3;
    r->d[6] = set_word(r->d[6], 0x8300u);                          /* 0x0084CA move.w #$8300,d6 */
    r->a[7] += 4u;                                                 /* 0x0084CE rts */
    return 0;
}
