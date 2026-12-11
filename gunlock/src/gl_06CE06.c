/* ROM 0x06CE06: Follow the parent position with lateral and depth offsets when enabled. */
#include "gl_auto.h"

int Gl_06CE06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    if (rd8(m, object + 0x40u) != 0u) {         /* 0x06CE06..0x06CE0A */
        uint32_t parent = rd32(m, object + 0x60u);
        r->d[0] = rd32(m, parent + 8u);          /* 0x06CE0C */
        r->d[1] = rd32(m, parent + 0xCu);        /* 0x06CE14 */
        r->d[2] = rd32(m, parent + 0x10u);       /* 0x06CE1C */
        r->d[0] += rd32(m, object + 0x64u);      /* 0x06CE24 */
        r->d[1] += rd32(m, object + 0x68u);      /* 0x06CE28 */
        if (r->d[2] != 0u)                     /* 0x06CE2C..0x06CE2E */
            r->d[2] += 0x100u;                  /* 0x06CE30 */
        wr32(m, object + 8u, r->d[0]);           /* 0x06CE36 */
        wr32(m, object + 0xCu, r->d[1]);         /* 0x06CE3A */
        wr32(m, object + 0x10u, r->d[2]);        /* 0x06CE3E */
    }
    r->a[7] += 4u;                              /* 0x06CE42 */
    return 0;
}
