/* ROM 0x0D9848: initialize the enemy's palette, timers and opening mode. */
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

int Bb_0D9848(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a6 = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    wr32(m, sp - 8u, saved_d0);                       /* 0x0D9848 */
    wr32(m, sp - 4u, saved_d1);
    wr32(m, sp - 12u, 0x0D9944u);                    /* 0x0D984C */
    wr16(m, sp - 14u, 5u);                           /* 0x0D9850 */
    r->a[7] = sp - 14u;
    push_long(m, r, 0x0D985Au);                      /* 0x0D9854 */
    if (palette(m, r) < 0)
        return -1;
    uint16_t value = rd16(m, sp - 14u);               /* 0x0D985A */
    r->a[7] = sp - 8u;                               /* 0x0D985C */
    if (value == 0u) {                                /* 0x0D9860-0x0D9862 */
        wr32(m, a6, 0u);                              /* 0x0D9866-0x0D9868 */
    } else {
        wr8(m, a6 + 0xEu, (uint8_t)value);            /* 0x0D986C */
        wr8(m, a6 + 0x5Eu, (uint8_t)value);           /* 0x0D9870 */
        wr16(m, a6 + 4u, 0x14u);                    /* 0x0D9874 */
        wr16(m, a6 + 0x10u, 0u);                    /* 0x0D987A */
        wr16(m, a6 + 0x12u, 0x100u);                /* 0x0D9880 */
        wr8(m, a6 + 0xEu, 0u);                       /* 0x0D9886 */
        wr16(m, a6 + 0x18u, 0x7F81u);               /* 0x0D988C */
        value = rd16(m, a5 + 0x6E7Au);               /* 0x0D9892 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (value & 0x3Fu); /* 0x0D9896 */
        wr16(m, a6 + 0x12u, (uint16_t)(0x100u + (value & 0x3Fu))); /* 0x0D989A */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(value + 2u)); /* 0x0D989E */
        push_long(m, r, 0x0D98A8u);                  /* 0x0D98A2 */
        timing(m, r);
        wr16(m, a6 + 0x76u, 0u);                    /* 0x0D98A8 */
        for (uint32_t offset = 0x60u; offset <= 0x71u; ++offset)
            wr8(m, a6 + offset, 0u);                /* 0x0D98AC-0x0D98F2, 0x0D9902-0x0D990A */
        wr8(m, a6 + 0x65u, 0x40u);                  /* 0x0D98F6 */
        wr8(m, a6 + 0x68u, 0x10u);                  /* 0x0D98FC */
        value = rd16(m, a6 + 0x7Au);                /* 0x0D990E */
        uint16_t timer = (uint16_t)(value << 2);      /* 0x0D9912 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | timer;
        wr16(m, a6 + 0x60u, timer);                  /* 0x0D9914 */
        wr16(m, a6 + 0x72u, value);                  /* 0x0D9918 */
        if (rd8(m, a6) & 2u)                         /* 0x0D991E-0x0D9926 */
            wr8(m, a6 + 0x66u, 1u);                 /* 0x0D9928 */
        wr32(m, sp - 12u, a6);                       /* 0x0D992E */
        wr16(m, sp - 14u, 1u);                       /* 0x0D9930 */
        r->a[7] = sp - 14u;
        push_long(m, r, 0x0D993Au);                  /* 0x0D9934 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                               /* 0x0D993A */
    }
    r->d[0] = saved_d0;                              /* 0x0D993E */
    r->d[1] = saved_d1;
    r->a[7] = sp + 4u;                               /* 0x0D9942 */
    return 0;
}
