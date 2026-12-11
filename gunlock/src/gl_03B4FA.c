/* ROM 0x03B4FA: pick art pointer 0x0C4Fxx from the 16-entry table at 0x3B54C
 * using (A4+0x40 byte + 0x88) >> 2 & 0x3C, store it at A4+0x64 with script
 * 0x3BA8B at A4+0x60, then run the decaying per-frame tail at 0x03B450. */
#include "gl_auto.h"

int Gl_03B4FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr32(m, a4 + 0x60u, 0x0003BA8Bu);             /* 0x03B4FA move.l #$3ba8b,$60(a4) */

    d0 = r->d[0];
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x40u); /* 0x03B502 move.b $40(a4),d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((d0 + 0x80u) & 0xFFu); /* 0x03B506 addi.b #$80,d0 */
    /* 0x03B50A bra.b $3b530 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((d0 + 8u) & 0xFFu);    /* 0x03B530 addq.b #$8,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)((d0 & 0xFFu) >> 2);             /* 0x03B532 lsr.b #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x003Cu);                /* 0x03B534 andi.w #$3c,d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x64u, rd32(m, 0x0003B54Cu + d0)); /* 0x03B538 move.l $3b54c(pc,d0.w),$64(a4) */

    return Gl_03B450(m, r);                       /* 0x03B53E bra.w $3b450 */
}
