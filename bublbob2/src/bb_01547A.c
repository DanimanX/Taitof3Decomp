/* ROM 0x01547A: ceiling collision check (type 5, direction D5 = 5) for object A6
 * with hitbox A4 against map A5-0xB22 (same logic as 0x0153DE). Computes top
 * rows (A6+0xA / A6+0x1E + y0) >> 3; when both lie in [2, 0x1B] and differ, scans
 * new row across hitbox X columns [2..0x25]. On any solid tile (0), snaps A6+0xA
 * below that row (preserving D7 entry high word) and sets bit 0 of +2 and +1.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting).
 */

#include "bb_auto.h"

#define MI(a, b) (((uint16_t)((uint16_t)(a) - (uint16_t)(b))) & 0x8000u)
#define ASR3(x) ((uint16_t)((int16_t)(uint16_t)(x) >> 3))
#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

static int s_01547A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t y0 = rd16(m, a4 + 4u);
    uint16_t x = rd16(m, a6 + 6u);
    uint16_t d7 = rd16(m, a6 + 0x0Au);
    uint16_t py = rd16(m, a6 + 0x1Eu);
    uint16_t d6, d4, d5;
    uint32_t a0;

    if (d7 == py)                               /* 0x015482-0x015488 */
        d7 = (uint16_t)(d7 - 1u);
    d7 = ASR3((uint16_t)(d7 + y0));             /* 0x01548A-0x01548E */
    if (MI(d7, 2u) || !MI(d7, 0x1Cu))           /* 0x015490-0x01549A */
        goto out;
    d6 = ASR3((uint16_t)(py + y0));             /* 0x01549C-0x0154A4 */
    if (MI(d6, 2u) || !MI(d6, 0x1Cu) || d6 == d7) /* 0x0154A6-0x0154B4 */
        goto out;
    d4 = (uint16_t)((uint16_t)(rd16(m, a4) + x) >> 3); /* 0x0154B6-0x0154BC */
    if (MI(d4, 2u))                             /* 0x0154BE-0x0154C4 */
        d4 = 2u;
    d5 = (uint16_t)((uint16_t)(rd16(m, a4 + 2u) + x) >> 3); /* 0x0154C8-0x0154D0 */
    if (!MI(d5, 0x26u))                         /* 0x0154D2-0x0154D8 */
        d5 = 0x25u;
    d6 = (uint16_t)((uint32_t)d7 * 0x24u + d4); /* 0x0154DC-0x0154E4 */
    d5 = (uint16_t)(d5 - d4);                   /* 0x0154DE */
    a0 = a5 - 0x0B22u + SX(d6);                 /* 0x0154E6 lea $f4de(a5,d6.w),a0 */
    for (;;) {
        if (rd8(m, a0++) == 0u) {               /* 0x0154EC-0x0154EE */
            d7 = (uint16_t)((uint16_t)(d7 << 3) + 8u - y0); /* 0x0154F6-0x0154FA */
            wr32(m, a6 + 0x0Au, ((uint32_t)d7 << 16) | (r->d[7] >> 16)); /* 0x0154FE-0x015500 */
            wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x01u)); /* 0x015504 */
            wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x01u)); /* 0x01550A */
            break;
        }
        if (d5-- == 0u)                         /* 0x0154F0 */
            break;
    }
out:
    r->a[7] += 4u;                              /* 0x015510-0x015514 */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d4-d7/a0-a1 at entry (movem.l d4-d7/a0-a1,-(a7))
 * and pops it before the rts; the body is s_01547A (unchanged translation). */
int Bb_01547A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x18u;                    /* movem.l d4-d7/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[4]);
    wr32(m, r->a[7] + 0x04u, r->d[5]);
    wr32(m, r->a[7] + 0x08u, r->d[6]);
    wr32(m, r->a[7] + 0x0Cu, r->d[7]);
    wr32(m, r->a[7] + 0x10u, r->a[0]);
    wr32(m, r->a[7] + 0x14u, r->a[1]);
    rc = s_01547A(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
