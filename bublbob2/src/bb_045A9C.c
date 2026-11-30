/* ROM 0x045A9C: demo input step, by the mode word A5+0x4A0 (jump table
 * 0x045AA6): 0 nothing (0x045AF8); 1 (0x045AB2) play back: copy the byte
 * pair [A5+0x20C2]++ of the recording at *(A5+0x494) to A5+0x21DA/0x21DB;
 * 2 (0x045ACC) record: store the input ports 0x4A0007/0x4A0003 at
 * A5+0x4A2 + 2*[A5+0x20C2]++ and to A5+0x21DA/0x21DB.
 * Case exercised by the capture: ROM 0x045AF8 (mode 0); modes 1-2 are
 * translated but not reached by a capture yet (not counted). */
#include "bb_auto.h"

int Bb_045A9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t sel = rd16(m, a5 + 0x04A0u);       /* 0x045A9C move.w $4a0(a5),d0 */
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | sel;
    uint16_t i;
    uint32_t a0;

    switch (sel) {                              /* 0x045AA0 jmp ([$45aa6,pc,d0.w*4]) */
    case 0:                                     /* 0x045AF8 rts */
        break;
    case 1:                                     /* 0x045AB2 */
        i = rd16(m, a5 + 0x20C2u);
        d0 = (d0 & 0xFFFF0000u) | i;
        wr16(m, a5 + 0x20C2u, (uint16_t)(i + 1u)); /* 0x045AB6 addq.w #1 */
        a0 = rd32(m, a5 + 0x0494u);             /* 0x045ABA */
        r->a[0] = a0;
        wr8(m, a5 + 0x21DAu, rd8(m, a0 + (uint32_t)((int32_t)(int16_t)i * 2))); /* 0x045ABE */
        wr8(m, a5 + 0x21DBu, rd8(m, a0 + 1u + (uint32_t)((int32_t)(int16_t)i * 2))); /* 0x045AC4 */
        break;
    case 2:                                     /* 0x045ACC */
        i = rd16(m, a5 + 0x20C2u);
        d0 = (d0 & 0xFFFF0000u) | i;
        wr16(m, a5 + 0x20C2u, (uint16_t)(i + 1u)); /* 0x045AD0 */
        wr8(m, a5 + 0x04A2u + (uint32_t)((int32_t)(int16_t)i * 2), rd8(m, 0x004A0007u)); /* 0x045AD4 */
        wr8(m, a5 + 0x04A3u + (uint32_t)((int32_t)(int16_t)i * 2), rd8(m, 0x004A0003u)); /* 0x045ADE */
        wr8(m, a5 + 0x21DAu, rd8(m, 0x004A0007u)); /* 0x045AE8 */
        wr8(m, a5 + 0x21DBu, rd8(m, 0x004A0003u)); /* 0x045AF0 */
        break;
    default:
        return -1;
    }
    r->d[0] = d0;
    r->a[7] += 4u;                              /* rts */
    return 0;
}
