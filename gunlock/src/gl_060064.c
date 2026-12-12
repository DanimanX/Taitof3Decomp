/* ROM 0x060064: synthetic entry in the operand of 0x060060, followed by
 * two palette updates and projection of two sprite positions. */
#include "gl_auto.h"

static uint32_t project(uint32_t value, int16_t depth)
{
    int64_t n = (int32_t)value;
    int64_t q = n / depth;
    if (q < -32768 || q > 32767) return value;
    return ((uint32_t)(n % depth) << 16) | (uint16_t)q;
}

int Gl_060064(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    --r->a[0];                                              /* 0x060064 */
    wr8(m, r->a[0], rd8(m, r->a[0]) | 0x40u);
    for (unsigned i = 0; i < 2; ++i) {
        r->a[0] = 0x05D0AEu;                               /* 0x060068, 0x06007A */
        r->d[2] = i ? 4 : 8;                               /* 0x06006C, 0x06007E */
        r->d[0] = set_word(r->d[0], i ? 0x5C44 : 0x5C04); /* 0x06006E, 0x060080 */
        r->d[1] = 14;                                      /* 0x060072, 0x060084 */
        push_long(m, r, i ? 0x06008Cu : 0x06007Au);        /* 0x060074, 0x060086 */
        if (Gl_002CCA(m, r) < 0) return -1;
    }

    /* 0x06008C jumps to the two projections at 0x06091E. */
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t z = (int32_t)rd32(m, obj + 0x10u) >> 8;   /* 0x06091E..0x060924, 0x060970..0x060976 */
        int16_t depth = (int16_t)(z + 0x100u);             /* 0x06092A, 0x06097C */
        uint8_t scale = rd8(m, 0x02EE74u + depth);         /* 0x06092E..0x060934, 0x060980..0x060986 */
        uint8_t width = scale + rd8(m, obj + 0x14Eu);      /* 0x060938..0x06093E, 0x06098A..0x060990 */
        r->d[4] = set_word(r->d[4], (width << 8) | scale); /* 0x060942..0x060944, 0x060994..0x060996 */
        if (i) wr16(m, obj + 0x14Cu, r->d[4]);             /* 0x060998 */
        uint32_t pos = obj + 0x13Cu + 8u * i;
        r->d[0] = rd32(m, pos);                            /* 0x060946, 0x06099C */
        r->d[1] = rd32(m, pos + 4u);                       /* 0x06094A, 0x0609A0 */
        r->d[2] = set_word(z, depth);                      /* 0x06094E..0x060954, 0x0609A4..0x0609AA */
        r->d[0] -= rd32(m, r->a[5] - 0x2968u);             /* 0x060958, 0x0609AE */
        if (!depth) return -1;
        r->d[0] = project(r->d[0], depth);                 /* 0x06095C, 0x0609B2 */
        r->d[1] = project(r->d[1], depth);                 /* 0x06095E, 0x0609B4 */
        if (i) {
            wr16(m, obj + 0xA0u, r->d[0]);                 /* 0x0609B6 */
            wr16(m, obj + 0xA2u, r->d[1]);                 /* 0x0609BA */
        }
        r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u)); /* 0x060960, 0x0609BE */
        r->a[0] = i ? 0x0C2C30u : 0x0C2C22u;              /* 0x060964, 0x0609C2 */
        push_long(m, r, i ? 0x0609CEu : 0x060970u);        /* 0x06096A, 0x0609C8 */
        if (Gl_02EC24(m, r) < 0) return -1;
    }
    r->a[7] += 4u;                                         /* 0x0609CE */
    return 0;
}
