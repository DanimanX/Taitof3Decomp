/* ROM 0x029566: animate the attract-mode scanline zoom, scroll and alpha tables. */
#include "kk_auto.h"

static uint32_t scanline_start(const f3mem_t *m, uint32_t base, uint16_t bias)
{
    uint32_t position = 0xFF100000u - rd32(m, base + 0x40F4u);
    uint32_t swapped = (position << 16) | (position >> 16);
    return set_word(swapped, (uint16_t)(swapped + bias));
}

int Kk_029566(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];
    int16_t offset;

    switch (r->pc) {
    case 0x029566u: break;
    case 0x0295D4u: goto resume_0295D4;
    default: return -1;
    }

    push_long(m, r, r->a[6]);                                   /* 0x029566 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x140u;
    r->d[4] = set_word(r->d[4], 0x4Fu);                         /* 0x02956A */
    r->d[3] = 0x14000u;                                         /* 0x02956E */
    r->a[0] = r->a[6] - 0x140u;                                 /* 0x029574 */
    do {
        uint32_t divisor = r->d[3] >> 8;                         /* 0x029578, 0x02957A */
        uint32_t quotient = 0x10000u / divisor;                 /* 0x02957C, 0x029582 */
        uint16_t zoom = (uint16_t)(0x100u - quotient);           /* 0x029584, 0x029586 */

        r->d[0] = set_word(divisor, (uint16_t)((zoom << 8) | 0x80u)); /* 0x02958A, 0x02958C, 0x02958E */
        wr16(m, r->a[0], (uint16_t)r->d[0]);                    /* 0x029592 */
        r->a[0] += 2u;
        r->d[1] = zoom * 0xB7u;                                 /* 0x029594 */
        r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 2)); /* 0x029598 */
        wr16(m, r->a[0], (uint16_t)r->d[1]);                    /* 0x02959A */
        r->a[0] += 2u;
        r->d[3] += 0x200u;                                      /* 0x02959C */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));   /* 0x0295A2 */
    } while ((uint16_t)r->d[4] != 0xFFFFu);

    r->a[0] = 0x620800u;                                       /* 0x0295A6 */
    r->d[0] = set_word(r->d[0], 0xEu);                          /* 0x0295AC */
    push_long(m, r, 0x0295B6u);                                 /* 0x0295B0 */
    if (Kk_029DA8(m, r) < 0)
        return -1;
    wr8(m, base + 0x40D8u, 0xEu);                              /* 0x0295B6 */
    r->d[5] = 0x2000u;                                         /* 0x0295BC */
    if (rd8(m, base - 0x7EFAu) == 0u)                           /* 0x0295C2, 0x0295C6 */
        r->d[5] = 0u - r->d[5];                                 /* 0x0295C8 */
    r->d[7] = 0u;                                              /* 0x0295CA */

yield_frame:
    push_word(m, r, 1u);                                        /* 0x0295CC */
    push_long(m, r, 0x0295D4u);                                 /* 0x0295D0 */
    r->pc = 0x000A86u;
    return 0;

