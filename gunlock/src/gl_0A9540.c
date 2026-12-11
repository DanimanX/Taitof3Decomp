/* ROM 0x0A9540: attract/ending credits palette and sprite-row sweep task (0x0A98E0 + 0x02EDCC loops), yielding per frame via 0x0014F2. */
#include "gl_auto.h"

static int run_row_loop(const f3mem_t *m, f3regs_t *r, uint32_t tbl_base, uint32_t ret1, uint32_t ret2)
{
    uint16_t d6w = 7u;

    r->d[2] = set_word(r->d[2], 0x0300u);                /* 0x0A9556/0x0A9596 move.w #$300, d2 */
    r->d[3] = set_word(r->d[3], 0x013Cu);                /* 0x0A955A/0x0A959A move.w #$13c, d3 */
    r->d[5] = 0u;                                        /* 0x0A955E/0x0A959E moveq #$0, d5 */
    r->a[0] = 0x000C662Eu;                               /* 0x0A9560/0x0A95A0 lea.l $c662e.l, a0 */
    r->a[3] = tbl_base + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]); /* 0x0A9566..0x0A956C / 0x0A95A6..0x0A95AC */

    for (;;) {
        uint16_t d7w = rd16(m, r->a[3]);                 /* 0x0A9570/0x0A95B0 move.w (a3)+, d7 */
        r->a[3] += 2u;
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0u)                                   /* 0x0A9572/0x0A95B2 bne.w */
            break;

        r->d[4] = set_word(r->d[4], rd16(m, r->a[3])); r->a[3] += 2u; /* 0x0A9576/0x0A95B6 */
        r->d[5] = set_word(r->d[5], rd16(m, r->a[3])); r->a[3] += 2u; /* 0x0A9578/0x0A95B8 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u; /* 0x0A957A/0x0A95BA */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[3])); r->a[3] += 2u; /* 0x0A957C/0x0A95BC */
        push_long(m, r, ret1);                           /* 0x0A957E/0x0A95BE jsr $2edcc.l */
        if (Gl_02EDCC(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u; /* 0x0A9584/0x0A95C4 */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[3])); r->a[3] += 2u; /* 0x0A9586/0x0A95C6 */
        push_long(m, r, ret2);                           /* 0x0A9588/0x0A95C8 jsr $2edcc.l */
        if (Gl_02EDCC(m, r) < 0)
            return -1;

        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u)); /* 0x0A958E/0x0A95CE subq.w #$1, d2 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 2u)); /* 0x0A9590/0x0A95D0 subq.w #$2, d3 */
        d6w = (uint16_t)(d6w - 1u);                      /* 0x0A9592/0x0A95D2 dbra d6 */
        if (d6w == 0xFFFFu)
            break;
    }

    r->d[6] = set_word(r->d[6], d6w);
    return 0;
}

int Gl_0A9540(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;

    push_long(m, r, r->a[2]);                            /* 0x0A9540 link.w a2, #$fffe */
    a2 = r->a[7];
    r->a[7] = a2 - 2u;
    a2 -= 2u;
    wr16(m, a2, 0u);                                     /* 0x0A9544 move.w #$0, -(a2) */
    r->a[2] = a2;

    push_long(m, r, 0x000A954Eu);                        /* 0x0A9548 jsr $a98e0.l */
    if (Gl_0A98E0(m, r) < 0)
        return -1;

    r->d[7] = set_word(r->d[7], 0x0043u);                /* 0x0A954E move.w #$43, d7 */
    push_long(m, r, r->d[7]);                            /* 0x0A9552 movem.l d7, -(a7) */

    if (run_row_loop(m, r, 0x000AA576u, 0x000A9584u, 0x000A958Eu) < 0) /* 0x0A9556..0x0A9592 */
        return -1;
    if (run_row_loop(m, r, 0x000AA99Eu, 0x000A95C4u, 0x000A95CEu) < 0) /* 0x0A9596..0x0A95D2 */
        return -1;

    push_word(m, r, 1u);                                 /* 0x0A95D6 move.w #$1, -(a7) */
    push_long(m, r, 0x000A95E0u);                        /* 0x0A95DA jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A95E0u)                            /* yielded to scheduler */
        return 0;

    /* 0x0A95E0..0x0A95F6 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
