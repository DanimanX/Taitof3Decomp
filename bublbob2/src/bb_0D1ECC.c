/* ROM 0x0D1ECC: spawn the attract-mode enemies in the next free slots. */
#include "bb_auto.h"

/* ROM 0x0174B2: find and clear the first free record in the supplied pool. */
static void find_free_enemy(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t object = rd32(m, sp + 12u);                 /* 0x0174B6 */
    uint16_t remaining = rd16(m, sp + 8u);               /* 0x0174BA */
    int16_t stride = (int16_t)rd16(m, sp + 10u);         /* 0x0174BE */
    uint16_t index = 0u;                                 /* 0x0174C2 */

    push_movem(m, r, 0x0107u);                           /* 0x0174B2 */
    do {
        if (!(rd8(m, object) & 0x80u)) {                 /* 0x0174C4 */
            for (uint32_t offset = 0; offset < 4u; ++offset)
                wr8(m, object + offset, 0u);             /* 0x0174CA-0x0174DE */
            wr8(m, object + 0xFu, 0u);                   /* 0x0174E0 */
            wr32(m, sp + 4u, object);                    /* 0x0174E6 */
            wr16(m, sp + 8u, index);                     /* 0x0174EA */
            break;
        }
        object += (uint32_t)(int32_t)stride;             /* 0x0174F0 */
        ++index;                                         /* 0x0174F2 */
    } while (remaining-- != 0u);                         /* 0x0174F4 */
    r->a[7] = sp + 4u;                                  /* 0x0174F8-0x0174FC */
}

/* ROM 0x0D1F3E: set up the enemy script and run its initializer. */
static int init_enemy(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[0];

    push_movem(m, r, 0x0F3Fu);                           /* 0x0D1F3E */
    wr32(m, object, 0u);                                 /* 0x0D1F42 */
    wr8(m, object, 0x8Eu);                               /* 0x0D1F48 */
    wr16(m, object + 4u, 0x14u);                         /* 0x0D1F4C */
    wr16(m, object + 0x10u, 0u);                         /* 0x0D1F52 */
    wr8(m, object + 0xEu, 0u);                           /* 0x0D1F58 */
    wr16(m, object + 0x12u, 0x100u);                     /* 0x0D1F5E */
    wr8(m, object + 3u, rd8(m, object + 3u) | 1u);        /* 0x0D1F64 */
    wr16(m, object + 0x4Eu, 0u);                         /* 0x0D1F6A */
    wr32(m, object + 0x22u, 0x0BD46Cu);                  /* 0x0D1F70 */
    r->a[3] = rd32(m, 0x0BD454u);                       /* 0x0D1F78-0x0D1F7E */
    r->a[2] = 0x0BD458u;
    wr32(m, object + 0x32u, r->a[2]);                    /* 0x0D1F80 */
    push_movem(m, r, 0x4100u);                           /* 0x0D1F84 */
    r->a[6] = object;                                    /* 0x0D1F88 */
    push_long(m, r, 0x0D1F8Cu);                         /* 0x0D1F8A */
    if (Bb_0BD5A8(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, r->a[7]);                          /* 0x0D1F8C */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    wr16(m, object + 0x54u, rd16(m, object + 0x3Eu));    /* 0x0D1F90 */
    wr16(m, object + 0x58u, 0u);                         /* 0x0D1F96 */
    wr32(m, object + 0x40u, 0u);                         /* 0x0D1F9C */
    for (unsigned i = 0; i < 6; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);            /* 0x0D1FA4 */
    for (unsigned i = 0; i < 4; ++i)
        r->a[i] = rd32(m, r->a[7] + 24u + 4u * i);
    r->a[7] += 44u;                                     /* 0x0D1FA8 */
    return 0;
}

int Bb_0D1ECC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_movem(m, r, 0x0303u);                           /* 0x0D1ECC */
    uint16_t remaining = 2u;                            /* 0x0D1EE6 */
    if (rd8(m, a5 + 0x6F26u) == 0u) {                   /* 0x0D1ED0-0x0D1ED4 */
        remaining = 0u;                                 /* 0x0D1ED6 */
        wr16(m, a5 + 0x6F20u, 0u);                      /* 0x0D1EDA */
        wr16(m, a5 + 0x6F22u, 0x1A4u);                  /* 0x0D1EDE */
    }
    r->a[1] = 0x0D204Au;                                /* 0x0D1EEA */
    do {
        r->d[0] = set_word(r->d[0], remaining);
        push_long(m, r, 0x404148u);                     /* 0x0D1EEE */
        push_word(m, r, 0x80u);                         /* 0x0D1EF4 */
        push_word(m, r, 0x10u);                         /* 0x0D1EF8 */
        push_long(m, r, 0u);                            /* 0x0D1EFC */
        push_long(m, r, 0x0D1F08u);                    /* 0x0D1F02 */
        find_free_enemy(m, r);
        r->a[0] = rd32(m, r->a[7]);                     /* 0x0D1F08 */
        r->a[7] += 12u;                                 /* 0x0D1F0A */
        if (r->a[0] == 0u)                              /* 0x0D1F0E-0x0D1F14 */
            goto restore;
        push_long(m, r, 0x0D1F1Au);                    /* 0x0D1F16 */
        if (init_enemy(m, r) < 0)
            return -1;
        wr16(m, r->a[0] + 6u, rd16(m, r->a[1]));        /* 0x0D1F1A */
        wr16(m, r->a[0] + 0xAu, rd16(m, r->a[1] + 2u)); /* 0x0D1F1E */
        wr16(m, r->a[0] + 0x5Au, rd16(m, r->a[0] + 0xAu)); /* 0x0D1F24 */
        r->a[1] += 4u;                                  /* 0x0D1F2A */
    } while (remaining-- != 0u);                         /* 0x0D1F2E */
    wr8(m, a5 + 0x6F26u, 1u);                           /* 0x0D1F32 */

restore:
    r->d[0] = rd32(m, r->a[7]);                          /* 0x0D1F38 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;                                     /* 0x0D1F3C */
    return 0;
}