resume_0295D4:
    r->a[7] += 2u;                                             /* 0x0295D4 */
    r->d[6] = scanline_start(m, base, 0x40u);                    /* 0x0295D6, 0x0295DC, 0x0295E0, 0x0295E2 */
    r->a[1] = 0x62A000u + (int16_t)rd16(m, base - 0x7EF8u);    /* 0x0295E6, 0x0295EC */
    r->d[4] = set_word(r->d[4], 0x2Fu);                         /* 0x0295F0 */
    push_long(m, r, r->d[7]);                                   /* 0x0295F4 */
    do {
        uint16_t line = (uint16_t)r->d[6];
        if (line < 0xE0u) {                                    /* 0x0295F6, 0x0295FA */
            r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);      /* 0x0295FC */
            push_long(m, r, 0x029604u);                         /* 0x0295FE */
            if (Kk_02A182(m, r) < 0)
                return -1;
            wr16(m, r->a[1] - 0x2000u + 2u * line, 0x1080u);   /* 0x029604 */
            r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);        /* 0x02960C */
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] + 0x2DCu) ^ 0x3Fu)); /* 0x02960E, 0x029612 */
            wr16(m, r->a[1] + 2u * line, (uint16_t)r->d[0]);    /* 0x029616 */
        }
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));   /* 0x02961A */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 0x22Bu)); /* 0x02961C */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));   /* 0x029620 */
    } while ((uint16_t)r->d[4] != 0xFFFFu);
    r->d[7] = rd32(m, r->a[7]);                                 /* 0x029624 */
    r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 2u));       /* 0x029626 */
    r->d[6] = scanline_start(m, base, 0x70u);                    /* 0x029628, 0x02962E, 0x029632, 0x029634 */
    if (rd8(m, base - 0x7EFAu) == 0u)                           /* 0x029638, 0x02963C */
        r->d[5] += 10u;                                         /* 0x02963E, 0x029644 */
    else
        r->d[5] -= 10u;                                         /* 0x029646 */
    r->d[5] = (r->d[5] >> 2) | (r->d[5] << 30);                 /* 0x02964C */
    r->d[4] = set_word(r->d[4], 0x4Fu);                         /* 0x02964E */
    r->d[3] = 0x14000u;                                         /* 0x029652 */
    offset = (int16_t)rd16(m, base - 0x7EF8u);                   /* 0x029664 */
    r->d[0] = set_word(r->d[0], (uint16_t)offset);
    r->a[0] = 0x628000u + offset;                               /* 0x029658, 0x029668 */
    r->a[1] = 0x62A000u + offset;                               /* 0x02965E, 0x02966A */
    r->a[2] = r->a[6] - 0x140u;                                 /* 0x02966C */
    do {
        uint16_t line = (uint16_t)r->d[6];
        if (line < 0xE0u) {                                    /* 0x029670, 0x029674 */
            wr16(m, r->a[0] + 2u * line, rd16(m, r->a[2]));     /* 0x029676 */
            uint16_t scroll = rd16(m, r->a[2] + 2u);            /* 0x02967A */
            r->d[0] = set_word(r->d[0], (uint16_t)((scroll + r->d[5]) ^ 0x3Fu)); /* 0x02967E, 0x029680 */
            wr16(m, r->a[1] + 2u * line, (uint16_t)r->d[0]);    /* 0x029684 */
        }
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));   /* 0x029688 */
        r->d[3] += 0x200u;                                      /* 0x02968A */
        r->a[2] += 4u;                                         /* 0x029690 */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));   /* 0x029692 */
    } while ((uint16_t)r->d[4] != 0xFFFFu);

    r->d[5] = (r->d[5] << 2) | (r->d[5] >> 30);                 /* 0x029696 */
    r->d[0] = set_word(r->d[0], 0x80u);                         /* 0x029698 */
    r->d[1] = set_word(r->d[1], 0x3Fu);                         /* 0x02969C */
    r->d[2] = 0xFu;                                            /* 0x0296A0 */
    do {
        uint16_t line = (uint16_t)r->d[6];
        if (line < 0xE0u) {                                    /* 0x0296A2, 0x0296A6 */
            wr16(m, r->a[0] + 2u * line, (uint16_t)r->d[0]);    /* 0x0296A8 */
            wr16(m, r->a[1] + 2u * line, (uint16_t)r->d[1]);    /* 0x0296AC */
        }
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));   /* 0x0296B0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));   /* 0x0296B2 */
    } while ((uint16_t)r->d[2] != 0xFFFFu);
    if ((uint16_t)r->d[6] < 0xE0u)                             /* 0x0296B6, 0x0296BA */
        goto yield_frame;

    push_long(m, r, 0x0296C2u);                                 /* 0x0296BE */
    r->a[6] = rd32(m, 0x40E162u);                               /* 0x000CFE */
    wr16(m, r->a[6] - 2u, 0u);                                  /* 0x000D04 */
    r->pc = 0x000A92u;                                         /* 0x000D08 */
    return 0;
}
