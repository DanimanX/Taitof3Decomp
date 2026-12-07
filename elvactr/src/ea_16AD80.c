/* ROM 0x16AD80: (re)arm a spawned "carried item" object (A4): clear +0xE4,
 * seed the +0x64 velocity from the +0xAC flag, bump the state at +0x4E, set
 * +0x90 / +0x68, stage type 0x173 at the object's +0x46 / +0x4A position and
 * create it with 0x00393C. The new object (D0) gets +0x40 back-pointer, A4 at
 * +0x3C, and copies of +0x96 / +0xAC / +0x4E (the last one decremented). */
#include "ea_auto.h"

int Ea_16AD80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    wr32(m, a4 + 0x00E4u, 0u);                     /* 0x16AD80 clr.l $e4(a4) */
    if (rd16(m, a4 + 0x00ACu) != 0u) {             /* 0x16AD84 tst.w $ac(a4) ; beq.b $16ad94 */
        wr32(m, a4 + 0x0064u, 0xFFFF1000u);        /* 0x16AD8A move.l #$ffff1000,$64(a4) */
    } else {
        wr32(m, a4 + 0x0064u, 0x0000F000u);        /* 0x16AD94 move.l #$f000,$64(a4) */
    }
    wr16(m, a4 + 0x004Eu, (uint16_t)(rd16(m, a4 + 0x004Eu) + 1u)); /* 0x16AD9C addq.w #$1,$4e(a4) */
    wr32(m, a4 + 0x0090u, 0x00001800u);            /* 0x16ADA0 move.l #$1800,$90(a4) */
    wr32(m, a4 + 0x0068u, 0x00028000u);            /* 0x16ADA8 move.l #$28000,$68(a4) */
    wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x0046u));  /* 0x16ADB0 */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));  /* 0x16ADB6 */
    wr16(m, a5 - 0x60C2u, 0x0173u);                /* 0x16ADBC move.w #$173,-$60c2(a5) */

    push_long(m, r, 0x16ADC8u);                    /* 0x16ADC2 jsr $393c.l */
    if (Ea_00393C(m, r) < 0)                       /* runs the 0x16F0EA initialiser */
        return -1;
    d0 = r->d[0];                                  /* 0x16ADC8 tst.l d0 ; beq.b $16adec */
    if (d0 != 0u) {
        r->a[0] = d0;                              /* 0x16ADCC movea.l d0,a0 */
        wr32(m, a4 + 0x0040u, d0);                 /* 0x16ADCE move.l d0,$40(a4) */
        wr32(m, d0 + 0x003Cu, a4);                 /* 0x16ADD2 move.l a4,$3c(a0) */
        wr16(m, d0 + 0x0096u, rd16(m, a4 + 0x0096u)); /* 0x16ADD6 */
        wr16(m, d0 + 0x00ACu, rd16(m, a4 + 0x00ACu)); /* 0x16ADDC */
        wr16(m, d0 + 0x004Eu, rd16(m, a4 + 0x004Eu)); /* 0x16ADE2 */
        wr16(m, d0 + 0x004Eu, (uint16_t)(rd16(m, d0 + 0x004Eu) - 1u)); /* 0x16ADE8 */
    }
    r->a[7] = sp + 4u;                             /* 0x16ADEC rts */
    return 0;
}
