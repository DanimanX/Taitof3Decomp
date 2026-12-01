/* ROM 0x0C29AE: two-stage probe on the record at A4 -- D0.w is set from
 * "word at A4+0x6A != 0" and then inverted by the sign of the word at
 * A4+0x36+(D0.w); the result is 0xFFFF or 0x0000 in the low word of D0
 * (D0's high word is left untouched).
 *
 *   0C29AE  tst.w   $6a(A4)          ; Z = (word == 0), V=C=0
 *   0C29B2  sne.b   D0               ; 0xFF if non-zero, else 0x00
 *   0C29B4  ext.w   D0               ; -> 0xFFFF / 0x0000
 *   0C29B6  tst.w   $36(A4,D0.w)     ; index = sign-extended D0.w (-1 or 0)
 *   0C29BA  spl.b   D0               ; 0xFF if N==0 (plus), else 0x00
 *   0C29BC  ext.w   D0
 *   0C29BE  rts
 *
 * No stack use beyond the caller's return address; only D0 changes. */
#include "ea_auto.h"

int Ea_0C29AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint16_t w;
    uint8_t b;
    int16_t idx;

    w = rd16(m, a4 + 0x006Au);                     /* 0x0C29AE tst.w $6a(A4) */
    b = (w != 0u) ? 0xFFu : 0x00u;                 /* 0x0C29B2 sne.b D0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)b;
    idx = (int16_t)(int8_t)b;                      /* 0x0C29B4 ext.w D0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)idx;

    /* 0x0C29B6 tst.w $36(A4,D0.w*2): brief extension word, .w index,
     * scale 2, signed -> base = A4 + 0x36 - 2 or A4 + 0x36. */
    w = rd16(m, a4 + 0x0036u + (uint32_t)(int32_t)idx * 2u);
    b = (w & 0x8000u) ? 0x00u : 0xFFu;             /* 0x0C29BA spl.b D0 (V=0 -> PL = N==0) */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)b;
    idx = (int16_t)(int8_t)b;                      /* 0x0C29BC ext.w D0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)idx;

    r->d[0] = d0;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | (idx ? 0x0008u : 0x0004u));
    r->a[7] += 4u;                                 /* 0x0C29BE rts pops the caller's PC */
    return 0;
}
