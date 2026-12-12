#include "gl_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t value)
{
    return (reg & 0xFFFFFF00u) | value;
}

/* ROM 0x08FF4A: Draw the two rows of boss attachment sprites.
 * The instruction at 0x08FFFE spans 0x090000 and execution continues
 * through the final jump at 0x090232.
 * ROM 0x090000: Ghidra's separate entry for that tail (0x090000-0x090231,
 * not an instruction start) is translated here, inline. */
int Gl_08FF4A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08FF4A move.l (a7)+, $178(a4) */
    uint32_t return_address = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr32(m, r->a[4] + 0x178u, return_address);
    /* 0x08FF4E movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FF52 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FF56 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FF58 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FF5A sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x08FF5C move.w #$12, d6 */
    r->d[6] = set_word(r->d[6], 0x12u);
    /* 0x08FF60 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FF62 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FF64 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08FF66 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FF6A lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x08FF70 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x08FF74 subq.w #$7, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 7u);
    /* 0x08FF76 moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x08FF78 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FF7E jsr $2ecce.l */
    push_long(m, r, 0x8FF84u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08FF84 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FF88 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FF8C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FF8E asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FF90 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x08FF92 move.w #$d, d6 */
    r->d[6] = set_word(r->d[6], 0xDu);
    /* 0x08FF96 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FF98 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FF9A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08FF9C move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FFA0 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x08FFA6 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x08FFAA subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 6u);
    /* 0x08FFAC moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x08FFAE lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FFB4 jsr $2ecce.l */
    push_long(m, r, 0x8FFBAu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08FFBA movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FFBE move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FFC2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FFC4 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FFC6 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x08FFC8 move.w #$16, d6 */
    r->d[6] = set_word(r->d[6], 0x16u);
    /* 0x08FFCC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FFCE asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FFD0 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x08FFD2 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x08FFD6 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x08FFDC move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x08FFE0 subq.w #$5, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 5u);
    /* 0x08FFE2 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x08FFE4 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x08FFEA jsr $2ecce.l */
    push_long(m, r, 0x8FFF0u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08FFF0 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x08FFF4 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x08FFF8 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x08FFFA asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x08FFFC sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x08FFFE move.w #$19, d6 */
    r->d[6] = set_word(r->d[6], 0x19u);
    /* 0x090002 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090004 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090006 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x090008 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x09000C lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x090012 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x090016 subq.w #$4, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 4u);
    /* 0x090018 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x09001A lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x090020 jsr $2ecce.l */
    push_long(m, r, 0x90026u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x090026 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x09002A move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09002E muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090030 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090032 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x090034 move.w #$1d, d6 */
    r->d[6] = set_word(r->d[6], 0x1Du);
    /* 0x090038 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x09003A asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x09003C add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x09003E move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090042 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x090048 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x09004C subq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 3u);
    /* 0x09004E moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x090050 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x090056 jsr $2ecce.l */
    push_long(m, r, 0x9005Cu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x09005C movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x090060 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x090064 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090066 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090068 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x09006A move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x09006E muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090070 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090072 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x090074 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x09007A move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x09007E move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x090082 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 2u);
    /* 0x090084 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x090086 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x09008C jsr $2edcc.l */
    push_long(m, r, 0x90092u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x090092 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x090096 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09009A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x09009C asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x09009E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x0900A0 move.w #$12, d6 */
    r->d[6] = set_word(r->d[6], 0x12u);
    /* 0x0900A4 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0900A6 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0900A8 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x0900AA move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0900AE lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x0900B4 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x0900B8 subq.w #$7, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 7u);
    /* 0x0900BA moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x0900BC lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x0900C2 jsr $2ecce.l */
    push_long(m, r, 0x900C8u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x0900C8 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x0900CC move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x0900D0 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0900D2 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0900D4 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x0900D6 move.w #$d, d6 */
    r->d[6] = set_word(r->d[6], 0xDu);
    /* 0x0900DA muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0900DC asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0900DE add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x0900E0 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0900E4 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x0900EA move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x0900EE subq.w #$6, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 6u);
    /* 0x0900F0 moveq #$1, d5 */
    r->d[5] = 1u;
    /* 0x0900F2 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x0900F8 jsr $2ecce.l */
    push_long(m, r, 0x900FEu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x0900FE movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x090102 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x090106 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090108 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x09010A add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x09010C move.w #$16, d6 */
    r->d[6] = set_word(r->d[6], 0x16u);
    /* 0x090110 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090112 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090114 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x090116 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x09011A lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x090120 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x090124 subq.w #$5, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 5u);
    /* 0x090126 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x090128 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x09012E jsr $2ecce.l */
    push_long(m, r, 0x90134u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x090134 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x090138 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x09013C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x09013E asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090140 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x090142 move.w #$19, d6 */
    r->d[6] = set_word(r->d[6], 0x19u);
    /* 0x090146 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090148 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x09014A add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x09014C move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090150 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x090156 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x09015A subq.w #$4, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 4u);
    /* 0x09015C moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x09015E lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x090164 jsr $2ecce.l */
    push_long(m, r, 0x9016Au);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x09016A movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x09016E move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x090172 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x090174 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090176 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x090178 move.w #$1d, d6 */
    r->d[6] = set_word(r->d[6], 0x1Du);
    /* 0x09017C muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x09017E asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x090180 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x090182 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090186 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x09018C move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x090190 subq.w #$3, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 3u);
    /* 0x090192 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x090194 lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x09019A jsr $2ecce.l */
    push_long(m, r, 0x901A0u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x0901A0 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x0901A4 move.w #$18, d6 */
    r->d[6] = set_word(r->d[6], 0x18u);
    /* 0x0901A8 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0901AA asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0901AC add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x0901AE move.w #$20, d6 */
    r->d[6] = set_word(r->d[6], 0x20u);
    /* 0x0901B2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0901B4 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0901B6 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + r->d[6]);
    /* 0x0901B8 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x0901BE move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0901C2 move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x0901C6 subq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 2u);
    /* 0x0901C8 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x0901CA lea.l $c466c.l, a0 */
    r->a[0] = 0xC466Cu;
    /* 0x0901D0 jsr $2edcc.l */
    push_long(m, r, 0x901D6u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x0901D6 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x0901DA move.w #$1b, d6 */
    r->d[6] = set_word(r->d[6], 0x1Bu);
    /* 0x0901DE muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x0901E0 asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x0901E2 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[6]);
    /* 0x0901E4 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x0901E8 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x0901EE move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x0901F2 subq.w #$8, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 8u);
    /* 0x0901F4 moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x0901F6 lea.l $c463c.l, a0 */
    r->a[0] = 0xC463Cu;
    /* 0x0901FC jsr $2edcc.l */
    push_long(m, r, 0x90202u);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x090202 movem.l (a7), d0-d5 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    /* 0x090206 move.w #$1a, d6 */
    r->d[6] = set_word(r->d[6], 0x1Au);
    /* 0x09020A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(r->d[6]) * (uint32_t)(int16_t)(r->d[5]);
    /* 0x09020C asr.l #$8, d6 */
    r->d[6] = (int32_t)(r->d[6]) >> 8u;
    /* 0x09020E add.w d6, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + r->d[6]);
    /* 0x090210 move.w $238(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x238u));
    /* 0x090214 lea.l $2ee74.l, a0 */
    r->a[0] = 0x2EE74u;
    /* 0x09021A move.b (a0, d4.w), d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4]));
    /* 0x09021E subq.w #$8, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 8u);
    /* 0x090220 moveq #$4, d5 */
    r->d[5] = 4u;
    /* 0x090222 lea.l $c463c.l, a0 */
    r->a[0] = 0xC463Cu;
    /* 0x090228 jsr $2edcc.l */
    push_long(m, r, 0x9022Eu);
    if (Gl_02EDCC(m, r) < 0)
        return -1;
    /* 0x09022E movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x090232 jmp (a0) */
    return 0;  /* The entry return address was popped into the object. */
}
