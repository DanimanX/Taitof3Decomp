/* ROM 0x03AF02: Play the breakup sound, spawn a child effect, and start the debris animation. */
#include "gl_auto.h"

static int sGl_0B562A(const f3mem_t *m, f3regs_t *r);

/* ROM 0x03B294: Select the debris animation and sprite descriptor. */
/* ROM 0x03B410: Install the animation state. */
/* ROM 0x03B418: Queue the next frame and integrate debris velocity. */
static int start_debris(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    wr32(m, object + 0x60u, 0x03B9D7u);              /* 0x03B294 */
    wr32(m, object + 0x64u, 0x0C4D08u);              /* 0x03B29C */
    wr32(m, object + 4u, 0x03B418u);                 /* 0x03B2A4, 0x03B410 */
    r->a[0] = rd32(m, object + 0x60u);               /* 0x03B418 */
    int8_t frame = rd8(m, r->a[0]++);                /* 0x03B41C */
    r->d[5] = set_word(r->d[5], (int16_t)frame);     /* 0x03B41E */
    if (frame < 0) {                                 /* 0x03B420 */
        wr16(m, object, 0u);                         /* 0x03B44C */
        r->a[7] += 4u;                               /* 0x03B44E */
        return 0;
    }
    wr32(m, object + 0x60u, r->a[0]);                /* 0x03B422 */
    r->d[0] = rd32(m, object + 8u);                  /* 0x03B426 */
    r->d[1] = rd32(m, object + 12u);                 /* 0x03B42A */
    r->d[3] = 10u;                                   /* 0x03B42E */
    r->a[0] = rd32(m, object + 0x64u);                /* 0x03B430 */
    push_long(m, r, 0x03B43Au);                      /* 0x03B434 */
    if (Gl_02D544(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, object + 0x18u);               /* 0x03B43A */
    wr32(m, object + 8u, rd32(m, object + 8u) + r->d[0]); /* 0x03B43E */
    r->d[0] = rd32(m, object + 0x1Cu);               /* 0x03B442 */
    wr32(m, object + 12u, rd32(m, object + 12u) + r->d[0]); /* 0x03B446 */
    r->a[7] += 4u;                                   /* 0x03B44A */
    return 0;
}

int Gl_03AF02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    push_word(m, r, 0x31u);                          /* 0x03AF02 */
    push_long(m, r, 0x03AF0Cu);                      /* 0x03AF06 */
    if (sGl_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                   /* 0x03AF0C */
    wr32(m, object + 0x10u, 0u);                     /* 0x03AF0E */
    wr32(m, object + 0x20u, 0u);                     /* 0x03AF12 */
    r->d[4] = (r->d[4] >> 8) | (r->d[4] << 24);     /* 0x03AF16 */
    r->d[4] &= 0xFF000000u;                          /* 0x03AF18 */
    r->d[7] = rd32(m, r->a[5] - 0x7F0Au);           /* 0x03AF1E */
    push_long(m, r, 0x03AF26u);                      /* 0x03AF22 */
    if (Gl_03AE34(m, r) < 0)
        return -1;
    return start_debris(m, r);                       /* 0x03AF26 */
}

/* 0x0B55EA (no capture reaches it yet, not counted): copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B574E (no capture reaches it yet, not counted): queue op-2 sound packet into DPRAM via 0x0B55EA */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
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

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        goto out;
    }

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
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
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

