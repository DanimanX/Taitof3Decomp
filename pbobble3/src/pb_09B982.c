/* ROM 0x09B982: queue multi-part boss/machine sprite assembly around object A4 via Pb_08A5E2 unless A5+0x30FE is nonzero. */
#include "pb_auto.h"

static inline void set_w(uint32_t *reg, uint16_t v)
{
    *reg = (*reg & 0xFFFF0000u) | v;
}

/* Queue a single sprite entry via Pb_08A5E2 and pop the 16-byte stack frame. */
static int queue_sprite(const f3mem_t *m, f3regs_t *r,
                        uint16_t w6, uint16_t w5, uint16_t w4, uint16_t w3,
                        uint16_t w2, uint16_t w1, uint32_t l0, uint32_t ret)
{
    int rc;

    push_word(m, r, w6);
    push_word(m, r, w5);
    push_word(m, r, w4);
    push_word(m, r, w3);
    push_word(m, r, w2);
    push_word(m, r, w1);
    push_long(m, r, l0);
    push_long(m, r, ret);
    rc = Pb_08A5E2(m, r);
    r->a[7] += 16u;
    return rc;
}

/* ROM 0x09BAEE: queue vertical column sprite segments (0x1CAB0) stepping D3.w by -16 while D3.w >= -16. */
static int sub_09BAEE(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFF0u)); /* 0x09BAEE addi.w #$fff0, d3 */
        if ((int16_t)r->d[3] < (int16_t)0xFFF0u) {      /* 0x09BAF2..0x09BAF6 cmpi.w #$fff0, d3 ; blt.b $9bb1e */
            break;
        }
        if (queue_sprite(m, r, 0u, 0x01D1u, 0u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CAB0u, 0x0009BB18u) < 0) /* 0x09BAF8..0x09BB18 */
            return -1;
        continue;                                       /* 0x09BB1C bra.b $9baee */
    }
    r->a[7] += 4u;                                      /* 0x09BB1E rts */
    return 0;
}

