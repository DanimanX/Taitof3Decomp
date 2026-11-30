/* ROM 0x00BC8E: palette cycling of the title sprites: the 8 sprite records
 * from A5-0x6BB8 (0x20 apart) get their colour byte +0xE from the 6-colour
 * ring at 0x00BCEA, phase (frame word A5-0x7FFE / 16) mod 6; the next two
 * records get tiles from 0x00BD78 for the 3-bit blink counter (bits 4-2 of
 * the long A5-0x8000), the second one with bit 2 of the counter flipped. */
#include "bb_auto.h"

int Bb_00BC8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = a5 - 0x6BB8u, d0, d1;
    int i;

    r->a[0] = 0x0000BCEAu;                     /* 0x00BC92 */
    d0 = (uint32_t)(rd16(m, a5 - 0x7FFEu) >> 4); /* 0x00BC96-0x00BC9C */
    d0 = ((d0 % 6u) << 16) | (d0 / 6u);        /* 0x00BC9E divu.w #6 */
    d0 = (d0 >> 16) | (d0 << 16);              /* 0x00BCA2 swap */
    for (i = 0; i < 8; i++) {                  /* 0x00BCA4 moveq #7,d1 ... dbra */
        wr8(m, a6 + 0x0Eu, rd8(m, 0x0000BCEAu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0)); /* 0x00BCA6 */
        a6 += 0x20u;                           /* 0x00BCAC */
        d0 += 1u;                              /* 0x00BCB0 addq.l #1 */
    }
    d0 = (rd32(m, a5 - 0x8000u) >> 2) & 7u;    /* 0x00BCB6 bfextu {27:3} */
    d1 = d0 ^ 4u;                              /* 0x00BCBC move.w ; bchg #2 (d1 high word was 0) */
    wr16(m, a6 + 4u, rd16(m, 0x0000BD78u + d0 * 2u)); /* 0x00BCC2 */
    wr16(m, a6 + 0x24u, rd16(m, 0x0000BD78u + d1 * 2u)); /* 0x00BCCA */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[6] = a6;
    r->a[7] += 4u;                             /* 0x00BCD2 rts */
    return 0;
}
