/* ROM 0x0B4526: update swinging/moving bubble position along arc or toward target slot and transfer on arrival. */
#include "pb_auto.h"

int Pb_0B4526(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = set_word(r->d[0], 4u);                /* 0x0B4526 move.w #4,d0 */
    uint32_t d1 = r->d[1];
    uint16_t d0w = 4u;
    uint32_t a2;

    if (rd32(m, 0x0041F680u) == 0xFFFFFFFFu) {          /* 0x0B452A..0x0B4534 */
        /* 0x0B4538..0x0B45E4 (no capture reaches it yet, not counted) */
        a2 = rd32(m, 0x0041F694u);
        r->a[2] = a2;
        d1 = set_word(d1, rd16(m, a2 + 0x0Cu));
        r->d[1] = d1;
        for (;;) {
            uint16_t cur = rd16(m, a0 + 0x0Cu);
            if (cur == (uint16_t)d1) {
                goto arrived;
            }
            if ((uint16_t)d1 < cur) {
                wr16(m, a0 + 0x0Cu, (uint16_t)(cur - 1u));
            } else {
                wr16(m, a0 + 0x0Cu, (uint16_t)(cur + 1u));
            }
            d0w = (uint16_t)(d0w - 1u);
            if (d0w == 0xFFFFu)
                break;
        }
        r->d[0] = set_word(d0, d0w);
        wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x40u));
        r->a[7] += 4u;
        return 0;
    }

    for (;;) {
        uint8_t v = rd8(m, 0x0041F856u);                /* 0x0B4562 tst.b $41f856.l */
        if (v == 0u) {                                  /* 0x0B4568 beq.w $b45e6 */
            r->d[0] = set_word(d0, d0w);
            goto arrived;
        }
        if ((v & 0x80u) == 0u) {                        /* 0x0B456C bmi.b $b4580 */
            wr8(m, 0x0041F855u, (uint8_t)(rd8(m, 0x0041F855u) + 1u)); /* 0x0B456E */
            wr8(m, 0x0041F856u, (uint8_t)(v - 1u));     /* 0x0B4576 */
        } else {
            wr8(m, 0x0041F855u, (uint8_t)(rd8(m, 0x0041F855u) - 1u)); /* 0x0B4580 */
            wr8(m, 0x0041F856u, (uint8_t)(v + 1u));     /* 0x0B4588 */
        }
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B4590 dbra d0,$b4562 */
        if (d0w == 0xFFFFu)
            break;
    }

    {
        int16_t idx0 = (int16_t)(int8_t)rd8(m, 0x0041F855u); /* 0x0B4596..0x0B459C */
        uint16_t off0 = (uint16_t)((uint16_t)idx0 << 2);     /* 0x0B459E..0x0B45A0 */
        uint16_t off1 = (uint16_t)(off0 - 0x0100u);          /* 0x0B45A2..0x0B45A4 */
        uint32_t tbl = 0x0000A65Cu;                          /* 0x0B45A8 lea.l $a65c.l,a1 */
        uint32_t val1 = rd32(m, tbl + (uint32_t)(int32_t)(int16_t)off1); /* 0x0B45AE */
        uint32_t val0 = rd32(m, tbl + (uint32_t)(int32_t)(int16_t)off0); /* 0x0B45B2 */

        val0 >>= 8;                                     /* 0x0B45B6 lsr.l #8,d0 */
        val1 >>= 8;                                     /* 0x0B45B8 lsr.l #8,d1 */
        val0 = (uint32_t)((uint16_t)val0 * 0x10u);      /* 0x0B45BA..0x0B45BE mulu.w #$10,d0 */
        val1 = (uint32_t)((uint16_t)val1 * 0x10u);      /* 0x0B45C0 mulu.w #$10,d1 */
        val0 >>= 8;                                     /* 0x0B45C2 lsr.l #8,d0 */
        val1 >>= 8;                                     /* 0x0B45C4 lsr.l #8,d1 */

        a2 = rd32(m, 0x0041F680u);                      /* 0x0B45C6 movea.l $41f680.l,a2 */
        d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) + (uint16_t)val0); /* 0x0B45CC */
        wr16(m, a0 + 0x0Cu, d0w);                       /* 0x0B45D0 move.w d0,$c(a0) */
        d1 = (val1 & 0xFFFF0000u) | (uint16_t)(rd16(m, a2 + 0x0Eu) + (uint16_t)val1); /* 0x0B45D4 */
        wr16(m, a0 + 0x0Eu, (uint16_t)d1);              /* 0x0B45D8 move.w d1,$e(a0) */

        r->a[1] = tbl;
        r->a[2] = a2;
        r->d[0] = (val0 & 0xFFFF0000u) | d0w;
        r->d[1] = d1;
        r->d[2] = set_word(r->d[2], 0x10u);
        wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) | 0x40u)); /* 0x0B45DC bset.b #6,$41f838.l */
        r->a[7] += 4u;                                  /* 0x0B45E4 rts */
        return 0;
    }

arrived:
    a2 = rd32(m, 0x0041F694u);                          /* 0x0B45E6 movea.l $41f694.l,a2 */
    wr8(m, a2, 0x80u);                                  /* 0x0B45EC move.b #$80,(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a0 + 1u) & 0x20u)); /* 0x0B45F0..0x0B45F6 */
    wr8(m, a2 + 2u, rd8(m, a0 + 2u));                   /* 0x0B45FC */
    wr8(m, a2 + 6u, rd8(m, a0 + 6u));                   /* 0x0B4602 */
    wr8(m, a2 + 7u, rd8(m, a0 + 7u));                   /* 0x0B4608 */
    wr8(m, a0 + 4u, rd8(m, a2 + 4u));                   /* 0x0B460E */
    wr8(m, a0 + 5u, rd8(m, a2 + 5u));                   /* 0x0B4614 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x02u));          /* 0x0B461A bset.b #1,(a2) */
    r->a[1] = rd32(m, 0x0041F680u);                     /* 0x0B461E movea.l $41f680.l,a1 */
    r->a[2] = a2;
    wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) & (uint8_t)~0x40u)); /* 0x0B4624 bclr.b #6,$41f838.l */
    r->a[7] += 4u;                                      /* 0x0B462C rts */
    return 0;
}
