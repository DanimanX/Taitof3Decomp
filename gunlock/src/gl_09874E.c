/* ROM 0x09874E: synthetic entry in the immediate at 0x09874C, update four spawn timers. */
#include "gl_auto.h"
/* ROM 0x047DEA: initialize an animation descriptor from the two script tables. */
static void init_anim(const f3mem_t *m, f3regs_t *r)
{
    uint32_t dst = r->a[3];
    wr16(m, dst, 0xFFFFu);                                       /* 0x047DEA */
    wr32(m, dst + 12u, rd32(m, 0x047ECCu + 4u * (int16_t)r->d[1])); /* 0x047DEE */
    uint32_t src = rd32(m, 0x047EECu + 4u * (int16_t)r->d[0]);   /* 0x047DF6 */
    wr32(m, dst + 8u, rd32(m, src));                             /* 0x047DFC */
    wr16(m, dst + 2u, rd16(m, src + 4u));                        /* 0x047E00 */
    r->a[0] = src + 6u;
    wr32(m, dst + 4u, r->a[0]);                                  /* 0x047E04 */
    r->a[7] += 4u;                                               /* 0x047E08 */
}

int Gl_09874E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    wr8(m, obj, rd8(m, obj) | 0x99u);                          /* 0x09874E */
    for (unsigned pass = 0; pass < 2; ++pass) {
        if (pass) {
            r->d[0] >>= 8;                                      /* 0x098764 */
            r->d[3] = set_word(r->d[3], r->d[3] + 25u);         /* 0x098766 */
            r->d[1] = (r->d[1] >> 3) | (r->d[1] << 29);         /* 0x09876A */
        }
        /* 0x098752..0x09875E and 0x09876C..0x098778 */
        r->d[2] = r->d[1] & 0xFFFF0003u;
        r->d[7] = (uint8_t)r->d[0];
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + r->d[2]));
        wr16(m, obj + 0x98u + 2u * r->d[7], r->d[3]);
    }
    wr32(m, obj + 0x60u, 0x098786u);                             /* 0x09877E */
    r->a[3] = obj + 0xC0u;                                       /* 0x098786 */
    r->d[7] = 0;                                                 /* 0x09878A */
    do {
        uint32_t i = r->d[7], src = r->a[3];
        uint32_t timer = obj + 0x98u + 2u * i;
        int16_t count = (int16_t)rd16(m, timer);                 /* 0x09878C */
        if (count < 0)                                           /* 0x098792 */
            goto next;
        if (!count && (int16_t)rd16(m, src) >= 0) {             /* 0x098796..0x09879C */
            wr16(m, src, 0xFFFFu);                               /* 0x0987A0 */
            r->d[6] = 0x40u * i;                                 /* 0x0987A4..0x0987AC */
            uint32_t dst = obj + 0x200u + r->d[6];
            r->a[2] = dst;                                       /* 0x0987AE */
            wr8(m, dst, 1u);                                     /* 0x0987B0 */
            uint32_t seed = rd32(m, r->a[5] - 0x7F0Au);          /* 0x0987B4 */
            wr8(m, dst + 1u, 0x20u + ((seed >> i) & 7u));        /* 0x0987B8..0x0987C2 */
            wr16(m, dst + 2u, rd16(m, src + 0x1Eu));            /* 0x0987C6 */
            wr16(m, dst + 6u, rd16(m, src + 0x18u));            /* 0x0987CC */
            uint16_t angle = rd16(m, src + 0x16u) + 0x2000u - rd16(m, dst + 6u);
            wr16(m, dst + 4u, angle & 0x3FFFu);                  /* 0x0987D2..0x0987E2 */
            wr8(m, dst + 14u, rd8(m, src + 0x45u));              /* 0x0987E6 */
            wr16(m, dst + 8u, rd16(m, src + 0x1Au));             /* 0x0987EC..0x0987F0 */
            wr16(m, dst + 10u, rd16(m, 0x09A454u + 2u * i));     /* 0x0987F4 */
            wr32(m, dst + 16u, rd32(m, obj + 0x18u));            /* 0x0987FC */
            wr32(m, dst + 20u, rd32(m, obj + 0x1Cu));            /* 0x098802 */
            r->d[0] = rd32(m, src + 0x30u) + rd32(m, obj + 8u)
                    + rd32(m, 0x099520u + 8u * i);               /* 0x098808..0x09881E */
            r->d[1] = rd32(m, src + 0x34u) + rd32(m, obj + 12u)
                    + rd32(m, 0x099524u + 8u * i);
            wr32(m, dst + 0x18u, r->d[0]);                       /* 0x098824 */
            wr32(m, dst + 0x1Cu, r->d[1]);                       /* 0x098828 */
            wr32(m, dst + 0x20u, 0u);                            /* 0x09882C */
            wr16(m, dst + 12u, rd16(m, src + 0x14u));           /* 0x098830 */
            if (!rd16(m, obj + 0x94u)) {                         /* 0x098836..0x09883A */
                r->d[0] = set_word(r->d[0], 0u);                 /* 0x09883C */
                r->d[1] = set_word(r->d[1], 6u);                 /* 0x098840 */
                push_long(m, r, src);                            /* 0x098844 */
                r->a[3] = dst + 0x30u;                           /* 0x098846 */
                push_long(m, r, 0x098850u);                      /* 0x09884A */
                init_anim(m, r);
                r->a[3] = rd32(m, r->a[7]);                      /* 0x098850 */
                r->a[7] += 4u;                                   /* 0x098852 */
            } else {
                wr8(m, dst + 1u, 5u);                            /* 0x098854 */
            }
        }
        wr16(m, timer, rd16(m, timer) - 1u);                     /* 0x09885A */
next:
        r->a[3] += 0x50u;                                       /* 0x098860 */
        ++r->d[7];                                              /* 0x098864 */
    } while (r->d[7] != 4u);                                    /* 0x098866..0x09886A */
    r->pc = rd32(m, r->a[7]);                                   /* 0x09886E */
    r->a[7] += 4u;
    return 0;
}
