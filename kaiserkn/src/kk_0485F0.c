/* ROM 0x0485F0: handle gauge flash/sound trigger for A2/A4 and tail into Kk_048626. */
#include "kk_auto.h"

/* 0x096D0A (no capture reaches it yet, not counted) */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 && (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) { /* 0x096D0A..0x096D16 */
        r->a[7] += 4u;                                             /* 0x096D18 rts */
        return 0;
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {                              /* 0x096D1A..0x096D1E */
        r->a[7] += 4u;                                             /* 0x096D20 rts */
        return 0;
    }
    return -1;
}

int Kk_0485F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = rd32(m, a2 - 8u);                                /* 0x0485F0 movea.l -$8(a2),a4 */
    r->a[4] = a4;

    if (rd8(m, a2) != 0u) {                                        /* 0x0485F4..0x0485F6 tst.b (a2) ; beq.b $48616 */
        if (rd8(m, a2 + 1u) == 0u) {                               /* 0x0485F8..0x0485FC tst.b $1(a2) ; beq.w $486e0 */
            wr32(m, a2 - 0x0Cu, 0x000486D8u);                      /* 0x0486E0 move.l #$486d8,-$c(a2) */
            return Kk_048626(m, r);
        }
        push_word(m, r, 0x01EDu);                                  /* 0x048600 move.w #$1ed,-(a7) */
        push_long(m, r, 0x0004860Au);                              /* 0x048604 jsr $96d0a.l */
        if (sKk_096D0A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                             /* 0x04860A addq.l #$2,a7 */
        wr8(m, a2, 0u);                                            /* 0x04860C sf.b (a2) */
        wr16(m, a2 + 4u, 0x0006u);                                 /* 0x04860E move.w #$6,$4(a2) ; 0x048614 bra.b $48626 */
    } else {
        uint16_t d0w = rd16(m, a2 + 4u);                           /* 0x048616 move.w $4(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x04861A beq.b $48626 */
            if ((int16_t)d0w < 0) {                                /* 0x04861C bpl.b $48620 */
                d0w = (uint16_t)(d0w + 1u);                        /* 0x04861E addq.w #$1,d0 */
            }
            d0w = (uint16_t)(-(int16_t)d0w);                       /* 0x048620 neg.w d0 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 4u, d0w);                                 /* 0x048622 move.w d0,$4(a2) */
        }
    }

    return Kk_048626(m, r);                                        /* 0x048626 (fallthrough) */
}
