/* ROM 0x03B4A8: pick art pointer 0x0C4Fxx from the 16-entry table at 0x3B54C
 * using (A4+0x40 byte + 0x88) >> 2 & 0x3C, store it at A4+0x64 with script
 * 0x3BA8B at A4+0x60, then run the per-frame tail at 0x03B418. */
#include "gl_auto.h"

int Gl_03B4A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr32(m, a4 + 0x60u, 0x0003BA8Bu);             /* 0x03B4A8 move.l #$3ba8b,$60(a4) */

    d0 = r->d[0];
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x40u); /* 0x03B4B0 move.b $40(a4),d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((d0 + 0x80u) & 0xFFu); /* 0x03B4B4 addi.b #$80,d0 */
    /* 0x03B4B8 bra.b $3b4de */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((d0 + 8u) & 0xFFu);    /* 0x03B4DE addq.b #$8,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)((d0 & 0xFFu) >> 2);             /* 0x03B4E0 lsr.b #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x003Cu);                /* 0x03B4E2 andi.w #$3c,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, rd32(m, 0x0003B54Cu + d0)); /* 0x03B4E6 move.l $3b54c(pc,d0.w),$64(a4) */

    /* 0x03B4EC bra.w $3b410 */
    wr32(m, a4 + 4u, 0x0003B418u);                /* 0x03B410 move.l #$3b418,$4(a4) */
    return Gl_03B418(m, r);                       /* fall through to 0x03B418 */
}
