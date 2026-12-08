/* ROM 0x040942: polar-velocity update -- take the 16-bit angle in D6.w, look up
 * its sine (ROM 0x9F76) and multiply by D2.w to ease velocity-X (A4+0x18)
 * toward it, then the cosine (ROM 0x9EF6) for velocity-Y (A4+0x1C), and fall
 * into 0x040930 to integrate both velocities into the position. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0 = sign-extended sine_table[D0.b] (A0 = 0x9F76) */
static void s_sin(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t tbl)
{
    push_long(m, r, ret);                                         /* 0x009E5E jsr */
    r->a[0] = tbl;                                                /* 0x009E5E lea */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl + 2u * (r->d[0] & 0xFFu)); /* 0x009E62 */
    r->a[7] += 4u;                                                /* 0x009E6C rts */
}

int Gl_040942(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);     /* 0x040942 move.w d6,d0 */
    s_sin(m, r, 0x04094Au, 0x009F76u);                            /* 0x040944 jsr 0x009E5E */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                  /* 0x04094A asr.l #8 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)(r->d[2] & 0xFFFFu));  /* 0x04094C muls.w d2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                  /* 0x04094E asr.l #6 */
    r->d[0] = r->d[0] - rd32(m, a4 + 0x18u);                      /* 0x040950 sub.l */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                  /* 0x040954 asr.l #5 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);           /* 0x040956 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);     /* 0x04095A move.w d6,d0 */
    s_sin(m, r, 0x040962u, 0x009EF6u);                            /* 0x04095C jsr 0x009E4E */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                  /* 0x040962 asr.l #8 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)(r->d[2] & 0xFFFFu));  /* 0x040964 muls.w d2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                  /* 0x040966 asr.l #6 */
    r->d[0] = r->d[0] - rd32(m, a4 + 0x1Cu);                      /* 0x040968 sub.l */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                  /* 0x04096C asr.l #5 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);           /* 0x04096E */

    /* 0x040972 bra 0x040930: integrate the velocities into the position */
    r->d[0] = rd32(m, a4 + 0x18u);                                /* 0x040930 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);           /* 0x040934 */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                /* 0x040938 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);           /* 0x04093C */
    r->a[7] += 4u;                                                /* 0x040940 rts */
    return 0;
}
