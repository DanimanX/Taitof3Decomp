/* ROM 0x00239A: unused branch into the digit loop of 0x00239C (exit r->pc = 0x0023A6). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_00239A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0023A6u) goto L_0023A6;
    r->pc = 0x0023A6u;                                               /* 0x00239A bra.b $23a6 */
    return 0;
L_0023A6:
    r->d[4] = set_word(r->d[4], (uint16_t)(((uint16_t)r->d[4] << 4) | ((uint16_t)r->d[4] >> 12))); /* 0x0023A6 rol.w #$4, d4 */
    r->d[6] = set_byte(r->d[6], (uint8_t)r->d[4]);                   /* 0x0023A8 move.b d4, d6 */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] & 0xFu));          /* 0x0023AA andi.b #$f, d6 */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] + 0x30u));         /* 0x0023AE addi.b #$30, d6 */
    if ((uint8_t)r->d[6] < 0x3Au) goto L_0023BA;                     /* 0x0023B2 cmpi.b #$3a, d6 ; 0x0023B6 bcs.b $23ba */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] + 7u));            /* 0x0023B8 addq.b #$7, d6 */
L_0023BA:
    wr16(m, r->a[0], (uint16_t)r->d[6]);                             /* 0x0023BA move.w d6, (a0) */
    r->a[0] += 0xFFFFFF80u;                                          /* 0x0023BC adda.l #$ffffff80, a0 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));           /* 0x0023C2 dbra d5, $23a6 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_0023A6;
    r->d[4] = rd32(m, r->a[7]);                                      /* 0x0023C6 movem.l (a7)+, d4-d5 */
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x0023CA rts */
    r->a[7] += 4u;
    return 0;
}
