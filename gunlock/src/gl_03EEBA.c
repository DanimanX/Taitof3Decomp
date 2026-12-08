/* ROM 0x03EEBA: integrate one step of the object's velocity: two table-based
 * sine/cosine terms (+0x18/+0x1C) driven by the angle +0x38 and the speed
 * +0x64 are eased and added to the position (+0x08/+0x0C). D0 = new +0x1C. */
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

int Gl_03EEBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], d2, d6;

    r->d[6] = 0u;                                                      /* 0x03EEBA moveq #$0, d6 */
    d6 = (uint32_t)rd8(m, a4 + 0x38u);                                 /* 0x03EEBC move.b $38(a4), d6 */
    r->d[6] = d6;
    d2 = rd32(m, a4 + 0x64u);                                          /* 0x03EEC0 move.l $64(a4), d2 */
    r->d[2] = d2;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d6;                  /* 0x03EEC4 move.w d6, d0 */

    push_long(m, r, 0x03EECCu);                                        /* 0x03EEC6 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EECC asr.l #6, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03EECE muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x03EED0 asr.l #8, d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x03EED2 sub.l $18(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EED6 asr.l #6, d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x03EED8 add.l d0, $18(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x03EEDC move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x03EEE0 add.l d0, $8(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d6;                  /* 0x03EEE4 move.w d6, d0 */
    push_long(m, r, 0x03EEECu);                                        /* 0x03EEE6 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EEEC asr.l #6, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03EEEE muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x03EEF0 asr.l #8, d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                                    /* 0x03EEF2 sub.l $1c(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EEF6 asr.l #6, d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);                /* 0x03EEF8 add.l d0, $1c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x03EEFC move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x03EF00 add.l d0, $c(a4) */

    r->a[7] += 4u;                                                     /* 0x03EF04 rts */
    return 0;
}
