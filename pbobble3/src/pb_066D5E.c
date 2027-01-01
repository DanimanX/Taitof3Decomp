/* ROM 0x066D5E: clear 0x800 longwords at 0x61C000 and four words/longs at A5-0x7EF2..0x7EC6, then tail-call 0x006F38 (test-menu entry setup + Pb_00604A clear + trap #5 yield). */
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

int Pb_066D5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = 0x0061C000u;
    uint16_t d0w;
    int rc;

    r->a[7] = save_sp;                              /* 0x066D5E movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    for (d0w = 0x07FFu; d0w != 0xFFFFu; d0w--) {    /* 0x066D62..0x066D70 */
        wr32(m, a0, 0u);                            /* 0x066D6E move.l d1, (a0)+ */
        a0 += 4u;
    }

    wr16(m, a5 - 0x7EF2u, 0u);                      /* 0x066D74 move.w d1, -$7ef2(a5) */
    wr16(m, a5 - 0x7EEEu, 0u);                      /* 0x066D78 move.w d1, -$7eee(a5) */
    wr32(m, a5 - 0x7ECAu, 0u);                      /* 0x066D7C move.l d1, -$7eca(a5) */
    wr16(m, a5 - 0x7EC6u, 0u);                      /* 0x066D80 move.w d1, -$7ec6(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x066D84 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    push_long(m, r, 0x00066D8Cu);                   /* 0x066D88 jsr $6f38.w */
    if ((rc = s006F38(m, r)) < 0) return rc;
    if (r->pc == 0x00001108u) return 0;

    /* 0x066D8C (no capture reaches it yet, not counted) */
    r->pc = 0x00066D8Cu;                            /* 0x066D8C rts */
    return 0;
}
