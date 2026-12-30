/* partial 0x0B357E: look up neighbor bubble color byte in D1.b for slot A1 and direction D0.b (0xFF if out of bounds). */
#include "pb_auto.h"

/* ROM 0x0B375C: classify bubble slot A1's grid boundary/row-parity case (0..8) into D1.w. */
static int sub_0B375C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t parity_flag = (uint8_t)((rd8(m, 0x0041F838u) >> 1) & 1u); /* 0x0B375C */
    uint8_t row = rd8(m, a1 + 5u);
    uint8_t col = rd8(m, a1 + 4u);
    uint8_t w_m2;
    uint16_t res;

    if (parity_flag != (row & 1u)) {                    /* 0x0B3764..0x0B3776 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | 1u;         /* 0x0B3778..0x0B377C */
        if (row == 1u) {                                /* 0x0B3780..0x0B3784 */
            if (col == 0u) {                            /* 0x0B3786..0x0B378A */
                res = 4u;                               /* 0x0B378C */
            } else {
                w_m2 = (uint8_t)(rd8(m, 0x0041F828u) - 2u); /* 0x0B3792..0x0B3798 */
                res = (w_m2 == col) ? 5u : 3u;          /* 0x0B379A..0x0B37A6 */
            }
        } else {
            if (col == 1u) {                            /* 0x0B37AC..0x0B37B2 */
                res = 1u;                               /* 0x0B37C8 */
            } else {
                w_m2 = (uint8_t)(rd8(m, 0x0041F828u) - 2u); /* 0x0B37B4..0x0B37BA */
                res = (w_m2 == col) ? 2u : 0u;          /* 0x0B37BC..0x0B37C2 */
            }
        }
    } else {
        w_m2 = (uint8_t)(rd8(m, 0x0041F828u) - 2u);     /* 0x0B37D4..0x0B37DA */
        if (col == 0u) {                                /* 0x0B37DC..0x0B37E0 */
            res = 7u;                                   /* 0x0B37EE */
        } else if (w_m2 == col) {                       /* 0x0B37E2..0x0B37E6 */
            res = 8u;                                   /* 0x0B37F4 */
        } else {
            res = 6u;                                   /* 0x0B37E8 */
        }
    }

    r->d[1] = set_word(r->d[1], res);
    r->a[7] += 4u;                                      /* 0x0B37F8 rts */
    return 0;
}

int Pb_0B357E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;
    int16_t d0w, d1w;
    uint32_t d1;
    uint8_t idx;

    push_long(m, r, 0x000B3582u);                       /* 0x0B357E bsr.w $b375c */
    if (sub_0B375C(m, r) < 0) {
        return -1;
    }

    d1w = (int16_t)(uint16_t)(r->d[1] << 2);            /* 0x0B3588 lsl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    a2 = rd32(m, 0x000B365Cu + (uint32_t)(int32_t)d1w); /* 0x0B3582..0x0B358A */

    d0w = (int16_t)(int8_t)(uint8_t)r->d[0];            /* 0x0B358E ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    idx = rd8(m, a2 + (uint32_t)(int32_t)d0w);          /* 0x0B3590 move.b (a2, d0.w), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | idx;

    if (idx == 0xFFu) {                                 /* 0x0B3594..0x0B3598 cmpi.b #$ff, d1 ; bne.w $b359e */
        r->a[2] = a2;
        r->a[7] += 4u;                                  /* 0x0B359C rts */
        return 0;
    }

    d1w = (int16_t)(int8_t)idx;                         /* 0x0B359E ext.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    push_long(m, r, r->d[1]);                           /* 0x0B35A6 movem.l d1, -(a7) */
    a2 = rd32(m, 0x000B35B8u + (uint32_t)(int32_t)(int16_t)(d1w << 2)); /* 0x0B35A0..0x0B35AC */
    d1 = rd32(m, r->a[7]);                              /* 0x0B35B0 movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->d[1] = d1;

    switch (a2) {                                       /* 0x0B35B4 jmp (a2) */
    case 0x000B35D8u:
        d1 = (uint32_t)(uint16_t)((rd8(m, 0x0041F828u) + 1u) << 4);
        a2 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
        break;
    case 0x000B35EAu:
        d1 = set_word(d1, 0x0010u);
        a2 = a1 + 0x10u;
        break;
    case 0x000B35F6u:
        d1 = (uint32_t)(uint16_t)((uint16_t)(rd8(m, 0x0041F828u) - 1u) << 4);
        a2 = a1 - (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
        break;
    case 0x000B3608u:
        d1 = (uint32_t)(uint16_t)(rd8(m, 0x0041F828u) << 4);
        a2 = a1 - (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
        break;
    case 0x000B3618u:
        d1 = set_word(d1, 0x0010u);
        a2 = a1 - 0x10u;
        break;
    case 0x000B3624u:
        d1 = (uint32_t)(uint16_t)(rd8(m, 0x0041F828u) << 4);
        a2 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
        break;
    case 0x000B3634u:
        d1 = (uint32_t)(uint16_t)((rd8(m, 0x0041F828u) + 1u) << 4);
        a2 = a1 - (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
        break;
    case 0x000B3646u:
        d1 = (uint32_t)(uint16_t)((uint16_t)(rd8(m, 0x0041F828u) - 1u) << 4);
        a2 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
        break;
    default:
        return -1;
    }

    r->a[2] = a2;
    r->d[1] = (d1 & 0xFFFFFF00u) | rd8(m, a2 + 2u);     /* 0x0B3656 move.b $2(a2), d1 */
    r->a[7] += 4u;                                      /* 0x0B365A rts */
    return 0;
}
