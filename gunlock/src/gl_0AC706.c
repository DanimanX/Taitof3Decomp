/* ROM 0x0AC706: Interpolate sprite coordinates and queue the sequence of projected records. */
#include "gl_auto.h"

static void read_record(const f3mem_t *m, f3regs_t *r)
{
    uint32_t record = r->a[2];
    r->a[0] = rd32(m, record);                         /* 0x0AC744, 0x0AC75C, 0x0AC774, 0x0AC78C, 0x0AC7A4 */
    r->d[2] = set_word(r->d[2], rd16(m, record + 4u)); /* 0x0AC746, 0x0AC75E, 0x0AC776, 0x0AC78E, 0x0AC7A6 */
    r->d[5] = set_word(r->d[5], rd16(m, record + 6u)); /* 0x0AC748, 0x0AC760, 0x0AC778, 0x0AC790, 0x0AC7A8 */
    r->d[4] = set_word(r->d[4], rd16(m, record + 8u)); /* 0x0AC74A, 0x0AC762, 0x0AC77A, 0x0AC792, 0x0AC7AA */
    r->d[3] = set_word(r->d[3], rd16(m, record + 10u)); /* 0x0AC74C, 0x0AC764, 0x0AC77C, 0x0AC794, 0x0AC7AC */
    r->a[2] += 12u;
}

int Gl_0AC706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    r->d[0] = rd32(m, object + 0x68u);                /* 0x0AC706 */
    r->d[0] -= rd32(m, object + 0x60u);               /* 0x0AC70A */
    r->d[0] = (int32_t)r->d[0] / 24;                 /* 0x0AC70E */
    wr32(m, object + 0x70u, r->d[0]);                /* 0x0AC716 */
    r->d[0] = rd32(m, object + 0x6Cu);                /* 0x0AC71A */
    r->d[0] -= rd32(m, object + 0x64u);               /* 0x0AC71E */
    r->d[0] = (int32_t)r->d[0] / 24;                 /* 0x0AC722 */
    wr32(m, object + 0x74u, r->d[0]);                /* 0x0AC72A */
    wr32(m, object + 0x78u, 0u);                     /* 0x0AC72E */
    wr32(m, object + 0x7Cu, 0u);                     /* 0x0AC736 */
    r->a[2] = 0x0AED2Au;                             /* 0x0AC73E */

    for (unsigned entry = 0; entry < 4u; ++entry) {
        read_record(m, r);
        r->d[0] = set_word(r->d[0], rd16(m, object + 0x60u)); /* 0x0AC74E, 0x0AC766, 0x0AC77E, 0x0AC796 */
        r->d[1] = set_word(r->d[1], rd16(m, object + 0x64u)); /* 0x0AC752, 0x0AC76A, 0x0AC782, 0x0AC79A */
        push_long(m, r, 0x0AC75Cu + entry * 0x18u);   /* 0x0AC756, 0x0AC76E, 0x0AC786, 0x0AC79E */
        if (Gl_02EDCC(m, r) < 0)
            return -1;
    }

    for (;;) {
        read_record(m, r);
        r->d[0] = rd32(m, object + 0x70u);            /* 0x0AC7AE */
        wr32(m, object + 0x78u, rd32(m, object + 0x78u) + r->d[0]); /* 0x0AC7B2 */
        r->d[0] = set_word(r->d[0], rd16(m, object + 0x60u)); /* 0x0AC7B6 */
        r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, object + 0x78u)); /* 0x0AC7BA */
        r->d[1] = rd32(m, object + 0x74u);            /* 0x0AC7BE */
        wr32(m, object + 0x7Cu, rd32(m, object + 0x7Cu) + r->d[1]); /* 0x0AC7C2 */
        r->d[1] = set_word(r->d[1], rd16(m, object + 0x64u)); /* 0x0AC7C6 */
        r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, object + 0x7Cu)); /* 0x0AC7CA */
        if (r->a[2] > 0x0AEE6Eu)                    /* 0x0AC7CE–0x0AC7D4 */
            break;
        push_long(m, r, 0x0AC7A4u);                  /* 0x0AC79E */
        if (Gl_02EDCC(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                                   /* 0x0AC7D8 */
    return 0;
}
