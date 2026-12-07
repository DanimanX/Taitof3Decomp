/* ROM 0x004226: increment stage counters and compare against animation tables */
#include "ea_auto.h"

int Ea_004226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    /* 0x004226 */
    v = rd16(m, a5 - 0x60ccu);
    wr16(m, a5 - 0x60ccu, v + 1);

    /* 0x00422A */
    v = rd16(m, a5 - 0x60c8u);
    wr16(m, a5 - 0x60c8u, v + 1);

    /* 0x00422E */
    v = rd16(m, a5 - 0x60ceu);
    if (v == 2) goto label_4252;

    /* 0x004236 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x60ccu);
    /* 0x00423A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x6104u);
    /* 0x00423E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (((r->d[1] & 0xFFFFu) << 1) & 0xFFFFu);
    /* 0x004240 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (((r->d[1] & 0xFFFFu) + (rd16(m, a5 - 0x60ceu) & 0xFFFFu)) & 0xFFFFu);
    /* 0x004244: cmp.w $4278(pc, d1.w*2), d0 */
    if ((int16_t)(r->d[0] & 0xFFFFu) <= (int16_t)rd16(m, 0x004278u + (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2))) goto label_4252;
    /* 0x004248..0x00424A */
    /* 0x00424C */
    /* 0x00424E */
    v = rd16(m, a5 - 0x60ceu);
    wr16(m, a5 - 0x60ceu, v + 1);

label_4252:
    /* 0x004252 */
    v = rd16(m, a5 - 0x60cau);
    if (v == 2) goto label_4276;

    /* 0x00425A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x60c8u);
    /* 0x00425E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x6104u);
    /* 0x004262 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (((r->d[1] & 0xFFFFu) << 1) & 0xFFFFu);
    /* 0x004264 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (((r->d[1] & 0xFFFFu) + (rd16(m, a5 - 0x60cau) & 0xFFFFu)) & 0xFFFFu);
    /* 0x004268: cmp.w $4290(pc, d1.w*2), d0 */
    if ((int16_t)(r->d[0] & 0xFFFFu) <= (int16_t)rd16(m, 0x004290u + (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2))) goto label_4276;
    /* 0x00426C..0x004270 */
    /* 0x004272: addq.w #$1, -$60ca(a5) */
    v = rd16(m, a5 - 0x60cau);
    wr16(m, a5 - 0x60cau, (uint16_t)(v + 1u));

label_4276:
    /* 0x004276 (rts) */
    r->a[7] = sp + 4u;
    return 0;
}
