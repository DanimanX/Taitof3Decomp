/* ROM 0x028F72: Append the final sprite list, sort active layers and yield to the scheduler. */
#include "gl_auto.h"

int Gl_028F72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t b = r->a[5];
    wr32(m, b + 0x31B2, 0x40B1B8); /* 0x028F72 */
    wr16(m, 0x40B6BC, 0xFFFF);      /* 0x028F7A */
    wr32(m, b + 0x36B8, 0x40B6BE); /* 0x028F82 */
    uint16_t key = rd16(m, b - 0x3EFC); /* 0x028F8A */
    if (!key || key >= 0x900) { /* 0x028F8E..0x028F94 */
        key = 0x8FF; /* 0x028F96 */
        wr16(m, b - 0x3EFC, key); /* 0x028F9A */
    }
    uint16_t index = r->d[7] + 1u; /* 0x028F9E */
    wr16(m, r->a[1], index); /* 0x028FA0 */
    wr16(m, r->a[1] + 2, key); /* 0x028FA2 */
    r->a[1] += 4;
    wr16(m, r->a[0], 1); /* 0x028FA4 */
    wr32(m, r->a[0] + 12, 0x40BBC2); /* 0x028FA8 */
    r->a[0] += 20; /* 0x028FB0 */
    wr16(m, 0x40BBC2, 0xFFFF); /* 0x028FB4 */
    wr32(m, b + 0x3BBE, 0x40BBC4); /* 0x028FBC */
    wr16(m, 0x40C0C8, 0xFFFF); /* 0x028FC4 */
    wr32(m, b + 0x40C4, 0x40C0CA); /* 0x028FCC */
    wr16(m, b - 0x291A, index); /* 0x028FD4 */
    wr32(m, b - 0x2918, r->a[1]); /* 0x028FD8 */
    wr32(m, b - 0x2914, r->a[0]); /* 0x028FDC */

    for (unsigned i = 0; i < 4; ++i) { /* 0x028FE0..0x029040 */
        uint32_t p = b - 0x46FC + 0x200*i;
        r->d[4+i] = (i << 16) | rd16(m, p);
        r->d[i] = rd8(m, p+8) ? rd32(m, p-24) : 0x7FFFFFFF;
    }
    for (unsigned i = 0; i < 3; ++i) /* 0x029044..0x029072 */
        for (unsigned j = i+1; j < 4; ++j)
            if ((int32_t)r->d[i] > (int32_t)r->d[j]) {
                for (unsigned k = 0; k <= 4; k += 4) {
                    uint32_t tmp = r->d[i+k];
                    r->d[i+k] = r->d[j+k];
                    r->d[j+k] = tmp;
                }
            }
    r->a[3] = 0xFFFFFFFFu; /* 0x029074 */
    r->a[2] = 0x7FFFFFFF; /* 0x029078 */
    r->a[0] = b + 0x45CC; /* 0x02907E */
    for (unsigned i = 0; i < 4; ++i) { /* 0x029082..0x0290A8 */
        if (r->d[i] == r->a[2]) continue;
        wr32(m, r->a[0], r->d[i]);
        wr32(m, r->a[0]+4, r->d[4+i]);
        r->a[0] += 8;
        ++r->a[3];
    }
    wr16(m, b+0x45CA, r->a[3]); /* 0x0290AA */
    push_word(m, r, 1); /* 0x0290AE */
    push_long(m, r, 0x0290B8); /* 0x0290B2 */
    r->pc = 0x0014F2;
    return 0;
}

