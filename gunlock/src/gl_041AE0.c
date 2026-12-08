/* ROM 0x041AE0: place a spawned effect slot (A2) at the owner's position
 * offset by cos/sin of its angle $38(a4) (+0x80), scaled by 3 or 2 bits, or
 * by the sum of the two shifts for variant $42(a4)==1. */
#include "gl_auto.h"

/* 0x009E4E: a0 = 0x9EF6 (byte index * 2 word table), sign-extended */
static int h_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, 0x9EF6u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)v;            /* 0x009E5A ext.l */
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* 0x009E5E: a0 = 0x9F76 (byte index * 2 word table), sign-extended */
static int h_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, 0x9F76u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)v;            /* 0x009E6A ext.l */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

int Gl_041AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a2 = r->a[2];
    uint32_t sp = r->a[7];
    uint8_t d0b;

    r->a[7] = sp - 20u;                                 /* 0x041AE0 movem.l */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[0]);

    r->d[6] = (r->d[6] & 0xFFFF0000u) | 3u;             /* 0x041AE4 move.w #3,d6 */
    if (rd8(m, a4 + 0x42u) == 1u) {                     /* 0x041AE8 cmpi.b #1 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | 3u;         /* 0x041B2E */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 1u;         /* 0x041B32 move.w #1,d7 */

        d0b = (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);    /* 0x041B36..0x041B3A */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        push_long(m, r, 0x041B44u);                     /* 0x041B3E jsr 9E5E */
        h_9E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u)); /* 0x041B44 asr.l */
        r->d[1] = r->d[0];                              /* 0x041B46 move.l d0,d1 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[7] & 63u)); /* 0x041B48 asr.l */
        r->d[0] += r->d[1];                             /* 0x041B4A add.l d1,d0 */
        r->d[0] += rd32(m, a4 + 0x08u);                 /* 0x041B4C add.l 8(a4) */
        wr32(m, a2 + 0x04u, r->d[0]);                   /* 0x041B50 */

        d0b = (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);    /* 0x041B54..0x041B58 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        push_long(m, r, 0x041B62u);                     /* 0x041B5C jsr 9E4E */
        h_9E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u)); /* 0x041B62 */
        r->d[1] = r->d[0];                              /* 0x041B64 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[7] & 63u)); /* 0x041B66 */
        r->d[0] += r->d[1];                             /* 0x041B68 */
        r->d[0] += rd32(m, a4 + 0x0Cu);                 /* 0x041B6A */
        wr32(m, a2 + 0x08u, r->d[0]);                   /* 0x041B6E */
    } else {
        if (rd8(m, a4 + 0x42u) == 2u)                   /* 0x041AF0 cmpi.b #2 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | 2u;     /* 0x041AF8 move.w #2,d6 */

        d0b = (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);    /* 0x041AFC..0x041B00 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        push_long(m, r, 0x041B0Au);                     /* 0x041B04 jsr 9E5E */
        h_9E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u)); /* 0x041B0A asr.l */
        r->d[0] += rd32(m, a4 + 0x08u);                 /* 0x041B0C */
        wr32(m, a2 + 0x04u, r->d[0]);                   /* 0x041B10 */

        d0b = (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);    /* 0x041B14..0x041B18 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        push_long(m, r, 0x041B22u);                     /* 0x041B1C jsr 9E4E */
        h_9E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> (r->d[6] & 63u)); /* 0x041B22 asr.l */
        r->d[0] += rd32(m, a4 + 0x0Cu);                 /* 0x041B24 */
        wr32(m, a2 + 0x08u, r->d[0]);                   /* 0x041B28 */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x041B72 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                  /* 0x041B76 rts */
    return 0;
}
