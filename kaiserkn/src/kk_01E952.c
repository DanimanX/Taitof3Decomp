/* ROM 0x01E952: clamp a signed 16-bit distance to [-0x40,+0x40] and store
 * the corresponding field from A1 into A2+0x1C when the bit-0 flag at A2+0x0C
 * is clear; otherwise store the alternate field. */
#include "kk_auto.h"

int Kk_01E952(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];

    /* 0x01E952  move.w $615e(a5), d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x615Eu);

    /* 0x01E956  addi.w #$a0, d0 */
    d0 = (d0 & 0xFFFF0000u) | ((uint16_t)(d0 + 0x00A0u));

    /* 0x01E95A  sub.w $4(a2), d0 */
    d0 = (d0 & 0xFFFF0000u) | ((uint16_t)(d0 - rd16(m, a2 + 0x0004u)));

    /* 0x01E95E  cmpi.w #$40, d0 */
    if ((int16_t)d0 > 0x40) {
        /* 0x01E962  bgt.b $1e96c */
        /* 0x01E96C  btst.b #$0, $c(a2) */
        if (rd8(m, a2 + 0x000Cu) & 0x01) {
            /* 0x01E972  bne.b $1e984 */
            /* 0x01E984  move.w $a(a1), $1c(a2) */
            wr16(m, a2 + 0x001Cu, rd16(m, a1 + 0x000Au));
        } else {
            /* 0x01E974  move.w $8(a1), $1c(a2) */
            wr16(m, a2 + 0x001Cu, rd16(m, a1 + 0x0008u));
        }
    } else if ((int16_t)d0 < -0x40) {
        /* 0x01E968  blt.b $1e97c */
        /* 0x01E97C  btst.b #$0, $c(a2) */
        if (rd8(m, a2 + 0x000Cu) & 0x01) {
            /* 0x01E982  bne.b $1e974 */
            /* 0x01E974  move.w $8(a1), $1c(a2) */
            wr16(m, a2 + 0x001Cu, rd16(m, a1 + 0x0008u));
        } else {
            /* fall through to 0x01E984 */
            /* 0x01E984  move.w $a(a1), $1c(a2) */
            wr16(m, a2 + 0x001Cu, rd16(m, a1 + 0x000Au));
        }
    } else {
        /* 0x01E96A  rts */
    }

    /* 0x01E97A / 0x01E98A  rts */
    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
