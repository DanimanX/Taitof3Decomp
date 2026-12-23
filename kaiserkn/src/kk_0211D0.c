/* ROM 0x0211E4: also translated in this file (lines with its addresses) */
/* ROM 0x0211D0, 0x0211E4: draw one debris particle record (A3): sprite 0x1288 + frame/4 (A3+2), X = A3+4,
   Y = A3+8, size 8, attribute 0x30E (X-flipped when the velocity A3+0xC is >= 0), tail-jump to 0x003E34.
   0x0211E4 is Ghidra's bogus entry on the move.w #$30e,d5 of this block (called from 0x02112E / 0x0211C0). */
#include "kk_auto.h"

int Kk_0211D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t w;

    w = (uint16_t)((int16_t)rd16(m, a3 + 2u) >> 2);                /* 0x0211D0 move.w $2(a3),d0 ; 0x0211D4 asr.w #$2,d0 */
    w = (uint16_t)(w + 0x1288u);                                   /* 0x0211D6 addi.w #$1288,d0 */
    r->d[0] = set_word(r->d[0], w);
    r->d[2] = set_word(r->d[2], rd16(m, a3 + 4u));                 /* 0x0211DA move.w $4(a3),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a3 + 8u));                 /* 0x0211DE move.w $8(a3),d3 */
    r->d[4] = 8u;                                                  /* 0x0211E2 moveq #$8,d4 */
    w = 0x030Eu;                                                   /* 0x0211E4 move.w #$30e,d5 */
    if ((rd16(m, a3 + 0x0Cu) & 0x8000u) == 0u)                     /* 0x0211E8 tst.w $c(a3) ; 0x0211EC bmi.b $211f2 */
        w ^= 0x0100u;                                              /* 0x0211EE eori.w #$100,d5 */
    r->d[5] = set_word(r->d[5], w);
    return Kk_003E34(m, r);                                        /* 0x0211F2 jmp $3e34.w */
}
