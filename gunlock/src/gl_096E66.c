/* ROM 0x096E66: scripted type-0x2A child spawner in state 3 driven by the
 * 8-byte entry table at 0x097C02 (count at 0x097C00). */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180 object slot from 0x414208 / 0x418A08. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0u;
    uint8_t b;
    uint16_t n;
    int found = 0;

    push_long(m, r, r->d[7]);                   /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);         /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                    /* 0x03A3BE bmi 0x03A3DE */
        a1 = 0x00418A08u;                       /* 0x03A3DE */
        n = 0x2Fu;                              /* 0x03A3E4 */
        for (;;) {
            a1 -= 0x180u;                       /* 0x03A3E8 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3EC */
            if (n == 0u) break;                 /* 0x03A3F0 */
            n--;
        }
    } else {
        a1 = 0x00414208u;                       /* 0x03A3C0 */
        n = 0x2Fu;                              /* 0x03A3C6 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3CA */
            if (n == 0u) break;                 /* 0x03A3D2 */
            n--;
            a1 += 0x180u;                       /* 0x03A3CE */
        }
    }
    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A3D6 / 0x03A3F4 */
    r->a[7] += 4u;
    if (!found) {
        /* 0x03A3D8 / 0x03A3F6 (no capture reaches it yet, not counted) */
        a1 = 0u;
    } else {
        wr16(m, a1, (uint16_t)r->d[3]);         /* 0x03A3FC */
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 8u, r->d[0]);              /* 0x03A406 */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 */
    }
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x03A42C rts */
}

int Gl_096E66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t tbl;
    uint16_t d5;

    if (rd16(m, a4 + 0xC8u) == 3u) {            /* 0x096E66..0x096E6C */
        if ((rd8(m, a4 + 0x75u) & 0x04u) == 0u) { /* 0x096E70..0x096E76 */
            wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) | 0x04u)); /* 0x096E78 */
            r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5CF0u)); /* 0x096E7E */
            wr32(m, a4 + 0xF0u, 0x00097C02u);   /* 0x096E82 */
            tbl = 0x00097C02u;
            wr16(m, a4 + 0xF8u, rd16(m, tbl - 2u)); /* 0x096E8A */
            wr16(m, a4 + 0x78u, rd16(m, tbl));      /* 0x096E94 */
            wr16(m, a4 + 0x7Au, 0u);            /* 0x096E9C */
        }
        while ((int16_t)rd16(m, a4 + 0x78u) < 0) { /* 0x096EA0..0x096EA4 */
            d5 = rd16(m, a4 + 0x7Au);           /* 0x096EA6 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF0u);
            uint32_t entry = tbl + (uint32_t)(int16_t)d5 * 8u;
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 4u) + rd32(m, a4 + 0x08u); /* 0x096EB2..0x096EC6 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, entry + 6u) + rd32(m, a4 + 0x0Cu); /* 0x096EBA..0x096ECA */
            r->d[2] = 0u;                       /* 0x096EAE */
            r->d[3] = 0x0000002Au;              /* 0x096ECE */
            r->d[4] = ((uint32_t)rd16(m, entry + 2u) << 16) | 0x0002u; /* 0x096ED2..0x096EDC */
            push_long(m, r, 0x00096EE6u);       /* 0x096EE0 jsr $3a3b8.l */
            sGl_03A3B8(m, r);
            wr16(m, a4 + 0x7Au, (uint16_t)(rd16(m, a4 + 0x7Au) + 1u)); /* 0x096EE6 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xF8u)); /* 0x096EEA */
            if ((uint16_t)r->d[0] <= rd16(m, a4 + 0x7Au)) { /* 0x096EEE..0x096EF2 */
                wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) & ~0x04u)); /* 0x096F02 */
                break;
            }
            d5 = rd16(m, a4 + 0x7Au);           /* 0x096EF4 */
            r->d[5] = set_word(r->d[5], d5);
            tbl = rd32(m, a4 + 0xF0u);
            wr16(m, a4 + 0x78u, rd16(m, tbl + (uint32_t)(int16_t)d5 * 8u)); /* 0x096EF8 */
        }
    }
    wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) - 1u)); /* 0x096F08 */
    r->a[7] += 4u;                              /* 0x096F0C rts */
    return 0;
}
