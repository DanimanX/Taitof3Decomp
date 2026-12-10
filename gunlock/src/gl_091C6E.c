#include "gl_auto.h"

static uint32_t divide_signed(uint32_t reg, uint16_t divisor)
{
    int64_t dividend = (int32_t)reg;
    int32_t denominator = (int16_t)divisor;
    if (denominator == 0)
        return reg;
    int64_t quotient = dividend / denominator;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return reg;
    return ((uint32_t)(uint16_t)(dividend % denominator) << 16) | (uint16_t)quotient;
}

/* ROM 0x091C6E: Project and draw the active pieces of a composite object. */
int Gl_091C6E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x091C6E cmpi.w #$ff60, $26(a4) */
    /* 0x091C74 ble.w $91d14 */
    if ((int16_t)(rd16(m, r->a[4] + 0x26u)) <= (int16_t)(0xFF60u))
        goto loc_091D14;
    /* 0x091C78 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x091C7E asr.l #$8, d2 */
    r->d[2] = (int32_t)(r->d[2]) >> 8u;
    /* 0x091C80 addi.w #$100, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] + 0x100u);
    /* 0x091C84 sub.l -$2968(a5), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x091C88 divs.w d2, d0 */
    r->d[0] = divide_signed(r->d[0], r->d[2]);
    /* 0x091C8A divs.w d2, d1 */
    r->d[1] = divide_signed(r->d[1], r->d[2]);
    /* 0x091C8C move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x24u, r->d[0]);
    /* 0x091C90 move.w d1, $26(a4) */
    wr16(m, r->a[4] + 0x26u, r->d[1]);
    /* 0x091C94 move.w d2, $68(a4) */
    wr16(m, r->a[4] + 0x68u, r->d[2]);
    /* 0x091C98 lea.l $80(a4), a3 */
    r->a[3] = r->a[4] + 0x80u;
    /* 0x091C9C move.w #$5, d7 */
    r->d[7] = set_word(r->d[7], 5u);
loc_091CA0:
    /* 0x091CA0 move.w (a3), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[3]));
    /* 0x091CA2 bmi.w $91d0a */
    if ((int16_t)(r->d[6]) < 0)
        goto loc_091D0A;
    /* 0x091CA6 lea.l $c44de.l, a0 */
    r->a[0] = 0xC44DEu;
    /* 0x091CAC move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x091CB0 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x091CB4 add.w $91d18(pc, d6.w), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, 0x91D18u + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u));
    /* 0x091CB8 nop */
    /* 0x091CBA add.w $91d1a(pc, d6.w), d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, 0x91D1Au + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u));
    /* 0x091CBE nop */
    /* 0x091CC0 move.w $68(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x68u));
    /* 0x091CC4 move.w #$1e, d3 */
    r->d[3] = set_word(r->d[3], 0x1Eu);
    /* 0x091CC8 move.w $4(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 4u));
    /* 0x091CCC jsr $2ec78.l */
    push_long(m, r, 0x91CD2u);
    if (Gl_02EC78(m, r) < 0)
        return -1;
    /* 0x091CD2 cmpi.w #$2, $2(a3) */
    /* 0x091CD8 bgt.b $91d0a */
    if ((int16_t)(rd16(m, r->a[3] + 2u)) > (int16_t)(2u))
        goto loc_091D0A;
    /* 0x091CDA lea.l $c44de.l, a0 */
    r->a[0] = 0xC44DEu;
    /* 0x091CE0 move.w $24(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x091CE4 move.w $26(a4), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x26u));
    /* 0x091CE8 add.w $91d18(pc, d6.w), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, 0x91D18u + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u));
    /* 0x091CEC nop */
    /* 0x091CEE add.w $91d1a(pc, d6.w), d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, 0x91D1Au + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u));
    /* 0x091CF2 nop */
    /* 0x091CF4 addi.w #$ffc0, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0xFFC0u);
    /* 0x091CF8 move.w $68(a4), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x68u));
    /* 0x091CFC move.w #$1e, d3 */
    r->d[3] = set_word(r->d[3], 0x1Eu);
    /* 0x091D00 move.w $8(a3), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 8u));
    /* 0x091D04 jsr $2ec78.l */
    push_long(m, r, 0x91D0Au);
    if (Gl_02EC78(m, r) < 0)
        return -1;
loc_091D0A:
    /* 0x091D0A lea.l $10(a3), a3 */
    r->a[3] = r->a[3] + 0x10u;
    /* 0x091D0E dbra d7, $91ca0 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != UINT16_MAX)
        goto loc_091CA0;
    /* 0x091D12 rts */
    r->a[7] += 4u;
    return 0;
loc_091D14:
    /* 0x091D14 clr.w (a4) */
    wr16(m, r->a[4], 0u);
    /* 0x091D16 rts */
    r->a[7] += 4u;
    return 0;
}
