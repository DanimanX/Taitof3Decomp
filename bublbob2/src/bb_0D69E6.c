/* ROM 0x0D69E6: choose the jump strength from target height, nearby map
 * tiles, and the count of horizontal wall contacts.
 * Fixed (stack compare): read_cell (ROM 0x002160) movem.l d0/a0 frame added
 */
/* Stack fix: read_cell pushes the 0x002160 movem.l d0/a0 frame. */
#include "bb_auto.h"

/* ROM 0x002160: return the map cell at the supplied row and column. */
static void read_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t map;
    uint16_t row;
    uint16_t index;

    push_movem(m, r, 0x0101u);                    /* 0x002160 movem.l d0/a0,-(a7) */
    sp = r->a[7];
    map = rd32(m, sp + 0xCu);                     /* 0x002164 */
    row = rd16(m, sp + 0x12u);                    /* 0x002168 */
    index = (uint16_t)(row * 0x24u + rd16(m, sp + 0x14u)); /* 0x00216C–0x002170 */

    wr16(m, sp + 0x10u, rd8(m, map + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174–0x00217C */
    r->d[0] = rd32(m, sp);                        /* 0x002180 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, sp + 4u);
    r->a[7] = sp + 12u;                           /* 0x002184 rts */
}

int Bb_0D69E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];
    uint16_t y = rd16(m, object + 0x0Au);
    uint16_t target_y;

    r->a[0] = rd32(m, object + 0x7Cu);            /* 0x0D69E6 */
    target_y = rd16(m, r->a[0] + 0x0Au);          /* 0x0D69EA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | target_y;
    if (target_y > y) {                          /* 0x0D69EE–0x0D69F2 */
        uint8_t contacts = rd8(m, object + 0x62u);

        if (rd8(m, object + 1u) & 0x0Cu) {        /* 0x0D6A54–0x0D6A64 */
            contacts++;
            wr8(m, object + 0x62u, contacts);
        }
        r->d[0] = contacts;                      /* 0x0D6A68–0x0D6A6A */
        if (contacts > 2u) {                     /* 0x0D6A6E–0x0D6A76 */
            r->d[0] = 2u;
            wr8(m, object + 0x62u, 2u);
        }
        wr8(m, object + 0x63u, rd8(m, 0x0D6A84u + r->d[0])); /* 0x0D6A7C */
    } else if (target_y == y) {                  /* 0x0D69F4 */
        wr8(m, object + 0x62u, 0u);              /* 0x0D6A48 */
        wr8(m, object + 0x63u, 1u);              /* 0x0D6A4C */
    } else {
        uint16_t cell;

        wr8(m, object + 0x62u, 0u);              /* 0x0D69F6 */
        r->d[1] = 4u;                            /* 0x0D69FA */
        r->d[2] = 0u;                            /* 0x0D69FC */
        do {
            uint16_t col = (uint16_t)(rd16(m, object + 6u) - 0x10u) >> 3; /* 0x0D69FE–0x0D6A06 */
            uint16_t row = (uint16_t)(y - 0x0Cu - r->d[2]) >> 3; /* 0x0D6A0A–0x0D6A14 */

            r->d[0] = (r->d[0] & 0xFFFF0000u) | row;
            r->a[7] -= 2u; wr16(m, r->a[7], col); /* 0x0D6A08 */
            r->a[7] -= 2u; wr16(m, r->a[7], row); /* 0x0D6A16 */
            r->a[7] -= 2u; wr16(m, r->a[7], 0u); /* 0x0D6A18 */
            push_long(m, r, r->a[5] - 0xAD8u);    /* 0x0D6A1C */
            push_long(m, r, 0x0D6A26u);           /* 0x0D6A20 */
            read_cell(m, r);
            cell = rd16(m, r->a[7] + 4u);        /* 0x0D6A26 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | cell;
            r->a[7] += 10u;                       /* 0x0D6A2A */
            if (!cell)                           /* 0x0D6A2E–0x0D6A30 */
                break;
            r->d[2] += 8u;                        /* 0x0D6A32 */
        } while ((uint16_t)r->d[1]-- != 0u);      /* 0x0D6A34 */
        r->d[1] &= 0xFFFFu;
        wr8(m, object + 0x63u, cell != 0u);      /* 0x0D6A38 / 0x0D6A40 */
    }
    r->a[7] += 4u;                                /* 0x0D6A3E / 0x0D6A46 / 0x0D6A52 / 0x0D6A82 */
    return 0;
}
