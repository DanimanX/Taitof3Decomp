/* ROM 0x00775E: initialize HUD score-watch task frame, draw 1P/HIGH SCORE/2P headers, refresh scores, and yield via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x001D58: draw the inline text and replace the stacked return PC. */
static void draw_inline_text(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                              /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);                   /* 0x001D5A */
        r->d[1] = (r->d[1] & ~0xFFu) | glyph;
        if (glyph == 0u)                                     /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);                 /* 0x001D5E */
        r->a[0] += 0x80u;                                    /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                          /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                               /* 0x001D6E */
    r->a[7] += 4u;                                           /* 0x001D70 */
}

/* ROM 0x007898: draw P1 score at 0x61C04C via Gl_001ED0 and update high score if beaten. */
static int sGl_007898(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->d[1] = set_word(r->d[1], 0x4A00u);                    /* 0x007898 move.w #$4a00, d1 */
    r->d[2] = set_word(r->d[2], 0x4A00u);                    /* 0x00789C move.w d1, d2 */
    r->d[1] = set_word(r->d[1], 0x4600u);                    /* 0x00789E move.w #$4600, d1 */
    r->a[0] = 0x0061C04Cu;                                   /* 0x0078A2 lea $61c04c.l, a0 */
    r->d[0] = rd32(m, a5 - 0x5D16u);                         /* 0x0078A8 move.l -$5d16(a5), d0 */
    push_long(m, r, 0x000078B0u);                            /* 0x0078AC jsr $1ed0.w */
    if (Gl_001ED0(m, r) < 0)
        return -1;

    d0 = rd32(m, a5 - 0x5D16u);                              /* 0x0078B0 move.l -$5d16(a5), d0 */
    r->d[0] = d0;
    if (d0 > rd32(m, a5 - 0x5D06u)) {                        /* 0x0078B4..0x0078B8 cmp.l -$5d06(a5), d0 ; bhi.b $78de */
        wr32(m, a5 - 0x5D06u, d0);                           /* 0x0078DE move.l d0, -$5d06(a5) */
        return Gl_0078E2(m, r);                              /* 0x0078E2..0x0078F6 */
    }

    r->a[7] += 4u;                                           /* 0x0078BA rts */
    return 0;
}

/* ROM 0x0078BC: draw P2 score at 0x61CA4C via Gl_001ED0 and update high score if beaten. */
static int sGl_0078BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->d[1] = set_word(r->d[1], 0x4A00u);                    /* 0x0078BC move.w #$4a00, d1 */
    r->d[2] = set_word(r->d[2], 0x4A00u);                    /* 0x0078C0 move.w d1, d2 */
    r->d[1] = set_word(r->d[1], 0x4600u);                    /* 0x0078C2 move.w #$4600, d1 */
    r->a[0] = 0x0061CA4Cu;                                   /* 0x0078C6 lea $61ca4c.l, a0 */
    r->d[0] = rd32(m, a5 - 0x5D12u);                         /* 0x0078CC move.l -$5d12(a5), d0 */
    push_long(m, r, 0x000078D4u);                            /* 0x0078D0 jsr $1ed0.w */
    if (Gl_001ED0(m, r) < 0)
        return -1;

    d0 = rd32(m, a5 - 0x5D12u);                              /* 0x0078D4 move.l -$5d12(a5), d0 */
    r->d[0] = d0;
    if (d0 > rd32(m, a5 - 0x5D06u)) {                        /* 0x0078D8..0x0078DC cmp.l -$5d06(a5), d0 ; bls.b $78ba */
        wr32(m, a5 - 0x5D06u, d0);                           /* 0x0078DE move.l d0, -$5d06(a5) */
        return Gl_0078E2(m, r);                              /* 0x0078E2..0x0078F6 */
    }

    r->a[7] += 4u;                                           /* 0x0078BA rts */
    return 0;
}

int Gl_00775E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    push_long(m, r, r->a[6]);                                /* 0x00775E link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x20u;

    r->d[0] = 0xFFFFFFFFu;                                   /* 0x007762 moveq #$ff, d0 */
    wr16(m, a6 - 0x20u, 0xFFFFu);                            /* 0x007764 move.w d0, -$20(a6) */
    wr16(m, a6 - 0x1Eu, 0xFFFFu);                            /* 0x007768 move.w d0, -$1e(a6) */
    wr16(m, a6 - 0x1Cu, 0xFFFFu);                            /* 0x00776C move.w d0, -$1c(a6) */
    wr32(m, a6 - 0x18u, 0xFFFFFFFFu);                        /* 0x007770 move.l d0, -$18(a6) */
    wr32(m, a6 - 0x14u, 0xFFFFFFFFu);                        /* 0x007774 move.l d0, -$14(a6) */
    wr16(m, a6 - 0x1Au, 0x8080u);                            /* 0x007778 move.w #$8080, -$1a(a6) */

    r->a[0] = 0x0061C04Eu;                                   /* 0x00777E lea.l $61c04e.l, a0 */
    r->d[1] = set_word(r->d[1], 0x4400u);                    /* 0x007784 move.w #$4400, d1 */
    push_long(m, r, 0x0000778Eu);                            /* 0x007788 jsr $1d58.l "   1P    " */
    draw_inline_text(m, r);

    r->d[1] = set_word(r->d[1], 0x4600u);                    /* 0x007798 move.w #$4600, d1 */
    push_long(m, r, 0x000077A2u);                            /* 0x00779C jsr $1d58.l "HIGH SCORE  " */
    draw_inline_text(m, r);

    r->d[1] = set_word(r->d[1], 0x4400u);                    /* 0x0077B0 move.w #$4400, d1 */
    push_long(m, r, 0x000077BAu);                            /* 0x0077B4 jsr $1d58.l "  2P   " */
    draw_inline_text(m, r);

    push_long(m, r, 0x000077C6u);                            /* 0x0077C2 jsr $7898(pc) */
    if (sGl_007898(m, r) < 0)
        return -1;

    push_long(m, r, 0x000077CAu);                            /* 0x0077C6 jsr $78bc(pc) */
    if (sGl_0078BC(m, r) < 0)
        return -1;

    push_long(m, r, 0x000077CEu);                            /* 0x0077CA jsr $78e2(pc) */
    if (Gl_0078E2(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                     /* 0x0077CE move.w #$1, -(a7) */
    push_long(m, r, 0x000077D8u);                            /* 0x0077D2 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000077D8u)                                /* yielded to scheduler */
        return 0;

    /* 0x0077D8.. (no capture resumes past yield yet, not counted) */
    return -1;
}
