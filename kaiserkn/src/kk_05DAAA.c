/* ROM 0x05DAAA: advance the scroll/tilemap animation record of slot (D2>>16)&3, or initialise it when D2 < 0. */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 below the return address and find a free slot at A5-0x28C (1 = found). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 */
    uint32_t a0;
    uint16_t cnt = 0x000Fu;
    int found = 0;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 */
    wr32(m, r->a[7], r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A */
    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 */
            found = 1;
            break;
        }
        a0 += 0x12u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x002CA8 */
        if (cnt == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], cnt);
    r->a[7] += 4u;                                                 /* 0x002CAC */
    return found;
}

/* ROM 0x002CAE: advance A0 by 4 and assign the next non-zero sequence id at A5-0x16C. */
static void sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    r->a[0] += 4u;                                                 /* 0x002CAE */
    d1w = (uint16_t)(rd16(m, r->a[5] - 0x016Cu) + 1u);             /* 0x002CB0 */
    if (d1w == 0u) {
        /* 0x002CB8 (no capture reaches it yet, not counted) */
        r->d[1] = 1u;
        d1w = 1u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }
    wr16(m, r->a[5] - 0x016Cu, d1w);                               /* 0x002CBA */
    wr16(m, r->a[0], d1w);
    r->a[7] += 4u;
}

/* ROM 0x002CCE: queue a DMA slot at A5-0x28C (0x002D10/0x002D1E share it with other handlers). */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t handler)
{
    uint32_t sp = r->a[7];

    push_long(m, r, r->d[1]);                                      /* 0x002CCE */
    push_long(m, r, ret);
    if (!sKk_002C92(m, r)) {
        /* 0x002CFA (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7]);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->d[1] = rd32(m, r->a[7] + 8u);
        r->a[7] = sp + 4u;
        return 0;
    }
    r->a[1] = handler;                                             /* 0x002CD4 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7] + 8u));
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));
    push_long(m, r, 0x00002CEAu);
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002CF2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x002CF8 */
    return 0;
}

/* ROM 0x0481EE: compute scaled scroll coordinates in D2/D3 from D4 and A5-0x7EFA. */
static void sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (r->d[4] >> 16) | (r->d[4] << 16);               /* 0x0481EE */
    uint16_t d0w = (uint16_t)d0;
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d1w = (uint16_t)((uint8_t)((uint8_t)r->d[4] - 0x80u) << 8);
    int flip = rd16(m, r->a[5] - 0x7EFAu) != 0u;                   /* 0x0481F2 */

    if (flip)
        d3w = (uint16_t)((0x00E0u - d3w) * 2u);                    /* 0x0481F8 */
    else
        d3w = (uint16_t)((0xFFFFu - d3w) * 2u);                    /* 0x04821A */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w);
    if (flip)
        d2w = (uint16_t)(rd16(m, 0x000481DEu + (int32_t)(int16_t)d0w * 2) - d2w); /* 0x04820A */
    else
        d2w = (uint16_t)(d2w + rd16(m, 0x000481E6u + (int32_t)(int16_t)d0w * 2)); /* 0x04822A */
    d0w = (uint16_t)(r->d[4] & 0xFF00u);                           /* 0x048210 / 0x04822E */
    r->d[0] = set_word(d0, d0w);
    r->d[2] = (uint32_t)d0w * (uint32_t)d2w;                       /* 0x048214 / 0x048232 */
    if (flip)
        r->d[2] = 0u - r->d[2];                                    /* 0x048216 */
    r->a[7] += 4u;
}

/* ROM 0x048246: select layer buffer from D4 high word + A5-0x7EF8 and queue a tilemap DMA. */
static void sKk_048246(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[4] >> 16);                      /* 0x048246 */
    uint32_t a1 = rd32(m, 0x00048236u + (int32_t)(int16_t)d0w * 4); /* 0x04824A */

    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x04824E */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                /* 0x048252 */
    r->d[0] = 0x000100DFu;
    if (d0w == 1u)
        sKk_002CCE(m, r, 0x00002D16u, 0x00002DBAu);                /* 0x048270 jmp $2d10 */
    else if (d0w == 3u)
        sKk_002CCE(m, r, 0x00002D24u, 0x00002DCEu);                /* 0x04827A jmp $2d1e */
    else
        sKk_002CCE(m, r, 0x00002CD2u, 0x00002DE2u);                /* 0x048266 jmp $2cce */
}