/* 0x0290B8 (no capture reaches it yet, not counted). Resume after task switch. */
static inline int resume_layers(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t b = r->a[5];
    r->a[7] += 2; /* 0x0290B8 */
    push_long(m, r, 0x0290BE); /* 0x0290BA */
    if (Gl_029258(m, r) < 0) return -1;
    r->a[0] = rd32(m, b-0x7FF8); /* 0x0290BE */
    r->a[1] = r->a[0]+0x310; /* 0x0290C2 */
    wr32(m, b+0x6204, r->a[1]); /* 0x0290C6 */
    r->a[0] += 0x35E0; /* 0x0290CA */
    r->d[0] = set_word(r->d[0], rd16(m, b-0x291A)); /* 0x0290CE */
    if ((int16_t)r->d[0] >= 0) { /* 0x0290D2 */
        push_word(m, r, r->d[0]); /* 0x0290D6 */
        r->a[6] = b-0x2910; /* 0x0290D8 */
        for (;;) {
            uint32_t item = rd32(m, r->a[6]); /* 0x0290DC */
            r->a[6] += 4;
            int16_t off = rd16(m, 0x02E2AC + 2*(int16_t)(item >> 16)); /* 0x0290DE, 0x0290E0 */
            r->a[2] = b-0x26D0+off; /* 0x0290E6 */
            uint16_t tag = rd16(m, r->a[2]); /* 0x0290EC */
            r->a[2] += 2;
            r->d[0] = (item << 16) | tag;
            if (!tag) { /* 0x0290EE */
                static const unsigned regs[] = {4,5,2,3,6};
                for (unsigned i = 0; i < 5; ++i) { /* 0x02910E..0x029116 */
                    unsigned n = regs[i];
                    r->d[n] = set_word(r->d[n], rd16(m, r->a[2]));
                    r->a[2] += 2;
                }
                r->a[1] = rd32(m, r->a[2]); /* 0x029118 */
                r->a[2] += 4;
                push_long(m, r, 0x02911E); /* 0x02911A */
                r->pc = rd32(m, r->a[2]);
                return -1;
            } else if (tag == 2) { /* 0x0290F0, 0x0290F4 */
                static const int offsets[] = {-0x1CC4,-0x1A3E,-0x1998,-0x1492,
                    -0xA86,-0xF8C,0xE8C,-0x80,0x986};
                push_long(m, r, r->a[6]); /* 0x029180 */
                for (unsigned i = 0; i < 9; ++i) { /* 0x029182..0x0291C6 */
                    r->a[6] = b+offsets[i];
                    push_long(m, r, 0x02918A + i*8);
                    /* 0x0291D6..0x02920A dispatched by existing translation */
                    if (Gl_0291D6(m, r) < 0) return -1;
                }
            } else if (tag == 1) { /* 0x0290F8 */
                push_long(m, r, r->a[6]); /* 0x029128 */
                r->a[6] = rd32(m, r->a[2]+10); /* 0x02912A */
                push_long(m, r, r->a[6]); /* 0x02912E */
                push_long(m, r, 0x029134); /* 0x029130 */
                /* 0x02914A..0x02917E dispatched by existing translation */
                if (Gl_02914A(m, r) < 0) return -1;
                r->a[6] = rd32(m, r->a[7])+0x506; /* 0x029134, 0x029136 */
                r->a[7] += 4;
                push_long(m, r, 0x02913E); /* 0x02913A */
                if (Gl_02914A(m, r) < 0) return -1;
            } else {
                r->a[4] = rd32(m, r->a[2]+4); /* 0x0290FA */
                push_long(m, r, 0x029104); /* 0x0290FE */
                r->pc = rd32(m, r->a[2]+10);
                return -1;
            }
            r->a[6] = rd32(m, r->a[7]); /* 0x02913E, 0x0291CA */
            r->a[7] += 4;
            /* Shared loop tails 0x029104..0x02910A, 0x02911E..0x029124,
               0x029140..0x029146, 0x0291CC..0x0291D4 */
            uint16_t left = rd16(m, r->a[7])-1;
            wr16(m, r->a[7], left);
            if ((int16_t)left < 0) break;
        }
        r->a[7] += 2;
    }
    uint32_t slot = rd8(m,b-0x7FF3) ? 1 : 0; /* 0x02920C, 0x029210 */
    uint32_t ptr = b-0x1CD0+4*slot, floor = 0x600310+0x8000*slot;
    r->a[1] = rd32(m, ptr); /* 0x029212, 0x02922A */
    if (r->a[0] < floor) r->a[0] = floor; /* 0x029216..0x02921E, 0x02922E..0x029236 */
    wr32(m, ptr, r->a[0]); /* 0x029224, 0x029228, 0x02923C */
    while (r->a[1] < r->a[0]) { /* 0x029240..0x029252 */
        r->d[0] = 0;
        wr16(m, r->a[1], 0);
        r->a[1] += 16;
        wr16(m, r->a[1]-8, 0);
    }
    r->pc = 0x028D88; /* 0x029254 */
    return 0;
}
