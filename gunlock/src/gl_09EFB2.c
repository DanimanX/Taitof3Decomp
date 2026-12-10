/* ROM 0x09EFB2: object "step/wait" helper: stores 0xD8 into the frame's word at
 * $46(A4), picks one of four handler pointers from the table at 0x09EFA2 using
 * (byte $43(A4) & 3), saves it at $60(A4) plus the continuation 0x09EFCE at $4(A4),
 * reloads D0-D2 from $8/$C/$10(A4), adds the long at 0x4056B4 to D1 (writing it back
 * to $C(A4)), sets A0 = handler and D3 = the $46(A4) word, then calls 0x029E20.
 * After the call, if the signed low word of D1 is <= -240 ($FF20) the frame's first
 * word is cleared (the step is finished); otherwise the frame is left as-is. */
#include "gl_auto.h"

int Gl_09EFB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t idx;
    int32_t  d1w;

    wr16(m, a4 + 0x46u, 0x00D8u);                       /* 09EFB2 move.w #$d8,$46(a4) */

    r->d[0] = (uint32_t)rd8(m, a4 + 0x43u);             /* 09EFB8 move.b $43(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 3u); /* 09EFBC andi.w #$3,d0 */
    idx = r->d[0] & 3u;

    /* 09EFC0 move.l $9efa2(pc,d0.w),$60(a4)
     * PC base = extension word (0x09EFC4) + disp(-0x22) = 0x09EFA2, index *4 */
    wr32(m, a4 + 0x60u, rd32(m, 0x09EFA2u + 4u * idx));

    wr32(m, a4 + 0x04u, 0x0009EFCEu);                   /* 09EFC6 move.l #$9efce,$4(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 09EFCE movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);

    r->d[1] += rd32(m, a5 - 0x294Cu);                   /* 09EFD4 add.l -$294c(a5),d1 */
    wr32(m, a4 + 0x0Cu, r->d[1]);                       /* 09EFD8 move.l d1,$c(a4) */

    r->a[0] = rd32(m, a4 + 0x60u);                      /* 09EFDC movea.l $60(a4),a0 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x46u); /* 09EFE0 move.w $46(a4),d3 */

    push_long(m, r, 0x0009EFEAu);                       /* 09EFE4 jsr $29e20.l */
    Gl_029E20(m, r);

    d1w = (int32_t)(int16_t)(r->d[1] & 0xFFFFu);        /* 09EFEA cmpi.w #$ff20,d1 */
    if (d1w <= (int32_t)(int16_t)0xFF20u) {             /* 09EFEE ble.b $9eff2 */
        wr16(m, r->a[4], 0u);                           /* 09EFF2 clr.w (a4) */
    }

    r->a[7] = sp + 4u;                                  /* 09EFF0/09EFF4 rts */
    return 0;
}
