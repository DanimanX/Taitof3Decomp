/* ROM 0x0F44B6: send sound command number SP+4 unconditionally (no mute or
 * range check, unlike 0x0F42E6): command table *(A5-0x7348), type handler
 * by the offset table 0x0F44EE (0/1 0x0F44F8, 2 0x0F4530, 3/4 none) with
 * A1 = sound DPRAM 0xC00000, D1 = write index (word 0xC00480 / 2, stored
 * back doubled). d0-d2/a0-a3 are saved and restored. */
#include "bb_auto.h"

int Bb_0F44B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[7] = { r->d[0], r->d[1], r->d[2], r->a[0], r->a[1], r->a[2], r->a[3] };
    uint32_t entry_sp = r->a[7], sp, a0, a1 = 0x00C00000u;
    uint16_t n, d1;
    uint8_t type;
    int i;

    r->a[7] -= 28u;                             /* 0x0F44B6 movem.l d0-d2/a0-a3,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 7; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    n = rd16(m, sp + 0x20u);                    /* 0x0F44BA */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0F44BE-0x0F44C8 */
    a0 = rd32(m, r->a[5] - 0x7348u);            /* 0x0F44CA */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)n * 4)); /* 0x0F44CE */
    type = rd8(m, a0);                          /* 0x0F44D2 moveq ; move.b (a0)+,d0 */
    r->a[0] = a0 + 1u;
    r->a[1] = a1;
    r->d[1] = (sv[1] & 0xFFFF0000u) | d1;
    r->d[0] = rd16(m, 0x000F44EEu + (uint32_t)type * 2u); /* 0x0F44D6 */
    r->a[7] -= 4u;                              /* 0x0F44DE jsr $f44ee(pc,d0.w) */
    wr32(m, r->a[7], 0x000F44E2u);
    switch (type) {
    case 0: case 1: Bb_0F44F8(m, r); break;
    case 2: Bb_0F4530(m, r); break;
    case 3: case 4: r->a[7] += 4u; break;       /* 0x0F456C rts */
    default: return -1;
    }
    d1 = (uint16_t)r->d[1];
    wr16(m, a1 + 0x480u, (uint16_t)(d1 + d1));  /* 0x0F44E2 add.w d1,d1 ; 0x0F44E4 */
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2];
    r->a[0] = sv[3]; r->a[1] = sv[4]; r->a[2] = sv[5]; r->a[3] = sv[6];
    r->a[7] = entry_sp + 4u;                    /* 0x0F44E8 movem.l (a7)+ ; 0x0F44EC rts */
    return 0;
}
