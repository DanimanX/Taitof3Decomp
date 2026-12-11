/* ROM 0x09901C: Copy four pairs of table coordinates into component records. */
#include "gl_auto.h"

int Gl_09901C(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0xC0u;  /* 0x09901C */
    r->a[1] = 0x099076u;        /* 0x099020 */
    uint16_t offset = (uint16_t)(r->d[0] << 5); /* 0x099024 */
    r->a[1] += (int16_t)offset; /* 0x099026 */
    r->d[0] = set_word(r->d[0], 3u);     /* 0x099028 */
    do {
        wr32(m, r->a[0] + 0xCu, rd32(m, r->a[1]));  /* 0x09902C */
        r->a[1] += 4u;
        wr32(m, r->a[0] + 0x10u, rd32(m, r->a[1])); /* 0x099030 */
        r->a[1] += 4u;
        r->a[0] += 0x50u;      /* 0x099034 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x099038 */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->a[7] += 4u;             /* 0x09903C */
    return 0;
}
