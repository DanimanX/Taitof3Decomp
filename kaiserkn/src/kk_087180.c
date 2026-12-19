/* ROM 0x087180: zero-fill 224 bytes at address (A0 + signed offset from 0x402108) */
#include "kk_auto.h"

int Kk_087180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x087180: adda.w -$7ef8(a5), a0  — offset = (int16_t)0x8108 = -32248 */
    int32_t offset = (int32_t)(int16_t)rd16(m, a5 + (uint32_t)(int16_t)0x8108);
    r->a[0] = r->a[0] + (uint32_t)offset;

    /* 0x087184: move.w #$df, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu;

    /* 0x087188: move.w d0, (a0)+  — loop body (dbra d1, $87188) */
    /* 0x08718A: dbra d1, $87188  — 224 iterations (d1: 0xDF→0) */
    for (uint32_t i = 0; i < 224u; i++) {
        wr16(m, r->a[0], (uint16_t)r->d[0]);
        r->a[0] += 2u;
    }

    /* DBRA leaves D1 = -1 (0xFFFF) when loop completes (word result) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;

    /* 0x08718E: rts */
    r->a[7] += 4u;
    return 0;
}
