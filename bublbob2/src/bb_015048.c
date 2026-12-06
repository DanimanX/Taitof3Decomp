/* ROM 0x015048 (including continuation at 0x015064..0x0150E2): vertical screen
 * wrap-around for one object (A6, slot base in D4). Unless bit 6 of +3 is set,
 * clears bit 5 of +3 and compares Y (+0xA) against previous Y (+0x1E). Moving
 * above Y = -16 (0xFFF00000) wraps by +256 px (+0x01000000); moving at/below
 * Y = +240 (0x00F00000) wraps by -256 px (-0x01000000); sets bit 5 of +3 and
 * for players (D4 = 0x404948 or 0x4049C8) increments A5+0x6A77 via 0x005FC6.
 * Fixed: D0 carries the object's Y (0x01505A) when 0x005FC6 saves it. */
#include "bb_auto.h"

int Bb_015048(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], d4 = r->d[4];
    uint32_t d0, py;

    push_long(m, r, r->d[0]);                   /* 0x015048 move.l d0,-(a7) */
    if (rd8(m, a6 + 3u) & 0x40u)                /* 0x01504A btst.b #6,$3(a6) ; bne */
        goto out;
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x20u)); /* 0x015054 bclr.b #5,$3(a6) */
    d0 = rd32(m, a6 + 0x0Au);                   /* 0x01505A move.l $a(a6),d0 */
    r->d[0] = d0;                               /* D0 holds Y for the 0x005FC6 call */
    py = rd32(m, a6 + 0x1Eu);                   /* 0x01505E cmp.l $1e(a6),d0 */
    if (d0 == py)                               /* 0x015062 beq */
        goto out;
    if (((d0 - py) & 0x80000000u) != 0u) {      /* 0x015064 bpl $150a4 */
        if (((d0 - 0xFFF00000u) & 0x80000000u) != 0u) { /* 0x015066-0x01506C */
            wr32(m, a6 + 0x0Au, d0 + 0x01000000u); /* 0x01506E */
            wr32(m, a6 + 0x1Eu, py + 0x01000000u); /* 0x015076 */
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x20u)); /* 0x01507E */
            if (d4 == 0x00404948u || d4 == 0x004049C8u) { /* 0x015084-0x015092 */
                push_long(m, r, a5 + 0x6A77u);  /* 0x015094 */
                push_long(m, r, 0x0001509Eu);   /* 0x015098 jsr $5fc6.l */
                Bb_005FC6(m, r);
                r->a[7] += 4u;                  /* 0x01509E */
                goto out;                       /* 0x0150A2 */
            }
        }
    }
    if (((d0 - 0x00F00000u) & 0x80000000u) == 0u) { /* 0x0150A4-0x0150AA */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - 0x01000000u); /* 0x0150AC */
        wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x1Eu) - 0x01000000u); /* 0x0150B4 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x20u)); /* 0x0150BC */
        if (d4 == 0x00404948u || d4 == 0x004049C8u) { /* 0x0150C2-0x0150D0 */
            push_long(m, r, a5 + 0x6A77u);      /* 0x0150D2 */
            push_long(m, r, 0x000150DCu);       /* 0x0150D6 jsr $5fc6.l */
            Bb_005FC6(m, r);
            r->a[7] += 4u;                      /* 0x0150DC */
        }
    }
out:
    r->d[0] = rd32(m, r->a[7]);                 /* 0x0150E0 move.l (a7)+,d0 */
    r->a[7] += 8u;                              /* +4 pop d0, +4 rts */
    return 0;
}