int Pb_09B982(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x30FEu) != 0u) {                   /* 0x09B982..0x09B986 tst.b $30fe(a5) ; bne.w $9baec */
        goto L_09BAEC;
    }

    set_w(&r->d[0], rd16(m, a4 + 0x08u));               /* 0x09B98A move.w $8(a4), d0 */
    set_w(&r->d[1], rd16(m, a4 + 0x0Cu));               /* 0x09B98E move.w $c(a4), d1 */
    set_w(&r->d[2], (uint16_t)r->d[0]);                 /* 0x09B992 move.w d0, d2 */
    set_w(&r->d[3], (uint16_t)r->d[1]);                 /* 0x09B994 move.w d1, d3 */
    set_w(&r->d[2], (uint16_t)(r->d[2] + 0xFFF8u));     /* 0x09B996 addi.w #$fff8, d2 */
    set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFD0u));     /* 0x09B99A addi.w #$ffd0, d3 */
    if (queue_sprite(m, r, 0u, 0x01D1u, 0u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CAAAu, 0x0009B9BEu) < 0) /* 0x09B99E..0x09B9BE */
        return -1;

    push_long(m, r, 0x0009B9C6u);                       /* 0x09B9C2 bsr.w $9baee */
    if (sub_09BAEE(m, r) < 0)
        return -1;

    set_w(&r->d[2], (uint16_t)r->d[0]);                 /* 0x09B9C6 move.w d0, d2 */
    set_w(&r->d[3], (uint16_t)r->d[1]);                 /* 0x09B9C8 move.w d1, d3 */
    set_w(&r->d[2], (uint16_t)(r->d[2] + 0x0000u));     /* 0x09B9CA addi.w #$0, d2 */
    set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFE0u));     /* 0x09B9CE addi.w #$ffe0, d3 */
    if (queue_sprite(m, r, 1u, 0x01D0u, 1u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CA98u, 0x0009B9F2u) < 0) /* 0x09B9D2..0x09B9F2 */
        return -1;

    set_w(&r->d[2], (uint16_t)r->d[0]);                 /* 0x09B9F6 move.w d0, d2 */
    set_w(&r->d[3], (uint16_t)r->d[1]);                 /* 0x09B9F8 move.w d1, d3 */
    set_w(&r->d[2], (uint16_t)(r->d[2] + 0xFFE0u));     /* 0x09B9FA addi.w #$ffe0, d2 */
    set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFE0u));     /* 0x09B9FE addi.w #$ffe0, d3 */
    if (queue_sprite(m, r, 1u, 0x01D0u, 0u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CA98u, 0x0009BA22u) < 0) /* 0x09BA02..0x09BA22 */
        return -1;

    if (rd8(m, a4 + 0x26u) != 0u) {                     /* 0x09BA26..0x09BA2A tst.b $26(a4) ; bne.b $9ba8c */
        set_w(&r->d[2], (uint16_t)r->d[0]);             /* 0x09BA8C move.w d0, d2 */
        set_w(&r->d[3], (uint16_t)r->d[1]);             /* 0x09BA8E move.w d1, d3 */
        set_w(&r->d[2], (uint16_t)(r->d[2] + 0x0010u)); /* 0x09BA90 addi.w #$10, d2 */
        set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFF8u)); /* 0x09BA94 addi.w #$fff8, d3 */
        if (queue_sprite(m, r, 0u, 0x01D1u, 1u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CAB6u, 0x0009BAB8u) < 0) /* 0x09BA98..0x09BAB8 */
            return -1;

        set_w(&r->d[2], (uint16_t)r->d[0]);             /* 0x09BABC move.w d0, d2 */
        set_w(&r->d[3], (uint16_t)r->d[1]);             /* 0x09BABE move.w d1, d3 */
        set_w(&r->d[2], (uint16_t)(r->d[2] + 0xFFD0u)); /* 0x09BAC0 addi.w #$ffd0, d2 */
        set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFF8u)); /* 0x09BAC4 addi.w #$fff8, d3 */
        if (queue_sprite(m, r, 0u, 0x01D1u, 0u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CAB6u, 0x0009BAE8u) < 0) /* 0x09BAC8..0x09BAE8 */
            return -1;
    } else {
        set_w(&r->d[2], (uint16_t)r->d[0]);             /* 0x09BA2C move.w d0, d2 */
        set_w(&r->d[3], (uint16_t)r->d[1]);             /* 0x09BA2E move.w d1, d3 */
        set_w(&r->d[2], (uint16_t)(r->d[2] + 8u));      /* 0x09BA30 addq.w #$8, d2 */
        set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFF8u)); /* 0x09BA32 addi.w #$fff8, d3 */
        if (queue_sprite(m, r, 0u, 0x01D1u, 1u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CAD0u, 0x0009BA56u) < 0) /* 0x09BA36..0x09BA56 */
            return -1;

        set_w(&r->d[2], (uint16_t)r->d[0]);             /* 0x09BA5A move.w d0, d2 */
        set_w(&r->d[3], (uint16_t)r->d[1]);             /* 0x09BA5C move.w d1, d3 */
        set_w(&r->d[2], (uint16_t)(r->d[2] + 0xFFD8u)); /* 0x09BA5E addi.w #$ffd8, d2 */
        set_w(&r->d[3], (uint16_t)(r->d[3] + 0xFFF8u)); /* 0x09BA62 addi.w #$fff8, d3 */
        if (queue_sprite(m, r, 0u, 0x01D1u, 0u, 0u, (uint16_t)r->d[3], (uint16_t)r->d[2], 0x0001CAD0u, 0x0009BA86u) < 0) /* 0x09BA66..0x09BA86 */
            return -1;
        goto L_09BAEC;                                  /* 0x09BA8A bra.b $9baec */
    }

L_09BAEC:
    r->a[7] += 4u;                                      /* 0x09BAEC rts */
    return 0;
}
