/* ROM 0x041D08: banner zoom/spin task entry; initializes frame at A6, steps rotation/scale/position once, draws sprites via Kk_041E7E, yields at 0x041DE8 */
#include "kk_auto.h"

static uint32_t asr32(uint32_t v, unsigned shift)
{
    return ((int32_t)v < 0) ? ~((~v) >> shift) : (v >> shift);
}

static uint16_t asr16(uint16_t v, unsigned shift)
{
    return ((int16_t)v < 0) ? (uint16_t)(~(((uint32_t)(uint16_t)(~v)) >> shift)) : (uint16_t)(v >> shift);
}

int Kk_041D08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t d0, d1;
    uint16_t d0_w, d1_w;

    /* 0x041D08: link.w a6, #$ffe0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    a6 = r->a[6];
    r->a[7] = (uint32_t)(r->a[7] - 0x20u);

    /* 0x041D0C: lea.l $41c44(pc), a4 */
    r->a[4] = 0x00041C44u;
    /* 0x041D10: moveq #$b, d7 */
    r->d[7] = 0x0000000Bu;
    /* 0x041D12: move.l #$90, -$14(a6) */
    wr32(m, a6 - 0x14u, 0x00000090u);
    /* 0x041D1A: move.w #$a8, -$10(a6) */
    wr16(m, a6 - 0x10u, 0x00A8u);
    /* 0x041D20: bra.b $41d5e */

    /* 0x041D5E: move.w #$342, -$e(a6) */
    wr16(m, a6 - 0x0Eu, 0x0342u);
    /* 0x041D64: move.l #$fe000000, -$20(a6) */
    wr32(m, a6 - 0x20u, 0xFE000000u);
    /* 0x041D6C: move.w #$1000, -$1c(a6) */
    wr16(m, a6 - 0x1Cu, 0x1000u);
    /* 0x041D72: move.l #$a80000, -$18(a6) */
    wr32(m, a6 - 0x18u, 0x00A80000u);
    /* 0x041D7A: moveq #$7, d6 */
    r->d[6] = 0x00000007u;

    /* 0x041D7C..0x041D94: step angle -$20(a6) toward 0x00500000 */
    d0 = 0x00500000u;
    d1 = rd32(m, a6 - 0x20u);
    d0 = (uint32_t)(d0 - d1);
    d0 = asr32(d0, 4u);
    d1 = (uint32_t)(d1 + d0);
    if ((int32_t)d1 >= 0) {
        /* 0x041D8E..0x041D90 not counted: impossible in the first step, D1 = 0xFE000000 + 0x250000 (0x041D64) is negative; the later steps are in kk_041D22.c */
        d1 = 0u; r->d[6] &= ~0x00000001u;
    }
    wr32(m, a6 - 0x20u, d1);
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x041D98..0x041DB4: step scale -$1c(a6) toward 0x00E8 */
    d0_w = 0x00E8u;
    d1_w = rd16(m, a6 - 0x1Cu);
    d0_w = (uint16_t)(d0_w - d1_w);
    d0_w = asr16(d0_w, 3u);
    d1_w = (uint16_t)(d1_w + d0_w);
    if ((int16_t)d1_w <= 0x0100) {
        /* 0x041DAC..0x041DB0 not counted: impossible in the first step, D1.w = 0x1000 - 0x1E3 (0x041D6C) */
        d1_w = 0x0100u; r->d[6] &= ~0x00000002u;
    }
    wr16(m, a6 - 0x1Cu, d1_w);
    r->d[0] = set_word(r->d[0], d0_w);
    r->d[1] = set_word(r->d[1], d1_w);

    /* 0x041DB8..0x041DDA: step y -$18(a6) toward 0x00D80000 */
    d0 = 0x00D80000u;
    d1 = rd32(m, a6 - 0x18u);
    d0 = (uint32_t)(d0 - d1);
    d0 = asr32(d0, 4u);
    d1 = (uint32_t)(d1 + d0);
    if ((int32_t)d1 >= 0x00D00000) {
        /* 0x041DD0..0x041DD6 not counted: impossible in the first step, D1 = 0xA80000 + 0x30000 (0x041D72) */
        d1 = 0x00D00000u; r->d[6] &= ~0x00000004u;
    }
    wr32(m, a6 - 0x18u, d1);
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x041DDE: move.l d6, -(a7) */
    push_long(m, r, r->d[6]);
    /* 0x041DE0: jsr $41e7e(pc) */
    push_long(m, r, 0x00041DE4u);
    if (Kk_041E7E(m, r) < 0) {
        return -1;
    }
    /* 0x041DE4: move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x041DE8: jsr $a86.w */
    push_long(m, r, 0x00041DECu);
    r->pc = 0x000A86u;
    return 0;
    /* 0x041DEC..0x041E7A (not run in this copy, not counted here: validated in another file) */
}
