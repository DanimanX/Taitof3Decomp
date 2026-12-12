/* ROM 0x0A013E: Project and emit two optional groups of sprite strips. */
#include "gl_auto.h"

/* DIVS.W leaves the dividend untouched on quotient overflow. */
static int divide_signed(uint32_t *value, int16_t divisor)
{
    if (!divisor) return -1;
    int64_t dividend = (int32_t)*value;
    int64_t quotient = dividend / divisor;
    if (quotient >= -32768 && quotient <= 32767)
        *value = ((uint32_t)(dividend % divisor) << 16) | (uint16_t)quotient;
    return 0;
}

int Gl_0A013E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A013E btst.b #$0, $43(a4) */
    /* 0x0A0144 bne.w $a02e6 */
    if ((uint32_t)(rd8(m, r->a[4] + 0x43u) & 0x1u) != 0) { r->pc = 0xA02E6u; return 0; }
    /* 0x0A0148 movem.l d5-d7/a1-a4, -(a7) */
    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    /* 0x0A014C move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x0A0150 sub.l d6, d2 */
    r->d[2] = r->d[2] - r->d[6];
    /* 0x0A0152 divs.w d5, d2 */
    if (divide_signed(&r->d[2], (int16_t)r->d[5]) < 0) return -1;
    /* 0x0A0154 move.l $c(a4), d3 */
    r->d[3] = rd32(m, r->a[4] + 0xCu);
    /* 0x0A0158 divs.w d5, d3 */
    if (divide_signed(&r->d[3], (int16_t)r->d[5]) < 0) return -1;
    /* 0x0A015A move.w $44(a4), d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x0A015E move.w $46(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x46u));
    /* 0x0A0162 lea.l $c4ada.l, a1 */
    r->a[1] = 0xC4ADAu;
    /* 0x0A0168 jsr $32686.l */
    push_long(m, r, 0x0A016Eu);
    if (Gl_032686(m, r) < 0) return -1;
    /* 0x0A016E movem.l (a7)+, d5-d7/a1-a4 */
    r->d[5] = rd32(m, r->a[7]);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[3] = rd32(m, r->a[7] + 20u);
    r->a[4] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    /* 0x0A0172 tst.l $60(a4) */
    /* 0x0A0176 beq.w $a020c */
    if ((uint32_t)rd32(m, r->a[4] + 0x60u) == 0) goto L0A020C;
    /* 0x0A017A lea.l $d0014.l, a2 */
    r->a[2] = 0xD0014u;
    /* 0x0A0180 moveq #$2, d7 */
    r->d[7] = 0x2u;
    /* 0x0A0182 move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x0A0186 subi.l #$1000, d2 */
    r->d[2] = r->d[2] - 0x1000u;
    /* 0x0A018C move.l $60(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x60u);
    /* 0x0A0190 sub.l d6, d2 */
    r->d[2] = r->d[2] - r->d[6];
    /* 0x0A0192 lsr.l #$2, d1 */
    r->d[1] = (uint32_t)r->d[1] >> 0x2u;
L0A0194:
    /* 0x0A0194 cmpa.l a1, a0 */
    /* 0x0A0196 bls.w $9ff48 */
    if ((uint32_t)r->a[0] <= (uint32_t)r->a[1]) { r->pc = 0x9FF48u; return 0; }
    /* 0x0A019A subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A019C move.w #$7400, (a0) */
    wr16(m, r->a[0], 0x7400u);
    /* 0x0A01A0 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01A2 move.w $a(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0xAu));
    /* 0x0A01A6 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01A8 move.w #$cc00, (a0) */
    wr16(m, r->a[0], 0xCC00u);
    /* 0x0A01AC subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01AE move.w $8(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x8u));
    /* 0x0A01B2 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01B4 move.w #$7c00, (a0) */
    wr16(m, r->a[0], 0x7C00u);
    /* 0x0A01B8 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01BA move.w $6(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x6u));
    /* 0x0A01BE subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01C0 move.w #$cc00, (a0) */
    wr16(m, r->a[0], 0xCC00u);
    /* 0x0A01C4 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01C6 move.w $4(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x4u));
    /* 0x0A01CA subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01CC move.w #$7c00, (a0) */
    wr16(m, r->a[0], 0x7C00u);
    /* 0x0A01D0 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01D2 move.w $2(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x2u));
    /* 0x0A01D6 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A01D8 move.w $2c(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2Cu));
    /* 0x0A01DC addi.w #$800, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x800u);
    /* 0x0A01E0 move.w d0, (a0) */
    wr16(m, r->a[0], r->d[0]);
    /* 0x0A01E2 sub.l d1, d2 */
    r->d[2] = r->d[2] - r->d[1];
    /* 0x0A01E4 move.l d2, d0 */
    r->d[0] = r->d[2];
    /* 0x0A01E6 divs.w d5, d0 */
    if (divide_signed(&r->d[0], (int16_t)r->d[5]) < 0) return -1;
    /* 0x0A01E8 sub.w $4(a6), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[6] + 0x4u));
    /* 0x0A01EC andi.w #$fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFFu);
    /* 0x0A01F0 move.w d0, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[0]);
    /* 0x0A01F2 move.l $c(a4), d0 */
    r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x0A01F6 divs.w d5, d0 */
    if (divide_signed(&r->d[0], (int16_t)r->d[5]) < 0) return -1;
    /* 0x0A01F8 sub.w $6(a6), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[6] + 0x6u));
    /* 0x0A01FC andi.w #$fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFFu);
    /* 0x0A0200 move.w d0, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[0]);
    /* 0x0A0202 move.w $44(a4), -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], rd16(m, r->a[4] + 0x44u));
    /* 0x0A0206 move.w (a2), -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], rd16(m, r->a[2]));
    /* 0x0A0208 dbra d7, $a0194 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L0A0194;
L0A020C:
    /* 0x0A020C btst.b #$1, $43(a4) */
    /* 0x0A0212 bne.w $9ff48 */
    if ((uint32_t)(rd8(m, r->a[4] + 0x43u) & 0x2u) != 0) { r->pc = 0x9FF48u; return 0; }
    /* 0x0A0216 lea.l $d0000.l, a2 */
    r->a[2] = 0xD0000u;
    /* 0x0A021C moveq #$2, d7 */
    r->d[7] = 0x2u;
    /* 0x0A021E tst.l $64(a4) */
    /* 0x0A0222 bne.b $a0226 */
    if ((uint32_t)rd32(m, r->a[4] + 0x64u) != 0) goto L0A0226;
    /* 0x0A0224 moveq #$0, d7 */
    r->d[7] = 0x0u;
