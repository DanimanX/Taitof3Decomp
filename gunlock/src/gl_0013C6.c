/* ROM 0x0013C6: draw full and partial diagnostic meter tiles, then clear unused tiles. */
#include "gl_auto.h"

int Gl_0013C6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t units = (uint16_t)r->d[2];
    uint16_t remaining_tiles = (uint16_t)r->d[7];

    while (units >= 8u) {                              /* 0x0013C6, 0x0013CA */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xF0u;    /* 0x0013CC */
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x0013D0 */
        r->a[0] += 0x80u;                              /* 0x0013D2 */
        units -= 8u;                                   /* 0x0013D6 */
        if (remaining_tiles-- == 0u)                  /* 0x0013D8 */
            goto done;                                 /* 0x0013DC */
    }

    if (units != 0u) {                                 /* 0x0013DE, 0x0013E0 */
        units += 0xF0u;                                /* 0x0013E2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)units; /* 0x0013E6 */
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x0013E8 */
        r->a[0] += 0x80u;                              /* 0x0013EA */
        if (remaining_tiles-- == 0u)                   /* 0x0013EE */
            goto done;                                 /* 0x0013F2 */
    }

    r->d[1] = 0u;                                      /* 0x0013F4 */
    do {
        wr16(m, r->a[0], 0u);                         /* 0x0013F6 */
        r->a[0] += 0x80u;                              /* 0x0013F8 */
    } while (remaining_tiles-- != 0u);                 /* 0x0013FC */

done:
    r->d[2] = (r->d[2] & 0xFFFF0000u) | units;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | remaining_tiles;
    r->a[7] += 4u;                                     /* 0x001400 */
    return 0;
}
