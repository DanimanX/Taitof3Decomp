/* ROM 0x0A4810: sprite animation step of record A2 with script *(A2+0x14):
 * type 0: entries (wait byte +2, tile word +4 (-1 = loop to the first tile,
 * word +2 of the header), flag byte +7: 1 sets bit 1 of the record); the
 * frame counter A2+0x1A waits for the entry's time, A2+0x18 indexes the
 * entry. Type 1 also adds a y offset from the table chosen by the header
 * word (0x0A48A8) at A2+0x1E to A2+0xA, then runs as type 0 from +2. */
#include "bb_auto.h"

int Bb_0A4810(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = rd32(m, a2 + 0x14u), i;
    uint16_t d0, w;

    r->a[3] = a3;                              /* 0x0A4810 */
    w = rd16(m, a3);
    if (w == 1u) {                             /* 0x0A481A */
        uint32_t a0 = 0x000A48A8u;             /* 0x0A4884 lea */

        a3 += 2u;                              /* 0x0A488A */
        r->a[3] = a3;
        d0 = rd16(m, a3);                      /* 0x0A488E */
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0); /* 0x0A4890-0x0A4892 */
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x1Eu); /* 0x0A4894 */
        d0 = rd16(m, a0);                      /* 0x0A4898 */
        wr16(m, a2 + 0x0Au, (uint16_t)(rd16(m, a2 + 0x0Au) + d0)); /* 0x0A489A */
        wr16(m, a2 + 0x1Eu, (uint16_t)(rd16(m, a2 + 0x1Eu) + 2u)); /* 0x0A489E */
        r->a[0] = a0;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    } else if (w != 0u) {
        goto out;                              /* 0x0A4820 rts */
    }
    /* 0x0A4822 */
    d0 = rd16(m, a2 + 0x18u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    i = (uint32_t)(int32_t)(int16_t)d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a3 + 2u + i); /* 0x0A4826 */
    if ((uint8_t)r->d[2] != rd8(m, a2 + 0x1Au)) { /* 0x0A482A */
        wr8(m, a2 + 0x1Au, (uint8_t)(rd8(m, a2 + 0x1Au) + 1u)); /* 0x0A4830 */
        goto out;
    }
    w = rd16(m, a3 + 4u + i);                  /* 0x0A4836 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | w;
    if (w != 0xFFFFu) {
        wr16(m, a2 + 4u, w);                   /* 0x0A4840 */
        wr16(m, a2 + 0x18u, (uint16_t)(rd16(m, a2 + 0x18u) + 4u)); /* 0x0A4846 */
        wr8(m, a2 + 0x1Au, 0u);                /* 0x0A484A */
        w = rd8(m, a3 + 7u + i);               /* 0x0A484E */
    } else {
        wr16(m, a2 + 4u, rd16(m, a3 + 2u));    /* 0x0A485C */
        wr16(m, a2 + 0x18u, 2u);               /* 0x0A4862 */
        wr8(m, a2 + 0x1Au, 0u);                /* 0x0A4868 */
        wr16(m, a2 + 0x1Eu, 0u);               /* 0x0A486C */
        w = rd8(m, a3 + 5u);                   /* 0x0A4870 */
    }
    if (w == 1u)
        wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x02u)); /* 0x0A487E */
    else
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x02u)); /* 0x0A4856 / 0x0A4878 */
out:
    r->a[7] += 4u;                             /* rts */
    return 0;
}
