/* ROM 0x001852: select the next longword test pattern if the previous pass matched. */
#include "gl_auto.h"

int Gl_001852(const f3mem_t *m, f3regs_t *r)
{
    if (!(r->sr & 4u)) {           /* 0x001852 */
        r->pc = 0x00186Eu;
        return 0;
    }
    r->d[1] = 0x00AAAAAAu;        /* 0x001856 */
    r->sr &= ~0x0Fu;
    r->a[6] = 0x001862u;          /* 0x00185C */
    /* 0x001860 bra.b $1892 */
    r->a[4] = r->a[2];                         /* 0x001892 */
    r->d[5] = r->d[0];                         /* 0x001894 */
    r->d[0] = (r->d[0] >> 2) - 1u;             /* 0x001896..0x001898 */
    do {
        wr32(m, r->a[2], r->d[1]);             /* 0x00189A */
        uint32_t value = rd32(m, r->a[2]);     /* 0x00189C */
        r->a[2] += 4u;
        if (value != r->d[1]) {                /* 0x00189E */
            uint32_t diff = r->d[1] - value;
            r->sr = (r->sr & ~15u) | ((diff >> 28) & 8u)
                  | (((r->d[1] ^ value) & (r->d[1] ^ diff)) >> 30 & 2u)
                  | (value > r->d[1]);
            r->pc = r->a[6];                   /* 0x001890 */
            return 0;
        }
        wr16(m, 0x4A0000u, 0u);                /* 0x0018A0 watchdog write */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
    } while ((uint16_t)r->d[0] != 0xFFFFu);    /* 0x0018A6 */
    r->a[2] = r->a[4];                         /* 0x0018AA */
    r->d[0] = r->d[5];                         /* 0x0018AC */
    r->d[5] &= 0xFFFFFF00u;                    /* 0x0018AE */
    r->sr = (r->sr & ~31u) | 4u;
    r->pc = r->a[6];                           /* 0x0018B0 */
    return 0;
}
