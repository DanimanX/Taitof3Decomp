/* ROM 0x08E96E: Queue the symmetric pair of secondary body pieces */
#include "gl_auto.h"




int Gl_08E96E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08E96E move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E972 lea.l $c4250.l, a0 */
    r->a[0] = 0x0C4250u;
    /* 0x08E978 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E97C move.w #$38, d6 */
    r->d[6] = set_word(r->d[6], 0x38u);
    /* 0x08E980 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E982 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E984 sub.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - (uint16_t)r->d[6]);
    /* 0x08E986 move.w #$2c, d6 */
    r->d[6] = set_word(r->d[6], 0x2cu);
    /* 0x08E98A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E98C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E98E sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E990 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x1u);
    /* 0x08E992 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E994 move.b $1f8(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)(rd8(m, r->a[4] + 0x1f8u));
    /* 0x08E998 jsr $2ecce.l */
    push_long(m, r, 0x08E99Eu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E99E lea.l $c4250.l, a0 */
    r->a[0] = 0x0C4250u;
    /* 0x08E9A4 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E9A8 move.w #$38, d6 */
    r->d[6] = set_word(r->d[6], 0x38u);
    /* 0x08E9AC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E9AE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E9B0 add.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + (uint16_t)r->d[6]);
    /* 0x08E9B2 move.w #$2c, d6 */
    r->d[6] = set_word(r->d[6], 0x2cu);
    /* 0x08E9B6 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E9B8 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E9BA sub.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[6]);
    /* 0x08E9BC addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x1u);
    /* 0x08E9BE moveq #$7, d5 */
    r->d[5] = 0x7u;
    /* 0x08E9C0 add.b $1f8(a4), d5 */
    r->d[5] = (r->d[5] & 0xffffff00u) | (uint8_t)((uint8_t)r->d[5] + rd8(m, r->a[4] + 0x1f8u));
    /* 0x08E9C4 jsr $2ecce.l */
    push_long(m, r, 0x08E9CAu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E9CA movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E9CE jmp (a0) */
    return 0;
}
