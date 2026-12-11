/* ROM 0x0AB7AC: queue sound/command 0x2E, set up scroll/blend frame state, compute initial offsets via Gl_0ABAF4, and yield via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x0B562A: conditional sound/command queue check (fast-path when inactive). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {         /* 0x0B562A..0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) { /* 0x0B5630..0x0B563A */
            r->a[7] += 4u;                           /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E..0x0B568C (no capture reaches it yet, not counted) */
    return -1;
}

int Gl_0AB7AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;

    push_word(m, r, 0x002Eu);                        /* 0x0AB7AC move.w #$2e, -(a7) */
    push_long(m, r, 0x000AB7B6u);                    /* 0x0AB7B0 jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                   /* 0x0AB7B6 addq.l #$2, a7 */

    /* 0x0AB7B8 link.w a2, #$fff0 */
    push_long(m, r, r->a[2]);
    a2 = r->a[7];
    r->a[2] = a2;
    r->a[7] = a2 - 16u;

    wr8(m, 0x004000CCu, 0x00u);                      /* 0x0AB7BC */
    wr8(m, 0x004000CDu, 0x80u);                      /* 0x0AB7C4 */
    wr8(m, 0x004000CEu, 0x00u);                      /* 0x0AB7CC */
    wr8(m, 0x004000D3u, 0x80u);                      /* 0x0AB7D4 */
    wr8(m, 0x004000D0u, 0xC4u);                      /* 0x0AB7DC */
    wr8(m, 0x004000D1u, 0x1Eu);                      /* 0x0AB7E4 */
    wr8(m, 0x004000D2u, 0xC4u);                      /* 0x0AB7EC */
    wr8(m, 0x004000CFu, 0x1Eu);                      /* 0x0AB7F4 */
    wr32(m, 0x004000ACu, 0u);                        /* 0x0AB7FC */
    wr32(m, 0x004000A8u, 0u);                        /* 0x0AB806 */
    wr32(m, 0x004000BCu, 0xFF540000u);               /* 0x0AB810 */
    wr32(m, 0x004000C4u, 0xFF540000u);               /* 0x0AB81A */
    wr32(m, a2 - 0x10u, 0x00940000u);                /* 0x0AB824 */
    wr32(m, a2 - 0x08u, 0xFF7C0000u);                /* 0x0AB82C */

    push_long(m, r, 0x000AB83Au);                    /* 0x0AB834 jsr $abaf4.l */
    if (Gl_0ABAF4(m, r) < 0)
        return -1;

    r->d[1] += rd32(m, a2 - 0x10u);                  /* 0x0AB83A */
    wr32(m, 0x004000B8u, r->d[1]);                   /* 0x0AB83E */
    r->d[3] += rd32(m, a2 - 0x08u);                  /* 0x0AB844 */
    wr32(m, 0x004000C0u, r->d[3]);                   /* 0x0AB848 */

    push_word(m, r, 1u);                             /* 0x0AB84E move.w #$1, -(a7) */
    push_long(m, r, 0x000AB858u);                    /* 0x0AB852 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000AB858u)
        return 0;

    /* 0x0AB858..0x0AB9DC (no capture resumes past the first yield yet, not counted) */
    return -1;
}
