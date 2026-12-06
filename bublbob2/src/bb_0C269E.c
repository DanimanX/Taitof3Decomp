/* ROM 0x0C269E: start an attack when its timer and target distance permit.
 * Fixed: 0x042694 extra-args read at SP+0x12, and Bb_0431AE's d0 = velocity movem slot (SP-0x2C). */
#include "bb_auto.h"

/* ROM 0x042694: dispatch the effect constructor indexed by the stack ID. */
static int spawn_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t saved_d[5], saved_a[3], saved_a6 = r->a[6];
    for (unsigned i = 0; i < 5; ++i)
        saved_d[i] = r->d[i];
    for (unsigned i = 0; i < 3; ++i)
        saved_a[i] = r->a[i];
    push_movem(m, r, 0x471Fu);                               /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                             /* 0x042698 */
    uint16_t id = rd16(m, sp + 4u);                         /* 0x04269C */
    r->d[0] = set_word(r->d[0], id);
    uint32_t entry = 0x0426DEu + (uint32_t)((int16_t)id * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, entry);                               /* 0x0426A4 */
    r->a[0] = entry + 4u;
    r->d[1] = rd32(m, sp + 14u);                            /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                            /* 0x0426AA */
    r->a[2] = sp + 0x12u;                                  /* 0x0426AE ($36(a7) after the 36-byte movem) */
    uint16_t extra = rd16(m, r->a[2]);                      /* 0x0426B2-0x0426BA */
    r->a[2] += 2u;
    r->d[3] = set_word(r->d[3], extra - 1u);
    r->d[4] = set_word(r->d[4], 0x12u);
    /* 0x0426BC (no capture reaches it yet, not counted): forward extra stack words. */
    if (extra != 0u) {
        r->a[2] += 2u + (uint32_t)((int16_t)(extra - 1u) * 2); /* 0x0426BC */
        do {
            r->a[2] -= 2u;
            push_word(m, r, rd16(m, r->a[2]));              /* 0x0426C0 */
            r->d[4] = set_word(r->d[4], r->d[4] + 2u);      /* 0x0426C2 */
        } while (--extra != 0u);                           /* 0x0426C4 */
        r->d[3] = set_word(r->d[3], 0xFFFFu);
    }
    push_long(m, r, r->a[6]);                                /* 0x0426C8 */
    push_long(m, r, r->a[1]);                                /* 0x0426CA */
    push_long(m, r, r->d[1]);                                /* 0x0426CC */
    push_long(m, r, r->d[2]);                                /* 0x0426CE */
    push_word(m, r, id);                                    /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                             /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x0C451Cu || Bb_0C451C(m, r) < 0)
        return -1;
    /* 0x0C4600: Bb_0431AE (translated elsewhere) saves d0 = the velocity at
     * SP-0x2C; that C omits the store, so write the same slot here. */
    if (rd32(m, r->a[7] - 0x20u) != 0u) {
        uint32_t parent = saved_a6;
        uint32_t index = (uint32_t)(int32_t)(int16_t)rd16(m, parent + 0x4Cu); /* 0x0C45C2 */
        uint32_t vel = rd32(m, 0x0001BCE0u + index * 4u) + 0x00020000u; /* 0x0C45C6-0x0C45CE */
        if (rd8(m, parent + 3u) & 1u)          /* 0x0C45D4-0x0C45DC */
            vel = 0u - vel;
        wr32(m, r->a[7] - 0x30u, vel);         /* 0x0431AE movem.l d0 save */
    }
    for (unsigned i = 0; i < 5; ++i)
        r->d[i] = saved_d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved_a[i];
    r->a[6] = saved_a6;                                     /* 0x0426D6-0x0426D8 */
    r->a[7] = sp + 4u;                                      /* 0x0426DC */
    return 0;
}

int Bb_0C269E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], target = r->a[0];
    if (rd8(m, enemy + 0x6Du) == 0u) {                      /* 0x0C269E-0x0C26A2 */
        uint16_t timer = rd16(m, enemy + 0x62u) - 1u;        /* 0x0C26A4 */
        wr16(m, enemy + 0x62u, timer);
        if (timer & 0x8000u) {                              /* 0x0C26A8 */
            timer = rd16(m, enemy + 0x78u);                  /* 0x0C26AA */
            r->d[0] = set_word(r->d[0], timer);
            wr16(m, enemy + 0x62u, timer);                   /* 0x0C26AE */

            uint16_t dy = rd16(m, enemy + 0xAu) - rd16(m, target + 0xAu); /* 0x0C26B2-0x0C26B6 */
            if (dy & 0x8000u) dy = 0u - dy;                 /* 0x0C26BA-0x0C26BC */
            uint16_t dx = rd16(m, enemy + 6u) - rd16(m, target + 6u); /* 0x0C26BE-0x0C26C2 */
            if (dx & 0x8000u) dx = 0u - dx;                 /* 0x0C26C6-0x0C26C8 */
            r->d[0] = set_word(r->d[0], dy);
            r->d[1] = set_word(r->d[1], dx);
            if ((int16_t)dy <= 0x40 && (dy != 0u || (int16_t)dx > 0x40) &&
                !(rd8(m, enemy + 2u) & 0x80u)) {            /* 0x0C26CA-0x0C26E2 */
                wr8(m, enemy + 0x6Du, 1u);                  /* 0x0C26E4 */
                wr32(m, enemy + 0x2Au, 0x0C2028u);          /* 0x0C26EA */
                wr16(m, enemy + 0x2Eu, 0u);                 /* 0x0C26F2 */
                push_word(m, r, 0u);                        /* 0x0C26F6 */
                push_long(m, r, rd32(m, enemy + 6u));       /* 0x0C26FA */
                push_long(m, r, rd32(m, enemy + 0xAu));     /* 0x0C26FE */
                push_long(m, r, enemy);                    /* 0x0C2702 */
                push_word(m, r, 0x1Eu);                     /* 0x0C2704 */
                push_long(m, r, 0x0C270Eu);                 /* 0x0C2708 */
                if (spawn_effect(m, r) < 0)
                    return -1;
                r->a[7] += 16u;                             /* 0x0C270E */
            }
        }
    }
    r->a[7] += 4u;                                          /* 0x0C2712 */
    return 0;
}
