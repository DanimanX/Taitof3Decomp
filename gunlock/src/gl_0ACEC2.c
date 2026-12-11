/* ROM 0x0ACEC2: Initialize 8 palette banks via 0x002C50 and populate 12 sprite-column records from 0x0AD090 into A4+0x20..0xAB. */
#include "gl_auto.h"

int Gl_0ACEC2(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t pal_dst[8] = {
        0x5BC0u, 0x5C40u, 0x5CC0u, 0x5D40u,
        0x5DC0u, 0x5E40u, 0x5EC0u, 0x5F40u
    };
    static const uint32_t pal_src[8] = {
        0x000B17D8u, 0x000B1816u, 0x000B1854u, 0x000B1892u,
        0x000B18D0u, 0x000B190Eu, 0x000B194Cu, 0x000B198Au
    };
    static const uint32_t ret_addrs[8] = {
        0x000ACEDCu, 0x000ACEEEu, 0x000ACF00u, 0x000ACF12u,
        0x000ACF24u, 0x000ACF36u, 0x000ACF48u, 0x000ACF5Au
    };
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d5w;
    uint16_t d7w;

    /* 0x0ACEC2  move.l #$acf84, $4(a4) */
    wr32(m, a4 + 0x04u, 0x000ACF84u);

    /* 0x0ACECA..0x0ACF54  load 8 palette blocks of 1 word (d1=0 -> 1 entry) */
    for (unsigned i = 0; i < 8u; ++i) {
        r->d[0] = set_word(r->d[0], pal_dst[i]);
        r->d[1] = 0u;
        r->a[0] = pal_src[i];
        push_long(m, r, ret_addrs[i]);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    /* 0x0ACF5A  move.w #$b, $18(a4) */
    wr16(m, a4 + 0x18u, 0x000Bu);

    /* 0x0ACF60..0x0ACF7E  copy 12 records (4 words each) from 0xAD090 */
    d7w = 0x000Bu;
    d5w = 0x0020u;
    a0 = 0x000AD090u;
    for (;;) {
        uint32_t base = a4 + (uint32_t)(int32_t)(int16_t)d5w;
        wr16(m, base + 0x00u, rd16(m, a0));             /* 0x0ACF6A move.w (a0)+, (a4, d5.w) */
        a0 += 2u;
        wr16(m, base + 0x04u, rd16(m, a0));             /* 0x0ACF6E move.w (a0)+, $4(a4, d5.w) */
        a0 += 2u;
        wr16(m, base + 0x08u, rd16(m, a0));             /* 0x0ACF72 move.w (a0)+, $8(a4, d5.w) */
        a0 += 2u;
        wr16(m, base + 0x0Au, rd16(m, a0));             /* 0x0ACF76 move.w (a0)+, $a(a4, d5.w) */
        a0 += 2u;
        d5w = (uint16_t)(d5w + 0x000Cu);                /* 0x0ACF7A addi.w #$c, d5 */
        d7w = (uint16_t)(d7w - 1u);                     /* 0x0ACF7E dbra d7, $acf6a */
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[5] = (uint32_t)d5w;
    r->d[7] = (uint32_t)d7w;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                  /* 0x0ACF82 rts */
    return 0;
}
