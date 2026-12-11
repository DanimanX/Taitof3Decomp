/* ROM 0x013886: initialize round-intro state, clear score/work slots via 0x09A65E, call 0x01349A, queue palettes, and yield via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x09A65E: clear 8 longs at A5+0x68E6. */
static int sub_09A65E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x68E6u;                    /* 0x09A662 lea.l $68e6(a5), a0 */
    uint16_t d1w = 7u;                                  /* 0x09A660 moveq #$7, d1 */

    r->d[0] = 0u;                                       /* 0x09A65E moveq #$0, d0 */
    do {
        wr32(m, a0, 0u);                                /* 0x09A666 move.l d0, (a0)+ */
        a0 += 4u;
        d1w = (uint16_t)(d1w - 1u);                     /* 0x09A668 dbra d1, $9a666 */
    } while (d1w != 0xFFFFu);

    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x09A66C rts */
    return 0;
}

int Gl_013886(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x5CEEu, 1u);                          /* 0x013886 move.w #$1, -$5cee(a5) */
    wr16(m, a5 - 0x5CE4u, 0u);                          /* 0x01388C clr.w -$5ce4(a5) */
    wr8(m, a5 - 0x473Eu, 0u);                           /* 0x013890 sf.b -$473e(a5) */

    push_long(m, r, 0x0001389Au);                       /* 0x013894 jsr $9a65e.l */
    sub_09A65E(m, r);

    /* 0x01389A fallthrough */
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

    /* 0x013904..0x013942 (no capture resumes past yield yet, not counted) */
    return -1;
}
