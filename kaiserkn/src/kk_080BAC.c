/* ROM 0x080BAC: look up sprite-entry pointer for 0x00047DDA in stage table indexed by A5+0x45AC and scale field +6 relative to 0xA0 by reciprocal of word (A0). */
#include "kk_auto.h"

int Kk_080BAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x45ACu);                          /* 0x080BAC move.w $45ac(a5),d0 */
    uint32_t a0 = 0x00080BE4u + (uint32_t)((int32_t)(int16_t)d0w * 2); /* 0x080BB0 lea.l $80be4(pc,d0.w*2),a0 ; 0x080BB4 nop ; 0x080BB6 nop */
    uint32_t d0l;
    uint16_t div;

    a0 = (uint32_t)((int32_t)a0 + (int16_t)rd16(m, a0));           /* 0x080BB8 adda.w (a0),a0 */
    for (;;) {
        uint32_t tag = rd32(m, a0);                                /* 0x080BBA cmpi.l #$47dda,(a0) */
        a0 += 8u;                                                  /* 0x080BC0 lea.l $8(a0),a0 */
        if (tag == 0x00047DDAu) {                                  /* 0x080BC4 bne.b $80bba */
            break;
        }
    }
    a0 = rd32(m, a0 - 4u);                                         /* 0x080BC6 movea.l -$4(a0),a0 */
    r->a[0] = a0;

    d0w = rd16(m, a0 + 6u);                                        /* 0x080BCA move.w $6(a0),d0 */
    d0w = (uint16_t)(d0w << 4);                                    /* 0x080BCE lsl.w #$4,d0 */
    d0w = (uint16_t)(d0w - 0x00A0u);                               /* 0x080BD0 subi.w #$a0,d0 */
    d0l = (uint32_t)d0w << 16;                                     /* 0x080BD4..0x080BD6 swap d0 ; clr.w d0 */

    div = rd16(m, a0);                                             /* 0x080BD8 divu.w (a0),d0 */
    if (div != 0u) {
        uint32_t q = d0l / div;
        if (q <= 0xFFFFu) {
            uint32_t rem = d0l % div;
            d0l = (rem << 16) | (q & 0xFFFFu);
        }
    }

    d0w = (uint16_t)((d0l & 0xFFFFu) + 8u);                        /* 0x080BDA addq.w #$8,d0 */
    d0w >>= 4;                                                     /* 0x080BDC lsr.w #$4,d0 */
    d0w = (uint16_t)(d0w + 0x00A0u);                               /* 0x080BDE addi.w #$a0,d0 */
    r->d[0] = (d0l & 0xFFFF0000u) | d0w;

    r->a[7] += 4u;                                                 /* 0x080BE2 rts */
    return 0;
}
