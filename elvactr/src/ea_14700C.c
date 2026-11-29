/* ROM 0x14700C: clamp the word counter at A4+0x14 to 0x80 and store the
 * matching entry of the 0x81-word ramp table at 0x14702C (0,2,4,...,0x80)
 * into A4+0x18. D0.w becomes the clamped counter.
 *
 *   14700C  cmpi.w #$80,$14(a4) ; bls.w $14701C
 *   147016  move.w #$80,$14(a4)
 *   14701C  move.w $14(a4),d0
 *   147020  move.w $14702C(pc,d0.w*2),$18(a4)
 *   14702A  rts
 *
 * The counter is unsigned-compared, the table index is D0.W sign-extended. */
#include "ea_auto.h"

int Ea_14700C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t idx;
    uint32_t tbl;

    if ((uint16_t)rd16(m, a4 + 0x14u) > 0x80u)             /* 0x14700C cmpi/bls */
        wr16(m, a4 + 0x14u, 0x0080u);                      /* 0x147016 */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x14u));      /* 0x14701C */

    idx = (int16_t)(uint16_t)r->d[0];                      /* D0.W, sign-extended */
    tbl = 0x14702Cu + (uint32_t)(idx * 2);                 /* 0x147020: base = ext word 0x147022 + 0xA */
    wr16(m, a4 + 0x18u, rd16(m, tbl));                     /* 0x147020 */

    r->a[7] += 4u;                                         /* 0x14702A rts */
    return 0;
}
