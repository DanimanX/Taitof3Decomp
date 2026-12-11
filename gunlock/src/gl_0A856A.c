/* ROM 0x0A856A: attract-sequence text banner task; steps scroll state via 0x0A85FE, queues 14 glyph blocks from 0xAA3F0 via 0x02EE20, and yields per frame via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x0B562A: sound/command helper (early exit when sound flags disabled). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {                /* 0x0B562A..0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) { /* 0x0B5630..0x0B563A */
            r->a[7] += 4u;                                  /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E..0x0B568C (no capture reaches it yet, not counted) */
    return -1;
}

int Gl_0A856A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    uint16_t d6w;

    push_word(m, r, 0x0041u);                               /* 0x0A856A move.w #$41, -(a7) */
    push_long(m, r, 0x000A8574u);                           /* 0x0A856E jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A8574 addq.l #$2, a7 */

    push_long(m, r, r->a[2]);                               /* 0x0A8576 link.w a2, #$fff8 */
    a2 = r->a[7];
    r->a[7] -= 8u;
    a2 -= 4u; wr32(m, a2, 0u);                              /* 0x0A857A move.l #$0, -(a2) */
    a2 -= 4u; wr32(m, a2, 0u);                              /* 0x0A8580 move.l #$0, -(a2) */
    r->a[2] = a2;

    r->d[1] = set_word(r->d[1], rd16(m, 0x0040F072u));      /* 0x0A8586 move.w $40f072.l, d1 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x0040F074u));      /* 0x0A858C move.w $40f074.l, d2 */
    r->d[3] = set_word(r->d[3], 0x0126u);                   /* 0x0A8592 move.w #$126, d3 */
    r->d[4] = (uint8_t)r->d[2];                             /* 0x0A8596..0x0A8598 moveq #0, d4 ; move.b d2, d4 */
    r->d[5] = 0u;                                           /* 0x0A859A moveq #$0, d5 */
    r->a[0] = 0x000C6682u;                                  /* 0x0A859C lea.l $c6682.l, a0 */
    r->a[1] = 0x000AA3F0u;                                  /* 0x0A85A2 lea.l $aa3f0.l, a1 */
    r->d[7] = 0x25u;                                        /* 0x0A85A8 moveq #$25, d7 */

    push_long(m, r, 0x000A85B0u);                           /* 0x0A85AA jsr $a85fe.l */
    if (Gl_0A85FE(m, r) < 0)
        return -1;

    d6w = 0x000Du;                                          /* 0x0A85B0 moveq #$d, d6 */
    for (;;) {
        r->d[5] = set_word(r->d[5], rd16(m, r->a[1]));      /* 0x0A85B2 move.w (a1)+, d5 */
        r->a[1] += 2u;

        r->a[7] -= 44u;                                     /* 0x0A85B4 movem.l d0-d7/a0-a2, -(a7) */
        for (uint32_t i = 0; i < 8u; ++i)
            wr32(m, r->a[7] + i * 4u, r->d[i]);
        for (uint32_t i = 0; i < 3u; ++i)
            wr32(m, r->a[7] + 32u + i * 4u, r->a[i]);

        push_long(m, r, 0x000A85BEu);                       /* 0x0A85B8 jsr $2ee20.l */
        if (Gl_02EE20(m, r) < 0)
            return -1;

        for (uint32_t i = 0; i < 8u; ++i)                   /* 0x0A85BE movem.l (a7)+, d0-d7/a0-a2 */
            r->d[i] = rd32(m, r->a[7] + i * 4u);
        for (uint32_t i = 0; i < 3u; ++i)
            r->a[i] = rd32(m, r->a[7] + 32u + i * 4u);
        r->a[7] += 44u;

        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0010u)); /* 0x0A85C2 addi.w #$10, d0 */
        if (d6w-- == 0u) {                                  /* 0x0A85C6 dbra d6, $a85b2 */
            d6w = 0xFFFFu;
            break;
        }
    }
    r->d[6] = set_word(r->d[6], d6w);

    push_word(m, r, 1u);                                    /* 0x0A85CA move.w #$1, -(a7) */
    push_long(m, r, 0x000A85D4u);                           /* 0x0A85CE jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A85D4u)                               /* yielded to scheduler */
        return 0;

    /* 0x0A85D4..0x0A85FC (no capture reaches it yet, not counted) */
    return -1;
}