int Kk_05DAAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save[12];
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2, d4, d5;
    unsigned i;

    for (i = 0; i < 7u; i++)                                       /* 0x05DAAA movem.l d1-d7/a0-a4 */
        save[i] = r->d[i + 1u];
    for (i = 0; i < 5u; i++)
        save[7u + i] = r->a[i];
    r->a[7] = sp - 48u;
    for (i = 0; i < 12u; i++)
        wr32(m, r->a[7] + i * 4u, save[i]);

    if ((int32_t)r->d[2] < 0) {                                    /* 0x05DAAE; init branch: no capture reaches it yet */
        d4 = r->d[2];
        r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);
        r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] & 3u) * 4u));
        a0 = rd32(m, 0x0005DB62u + (uint16_t)r->d[2]);             /* 0x05DBAE */
        wr32(m, a0, d4 & 0x00FFFFFFu);                             /* 0x05DBB6 */
        wr32(m, a0 + 4u, r->d[1]);
        wr8(m, a0 + 0x0Cu, (uint8_t)r->d[0]);
        wr32(m, a0 + 8u, r->d[3]);
        r->d[0] = 0u;                                              /* 0x05DBCA */
        goto restore;
    }

    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                   /* 0x05DABE */
    r->d[2] = set_word(r->d[2], (uint16_t)((r->d[2] & 3u) * 4u));
    a0 = rd32(m, 0x0005DB62u + (uint16_t)r->d[2]);                 /* 0x05DAC8 */
    r->a[0] = a0;
    if ((int32_t)rd32(m, a0) < 0)                                  /* 0x05DAD0 */
        goto restore;

    r->d[2] = rd16(m, a0 + 4u);                                    /* 0x05DAD4 */
    r->d[3] = rd16(m, a0 + 6u);
    d4 = rd32(m, a0);
    d5 = rd32(m, a0 + 8u);
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(d4 + d5);                  /* 0x05DAE6 */
    d5 = (d5 >> 16) | (d5 << 16);
    d4 = set_word(d4, (uint16_t)(d4 + d5));                        /* 0x05DAEA */
    r->d[4] = d4;
    r->d[5] = d5;
    wr32(m, a0, d4);

    {
        int last = (uint8_t)d4 == rd8(m, a0 + 0x0Cu);              /* 0x05DAEE; only last=1 is captured */

        push_long(m, r, a0);                                       /* 0x05DAF6 / 0x05DB28 */
        push_long(m, r, last ? 0x0005DB32u : 0x0005DB00u);
        sKk_0481EE(m, r);
        push_long(m, r, last ? 0x0005DB38u : 0x0005DB06u);
        sKk_048246(m, r);
        a0 = rd32(m, r->a[7]);                                     /* 0x05DB06 / 0x05DB38 */
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a0) * 4u)); /* 0x05DB0A / 0x05DB3C */
        if (last)
            wr32(m, a0, 0xFFFFFFFFu);                              /* 0x05DB42 */
        a0 = rd32(m, 0x0005DB72u + (int32_t)(int16_t)r->d[0]);     /* 0x05DB14 / 0x05DB4C */
        a1 = rd32(m, a0);
        a2 = rd32(m, a0 + 4u);
        wr32(m, a1, r->d[2]);                                      /* 0x05DB1E / 0x05DB56 */
        wr32(m, a2, r->d[3]);
        if (last)
            r->d[0] = set_word(r->d[0], 0xFFFFu);                  /* 0x05DB5A */
        else
            r->d[0] = 0u;                                          /* 0x05DB22 */
    }

restore:                                                           /* 0x05DAB8 */
    for (i = 0; i < 12u; i++)
        save[i] = rd32(m, sp - 48u + i * 4u);
    for (i = 0; i < 7u; i++)
        r->d[i + 1u] = save[i];
    for (i = 0; i < 5u; i++)
        r->a[i] = save[7u + i];
    r->a[7] = sp + 4u;                                             /* 0x05DABC rts */
    return 0;
}
