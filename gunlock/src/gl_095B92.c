/* ROM 0x095B92: Emit an animated sprite if the backwards list has room. */
#include "gl_auto.h"

int Gl_095B92(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t lower = rd32(m, rd32(m, a5 + 0x6204u) + 0x10u);
    if ((int32_t)r->a[0] > (int32_t)lower) {            /* 0x095B92 cmpa, 0x095B9A ble */
        r->a[0] -= 8u;                                 /* 0x095B9E subq */
        wr16(m, r->a[0], rd16(m, a4 + 0x46u));          /* 0x095BA0 move.w */
        r->d[0] = rd32(m, a4 + 0x60u);                  /* 0x095BA4 move.l */
        r->d[1] = rd32(m, a4 + 0x64u);                  /* 0x095BA8 move.l */
        r->d[0] -= rd32(m, a5 - 0x2968u);              /* 0x095BAC sub.l */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);     /* 0x095BB0 asr.l */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);     /* 0x095BB2 asr.l */
        r->d[2] = set_word(r->d[2], 0x100u);            /* 0x095BB4 move.w */
        r->d[3] = set_word(r->d[3], 8u);                /* 0x095BB8 move.w */
        r->d[2] = set_word(r->d[2], r->d[2] - rd16(m, a4 + 0x44u)); /* 0x095BBC sub.w */
        r->d[3] = (uint32_t)(8 * (int32_t)(int16_t)r->d[2]); /* 0x095BC0 muls.w */
        r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);     /* 0x095BC2 asr.l */
        r->d[0] = set_word(r->d[0], r->d[0] - r->d[3]);  /* 0x095BC4 sub.w */
        r->d[1] = set_word(r->d[1], r->d[1] - r->d[3]);  /* 0x095BC6 sub.w */
        r->d[0] &= 0xFFFF0FFFu;                         /* 0x095BC8 andi.w */
        r->d[1] &= 0xFFFF0FFFu;                         /* 0x095BCC andi.w */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[0]);                      /* 0x095BD0 move.w */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[1]);                      /* 0x095BD2 move.w */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x44u)); /* 0x095BD4 move.w */
        r->d[0] = set_word(r->d[0], r->d[0] << 8);       /* 0x095BD8 lsl.w */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x45u); /* 0x095BDA move.b */
        r->a[0] -= 2u;
        wr16(m, r->a[0], r->d[0]);                      /* 0x095BDE move.w */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x78u)); /* 0x095BE0 move.w */
        r->d[0] = set_word(r->d[0], rd16(m, 0x095CCAu + 2u * (int32_t)(int16_t)r->d[0])); /* 0x095BE4 move.w */
        r->a[2] = 0x0C7D76u;                            /* 0x095BEA lea */
        r->a[0] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[2] + 2u + (int16_t)r->d[0])); /* 0x095BF0 move.w */
    }

    const uint16_t frame = (uint16_t)(rd16(m, a4 + 0x78u) + 1u);
    wr16(m, a4 + 0x78u, frame);                         /* 0x095BF4 addq.w */
    wr16(m, a4 + 0x78u, frame & 3u);                     /* 0x095BF8 andi.w */
    r->a[7] += 4u;                                      /* 0x095BFE rts */
    return 0;
}
