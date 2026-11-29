/* ROM 0x0C008E: script condition "rising and airborne". It returns D0.w = FFFF
 * when the object's signed A4+0x32 word is negative (moving up) and its
 * A4+0x3A word is zero (not in contact), else 0:
 *
 *   0C008E  tst.w $32(a4)        ; velocity word
 *   0C0092  bpl.b $c009e         ; >= 0 -> the zero result
 *   0C0094  tst.w $3a(a4)        ; contact / ground flag
 *   0C0098  seq.b d0             ; FF when the flag is zero
 *   0C009A  ext.w d0
 *   0C009C  rts
 *   0C009E  moveq #$0,d0
 *   0C00A0  rts
 *
 * Siblings in the same script-condition block: 0x0C2918 ($32 == 0),
 * 0x0C2922 ($32 >= 0), 0x0C292C ($32 < 0), 0x0C2A2A ($3a == 0). The high
 * half of D0 is left alone (seq.b/ext.w only touch the low byte/word). */
#include "ea_auto.h"

int Ea_0C008E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t v;

    v = rd16(m, a4 + 0x0032u);                        /* 0C008E tst.w $32(a4) */
    if ((int16_t)v < 0) {                             /* 0C0092 bpl.b */
        v = rd16(m, a4 + 0x003Au);                    /* 0C0094 tst.w $3a(a4) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u)
                  | (uint32_t)(v == 0u ? 0xFFu : 0x00u); /* 0C0098 seq.b d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                  | (uint32_t)(uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]; /* 0C009A ext.w d0 */
    } else {
        r->d[0] = 0u;                                 /* 0C009E moveq #0,d0 */
    }
    r->a[7] += 4u;                                    /* rts pops the caller's PC */
    return 0;
}
