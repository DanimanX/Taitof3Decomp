/* ROM 0x154F02: (re)initialise the object at A4 into its 0x154F42 script -
 * clear the +0x5E flags, +0x90 = 0x2800, +0x4E = 2, phase +0x56 = 1,
 * +0x96 = 0x46, D0/D1 = origin +0x46/+0x4A, step +0x1C = 0x154F42, script
 * pointer +0x20 = A4+0x34, +0x44 = 0 - then fall into the object prologue
 * 0x3A4A (install the four handlers, arm (A4) at 0x3A7A). */
#include "ea_auto.h"

/* 0x003A4A: install the 0x3A9A/0x3AA0/0x3AA6/0x3AAC handler slots, point the
 * script at A4+0x34 and re-arm the object at 0x3A7A. Entered by jmp. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                          /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

int Ea_154F02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x005Eu, 0u);                     /* 0x154F02 clr.w $5e(a4) */
    wr32(m, a4 + 0x0090u, 0x00002800u);            /* 0x154F06 move.l #$2800,$90(a4) */
    wr16(m, a4 + 0x004Eu, 2u);                     /* 0x154F0E move.w #$2,$4e(a4) */
    wr16(m, a4 + 0x0056u, 1u);                     /* 0x154F14 move.w #$1,$56(a4) */
    wr16(m, a4 + 0x0096u, 0x0046u);                /* 0x154F1A move.w #$46,$96(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x154F20 move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x154F24 move.w $4a(a4),d1 */
    wr32(m, a4 + 0x001Cu, 0x00154F42u);            /* 0x154F28 move.l #$154f42,$1c(a4) */
    r->a[0] = a4 + 0x0034u;                        /* 0x154F30 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x154F34 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x154F38 clr.w $44(a4) */
    s_3a4a(m, r);                                  /* 0x154F3C jmp $3a4a.l */
    return 0;
}
