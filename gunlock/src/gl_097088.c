/* ROM 0x097088: player/enemy "shot budget" tick at A4: if the high byte of the
 * word at $76(A4) is < 0x3F keep the current burst (state $C8 = 2, charge the
 * counter at $D4 by the long at $D0, advance $D0 by 0x75 and add the counter's
 * high byte to $76); otherwise end the burst (state $C8 = 3, clear $D0, reload
 * $D4 with 0x20000 and $76 with 0x3F00).  Finally store the high byte of $76
 * into the word at $A4(A4) and return. */
#include "gl_auto.h"

int Gl_097088(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;

    /* 0x097088 move.w $76(a4),d0 */
    d0 = rd16(m, a4 + 0x0076u);
    /* 0x09708C lsr.w #$8,d0  (word shift: result zero-extended to 32 bits) */
    d0 = (uint32_t)(uint16_t)(d0 >> 8);
    /* 0x09708E cmpi.w #$3f,d0 ; 0x097092 bge.b $970b6 (signed) */
    if ((int16_t)(uint16_t)d0 >= 0x003F) {
        /* 0x0970B6 move.w #$3,$c8(a4) */
        wr16(m, a4 + 0x00C8u, 0x0003u);
        /* 0x0970BC clr.l $d0(a4) */
        wr32(m, a4 + 0x00D0u, 0u);
        /* 0x0970C0 move.l #$20000,$d4(a4) */
        wr32(m, a4 + 0x00D4u, 0x00020000u);
        /* 0x0970C8 move.w #$3f00,$76(a4) */
        wr16(m, a4 + 0x0076u, 0x3F00u);
    } else {
        /* 0x097094 move.w #$2,$c8(a4) */
        wr16(m, a4 + 0x00C8u, 0x0002u);
        /* 0x09709A move.l $d0(a4),d0 */
        d0 = rd32(m, a4 + 0x00D0u);
        /* 0x09709E sub.l d0,$d4(a4) */
        wr32(m, a4 + 0x00D4u, rd32(m, a4 + 0x00D4u) - d0);
        /* 0x0970A2 move.l $d4(a4),d0 */
        d0 = rd32(m, a4 + 0x00D4u);
        /* 0x0970A6 asr.l #$8,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);
        /* 0x0970A8 add.w d0,$76(a4) */
        w = (uint16_t)(rd16(m, a4 + 0x0076u) + (uint16_t)d0);
        wr16(m, a4 + 0x0076u, w);
        /* 0x0970AC addi.l #$75,$d0(a4) */
        wr32(m, a4 + 0x00D0u, rd32(m, a4 + 0x00D0u) + 0x75u);
        /* 0x0970B4 bra.b $970ce */
    }

    /* 0x0970CE move.w $76(a4),d0 */
    d0 = rd16(m, a4 + 0x0076u);
    /* 0x0970D2 lsr.w #$8,d0 */
    d0 = (uint32_t)(uint16_t)(d0 >> 8);
    /* 0x0970D4 move.w d0,$a4(a4) */
    wr16(m, a4 + 0x00A4u, (uint16_t)d0);
    /* 0x0970D8 rts */
    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
