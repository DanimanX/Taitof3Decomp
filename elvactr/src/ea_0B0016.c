/* ROM 0x0B0016: install the frame of the "0D" animation/effect object A4:
 * the long handler pointer is picked from the ROM long table at 0x0B0034 with
 * the word at A5-0x60CA as index (word index, scale 4), stored at A4+0x1C; the
 * work area A4+0x34 is hung on A4+0x20 and the word A4+0x44 is cleared.
 *
 *   0B0016  move.w -$60ca(a5),d0
 *   0B001A  move.l $b0034(pc,d0.w*4),d0     ; PC = extension word 0x0B001C
 *   0B001E  nop ; 0B0020 nop
 *   0B0022  move.l d0,$1c(a4)
 *   0B0026  lea.l $34(a4),a0
 *   0B002A  move.l a0,$20(a4)
 *   0B002E  clr.w $44(a4)
 *   0B0032  rts */
#include "ea_auto.h"

int Ea_0B0016(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t d0;

    idx = rd16(m, a5 - 0x60CAu);                 /* 0x0B0016 move.w -$60ca(a5),d0 */
    d0 = rd32(m, 0x000B0034u + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0B001A */
    r->d[0] = d0;

    wr32(m, a4 + 0x001Cu, d0);                   /* 0x0B0022 move.l d0,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                      /* 0x0B0026 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);              /* 0x0B002A move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                   /* 0x0B002E clr.w $44(a4) */

    r->a[7] += 4u;                               /* 0x0B0032 rts */
    return 0;
}
