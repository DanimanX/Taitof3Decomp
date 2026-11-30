/* ROM 0x0C10DE: falling bonus item step (object A6): marks it active (bit 7
 * of +1, hit box 0x1919); once it has landed (bit 1 of +2) it turns into a
 * sparkle worth +0x76 (when 0xAA) or +0x5C at its position (0x0AFC24) and
 * is freed, otherwise it falls by +0x64. d0-d1/a6 are saved and restored. */
#include "bb_auto.h"

int Bb_0C10DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sv0 = r->d[0], sv1 = r->d[1], sp = r->a[7];
    uint32_t d0;

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, a6); /* 0x0C10DE movem.l d0-d1/a6,-(a7) */
    r->a[7] = sp - 12u;
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0C10E2 */
    wr16(m, a6 + 0x18u, 0x1919u);              /* 0x0C10E8 */
    if (rd8(m, a6 + 2u) & 0x02u) {             /* 0x0C10EE */
        d0 = rd16(m, a6 + 0x76u);              /* 0x0C10F6-0x0C10F8 */
        if (d0 != 0xAAu)                       /* 0x0C10FC */
            d0 = rd16(m, a6 + 0x5Cu);          /* 0x0C1102-0x0C1104 */
        r->d[0] = d0;
        r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)d0); /* 0x0C1108 */
        r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 6u)); /* 0x0C110A */
        r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 0x0Au)); /* 0x0C110E */
        push_long(m, r, 0x000C1118u);          /* 0x0C1112 jsr 0x0AFC24 */
        Bb_0AFC24(m, r);
        r->a[7] += 6u;                         /* 0x0C1118 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x80u)); /* 0x0C111C */
    } else {
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + rd32(m, a6 + 0x64u)); /* 0x0C1122-0x0C1126 */
    }
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = a6; /* 0x0C112A movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x0C112E rts */
    return 0;
}
