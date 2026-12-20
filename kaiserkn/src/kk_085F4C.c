/* ROM 0x085F4C: init and per-frame run of a 7+6 sprite particle burst effect object at A2. */
#include "kk_auto.h"

int Kk_085F4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int i;

    wr16(m, a2 - 4u, 0x0040u);                                   /* 0x085F4C */
    wr32(m, a2 - 0xCu, 0x00085F9Au);                             /* 0x085F52 */
    wr32(m, a2, 0u);                                             /* 0x085F5A */
    wr32(m, a2 + 4u, 0u);                                        /* 0x085F60 */
    wr32(m, a2 + 0x10u, 0x00C00000u);                            /* 0x085F68 */
    wr32(m, a2 + 8u, 0x00004000u);                               /* 0x085F70 */
    wr32(m, a2 + 0xCu, 0x00003F00u);                             /* 0x085F78 */
    wr16(m, a2 + 0x14u, 0u);                                     /* 0x085F80 */
    r->d[0] = 6u;                                                /* 0x085F84 */
    r->d[1] = 0u;                                                /* 0x085F86 */
    r->d[2] = set_word(r->d[2], 0x0100u);                                 /* 0x085F88 */
    for (i = 6; i >= 0; i--) {
        wr16(m, a2 + 0x16u + (uint32_t)i * 2u, (uint16_t)r->d[2]); /* 0x085F8C */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u));            /* 0x085F90 */
        wr32(m, a2 + 0x24u + (uint32_t)i * 4u, r->d[1]);         /* 0x085F92 */
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);                                 /* 0x085F96 */

    r->d[7] = 6u;                                                /* 0x085F9A */
    r->d[4] = 0xD0E0FFFEu;                                       /* 0x085F9C */
    r->d[5] = 0x000003F0u;                                       /* 0x085FA2 */
    do {
        uint32_t x;
        int32_t n;
        r->d[2] = rd32(m, a2);                                   /* 0x085FA8 */
        r->d[3] = set_word(r->d[3], rd16(m, a2 + 0x10u));                 /* 0x085FAA */
        n = (int16_t)r->d[7];
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x16u + (uint32_t)(n * 2))); /* 0x085FAE */
        push_long(m, r, 0x00085FB8u);                            /* 0x085FB2 */
        if (Kk_02A182(m, r) < 0) return -1;
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);             /* 0x085FB8 */
        n = (int16_t)r->d[7];
        x = a2 + 0x24u + (uint32_t)(n * 4);
        wr32(m, x, rd32(m, x) + r->d[0]);                        /* 0x085FBA */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + rd16(m, x)));    /* 0x085FBE */
        r->d[1] = set_word(r->d[1], rd16(m, 0x0008609Eu + (uint32_t)(n * 8))); /* 0x085FC2 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a2 + 0x14u))); /* 0x085FC8 */
        r->d[0] = set_word(r->d[0], 0x0F27u);                             /* 0x085FCC */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, 0x00086100u + (uint32_t)((int16_t)r->d[1] * 2)))); /* 0x085FD0 */
        r->d[2] -= rd32(m, 0x00086098u + (uint32_t)(n * 8));     /* 0x085FD6 */
        r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);             /* 0x085FDC */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - rd16(m, 0x0008609Cu + (uint32_t)(n * 8)))); /* 0x085FDE */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - rd16(m, r->a[5] - 0x7ED4u))); /* 0x085FE4 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - rd16(m, r->a[5] - 0x7EDCu))); /* 0x085FE8 */
        push_long(m, r, 0x00085FF2u);                            /* 0x085FEC */
        if (Kk_003E3C(m, r) < 0) return -1;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));            /* 0x085FF2 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->d[7] = 5u;                                                /* 0x085FF6 */
    r->d[4] = 0xD0E0FFFEu;                                       /* 0x085FF8 */
    r->d[5] = 0x000003F0u;                                       /* 0x085FFE */
    do {
        int32_t n = (int16_t)r->d[7];
        r->d[2] = rd32(m, a2 + 4u);                              /* 0x086004 */
        r->d[3] = set_word(r->d[3], rd16(m, a2 + 0x10u));                 /* 0x086008 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + rd16(m, a2 + 0x24u + (uint32_t)(n * 4)))); /* 0x08600C */
        r->d[1] = set_word(r->d[1], rd16(m, 0x000860D6u + (uint32_t)(n * 8))); /* 0x086010 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a2 + 0x14u))); /* 0x086016 */
        r->d[0] = set_word(r->d[0], 0x0F27u);                             /* 0x08601A */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, 0x00086100u + (uint32_t)((int16_t)r->d[1] * 2)))); /* 0x08601E */
        r->d[2] -= rd32(m, 0x000860D0u + (uint32_t)(n * 8));     /* 0x086024 */
        r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);             /* 0x08602A */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - rd16(m, 0x000860D4u + (uint32_t)(n * 8)))); /* 0x08602C */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - rd16(m, r->a[5] - 0x7ED4u))); /* 0x086032 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - rd16(m, r->a[5] - 0x7EDCu))); /* 0x086036 */
        push_long(m, r, 0x00086040u);                            /* 0x08603A */
        if (Kk_003E3C(m, r) < 0) return -1;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));            /* 0x086040 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    /* Not reached by any capture (not counted): the 0x08604C early exit, and,
     * because the init above zeroes +0x14, the 0x086066 wrap and the
     * 0x086086..0x086092 rotation. */
    if (rd8(m, r->a[5] + 0x13A9u) & 1u)                          /* 0x086044 */
        goto out;                                                /* 0x08604C */

    r->d[0] = rd32(m, a2 + 8u);                                  /* 0x08604E */
    r->d[1] = rd32(m, a2 + 0xCu);
    wr32(m, a2, rd32(m, a2) + r->d[0]);                          /* 0x086054 */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);                /* 0x086056 */
    wr16(m, a2 + 0x14u, (uint16_t)(rd16(m, a2 + 0x14u) + 1u));   /* 0x08605A */
    if (rd16(m, a2 + 0x14u) >= 0x20u) {                          /* 0x08605E */
        wr16(m, a2 + 0x14u, 0u);                                 /* 0x086066 */
        wr32(m, a2 + 0xCu, r->d[0]);                             /* 0x08606A */
        wr32(m, a2 + 8u, r->d[1]);                               /* 0x08606E */
    }
    if ((rd8(m, a2 + 0x15u) & 1u) && (rd8(m, a2 + 0x15u) & 2u)) { /* 0x086072 */
        r->d[0] = 5u;                                            /* 0x086086 */
        for (i = 5; i >= 0; i--)
            wr16(m, a2 + 0x18u + (uint32_t)i * 2u, rd16(m, a2 + 0x16u + (uint32_t)i * 2u)); /* 0x086088 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                             /* 0x08608E */
        wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) + 1u)); /* 0x086092 */
    }
out:
    r->a[7] += 4u;                                               /* 0x086096 */
    return 0;
}
