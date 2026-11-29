/* ROM 0x0C2A16: signed-word predicate on A4+0x38 -- D0.w becomes 0xFFFF when
 * the word is >= 0 (Scc PL), 0 when its bit 15 is set:
 *
 *   0C2A16  tst.w $38(A4)   ; N = bit 15 of the word (V=C=0, Z = word == 0)
 *   0C2A1A  spl.b D0        ; low BYTE of D0 = 0xFF if N==0 else 0x00
 *   0C2A1C  ext.w D0        ; low WORD of D0 = sign extension of that byte
 *   0C2A1E  rts
 *
 * spl.b touches only the low byte; ext.w rewrites only the low word, so the
 * high word of D0 survives. Nothing is written to memory and A4 is only read.
 * Real callers jmp here from the player state predicates at 0x0BFF2A,
 * 0x0BFFC0, 0x0C0004, 0x0C0028, 0x0C004C (also jsr 0x0C2A16 from 0x0C2734)
 * and use D0 as a boolean, so both the 0xFFFF and the 0 paths matter. */
#include "ea_auto.h"

int Ea_0C2A16(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, r->a[4] + 0x38u);              /* 0x0C2A16 tst.w $38(A4) */
    uint8_t  b = (v & 0x8000u) ? 0x00u : 0xFFu;         /* 0x0C2A1A spl.b D0 */
    uint16_t w = (uint16_t)(int16_t)(int8_t)b;          /* sign-extended byte */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;              /* 0x0C2A1C ext.w D0 */
    r->a[7] = r->a[7] + 4u;                             /* 0x0C2A1E rts */
    return 0;
}
