/* ROM 0x00C7B0: snapshot input words into object +0x66/+0x68 and shift two
 * 222-byte history buffers at +0x70/+0x74 by one byte, inserting the new low
 * bytes at index 0. */
#include "kk_auto.h"

int Kk_00C7B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0w;

    if (rd16(m, a2 + 0x14u) == 6u) {              /* 0x00C7B0..0x00C7B6 */
        wr16(m, a2 + 0x66u, rd16(m, a5 + 0x138Au)); /* 0x00C7B8 */
        wr16(m, a2 + 0x68u, rd16(m, a5 + 0x138Eu)); /* 0x00C7BE */
    } else {                                       /* 0x00C7C4..0x00C7CC (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x66u, rd16(m, a5 + 0x138Cu));
        wr16(m, a2 + 0x68u, rd16(m, a5 + 0x1390u));
    }

    d0w = 0x00DCu;                                 /* 0x00C7D2 */
    a0 = rd32(m, a2 + 0x70u) + 0x00DCu;            /* 0x00C7D6, 0x00C7DE */
    a1 = rd32(m, a2 + 0x74u) + 0x00DCu;            /* 0x00C7DA, 0x00C7E2 */
    do {                                           /* 0x00C7E6..0x00C7F2 */
        wr8(m, a0 + 1u, rd8(m, a0));               /* 0x00C7E6 */
        wr8(m, a1 + 1u, rd8(m, a1));               /* 0x00C7EA */
        a0 -= 1u;                                  /* 0x00C7EE */
        a1 -= 1u;                                  /* 0x00C7F0 */
    } while (d0w-- != 0u);                         /* 0x00C7F2 dbra */

    a0 = rd32(m, a2 + 0x70u);                      /* 0x00C7F6 */
    a1 = rd32(m, a2 + 0x74u);                      /* 0x00C7FA */
    wr8(m, a0, rd8(m, a2 + 0x67u));                /* 0x00C7FE */
    wr8(m, a1, rd8(m, a2 + 0x69u));                /* 0x00C802 */

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x00C806 rts */
    return 0;
}
