/* ROM 0x16CF28: reset an object's animation/state fields, then seed A4+0x68
 * with 0x37000 plus the low 15 bits of two Rng_Next (0x001338) draws.
 *
 *   16CF28  jsr 0x001338            ; Rng_Next (mixes A5-0x785E)
 *   16CF2C  D0 = (A5-0x785E).w      ; sign picks the SMI byte
 *   16CF30  smi.b (A4+0x5D)         ; 0xFF when that word is negative, else 0
 *   16CF34  (A4+0x56).w = 1 ; (A4+0x60).w = 1 ; (A4+0x90).l = 0
 *   16CF48  jsr 0x001338
 *   16CF4C  D0 = (A5-0x785E).w & 0x7FFF
 *   16CF56  (A4+0x4E).w = 0 ; (A4+0x68).l = 0x37000 ; (A4+0x68).l += D0 */
#include "ea_auto.h"

int Ea_16CF28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t seed;
    uint32_t d0;

    push_long(m, r, 0x0016CF2Cu);                    /* 0x16CF28 jsr $1338.w */
    Ea_001338(m, r);

    d0 = rd16(m, a5 - 0x785Eu);                      /* 0x16CF2C move.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a4 + 0x005Du, (uint16_t)(d0 & 0x8000u) ? 0xFFu : 0x00u); /* 0x16CF30 smi.b */
    wr16(m, a4 + 0x0056u, 0x0001u);                  /* 0x16CF34 */
    wr16(m, a4 + 0x0060u, 0x0001u);                  /* 0x16CF3A */
    wr32(m, a4 + 0x0090u, 0u);                       /* 0x16CF40 */

    push_long(m, r, 0x0016CF4Cu);                    /* 0x16CF48 jsr $1338.w */
    Ea_001338(m, r);

    seed = rd16(m, a5 - 0x785Eu);                    /* 0x16CF4C moveq #0 + 0x16CF4E */
    d0 = (uint32_t)(seed & 0x7FFFu);                 /* 0x16CF52 andi.w #$7fff */
    r->d[0] = d0;                                    /* moveq cleared the high half too */

    wr16(m, a4 + 0x004Eu, 0u);                       /* 0x16CF56 */
    wr32(m, a4 + 0x0068u, 0x00037000u);              /* 0x16CF5C */
    wr32(m, a4 + 0x0068u, rd32(m, a4 + 0x0068u) + d0); /* 0x16CF64 add.l d0 */

    r->a[7] += 4u;                                   /* 0x16CF68 rts */
    return 0;
}