L0A0226:
    /* 0x0A0226 move.l $8(a4), d2 */
    r->d[2] = rd32(m, r->a[4] + 0x8u);
    /* 0x0A022A clr.b d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x0A022C addi.l #$1000, d2 */
    r->d[2] = r->d[2] + 0x1000u;
    /* 0x0A0232 move.l $64(a4), d1 */
    r->d[1] = rd32(m, r->a[4] + 0x64u);
    /* 0x0A0236 sub.l d6, d2 */
    r->d[2] = r->d[2] - r->d[6];
    /* 0x0A0238 lsr.l #$2, d1 */
    r->d[1] = (uint32_t)r->d[1] >> 0x2u;
    /* 0x0A023A move.l $c(a4), d4 */
    r->d[4] = rd32(m, r->a[4] + 0xCu);
    /* 0x0A023E clr.b d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x0A0240 addi.l #$1000, d4 */
    r->d[4] = r->d[4] + 0x1000u;
L0A0246:
    /* 0x0A0246 cmpa.l a1, a0 */
    /* 0x0A0248 bls.w $9ff48 */
    if ((uint32_t)r->a[0] <= (uint32_t)r->a[1]) { r->pc = 0x9FF48u; return 0; }
    /* 0x0A024C subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A024E move.w #$7600, (a0) */
    wr16(m, r->a[0], 0x7600u);
    /* 0x0A0252 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0254 move.w $c(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0xCu));
    /* 0x0A0258 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A025A move.w #$7e00, (a0) */
    wr16(m, r->a[0], 0x7E00u);
    /* 0x0A025E subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0260 move.w $e(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0xEu));
    /* 0x0A0264 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0266 move.w #$ce00, (a0) */
    wr16(m, r->a[0], 0xCE00u);
    /* 0x0A026A subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A026C move.w $10(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));
    /* 0x0A0270 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0272 move.w #$7e00, (a0) */
    wr16(m, r->a[0], 0x7E00u);
    /* 0x0A0276 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0278 move.w $6(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x6u));
    /* 0x0A027C subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A027E move.w #$7e00, (a0) */
    wr16(m, r->a[0], 0x7E00u);
    /* 0x0A0282 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0284 move.w $8(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x8u));
    /* 0x0A0288 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A028A move.w #$ce00, (a0) */
    wr16(m, r->a[0], 0xCE00u);
    /* 0x0A028E subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0290 move.w $a(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0xAu));
    /* 0x0A0294 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A0296 move.w #$7e00, (a0) */
    wr16(m, r->a[0], 0x7E00u);
    /* 0x0A029A subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A029C move.w (a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2]));
    /* 0x0A029E subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A02A0 move.w #$7e00, (a0) */
    wr16(m, r->a[0], 0x7E00u);
    /* 0x0A02A4 subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A02A6 move.w $2(a2), (a0) */
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x2u));
    /* 0x0A02AA subq.l #$8, a0 */
    r->a[0] = r->a[0] - 0x8u;
    /* 0x0A02AC move.w $2e(a4), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2Eu));
    /* 0x0A02B0 addi.w #$a00, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0xA00u);
    /* 0x0A02B4 move.w d0, (a0) */
    wr16(m, r->a[0], r->d[0]);
    /* 0x0A02B6 add.l d1, d2 */
    r->d[2] = r->d[2] + r->d[1];
    /* 0x0A02B8 move.l d2, d0 */
    r->d[0] = r->d[2];
    /* 0x0A02BA divs.w d5, d0 */
    if (divide_signed(&r->d[0], (int16_t)r->d[5]) < 0) return -1;
    /* 0x0A02BC sub.w $6(a6), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[6] + 0x6u));
    /* 0x0A02C0 andi.w #$fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFFu);
    /* 0x0A02C4 move.w d0, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[0]);
    /* 0x0A02C6 add.l d1, d4 */
    r->d[4] = r->d[4] + r->d[1];
    /* 0x0A02C8 move.l d4, d0 */
    r->d[0] = r->d[4];
    /* 0x0A02CA divs.w d5, d0 */
    if (divide_signed(&r->d[0], (int16_t)r->d[5]) < 0) return -1;
    /* 0x0A02CC sub.w $6(a6), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[6] + 0x6u));
    /* 0x0A02D0 andi.w #$fff, d0 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFFu);
    /* 0x0A02D4 move.w d0, -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], r->d[0]);
    /* 0x0A02D6 move.w $44(a4), -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], rd16(m, r->a[4] + 0x44u));
    /* 0x0A02DA move.w $4(a2), -(a0) */
    r->a[0] -= 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x4u));
    /* 0x0A02DE dbra d7, $a0246 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L0A0246;
    /* 0x0A02E2 movea.l (a7)+, a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x0A02E4 rts  */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;
    r->a[7] += 4u;
    return 0;
}
