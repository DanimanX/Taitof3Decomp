/* ROM 0x05A2DA: object steering. Turns the heading byte at A4+0x38 into
 * sin/cos offsets scaled by A4+0x64 (== D2 on entry) and eases the velocity
 * pair A4+0x18 / A4+0x1C towards them, then integrates the velocity into the
 * position pair A4+0x08 / A4+0x0C.
 *
 *   05A2DA  D2 = [A4+0x64] ; D6 = byte [A4+0x38]
 *   05A2E6  jsr 0x9E5E   ; cos table [0x9F76]
 *   05A2FE  jsr 0x9E4E   ; sin table [0x9EF6]
 *   05A324  rts
 */
#include "gl_auto.h"

/* 0x009E5E: A0 = 0x9F76 (cos), D0 = sign-extended word table[D0 & 0xFF]. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0009F76u;                            /* 0x009E5E lea */
    r->d[0] = rd16(m, 0x0009F76u + ((r->d[0] & 0xFFu) * 2u)); /* 0x009E62 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x009E6A ext.l */
    r->a[7] += 4u;                                   /* 0x009E6C rts */
}

/* 0x009E4E: A0 = 0x9EF6 (sin), D0 = sign-extended word table[D0 & 0xFF]. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0009EF6u;                            /* 0x009E4E lea */
    r->d[0] = rd16(m, 0x0009EF6u + ((r->d[0] & 0xFFu) * 2u)); /* 0x009E52 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x009E5A ext.l */
    r->a[7] += 4u;                                   /* 0x009E5C rts */
}

int Gl_05A2DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2, d6;

    r->d[2] = rd32(m, a4 + 0x64u);                   /* 0x05A2DA move.l */
    d2 = r->d[2];
    r->d[6] = 0u;                                    /* 0x05A2DE moveq #0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x05A2E0 */
    d6 = r->d[6];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d6 & 0xFFFFu); /* 0x05A2E4 */
    push_long(m, r, 0x0005A2ECu);                    /* 0x05A2E6 jsr 0x9E5E */
    sGl_009E5E(m, r);
    d0 = r->d[0] >> 8;                               /* 0x05A2EC asr.l #8 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x05A2EE */
    d0 = (uint32_t)((int32_t)d0 >> 6);               /* 0x05A2F0 */
    d0 -= rd32(m, a4 + 0x18u);                       /* 0x05A2F2 sub.l */
    d0 = (uint32_t)((int32_t)d0 >> 6);               /* 0x05A2F6 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0);   /* 0x05A2F8 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d6 & 0xFFFFu); /* 0x05A2FC */
    push_long(m, r, 0x0005A304u);                    /* 0x05A2FE jsr 0x9E4E */
    sGl_009E4E(m, r);
    d0 = r->d[0] >> 8;                               /* 0x05A304 asr.l #8 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x05A306 */
    d0 = (uint32_t)((int32_t)d0 >> 6);               /* 0x05A308 */
    d0 -= rd32(m, a4 + 0x1Cu);                       /* 0x05A30A sub.l */
    d0 = (uint32_t)((int32_t)d0 >> 6);               /* 0x05A30E */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0);   /* 0x05A310 */

    r->d[0] = rd32(m, a4 + 0x18u);                   /* 0x05A314 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x05A318 */
    r->d[0] = rd32(m, a4 + 0x1Cu);                   /* 0x05A31C */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x05A320 */

    r->a[7] += 4u;                                   /* 0x05A324 rts */
    return 0;
}
