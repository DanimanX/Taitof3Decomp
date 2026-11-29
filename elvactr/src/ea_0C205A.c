/* ROM 0x0C205A: clear the word at A4+0x814, then branch into the shared body at
 * 0x0C2080, which expands the two 32-bit (x:y) pairs at A4+0xE6/0xEA and
 * A4+0xEE/0xF2 by the 16-bit steps at A4+0xA0/0xA4 -- each pass adds the step to
 * the low word, swaps halves, adds again, swaps back -- and stores the four
 * results at A4+0x816/0x81A and A4+0x81E/0x822, then clears the word at
 * A4+0x826, the long at A4+0x5A and the byte at A4+0x828 before the rts:
 *
 *   0C205A  clr.w $814(a4)
 *   0C205E  bra.w $C2080            (target = ext word + 0x20; 0C2062..0C207E dead)
 *   0C2080  D2 = word A4+0xA0 ; D3 = word A4+0xA4
 *   0C2088  D0 = long A4+0xE6 ; D1 = long A4+0xEA
 *   0C2090  add.w D2,D0 ; add.w D3,D1 ; swap D0 ; swap D1 (x2)
 *   0C20A0  long A4+0x816 = D0 ; long A4+0x81A = D1
 *   0C20A8  D0 = long A4+0xEE ; D1 = long A4+0xF2 ; same add/swap (x2)
 *   0C20C0  long A4+0x81E = D0 ; long A4+0x822 = D1
 *   0C20C8  clr.w A4+0x826 ; clr.l A4+0x5A ; clr.b A4+0x828 ; rts
 *
 * Only D0..D3 and those Work RAM bytes change; A0-A6 are untouched. */
#include "ea_auto.h"

int Ea_0C205A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, d3;

    wr16(m, a4 + 0x0814u, 0u);                     /* 0x0C205A clr.w $814(a4) */

    /* 0x0C205E bra.w $C2080 -> fall through into the shared body (word halves
     * of D2/D3 only: move.w leaves the high halves at their entry values). */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x00A0u);  /* 0x0C2080 */
    d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x00A4u);  /* 0x0C2084 */

    /* first pair: A4+0xE6 / A4+0xEA -> A4+0x816 / A4+0x81A */
    d0 = rd32(m, a4 + 0x00E6u);                    /* 0x0C2088 */
    d1 = rd32(m, a4 + 0x00EAu);                    /* 0x0C208C */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + (uint16_t)d2); /* 0x0C2090 add.w */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d3); /* 0x0C2092 add.w */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0C2094 swap D0 */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x0C2096 swap D1 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + (uint16_t)d2); /* 0x0C2098 add.w */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d3); /* 0x0C209A add.w */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0C209C swap D0 */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x0C209E swap D1 */
    wr32(m, a4 + 0x0816u, d0);                     /* 0x0C20A0 */
    wr32(m, a4 + 0x081Au, d1);                     /* 0x0C20A4 */

    /* second pair: A4+0xEE / A4+0xF2 -> A4+0x81E / A4+0x822 */
    d0 = rd32(m, a4 + 0x00EEu);                    /* 0x0C20A8 */
    d1 = rd32(m, a4 + 0x00F2u);                    /* 0x0C20AC */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + (uint16_t)d2); /* 0x0C20B0 add.w */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d3); /* 0x0C20B2 add.w */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0C20B4 swap D0 */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x0C20B6 swap D1 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + (uint16_t)d2); /* 0x0C20B8 add.w */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d3); /* 0x0C20BA add.w */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0C20BC swap D0 */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x0C20BE swap D1 */
    wr32(m, a4 + 0x081Eu, d0);                     /* 0x0C20C0 */
    wr32(m, a4 + 0x0822u, d1);                     /* 0x0C20C4 */

    wr16(m, a4 + 0x0826u, 0u);                     /* 0x0C20C8 clr.w */
    wr32(m, a4 + 0x005Au, 0u);                     /* 0x0C20CC clr.l */
    wr8(m, a4 + 0x0828u, 0u);                      /* 0x0C20D0 clr.b */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] = sp + 4u;                             /* 0x0C20D4 rts pops the caller's PC */
    return 0;
}
