/* ROM 0x0A9424: initialize the ship and queue its first frame up to the task yield. */
#include "gl_auto.h"

/* ROM 0x0B562A: check whether sound dispatch is enabled. */
static int sound_gate(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    if (((int8_t)rd8(m, base - 0x5D1Cu) < 0 ||               /* 0x0B562A..0x0B562E */
         (rd8(m, base - 0x5D50u) && rd8(m, base - 0x5CF7u))) /* 0x0B5630..0x0B563A */
        && (int8_t)rd8(m, base - 0x7F5Cu) >= 0)              /* 0x0B563E..0x0B5642 */
        return -1; /* 0x0B5644 sound dispatch */
    r->a[7] += 4u;                                           /* 0x0B563C */
    return 0;
}

int Gl_0A9424(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    push_word(m, r, 0x38u);                                  /* 0x0A9424 */
    push_long(m, r, 0x0A942Eu);                              /* 0x0A9428 */
    if (sound_gate(m, r) < 0) return -1;
    r->a[7] += 2u;                                           /* 0x0A942E */
    wr32(m, 0x4000C4u, 0);                                   /* 0x0A9430 */
    wr32(m, base - 0x2954u, 0xFFE00000u);                    /* 0x0A943A */
    wr16(m, base - 0x292Au, 0);                              /* 0x0A9442 */
    push_long(m, r, 0x0A944Eu);                              /* 0x0A9448 */
    if (Gl_02E3AC(m, r) < 0) return -1;
    push_long(m, r, 0x0A9540u);                              /* 0x0A944E */
    push_word(m, r, 1);                                      /* 0x0A9454 */
    push_long(m, r, 0x0A945Eu);                              /* 0x0A9458 */
    if (Gl_001638(m, r) < 0) return -1;
    r->a[7] += 6u;                                           /* 0x0A945E */
    r->d[0] = set_word(r->d[0], rd16(m, base - 0x2968u));    /* 0x0A9460 */
    r->d[1] = set_word(r->d[1], rd16(m, base - 0x2964u) + 0x20u); /* 0x0A9464..0x0A9468 */
    r->d[2] = set_word(r->d[2], rd16(m, base - 0x2960u));    /* 0x0A946C */
    r->d[1] = set_word(r->d[1], r->d[1] - 5u);               /* 0x0A9470 */
    push_long(m, r, 0x0A9478u);                              /* 0x0A9472 */
    if (Gl_0A94C6(m, r) < 0) return -1;
    push_word(m, r, 1);                                      /* 0x0A9478 */
    push_long(m, r, 0x0A9482u);                              /* 0x0A947C */
    r->pc = 0x0014F2u;
    return 0;
}
