/* ROM 0x03F2B2: ease the velocity +0x18/+0x1C toward the sine/cosine of the
 * angle D6 scaled by the speed D2, then add it to the position +0x08/+0x0C. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

int Gl_03F2B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], d2 = r->d[2], u;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[6];             /* 0x03F2B2 move.w d6, d0 */
    push_long(m, r, 0x03F2BAu);                                        /* 0x03F2B4 jsr $9e5e.l */
    sub_9E5E(m, r);
    u = (uint32_t)r->d[0] << 6;                                        /* 0x03F2BA asl.l #$6, d0 */
    r->d[0] = (u << 16) | (u >> 16);                                   /* 0x03F2BC swap d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03F2BE muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x03F2C0 asr.l #$4, d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x03F2C2 sub.l $18(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03F2C6 asr.l #$6, d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x03F2C8 add.l d0, $18(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[6];             /* 0x03F2CC move.w d6, d0 */
    push_long(m, r, 0x03F2D4u);                                        /* 0x03F2CE jsr $9e4e.l */
    sub_9E4E(m, r);
    u = (uint32_t)r->d[0] << 6;                                        /* 0x03F2D4 asl.l #$6, d0 */
    r->d[0] = (u << 16) | (u >> 16);                                   /* 0x03F2D6 swap d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03F2D8 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x03F2DA asr.l #$4, d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                                    /* 0x03F2DC sub.l $1c(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03F2E0 asr.l #$6, d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);                /* 0x03F2E2 add.l d0, $1c(a4) */

    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x03F2A0 move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x03F2A4 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x03F2A8 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x03F2AC add.l d0, $c(a4) */

    r->a[7] += 4u;                                                     /* 0x03F2B0 rts */
    return 0;
}
