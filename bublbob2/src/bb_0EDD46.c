/* ROM 0x0EDD46: latch the JAMMA input ports into A5-0x78CC. Reads port 1
 * (0x4A0001), folds port 0 (0x4A0000) into it (rotated right twice and with
 * 0xFD forced in, so only bit 1 can be cleared) and stores the AND. */
#include "bb_auto.h"

int Bb_0EDD46(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d1, d2;

    d1 = rd8(m, 0x4A0001u);                    /* 0x0EDD46 move.b $4a0001.l,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    d2 = rd8(m, 0x4A0000u);                    /* 0x0EDD4C move.b $4a0000.l,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d2 = (uint8_t)((d2 >> 2) | (d2 << 6));     /* 0x0EDD52 ror.b #$2,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d2 = (uint8_t)(d2 | 0xFDu);                /* 0x0EDD54 ori.b #$fd,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d1 = (uint8_t)(d1 & d2);                   /* 0x0EDD58 and.b d2,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    wr8(m, r->a[5] - 0x78CCu, d1);             /* 0x0EDD5A move.b d1,-$78cc(a5) */
    r->a[7] += 4u;                             /* 0x0EDD5E rts */
    return 0;
}
