/* ROM 0x01F112: step of a tile script: D6 = (frames left - 1).w | tile.w (the tile is in the low word between calls); when the frames are over take
 * the next long at A6+, a negative one moves A6 by its low word * 4 - 4. The caller tests Z: D6 == 0 is the end of the script. */
#include "kk_auto.h"

int Kk_01F112(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x01F112 swap d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x01F114..0x01F116 subq.w #$1, d6 ; bne.b $1f122 */
    if ((uint16_t)r->d[6] != 0u) goto L_01F122;
L_01F118:
    r->d[6] = rd32(m, r->a[6]);                                        /* 0x01F118..0x01F11A move.l (a6)+, d6 ; bpl.b $1f124 */
    r->a[6] += 4u;
    if ((int32_t)r->d[6] >= 0) goto L_01F124;
    r->a[6] = r->a[6] + 0xFFFFFFFCu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u; /* 0x01F11C lea.l -$4(a6, d6.w), a6 */
    goto L_01F118;                                                     /* 0x01F120 bra.b $1f118 */
L_01F122:
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x01F122 swap d6 */
L_01F124:
    r->a[7] += 4u;                                                     /* 0x01F124 rts  */
    return 0;
}
