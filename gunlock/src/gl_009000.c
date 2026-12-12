/* ROM 0x009000: Read the first input record and yield the task. */
#include "gl_auto.h"

int Gl_009000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t b = r->a[5], *d = r->d;
    r->a[2] = rd32(m, r->a[7]);                       /* 0x009000 */
    r->a[7] += 4;
    d[6] = 0xFFFFFFFFu;                               /* 0x009002 */
    wr32(m, b-0x7F06, rd32(m, b-0x7F0A));            /* 0x009004 */
    wr32(m, b-0x7F0A, 0);                             /* 0x00900A */
    wr16(m, b-0x7F62, 0);                             /* 0x00900E */
    wr16(m, b-0x7F60, 0);                             /* 0x009012 */
    d[0] = 0xFFFFFFFFu;                               /* 0x009016 */
    wr8(m, b-0x7F64, 0xFF);                           /* 0x009018 */
    wr16(m, b-0x7F68, 0xFFFF);                        /* 0x00901C */
    d[4] |= 0xFF;                                     /* 0x009020 */
    uint8_t input = rd8(m, r->a[2]++);                /* 0x009022 */
    d[6] = 0xFFFFFF00u | input;
    d[5] = rd8(m, r->a[2]++);                         /* 0x009024, 0x009026 */
    if (!rd8(m, b-0x5D1A) && !(input & 0x80))         /* 0x009028..0x009032 */
        return -1;                                    /* 0x009034: Gl_026BFA unavailable */
    wr8(m, b-0x7F68, d[4]);                           /* 0x009040 */
    wr8(m, b-0x7F67, input);                          /* 0x009044 */
    d[0] &= 0xFFFFFF00u;                              /* 0x009048, 0x00904A */
    d[1] = (d[1] & 0xFFFFFF00u) | input;              /* 0x00904C, 0x00904E */
    wr8(m, b-0x7F64, input);                          /* 0x009050 */
    d[4] = (d[4] & 0xFFFFFF00u) | input;              /* 0x009054 */
    wr16(m, b-0x5CF0, 3);                             /* 0x009056 */
    if (rd16(m, b-0x5CEE) == 3) {                     /* 0x00905C, 0x009062 */
        wr16(m, b-0x346A, 0x500);                     /* 0x009064 */
        wr16(m, b-0x3452, 3);                         /* 0x00906A */
    }
    push_word(m, r, 1);                                /* 0x009070 */
    push_long(m, r, 0x00907Au);                        /* 0x009074 */
    return Gl_0014F2(m, r);
}
