/* ROM 0x14F1F0: reset the stage working area: clear three 0x5B2-byte level
 * blocks, fill 61 16-byte records with 0xBBBBBBBB, zero the counters and the
 * eight-record table at A5+0x4DCA. */
#include "ea_auto.h"

int Ea_14F1F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0w, d1w;

    wr16(m, a5 + 0x3790u, 0u);                       /* 0x14F1F0 */
    wr16(m, a5 + 0x378Eu, rd16(m, a5 + 0x1C10u));    /* 0x14F1F6 */

    a0 = a5 + 0x37B4u;                               /* 0x14F1FC */
    d0w = 2u;                                        /* 0x14F200 */
    do {
        wr16(m, a0, 0u);                             /* 0x14F204 */
        a0 += 0x5B2u;                                /* 0x14F208 */
    } while (d0w-- != 0u);                           /* 0x14F20C dbra d0 */

    a0 = a5 + 0x4968u;                               /* 0x14F210 */
    d0w = 0x3Cu;                                     /* 0x14F214 */
    do {
        wr32(m, a0 + 0u, 0xBBBBBBBBu);               /* 0x14F218 */
        wr32(m, a0 + 4u, 0xBBBBBBBBu);               /* 0x14F21E */
        wr32(m, a0 + 8u, 0xBBBBBBBBu);               /* 0x14F224 */
        wr32(m, a0 + 12u, 0xBBBBBBBBu);              /* 0x14F22A */
        a0 += 16u;                                   /* 0x14F218 (a0)+ quads */
    } while (d0w-- != 0u);                           /* 0x14F230 dbra d0 */
    /* 61 iterations of 16 bytes -> a0 = A5+0x4968+0x3D0 = A5+0x4D38 */

    wr16(m, a5 + 0x4DB8u, 0u);                       /* 0x14F234 */
    wr16(m, a5 + 0x4DBAu, 0u);                       /* 0x14F23A */
    wr16(m, a5 + 0x3792u, 0u);                       /* 0x14F240 */
    wr16(m, a5 + 0x4DBCu, 0u);                       /* 0x14F246 */
    wr16(m, a5 + 0x4DEAu, 0u);                       /* 0x14F24C */
    wr16(m, a5 + 0x378Cu, 0u);                       /* 0x14F252 */
    wr16(m, a5 + 0x3788u, 0u);                       /* 0x14F258 */
    wr16(m, a5 + 0x378Au, 0u);                       /* 0x14F25E */
    wr16(m, a5 + 0x3786u, 0u);                       /* 0x14F264 */
    wr16(m, a5 + 0x4DC8u, 0u);                       /* 0x14F26A */
    wr16(m, a5 + 0x4DF6u, 0u);                       /* 0x14F270 */

    a1 = a5 + 0x4DCAu;                               /* 0x14F276 */
    d1w = 7u;                                        /* 0x14F27A */
    do {
        wr32(m, a1, 0u);                             /* 0x14F27E */
        a1 += 4u;                                    /* 0x14F284 */
    } while (d1w-- != 0u);                           /* 0x14F288 dbra d1 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;     /* dbra d0 leaves -1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;     /* dbra d1 leaves -1 */
    r->a[0] = a0;                                    /* 0x4D38(A5) */
    r->a[1] = a1;                                    /* 0x4DEA(A5) */
    r->a[7] += 4u;                                   /* rts */
    return 0;
}
