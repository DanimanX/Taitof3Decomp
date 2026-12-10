/* ROM 0x092A74: Advance the flat trail and emit 32 sprite entries. */
#include "gl_auto.h"

int Gl_092A74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint32_t old_d7 = r->d[7];

    push_long(m, r, 0x092A78u);                            /* 0x092A74 */
    if (Gl_092C92(m, r) < 0)
        return -1;
    r->d[7] = set_word(old_d7, r->d[7]);                   /* 0x092CE6: DBRA preserves the high word. */

    if ((int32_t)r->a[0] > (int32_t)rd32(m, rd32(m, r->a[5] + 0x6204u) + 0x200u)) { /* 0x092A78–0x092A80 */
        r->d[0] = rd32(m, object + 8u);                    /* 0x092A84 */
        r->d[1] = rd32(m, object + 0xCu);                  /* 0x092A88 */
        wr32(m, object + 0x28u, r->d[0]);                   /* 0x092A8C */
        wr32(m, object + 0x2Cu, r->d[1]);                   /* 0x092A90 */
        r->a[3] = object + 0x80u;                           /* 0x092A94 */
        wr16(m, object + 0x46u, 0xE0u);                     /* 0x092A98 */
        r->d[0] = set_word(r->d[0], 31u);                   /* 0x092A9E */
        wr8(m, object + 0x7Cu, 32u);                        /* 0x092AA2 */
        do {
            r->a[0] -= 8u;                                 /* 0x092AA8 */
            r->a[2] = 0x092B86u;                           /* 0x092AAA */
            uint16_t angle = ((rd8(m, r->a[3] + 7u) + 4u) & 0xF8u) >> 3; /* 0x092AB0–0x092ABA */
            r->d[7] = set_word(r->d[7], (rd16(m, r->a[2] + 2u * angle) +
                                       rd16(m, object + 0x46u)) & 0xFFFEu); /* 0x092ABC–0x092AC4 */
            wr16(m, r->a[0], r->d[7]);                     /* 0x092AC8 */

            uint32_t x = rd32(m, object + 0x28u) + (int16_t)rd16(m, r->a[3]);      /* 0x092ACA, 0x092AD0, 0x092AD4 */
            uint32_t y = rd32(m, object + 0x2Cu) + (int16_t)rd16(m, r->a[3] + 2u); /* 0x092ACC, 0x092AD2, 0x092AD8 */
            wr32(m, object + 0x28u, x);
            wr32(m, object + 0x2Cu, y);
            r->d[6] = ((int32_t)(x - rd32(m, r->a[5] - 0x2968u)) >> 8) - 8; /* 0x092ADC, 0x092AE4–0x092AE8, 0x092AEC */
            r->d[7] = ((int32_t)y >> 8) - 8;               /* 0x092AE0, 0x092AEA, 0x092AEE */
            r->d[3] = set_word(r->d[3], r->d[6]);          /* 0x092AF0 */
            r->d[4] = set_word(r->d[4], r->d[7]);          /* 0x092AF2 */
            r->d[6] = set_word(r->d[6], r->d[6] & 0xFFFu); /* 0x092AF4 */
            r->d[7] = set_word(r->d[7], r->d[7] & 0xFFFu); /* 0x092AF8 */
            r->a[0] -= 2u;
            wr16(m, r->a[0], r->d[6]);                     /* 0x092AFC */
            r->a[0] -= 2u;
            wr16(m, r->a[0], r->d[7]);                     /* 0x092AFE */
            r->a[0] -= 2u;
            wr16(m, r->a[0], 0);                           /* 0x092B00 */
            r->a[2] = 0x092B46u;                           /* 0x092B02 */
            r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 2u * angle)); /* 0x092B08–0x092B14 */
            r->a[2] = 0xCD35Cu;                            /* 0x092B18 */
            r->a[0] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[2] + 2u + (int16_t)r->d[5])); /* 0x092B1E */
            r->d[3] = set_word(r->d[3], r->d[3] + 0x78u);  /* 0x092B22 */
            if ((uint16_t)r->d[3] <= 0xF0u)                /* 0x092B26–0x092B2A */
                r->d[4] = set_word(r->d[4], r->d[4] + 0xA8u); /* 0x092B2C */
            if ((uint16_t)r->d[3] > 0xF0u || (uint16_t)r->d[4] > 0x150u) /* 0x092B30–0x092B34 */
                wr8(m, object + 0x7Cu, rd8(m, object + 0x7Cu) - 1u); /* 0x092B36 */
            wr8(m, object + 0x47u, rd8(m, object + 0x47u) + 1u); /* 0x092B3A */
            r->a[3] += 8u;                                  /* 0x092B3E */
            r->d[0] = set_word(r->d[0], r->d[0] - 1u);      /* 0x092B40 */
        } while ((uint16_t)r->d[0] != 0xFFFFu);
    }
    r->a[7] += 4u;                                          /* 0x092B44 */
    return 0;
}
