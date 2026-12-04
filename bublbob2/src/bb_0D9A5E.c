#include "bb_auto.h"

/* ROM 0x0D9A5E: classify the target's position and update the enemy's decision timer. */
int Bb_0D9A5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], target = rd32(m, a6 + 0x7Cu);
    r->a[0] = target;                                /* 0x0D9A5E */
    if (rd8(m, a6 + 0x6Du) != 3u) {                  /* 0x0D9A62-0x0D9A68 */
        uint16_t dy = (uint16_t)(rd16(m, target + 0xAu) - rd16(m, a6 + 0xAu)); /* 0x0D9A6A-0x0D9A6E */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | dy;
        if (dy == 0u) {                              /* 0x0D9A72 */
            wr8(m, a6 + 0x6Au, 0u);                 /* 0x0D9A74 */
            wr8(m, a6 + 0x64u, 0u);                 /* 0x0D9A78 */
            wr8(m, a6 + 0x6Du, 2u);                 /* 0x0D9A7C-0x0D9A82 */
        } else if (dy & 0x8000u) {                   /* 0x0D9A84-0x0D9A86 */
            wr8(m, a6 + 0x6Du, 0u);                 /* 0x0D9A88-0x0D9A8C */
        } else {
            wr8(m, a6 + 0x64u, 0u);                 /* 0x0D9A8E */
            wr8(m, a6 + 0x6Du, 1u);                 /* 0x0D9A92 */
        }
        if ((int16_t)dy >= 0 && (int16_t)dy <= 0x28) { /* 0x0D9A8C, 0x0D9A98-0x0D9A9C */
            uint16_t dx = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, target + 6u)); /* 0x0D9A9E-0x0D9AA2 */
            if (dx & 0x8000u)
                dx = (uint16_t)(0u - dx);            /* 0x0D9AA6-0x0D9AA8 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | dx;
            if ((int16_t)dx >= 0x50) {               /* 0x0D9AAA-0x0D9AAE */
                wr8(m, a6 + 0x6Du, 3u);             /* 0x0D9AB0 */
                wr8(m, a6 + 0x70u, 0u);             /* 0x0D9AB6 */
                wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & 0xFEu); /* 0x0D9ABA */
                wr32(m, a6 + 0x26u, 0x0D9828u);    /* 0x0D9AC0 */
                wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x0D9AC8 */
                wr16(m, a6 + 0x2Eu, 0u);            /* 0x0D9ACE */
                wr16(m, a6 + 0x6Eu, rd16(m, 0x0D9F42u)); /* 0x0D9AD2 index suppressed */
                goto done;                          /* 0x0D9ADC */
            }
        }
    }
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);
    wr16(m, a6 + 0x60u, timer);                       /* 0x0D9ADE */
    if (timer & 0x8000u) {                            /* 0x0D9AE2 */
        timer = rd16(m, a6 + 0x7Au);                 /* 0x0D9AE4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | timer;
        wr16(m, a6 + 0x60u, timer);                   /* 0x0D9AE8 */
        wr8(m, a6 + 0x64u, 0u);                      /* 0x0D9AEC */
        wr8(m, a6 + 0x67u, rd8(m, a6 + 0x67u) ^ 1u); /* 0x0D9AF0 */
    }
done:
    r->a[7] += 4u;                                   /* 0x0D9AF6 */
    return 0;
}
