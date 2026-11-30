/* ROM 0x00D522: by the mode byte at A5+0x185 + D7*2 (jump table 0x00D530):
 * mode 0 (0x00D538) clears bit 2 of the first byte of 8 consecutive
 * 0x40-byte object records from A6 (A6 ends 0x200 further), mode 1
 * (0x00D578) does nothing.
 * Case exercised bit-exact by the capture: ROM 0x00D538. */
#include "bb_auto.h"

int Bb_00D522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd8(m, r->a[5] + 0x185u + (uint32_t)((int32_t)(int16_t)r->d[7] * 2)); /* 0x00D522 moveq ; 0x00D524 */
    int i;

    r->d[0] = d0;
    switch (d0) {                               /* 0x00D52A jmp ([$d530,pc,d0.w*4]) */
    case 0:                                     /* 0x00D538 */
        for (i = 0; i < 8; i++) {
            wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x04u)); /* bclr.b #2,(a6) */
            a6 += 0x40u;                        /* adda.w #$40,a6 */
        }
        r->a[6] = a6;
        break;
    case 1:                                     /* 0x00D578 rts */
        break;
    default:
        return -1;                              /* past the 2-entry table */
    }
    r->a[7] += 4u;                              /* 0x00D578 rts */
    return 0;
}
