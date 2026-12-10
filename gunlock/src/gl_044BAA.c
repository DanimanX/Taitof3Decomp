/* ROM 0x044BAA: allocate a group-11 object and attach its routine and record. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate an object by scanning the slots in alternating directions. */
static void allocate_object(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);                                      /* 0x03A3B8 */
    const uint32_t scan_flag = r->a[5] + 0x6209u;
    const uint8_t flag = (uint8_t)~rd8(m, scan_flag);                /* 0x03A3BA */
    wr8(m, scan_flag, flag);
    const int reverse = (flag & 0x80u) != 0u;                      /* 0x03A3BE */
    const uint32_t first = 0x414208u;                              /* 0x03A3C0 */
    const uint32_t end = 0x418A08u;                                /* 0x03A3DE */
    r->a[1] = 0;
    for (unsigned i = 0; i < 48; ++i) {                           /* 0x03A3C6/0x03A3E4 */
        const uint32_t slot = reverse ? end - (i + 1u) * 0x180u   /* 0x03A3E8 */
                                      : first + i * 0x180u;       /* 0x03A3CE */
        if (rd16(m, slot) != 0u)                                  /* 0x03A3CA/0x03A3CC/0x03A3D2; 0x03A3EC/0x03A3EE/0x03A3F0 */
            continue;

        r->a[1] = slot;
        const uint16_t group = (uint16_t)r->d[3];
        wr16(m, slot, group);                                     /* 0x03A3FC */
        wr32(m, slot + 4u, rd32(m, 0x3904Cu + (int16_t)group * 4u)); /* 0x03A3FE */
        wr32(m, slot + 8u, r->d[0]);                              /* 0x03A406 */
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);                           /* 0x03A40C */
        wr32(m, slot + 0x3Cu, 0u);                                /* 0x03A410 */
        wr16(m, slot + 0x34u, 0u);                                /* 0x03A414 */
        wr16(m, slot + 0x3Au, 0u);                                /* 0x03A418 */
        wr16(m, slot + 0x24u, 0x7FFu);                            /* 0x03A41C */
        wr16(m, slot + 0x26u, 0x7FFu);                            /* 0x03A422 */
        break;
    }
    /* Exhausted scans clear A1 at 0x03A3D8/0x03A3F6. */
    r->d[7] = rd32(m, r->a[7]);                                   /* 0x03A3D6/0x03A3F4/0x03A428 */
    r->a[7] += 8u;                                               /* 0x03A3DA/0x03A3DC; 0x03A3F8/0x03A3FA; 0x03A42A/0x03A42C */
}

int Gl_044BAA(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = rd32(m, r->a[4] + 0x46u);                         /* 0x044BAA */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[3]);               /* 0x044BAE */
    r->d[3] = 11u;                                               /* 0x044BB0 */
    push_long(m, r, 0x044BB8u);                                  /* 0x044BB2 */
    allocate_object(m, r);
    if (r->a[1] != 0u) {                                         /* 0x044BB8 */
        wr32(m, r->a[1] + 0x64u, r->a[0]);                      /* 0x044BBA */
        wr32(m, r->a[1] + 0x60u, r->a[2]);                      /* 0x044BBE */
    }
    r->a[7] += 4u;                                               /* 0x044BC2 */
    return 0;
}
