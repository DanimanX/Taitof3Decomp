/* ROM 0x028EDE: Finish list initialization, sort active layers and yield. */
#include "gl_auto.h"

int Gl_028EDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d, b = a[5];
    wr32(m, b+0x1D9A, 0x409DA0);                       /* 0x028EDE */
    wr16(m, 0x40A2A4, 0xFFFF);                         /* 0x028EE6 */
    wr32(m, b+0x22A0, 0x40A2A6);                       /* 0x028EEE */
    for (unsigned i = 0; i < 3; ++i) {
        /* 0x028EF6..0x028F06, 0x028F40..0x028F50, 0x028F8A..0x028F9A */
        uint32_t slot = b-0x42FC+0x200*i;
        uint16_t value = rd16(m, slot);
        if (!value || value >= 0x900) {
            value = 0x8FF;
            wr16(m, slot, value);
        }
        /* 0x028F0A..0x028F1C, 0x028F54..0x028F66, 0x028F9E..0x028FB0 */
        d[7] = set_word(d[7], d[7]+1);
        wr16(m, a[1], d[7]);
        wr16(m, a[1]+2, value);
        a[1] += 4;
        uint32_t head = 0x40A7AA + i*0xA0C;
        wr16(m, a[0], 1);
        wr32(m, a[0]+12, head);
        a[0] += 20;
        /* 0x028F20..0x028F38, 0x028F6A..0x028F82, 0x028FB4..0x028FCC */
        for (unsigned j = 0; j < 2; ++j, head += 0x506) {
            wr16(m, head, 0xFFFF);
            wr32(m, b + (head-0x408004), head+2);
        }
    }
    wr16(m, b-0x291A, d[7]);                           /* 0x028FD4 */
    wr32(m, b-0x2918, a[1]);                           /* 0x028FD8 */
    wr32(m, b-0x2914, a[0]);                           /* 0x028FDC */
    for (unsigned i = 0; i < 4; ++i) {                /* 0x028FE0..0x029040 */
        uint32_t slot = b-0x46FC+0x200*i;
        d[4+i] = (i<<16) | rd16(m, slot);
        d[i] = rd8(m, slot+8) ? rd32(m, slot-24) : 0x7FFFFFFF;
    }
    for (unsigned i = 0; i < 3; ++i)                  /* 0x029044..0x029072 */
        for (unsigned j = i+1; j < 4; ++j)
            if ((int32_t)d[i] > (int32_t)d[j]) {
                uint32_t tmp = d[i];
                d[i] = d[j]; d[j] = tmp;
                tmp = d[i+4]; d[i+4] = d[j+4]; d[j+4] = tmp;
            }
    a[3] = 0xFFFFFFFFu;                                /* 0x029074 */
    a[2] = 0x7FFFFFFF;                                 /* 0x029078 */
    a[0] = b+0x45CC;                                   /* 0x02907E */
    for (unsigned i = 0; i < 4; ++i) {                /* 0x029082..0x0290A8 */
        if (d[i] == a[2]) continue;
        wr32(m, a[0], d[i]);
        wr32(m, a[0]+4, d[i+4]);
        a[0] += 8;
        ++a[3];
    }
    wr16(m, b+0x45CA, a[3]);                           /* 0x0290AA */
    push_word(m, r, 1);                                /* 0x0290AE */
    push_long(m, r, 0x0290B8u);                        /* 0x0290B2 */
    return Gl_0014F2(m, r);
}
