/* ROM 0x066D8E: clear 30x20 longword grid at 0x61C000 (stride 0x80) and tail-call 0x006F38 (test-menu entry setup + Pb_00604A clear + trap #5 yield). */
#include "pb_auto.h"

/* ROM 0x006F38: configure test-menu item at *(A5-0x4B4) from *(A0+D0.w), clear 15x7 fix rect via Pb_00604A, and yield via trap #5. */
static int s006F38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]; /* 0x006F38 adda.w d0, a0 */
    uint32_t a4 = rd32(m, a5 - 0x04B4u);            /* 0x006F3A movea.l -$4b4(a5), a4 */
    uint32_t sp;
    int rc;

    r->a[0] = a0;
    r->a[4] = a4;
    wr8(m, a4 + 6u, rd8(m, a0));                    /* 0x006F3E move.b (a0), $6(a4) */
    wr32(m, a4, rd32(m, a0 + 4u));                  /* 0x006F42 move.l $4(a0), (a4) */

    a0 = rd32(m, a5 - 0x0562u);                     /* 0x006F46 movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x006F4A move.l a0, -(a7) */
    push_word(m, r, 0x0007u);                       /* 0x006F4C move.w #$7, -(a7) */
    push_word(m, r, 0x000Fu);                       /* 0x006F50 move.w #$f, -(a7) */
    push_long(m, r, 0x00006F5Au);                   /* 0x006F54 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x006F5A lea.l $8(a7), a7 */

    /* 0x006F5E trap #$5: Pb_00604A ends with clr.w (a0)+ (Z=1, N=V=C=0), X=0 from subq.w #1, d3. */
    sp = r->a[7];
    r->sr = (r->sr & ~0x001Fu) | 0x0004u;
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, 0x00006F60u);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_066D8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = 0x0061C000u;
    uint16_t d1w, d2w;
    uint32_t d3;
    int rc;

    r->a[7] = save_sp;                              /* 0x066D8E movem.l d0-d3/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);

    for (d1w = 0x001Du; d1w != 0xFFFFu; d1w--) {    /* 0x066D98..0x066DB0 */
        d3 = a0;                                    /* 0x066DA2 move.l a0, d3 */
        for (d2w = 0x0013u; d2w != 0xFFFFu; d2w--) {
            wr32(m, a0, 0u);                        /* 0x066DA4 move.l d0, (a0)+ */
            a0 += 4u;
        }
        a0 = d3 + 0x80u;                            /* 0x066DAA..0x066DAC movea.l d3, a0 ; lea.l $80(a0), a0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x066DB4 movem.l (a7)+, d0-d3/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 20u;

    push_long(m, r, 0x00066DBEu);                   /* 0x066DB8 jsr $6f38.l */
    if ((rc = s006F38(m, r)) < 0) return rc;
    if (r->pc == 0x00001108u) return 0;

    /* 0x066DBE (no capture reaches it yet, not counted) */
    r->pc = 0x00066DBEu;                            /* 0x066DBE rts */
    return 0;
}
