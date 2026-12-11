/* ROM 0x066624: initialize phase angle/velocity via 04B638, save Z into A4+0xA8, set Z=0x4000, and arm 06666E countdown. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = ext.l(word at 0x9EF6 + (D0 & 0xFF)*2), A0 = 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = ext.l(word at 0x9F76 + (D0 & 0xFF)*2), A0 = 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638 (local register-faithful copy preserving high bits of D2/D3): D1 = sin*D1, D0 = cos*D1. */
static void sGl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2 = (uint8_t)r->d[0];
    uint16_t d3 = (uint16_t)r->d[1];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;                 /* 0x04B638 move.b d0, d2 */
    r->d[3] = set_word(r->d[3], d3);                        /* 0x04B63A move.w d1, d3 */

    push_long(m, r, 0x0004B642u);                           /* 0x04B63C jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
    r->d[1] <<= 2;
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2;                 /* 0x04B64A move.b d2, d0 */
    push_long(m, r, 0x0004B652u);                           /* 0x04B64C jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)d3 * (int32_t)(int16_t)r->d[0]);
    r->d[0] <<= 2;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);

    r->a[7] += 4u;                                          /* 0x04B65A rts */
}

int Gl_066624(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w;

    /* 0x066624 move.b $43(a4), d0 ; 0x066628 lsl.w #$8, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x43u);
    d0w = (uint16_t)((r->d[0] & 0xFFFFu) << 8);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x06662A..0x066636 store angle in $38, $98, $9a, $68 */
    wr16(m, a4 + 0x38u, d0w);
    wr16(m, a4 + 0x98u, d0w);
    wr16(m, a4 + 0x9Au, d0w);
    wr16(m, a4 + 0x68u, d0w);

    /* 0x06663A move.b $38(a4), d0 ; 0x06663E move.w #$4c0, d1 ; 0x066642 jsr $4b638.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
    r->d[1] = set_word(r->d[1], 0x04C0u);
    push_long(m, r, 0x066648u);
    sGl_04B638(m, r);

    /* 0x066648 movem.l d0-d1, $18(a4) ; 0x06664E clr.l $20(a4) */
    wr32(m, a4 + 0x18u, r->d[0]);
    wr32(m, a4 + 0x1Cu, r->d[1]);
    wr32(m, a4 + 0x20u, 0u);

    /* 0x066652 move.l $10(a4), $a8(a4) ; 0x066658 move.l #$4000, $10(a4) */
    wr32(m, a4 + 0xA8u, rd32(m, a4 + 0x10u));
    wr32(m, a4 + 0x10u, 0x4000u);

    /* 0x066660 move.l #$6666e, $4(a4) ; 0x066668 move.w #$20, $60(a4) ; 0x06666E subq.w #$1, $60(a4) */
    wr32(m, a4 + 4u, 0x0006666Eu);
    wr16(m, a4 + 0x60u, 0x001Fu);

    /* 0x066672 bmi.b $66676 (not taken after loading $20); 0x066674 rts */
    r->a[7] += 4u;
    return 0;
}
