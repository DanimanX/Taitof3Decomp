/* ROM 0x0CB0FA: initialize spawned enemy slot A0 from parent A6 and run its descriptor init (0x0BF25C). */
#include "bb_auto.h"

int Bb_0CB0FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6], sp = r->a[7];
    uint32_t sv[8];
    uint32_t desc, init_fn;

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2]; sv[3] = r->d[3];
    sv[4] = a0;      sv[5] = r->a[1]; sv[6] = r->a[2]; sv[7] = r->a[3];
    r->a[7] -= 32u;                            /* 0x0CB0FA movem.l d0-d3/a0-a3,-(a7) */
    for (int i = 0; i < 8; ++i)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    wr32(m, a0, 0u);                           /* 0x0CB0FE */
    wr8(m, a0, 0x8Cu);                         /* 0x0CB104 */
    wr16(m, a0 + 4u, 0x14u);                   /* 0x0CB108 */
    wr16(m, a0 + 0x10u, 0u);                   /* 0x0CB10E */
    wr8(m, a0 + 0x0Eu, 0u);                    /* 0x0CB114 */
    wr16(m, a0 + 0x12u, 0x100u);               /* 0x0CB11A */
    wr32(m, a0 + 6u, rd32(m, a6 + 6u));        /* 0x0CB120 */
    wr32(m, a0 + 0x1Au, rd32(m, a6 + 6u));     /* 0x0CB126 */
    wr32(m, a0 + 0x0Au, rd32(m, a6 + 0x0Au));  /* 0x0CB12C */
    wr32(m, a0 + 0x1Eu, rd32(m, a6 + 0x0Au));  /* 0x0CB132 */
    wr16(m, a0 + 0x5Au, rd16(m, a6 + 0x0Au));  /* 0x0CB138 */
    wr16(m, a0 + 0x4Eu, 4u);                   /* 0x0CB13E */
    wr32(m, a0 + 0x22u, 0x000BF170u);          /* 0x0CB144 */

    desc = 0x000BF158u;                        /* 0x0CB14C */
    init_fn = rd32(m, desc);                   /* 0x0CB152 */
    desc += 4u;
    r->a[2] = desc;
    r->a[3] = init_fn;
    wr32(m, a0 + 0x32u, desc);                 /* 0x0CB154 */
    push_long(m, r, a6);                       /* 0x0CB158 movem.l a0/a6,-(a7) */
    push_long(m, r, a0);
    r->a[6] = a0;                              /* 0x0CB15C */
    push_long(m, r, 0x000CB160u);              /* 0x0CB15E jsr (a3) */
    if (init_fn != 0x000BF25Cu)
        return -1;
    if (Bb_0BF25C(m, r) < 0)
        return -1;
    r->a[0] = rd32(m, r->a[7]);                /* 0x0CB160 movem.l (a7)+,a0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a0 + 0x54u, rd16(m, a0 + 0x3Eu));  /* 0x0CB164 */
    wr16(m, a0 + 0x58u, 0u);                   /* 0x0CB16A */
    wr32(m, a0 + 0x40u, 0u);                   /* 0x0CB170 */

    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->a[0] = sv[4]; r->a[1] = sv[5]; r->a[2] = sv[6]; r->a[3] = sv[7];
    r->a[7] = sp + 4u;                         /* 0x0CB178-0x0CB17C */
    return 0;
}
