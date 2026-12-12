/* ROM 0x08342C: synthetic entry in the displacement of 0x08342A.
 * Select player coordinates and advance the object's action timer. */
#include "gl_auto.h"

int Gl_08342C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5], obj = r->a[4];
    wr8(m, r->a[1], rd8(m, r->a[1]) & r->d[5]);             /* 0x08342C */
    unsigned index = r->d[5] & 3u;                          /* 0x08342E */
    uint16_t target = rd16(m, 0x08343Cu + index * 2u);       /* 0x083432 */
    r->d[5] = set_word(r->d[5], target);
    if (target != 0xCAu) {                                   /* 0x083436..0x083438 */
        r->d[2] = rd32(m, base - 0x34E4u);                   /* 0x083444, 0x08345C, 0x083508 */
        r->d[3] = set_word(r->d[3], rd16(m, base - 0x34C6u)); /* 0x083448, 0x083460, 0x08350C */
        int second;
        switch (target) {
        case 8: second = rd16(m, base - 0x34ECu) != 0; break; /* 0x08344C..0x083450 */
        case 0x20: second = rd16(m, base - 0x34ECu) == 0; break; /* 0x083464..0x083468 */
        case 0xCC: second = (r->d[3] - 8u) & 0x8000u; break; /* 0x083510..0x083514 */
        default: return -1;
        }
        if (second) {
            r->d[2] = rd32(m, base - 0x33E4u);               /* 0x083452, 0x08346A, 0x083518 */
            r->d[3] = set_word(r->d[3], rd16(m, base - 0x33C6u)); /* 0x083456..0x08345A, 0x08346E, 0x08351C */
        }
        if (!((r->d[3] - 8u) & 0x8000u) &&                   /* 0x083472..0x083476, 0x083520..0x083524 */
            rd8(m, obj + 0xE9u)) {                           /* 0x08347A..0x08347E */
            uint16_t timer = rd16(m, obj + 0xA4u);
            if (!((timer - 10u) & 0x8000u)) return -1;       /* 0x083482..0x083488: 0x08352A untested */
            wr16(m, obj + 0xA4u, timer + 1u);                /* 0x08348C */
        }
    }
    r->a[7] += 4u;                                           /* 0x083490, 0x083506, 0x083528 */
    return 0;
}
