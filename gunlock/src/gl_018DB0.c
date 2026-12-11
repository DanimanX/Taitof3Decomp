/* ROM 0x018DB0: start the companion task, draw the initial tiles and activate the scrolling layer. */
#include "gl_auto.h"

/* ROM 0x018DF4: run the layer update with a temporarily limited scroll speed. */
static int update_layer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t speed_addr = r->a[5] - 0x2954u;
    int32_t speed = (int32_t)rd32(m, speed_addr);
    uint32_t layer = r->a[4];

    push_long(m, r, (uint32_t)speed);                           /* 0x018DF4 */
    if (speed > 0xC0) {                                        /* 0x018DF8, 0x018E00 */
        r->d[0] = (uint32_t)(((speed - 0xC0) >> 3) + 0xC0);    /* 0x018E02..0x018E0E */
        wr32(m, speed_addr, r->d[0]);                           /* 0x018E14 */
    }

    push_long(m, r, 0x018E1Eu);                                /* 0x018E18 */
    if (Gl_012B24(m, r) < 0)
        return -1;
    push_long(m, r, 0x018E24u);                                /* 0x018E1E */
    int16_t delta = (int16_t)(rd16(m, layer + 0x18u) -
                              rd16(m, layer + 0x1Au));          /* 0x01310A, 0x01310E */
    r->d[0] = set_word(r->d[0], (uint16_t)delta);
    if (delta >= 0x40) {                                       /* 0x013112, 0x013116 */
        if (Gl_01311A(m, r) < 0)                               /* 0x01311A */
            return -1;
    } else {
        /* 0x013118 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                         /* 0x013118 */
    }
    wr32(m, speed_addr, rd32(m, r->a[7]));                     /* 0x018E24 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                             /* 0x018E28 */
    return 0;
}

int Gl_018DB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];

    push_long(m, r, 0x018E90u);                          /* 0x018DB0 */
    push_word(m, r, 1u);                                 /* 0x018DB6 */
    push_long(m, r, 0x018DC0u);                          /* 0x018DBA */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                      /* 0x018DC0 */

    r->d[1] = 0x1Eu;                                    /* 0x018DC2 */
    r->d[0] = set_word(r->d[0], 0x2804u);                /* 0x018DC4 */
    r->a[0] = 0x018046u;                                /* 0x018DC8 */
    push_long(m, r, 0x018DD0u);                          /* 0x018DCC */
    if (Gl_002C50(m, r) < 0)
        return -1;
    push_long(m, r, 0x018DD6u);                          /* 0x018DD0 */
    if (Gl_013024(m, r) < 0)
        return -1;

    wr16(m, layer + 0x16u, 0x0106u);                     /* 0x018DD6 */
    r->d[0] = 0x00050000u;                               /* 0x018DDC */
    r->d[1] = set_word(r->d[1], 0xD556u);                /* 0x018DE2 */
    r->a[0] = 0x018E2Au;                                /* 0x018DE6 */
    push_long(m, r, 0x018DEEu);                          /* 0x018DEA */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, layer, 0x018DF4u);                           /* 0x018DEE */
    return update_layer(m, r);                          /* 0x018DF4 fallthrough */
}
