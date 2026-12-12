/* ROM 0x0A8EA6: Animate a projected entry for 40 ticks while scrolling two coordinates. */
#include "gl_auto.h"

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u)
        goto out;
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0)
        goto out;
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd)
        goto out;

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B5698u) {
        if (Gl_0B5698(m, r)) return -1;
    } else {
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_0A8EA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *d = r->d;
    d[0] = set_word(d[0], 0x40); /* 0x0A8EA6 */
    d[1] = set_word(d[1], 0x30); /* 0x0A8EAA */
    d[2] = set_word(d[2], 0x114); /* 0x0A8EAE */
    d[3] = set_word(d[3], 0x120); /* 0x0A8EB2 */
    d[5] = set_word(d[5], 6); /* 0x0A8EB6 */
    r->a[0] = 0xc64f6; /* 0x0A8EBA */
    d[6] = 39; /* 0x0A8EC0 */
    push_word(m, r, 0x36); /* 0x0A8EC2 */
    push_long(m, r, 0x0A8ECC); /* 0x0A8EC6 */
    if (sGl_0B562A(m, r)) return -1;
    r->a[7] += 2; /* 0x0A8ECC */
    do {
        push_long(m, r, 0x0A8ED4); /* 0x0A8ECE */
        if (Gl_02EC78(m, r)) return -1;
        d[7] = rd16(m, 0x40f04c) & 7; /* 0x0A8ED4..0x0A8ED6 */
        if (!d[7]) d[1] = set_word(d[1], d[1] - 1); /* 0x0A8EDC..0x0A8EE0 */
        push_word(m, r, 1); /* 0x0A8EE2 */
        push_long(m, r, 0x0A8EEC); /* 0x0A8EE6 */
        if (Gl_0014F2(m, r)) return -1;
        if (r->pc != 0x0A8EEC) return 0;
        r->a[7] += 2; /* 0x0A8EEC */
        wr32(m, 0x4000c0, rd32(m, 0x4000c0) + 0x8000); /* 0x0A8EEE */
        wr32(m, 0x4000c4, rd32(m, 0x4000c4) - 0x4000); /* 0x0A8EF8 */
        d[6] = set_word(d[6], d[6] - 1); /* 0x0A8F02 */
    } while ((uint16_t)d[6] != 65535);
    wr32(m, 0x4000c4, 0x2800000); /* 0x0A8F06 */
    wr32(m, 0x4000c0, 0xe00000); /* 0x0A8F10 */
    push_word(m, r, 0x36); /* 0x0A8F1A */
    push_long(m, r, 0x0A8F24); /* 0x0A8F1E */
    if (Gl_0B57D2(m, r)) return -1;
    r->a[7] += 2; /* 0x0A8F24 */
    r->a[7] += 4; /* 0x0A8F26 */
    return 0;
}
