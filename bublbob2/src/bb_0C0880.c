/* ROM 0x0C0880: the data table Ghidra takes for the entry of the "bubble
 * burst" init 0x0C08E0 (word/count pairs ending 0x0000/0xFFFF). Executed as
 * code it ANDs masks into eight address registers' memory (post-incrementing
 * A0-A6 two bytes each, except A4 which nets zero), setting A5 to A5+2, and
 * leaves D0 = 0xFF; then it falls through into 0x0C08E0, which does the real
 * work (palette 7, animation fields, 0x0C95AA, hand-off to 0x01BE54). The
 * capture is an abort capture on the rts at 0x0C09C0: the first instruction
 * ANDs the return address with 8, so the rts itself cannot be followed. */
/* Fixed: 0x0C08B0 andi.w #$10,-(a4) must predecrement the live A4 (entry+2); A4 nets zero. */
/* Fixed: 0x0C08E0's missing movem.l d0,-(a7) store is now written before the fall-through. */
#include "bb_auto.h"

int Bb_0C0880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, r->a[7], (uint16_t)(rd16(m, r->a[7]) & 0x0008u));  /* 0x0C0880 andi.w #$8,(a7) */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0x0008u));  /* 0x0C0884 andi.w #$8,(a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[1], (uint16_t)(rd16(m, r->a[1]) & 0x0008u));  /* 0x0C0888 */
    r->a[1] += 2u;
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0x0008u));  /* 0x0C088C */
    r->a[0] += 2u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;            /* 0x0C0890 ori.b #$ff,d0 */
    wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) & 0x0014u));  /* 0x0C0894 */
    r->a[3] += 2u;
    wr16(m, r->a[2], (uint16_t)(rd16(m, r->a[2]) & 0x0014u));  /* 0x0C0898 */
    r->a[2] += 2u;
    wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) & 0x000Eu));  /* 0x0C089C */
    r->a[3] += 2u;
    wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) & 0x0007u));  /* 0x0C08A0 */
    r->a[4] += 2u;
    wr16(m, r->a[5], (uint16_t)(rd16(m, r->a[5]) & 0x0014u));  /* 0x0C08A4 */
    r->a[5] += 2u;
    wr16(m, r->a[6], (uint16_t)(rd16(m, r->a[6]) & 0x0014u));  /* 0x0C08A8 */
    r->a[6] += 2u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;            /* 0x0C08AC */
    /* 0x0C08B0 andi.w #$10,-(a4): the predecrement cancels 0x0C08A0's
     * (a4)+, so A4 nets zero over this table run */
    a4 = r->a[4] - 2u;
    r->a[4] = a4;
    wr16(m, a4, (uint16_t)(rd16(m, a4) & 0x0010u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;            /* 0x0C08B4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] & 0x0006u); /* 0x0C08B8 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(r->d[3] & 0x0006u); /* 0x0C08BC */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] & 0x0006u); /* 0x0C08C0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(r->d[5] & 0x0006u); /* 0x0C08C4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;            /* 0x0C08C8 */
    wr16(m, r->a[3], (uint16_t)(rd16(m, r->a[3]) & 0x000Au));  /* 0x0C08CC */
    wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) & 0x000Au));  /* 0x0C08D0 */
    wr16(m, r->a[5], (uint16_t)(rd16(m, r->a[5]) & 0x000Au));  /* 0x0C08D4 */
    wr16(m, r->a[6], (uint16_t)(rd16(m, r->a[6]) & 0x000Au));  /* 0x0C08D8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x000000FFu;            /* 0x0C08DC ori.b #$ff,d0 */

    /* 0x0C08E0: the real init; the captured pair stops on its rts, so undo
     * the 4 bytes the rts pops. */
    /* Fixed: 0x0C08E0 movem.l d0,-(a7) store is missing from its translation */
    wr32(m, r->a[7] - 4u, r->d[0]);
    if (Bb_0C08E0(m, r) < 0)
        return -1;
    r->a[7] -= 4u;
    return 0;
}
