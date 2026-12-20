/* ROM 0x023D64: clamp horizontal velocity $34(A2) to +/-0x34000 when D0.w >= 0x40, then call 0x023F8A and yield inside 0x024688 via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x024688 up to its jsr $A86 at 0x024744: advance anim script A4, integrate motion, draw, emit hit/hurt boxes, and yield 1 frame. */
static int sKk_024688_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;
    uint32_t d1, y;

L_024688:
    d0w = (uint16_t)(rd16(m, a2 + 0x62u) + 1u);                    /* 0x024688 addq.w #$1, $62(a2) */
    wr16(m, a2 + 0x62u, d0w);                                      /* 0x02468C move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
L_024690:
    d1w = rd16(m, a4);                                             /* 0x024690 move.w (a4), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d1w < 0) {                                        /* 0x024692 bpl.b $2469e */
        a4 = rd32(m, a4 + 2u);                                     /* 0x024694 movea.l $2(a4), a4 */
        r->a[4] = a4;
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x024698 clr.w $62(a2) */
        goto L_024688;                                             /* 0x02469C bra.b $24688 */
    }
    if ((int16_t)d0w > (int16_t)d1w) {                             /* 0x02469E..0x0246A0 cmp.w d1, d0 ; ble.b $246b4 */
        if (rd32(m, a4 + 0x0Cu) != 0u) {                           /* 0x0246A2..0x0246A6 */
            a4 += 0x1Au;                                           /* 0x0246A8 lea.l $1a(a4), a4 */
        } else {
            a4 += 0x10u;                                           /* 0x0246AE lea.l $10(a4), a4 */
        }
        r->a[4] = a4;
        goto L_024690;
    }

    r->a[4] = a4;
    d1 = rd32(m, a2 + 0x34u);                                      /* 0x0246B4 move.l $34(a2), d1 */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                       /* 0x0246B8 add.l d1, $4(a2) */
    d1 = rd32(m, a2 + 0x38u);                                      /* 0x0246BC move.l $38(a2), d1 */
    wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + d1);                 /* 0x0246C0 add.l d1, $34(a2) */
    d1 = rd32(m, a2 + 0x3Cu);                                      /* 0x0246C4 move.l $3c(a2), d1 */
    y = rd32(m, a2 + 8u) + d1;                                     /* 0x0246C8 add.l d1, $8(a2) */
    wr32(m, a2 + 8u, y);
    if ((int32_t)y < 0) {                                          /* 0x0246CC bpl.b $246d2 */
        wr32(m, a2 + 8u, 0u);                                      /* 0x0246CE clr.l $8(a2) */
    }
    d1 = rd32(m, a2 + 0x40u);                                      /* 0x0246D2 move.l $40(a2), d1 */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1);                 /* 0x0246D6 add.l d1, $3c(a2) */
    r->d[1] = d1;

    if (rd16(m, a2 + 0x14u) == 0x001Du &&                          /* 0x0246DA..0x0246E0 (no capture reaches it yet, not counted) */
        (int16_t)rd16(m, a2 + 0x58u) > 3 &&
        rd8(m, a2 + 1u) != 0u) {
        wr16(m, a2 + 0x4Au, rd16(m, a2 + 0x48u));
        wr16(m, a2 + 0x48u, rd16(m, a2 + 0x46u));
        wr16(m, a2 + 0x46u, rd16(m, a2 + 0x44u));
        wr16(m, a2 + 0x44u, rd16(m, a2 + 4u));
        wr16(m, a2 + 0x2Au, rd16(m, a2 + 0x28u));
        wr16(m, a2 + 0x28u, rd16(m, a2 + 0x26u));
        wr16(m, a2 + 0x26u, rd16(m, a2 + 0x24u));
        wr16(m, a2 + 0x24u, rd16(m, a2 + 8u));
    }

    push_long(m, r, 0x00024724u);                                  /* 0x024720 jsr $24780(pc) */
    if (Kk_024780(m, r) < 0) {
        return -1;
    }
    if (rd32(m, r->a[4] + 0x0Cu) != 0u) {                          /* 0x024724..0x024728 (no capture reaches it yet, not counted) */
        r->a[0] = r->a[4];
        push_long(m, r, 0x00024732u);
        if (Kk_03C5CC(m, r) < 0) {
            return -1;
        }
    }
    if (rd32(m, r->a[4] + 8u) != 0u) {                             /* 0x024732..0x024736 (no capture reaches it yet, not counted) */
        r->a[0] = r->a[4];
        push_long(m, r, 0x00024740u);
        if (Kk_03C546(m, r) < 0) {
            return -1;
        }
    }
    push_word(m, r, 0x0001u);                                      /* 0x024740 move.w #$1, -(a7) */
    push_long(m, r, 0x00024748u);                                  /* 0x024744 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_023D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    if ((int16_t)r->d[0] >= 0x0040) {                              /* 0x023D64..0x023D68 cmpi.w #$40, d0 ; blt.b $23d82 */
        if ((int16_t)rd16(m, a2 + 0x34u) < 0) {                    /* 0x023D6A..0x023D6E tst.w $34(a2) ; bmi.b $23d7a */
            wr32(m, a2 + 0x34u, 0xFFFCC000u);                      /* 0x023D7A move.l #$fffcc000, $34(a2) */
        } else {
            wr32(m, a2 + 0x34u, 0x00034000u);                      /* 0x023D70 move.l #$34000, $34(a2) */
        }
    }
    {
        uint32_t d0_hi = r->d[0] & 0xFFFF0000u;
        int16_t dy = (int16_t)(rd16(m, a3 + 8u) + 0x0070u - rd16(m, a2 + 8u));
        push_long(m, r, 0x00023D86u);                              /* 0x023D82 jsr $23f8a(pc) */
        if (Kk_023F8A(m, r) < 0) {
            return -1;
        }
        /* ROM 0x023F8A preserves D0 high word on dy != 0 (.w ops only); work around kk_023F8A.c clearing it. */
        if (dy != 0) {
            r->d[0] = d0_hi | (r->d[0] & 0x0000FFFFu);
        }
    }
    push_long(m, r, 0x00023D8Au);                                  /* 0x023D86 jsr $24688(pc) */
    return sKk_024688_yield(m, r);
}
