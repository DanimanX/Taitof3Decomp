#include "gl_auto.h"

/* ROM 0x0902A4: Draw the boss cap and its two side pieces. */
int Gl_0902A4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0902A4 move.l (a7)+, $178(a4) */
    uint32_t return_address = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr32(m, r->a[4] + 0x178u, return_address);
    /* 0x0902A8 tst.w $232(a4) */
    /* 0x0902AC beq.w $90358 */
    if ((uint16_t)(rd16(m, r->a[4] + 0x232u)) == 0)
        goto loc_090358;
    /* 0x0902B0 lea.l $c4534.l, a0 */
    r->a[0] = 0xC4534u;
    /* 0x0902B6 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x0902BA move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x0902BE muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0902C0 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0902C2 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] - r->d[6]);
    /* 0x0902C4 subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 1u);
    /* 0x0902C6 move.w #$1e, d3 */
    r->d[3] = set_word(r->d[3], 0x1Eu);
    /* 0x0902CA jsr $2ead2.l */
    push_long(m, r, 0x902D0u);
    if (Gl_02EAD2(m, r) < 0)
        return -1;
    /* 0x0902D0 tst.w $1c0(a4) */
    /* 0x0902D4 bmi.w $90314 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C0u)) < 0)
        goto loc_090314;
    /* 0x0902D8 lea.l $c4522.l, a0 */
    r->a[0] = 0xC4522u;
    /* 0x0902DE movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x0902E2 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x0902E6 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0902E8 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0902EA sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x0902EC move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x0902F0 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0902F2 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0902F4 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] - r->d[6]);
    /* 0x0902F6 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 2u);
    /* 0x0902F8 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x0902FA cmpi.b #$5, $1f2(a4) */
    /* 0x090300 bne.b $90304 */
    if ((int8_t)(rd8(m, r->a[4] + 0x1F2u)) != (int8_t)(5u))
        goto loc_090304;
    /* 0x090302 addq.w #$1, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 1u);
loc_090304:
    /* 0x090304 tst.w $1ce(a4) */
    /* 0x090308 ble.b $9030e */
    if ((int16_t)(rd16(m, r->a[4] + 0x1CEu)) <= 0)
        goto loc_09030E;
    /* 0x09030A move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xA0u);
loc_09030E:
    /* 0x09030E jsr $2ecce.l */
    push_long(m, r, 0x90314u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
loc_090314:
    /* 0x090314 tst.w $1c2(a4) */
    /* 0x090318 bmi.w $90358 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1C2u)) < 0)
        goto loc_090358;
    /* 0x09031C lea.l $c4522.l, a0 */
    r->a[0] = 0xC4522u;
    /* 0x090322 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x090326 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09032A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x09032C asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x09032E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x090330 move.w #$28, d6 */
    r->d[6] = set_word(r->d[6], 0x28u);
    /* 0x090334 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090336 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090338 sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] - r->d[6]);
    /* 0x09033A subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 2u);
    /* 0x09033C moveq #$2, d5 */
    r->d[5] = 2u;
    /* 0x09033E cmpi.b #$5, $1f4(a4) */
    /* 0x090344 bne.b $90348 */
    if ((int8_t)(rd8(m, r->a[4] + 0x1F4u)) != (int8_t)(5u))
        goto loc_090348;
    /* 0x090346 addq.w #$1, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] + 1u);
loc_090348:
    /* 0x090348 tst.w $1d0(a4) */
    /* 0x09034C ble.b $90352 */
    if ((int16_t)(rd16(m, r->a[4] + 0x1D0u)) <= 0)
        goto loc_090352;
    /* 0x09034E move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xA0u);
loc_090352:
    /* 0x090352 jsr $2ecce.l */
    push_long(m, r, 0x90358u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
loc_090358:
    /* 0x090358 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x09035C jmp (a0) */
    return 0;  /* The entry return address was popped into the object. */
}
