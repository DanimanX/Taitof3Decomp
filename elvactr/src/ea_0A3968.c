/* ROM 0x0A3968: store D1 as a word into a slot table at A1, indexed by the
 * word counter at A5-0x7844 (signed compare against 15 selects the first
 * table at A1+0x80, otherwise the low 4 bits index the table at A1+0x200).
 *
 *   0A3968  move.w  -$7844(a5),D0        ; counter (word, zero-extended)
 *   0A396C  cmpi.w  #$f,D0
 *   0A3970  bgt.w   0A397E               ; signed
 *   0A3974  move.w  D1,$80(A1,D0.w*2)    ; D0.w sign-extended, scaled by 2
 *   0A397A  bra.w   0A3988
 *   0A397E  andi.w  #$f,D0
 *   0A3982  move.w  D1,$200(A1,D0.w*2)
 *   0A3988  rts
 *
 * Only the low word of D0 changes (andi.w does not touch the high word);
 * D1 and A1 are untouched, no callees. */
#include "ea_auto.h"

int Ea_0A3968(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t sp = r->a[7];
    uint16_t w;

    /* 0x0A3968: move.w -$7844(a5),D0 -- only the low word of D0 changes */
    w = rd16(m, a5 - 0x7844u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;

    /* 0x0A396C..0x0A3970: cmpi.w #$f,D0 ; bgt.w -- signed word compare */
    if ((int32_t)(int16_t)w > 0x0F) {
        /* 0x0A397E: andi.w #$f,D0 */
        w = (uint16_t)(w & 0x000Fu);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
        /* 0x0A3982: move.w D1,$200(A1,D0.w*2) */
        wr16(m, a1 + 0x0200u + (uint32_t)((int32_t)(int16_t)w * 2), (uint16_t)r->d[1]);
    } else {
        /* 0x0A3974: move.w D1,$80(A1,D0.w*2) */
        wr16(m, a1 + 0x0080u + (uint32_t)((int32_t)(int16_t)w * 2), (uint16_t)r->d[1]);
        /* 0x0A397A: bra.w 0A3988 */
    }

    /* 0x0A3988: rts */
    r->a[7] = sp + 4u;
    return 0;
}
