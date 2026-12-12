/* ROM 0x01389A: configure the round intro, queue five palettes and start task 0x01036C. */
#include "gl_auto.h"

int Gl_01389A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x000138A0u);                       /* 0x01389A jsr $1349a.l */
    if (Gl_01349A(m, r) < 0)
        return -1;

    wr16(m, a5 - 0x7F18u, 0x500Bu);                     /* 0x0138A0 move.w #$500b, -$7f18(a5) */
    wr16(m, a5 - 0x7F1Cu, 0x9008u);                     /* 0x0138A6 move.w #$9008, -$7f1c(a5) */
    wr16(m, a5 - 0x7F1Au, 0x5005u);                     /* 0x0138AC move.w #$5005, -$7f1a(a5) */
    wr16(m, a5 - 0x7F1Eu, 0x5002u);                     /* 0x0138B2 move.w #$5002, -$7f1e(a5) */
    wr16(m, a5 - 0x7F20u, 0x34AEu);                     /* 0x0138B8 move.w #$34ae, -$7f20(a5) */
    wr8(m, a5 - 0x5CCCu, 0x0Fu);                        /* 0x0138BE move.b #$f, -$5ccc(a5) */
    wr8(m, a5 - 0x5CCAu, 0x2Du);                        /* 0x0138C4 move.b #$2d, -$5cca(a5) */
    wr8(m, a5 - 0x5CC8u, 0x2Du);                        /* 0x0138CA move.b #$2d, -$5cc8(a5) */
    wr8(m, a5 - 0x5CD0u, 0u);                           /* 0x0138D0 sf.b -$5cd0(a5) */

    r->d[1] = 0x0000001Eu;                              /* 0x0138D4 moveq #$1e, d1 */
    r->d[0] = set_word(r->d[0], 0x2184u);               /* 0x0138D6 move.w #$2184, d0 */
    r->a[0] = 0x0001355Au;                              /* 0x0138DA lea.l $1355a(pc), a0 */
    push_long(m, r, 0x000138E2u);                       /* 0x0138DE jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x2204u);               /* 0x0138E2 move.w #$2204, d0 */
    r->a[0] = 0x00013598u;                              /* 0x0138E6 lea.l $13598(pc), a0 */
    push_long(m, r, 0x000138EEu);                       /* 0x0138EA jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x2284u);               /* 0x0138EE move.w #$2284, d0 */
    r->a[0] = 0x000135D6u;                              /* 0x0138F2 lea.l $135d6(pc), a0 */
    push_long(m, r, 0x000138FAu);                       /* 0x0138F6 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                /* 0x0138FA move.w #$1, -(a7) */
    push_long(m, r, 0x00013904u);                       /* 0x0138FE jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00013904u)                           /* yielded to scheduler */
        return 0;

    r->a[7] += 2u;                                /* 0x013904 */
    r->d[0] = set_word(r->d[0], 0x2304u);         /* 0x013906 */
    r->a[0] = 0x013614u;                          /* 0x01390A */
    push_long(m, r, 0x013912u);                   /* 0x01390E */
    if (Gl_002C50(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], 0x2404u);         /* 0x013912 */
    r->a[0] = 0x013652u;                          /* 0x013916 */
    push_long(m, r, 0x01391Eu);                   /* 0x01391A */
    if (Gl_002C50(m, r) < 0) return -1;

    push_word(m, r, 1u);                          /* 0x01391E */
    push_long(m, r, 0x013928u);                   /* 0x013922 */
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x013928u) return 0;
    r->a[7] += 2u;                                /* 0x013928 */
    wr16(m, r->a[5] - 0x4740u, 1u);              /* 0x01392A */
    push_long(m, r, 0x01036Cu);                   /* 0x013930 */
    push_word(m, r, 1u);                          /* 0x013936 */
    push_long(m, r, 0x013940u);                   /* 0x01393A */
    if (Gl_0016AA(m, r) < 0) {
        /* The allocator stops at the pending diagnostic call when all slots are busy. */
        if (rd32(m, r->a[7]) != 0x0016CEu) return -1;
        if (Gl_0019E8(m, r) < 0) return -1;  /* 0x0016C8 */
        r->a[7] += 4u;                       /* 0x0016CE */
    }
    r->a[7] += 6u;                                /* 0x013940 */
    r->a[7] += 4u;                                /* 0x013942 */
    return 0;
}
