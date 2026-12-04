/* ROM 0x0D9568: initialize the enemy using its cached palette and timing. */
#include "bb_auto.h"

/* ROM 0x01BC70: return a cached palette number through the selector word.
 * 0x01BCC0 uses Line-A when an uncached palette can be allocated. */
static int palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[7] + 4u;                    /* 0x01BC70-0x01BC74 */
    uint32_t a5 = r->a[5];
    uint8_t cached = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)rd16(m, slot)); /* 0x01BC78 */
    if (cached != 0u)                                /* 0x01BC7E */
        wr16(m, slot, (uint16_t)((r->d[2] & 0xFF00u) | cached)); /* 0x01BCCA */
    else if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) == 0u) /* 0x01BC80-0x01BC8A */
        wr16(m, slot, 0u);                          /* 0x01BCD0 */
    else
        return -1;                                  /* 0x01BC8C-0x01BCC8 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                  /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: select and advance two cyclic enemy timing values. */
static void timing(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t first = rd8(m, a5 + 0x6EC8u), second = rd8(m, a5 + 0x6EC9u);
    if ((int8_t)first > 20)                           /* 0x0C95B2-0x0C95BA */
        first = 0;
    if ((int8_t)second > 20)                          /* 0x0C95BE-0x0C95C6 */
        second = 0;
    uint16_t t = rd16(m, 0x0C94F4u + 2u * first);    /* 0x0C95CA-0x0C95CE */
    if (t & 0x80u) {                                  /* 0x0C95D4-0x0C95DC */
        t = rd16(m, 0x0C94F4u);
        first = 0;
    }
    wr16(m, a6 + 0x7Au, t);                          /* 0x0C95E0 */
    t = rd16(m, 0x0C951Eu + 2u * (uint32_t)(int32_t)(int16_t)((t & 0xFF00u) | second)); /* 0x0C95E4-0x0C95E8 */
    if (t & 0x80u) {                                  /* 0x0C95EE-0x0C95F6 */
        t = rd16(m, 0x0C951Eu);
        second = 0;
    }
    wr16(m, a6 + 0x78u, t);                          /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(first + 1u));      /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(second + 1u));     /* 0x0C9602 */
    r->a[7] += 4u;                                  /* 0x0C9606-0x0C960A */
}

int Bb_0D9568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a6 = r->a[6], saved_d0 = r->d[0];
    wr32(m, sp - 4u, saved_d0);                       /* 0x0D9568 */
    wr32(m, sp - 8u, 0x0D9638u);                     /* 0x0D956C */
    wr16(m, sp - 10u, 1u);                           /* 0x0D9570 */
    r->a[7] = sp - 10u;
    push_long(m, r, 0x0D957Au);                      /* 0x0D9574 */
    if (palette(m, r) < 0)
        return -1;
    uint16_t value = rd16(m, sp - 10u);               /* 0x0D957A */
    r->a[7] = sp - 4u;                               /* 0x0D957C */
    if (value == 0u) {                                /* 0x0D9580-0x0D9582 */
        wr32(m, a6, 0u);                              /* 0x0D9586-0x0D9588 */
    } else {
        wr8(m, a6 + 0xEu, (uint8_t)value);            /* 0x0D958C */
        wr8(m, a6 + 0x5Eu, (uint8_t)value);           /* 0x0D9590 */
        wr16(m, a6 + 4u, 0x14u);                    /* 0x0D9594 */
        wr16(m, a6 + 0x10u, 0u);                    /* 0x0D959A */
        wr16(m, a6 + 0x12u, 0x100u);                /* 0x0D95A0 */
        wr8(m, a6 + 0xEu, 0u);                       /* 0x0D95A6 */
        wr16(m, a6 + 0x18u, 0x8387u);               /* 0x0D95AC */
        value = rd16(m, a5 + 0x6E7Au);               /* 0x0D95B2 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (value & 0x3Fu); /* 0x0D95B6 */
        wr16(m, a6 + 0x12u, (uint16_t)(0x100u + (value & 0x3Fu))); /* 0x0D95BA */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(value + 2u)); /* 0x0D95BE */
        push_long(m, r, 0x0D95C8u);                  /* 0x0D95C2 */
        timing(m, r);
        wr16(m, a6 + 0x76u, 0u);                    /* 0x0D95C8 */
        for (uint32_t offset = 0x60u; offset <= 0x66u; ++offset)
            wr8(m, a6 + offset, 0u);                /* 0x0D95CC-0x0D95E4 */
        wr32(m, sp - 8u, a6);                        /* 0x0D95E8 */
        wr16(m, sp - 10u, 4u);                       /* 0x0D95EA */
        r->a[7] = sp - 10u;
        push_long(m, r, 0x0D95F4u);                  /* 0x0D95EE */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                               /* 0x0D95F4 */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 4u);     /* 0x0D95F8 */
        wr8(m, a6 + 0x60u, 0x94u);                  /* 0x0D95FE */
        if (rd8(m, a6) & 2u)                         /* 0x0D9604-0x0D9608 */
            wr8(m, a6 + 0x60u, 0xECu);              /* 0x0D960A */
        wr8(m, a6 + 0x66u, 0xFFu);                  /* 0x0D9610 */
        wr8(m, a6 + 0x62u, rd8(m, a6 + 0x60u));     /* 0x0D9616 */
        wr8(m, a6 + 0x65u, rd8(m, a6 + 0x60u));     /* 0x0D961C */
        value = rd16(m, a5 + 0x6F28u);               /* 0x0D9622 */
        wr16(m, a6 + 0x68u, value & 0x1Fu);         /* 0x0D9626-0x0D962A */
        wr16(m, a5 + 0x6F28u, (uint16_t)(value + 4u)); /* 0x0D962E */
    }
    r->d[0] = saved_d0;                              /* 0x0D9632 */
    r->a[7] = sp + 4u;                               /* 0x0D9636 */
    return 0;
}
