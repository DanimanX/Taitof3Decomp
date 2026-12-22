/* ROM 0x0025F2: clear the 28 text lines of the screen. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x001FD2: clear D1 text lines of D0 columns that end at A0, from the bottom up */
static int sub_001FD2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[7]);                              /* 0x001FD2 move.w d7, -(a7) */
    r->d[7] = set_word(r->d[7], 0u);                                 /* 0x001FD4 clr.w d7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001FD6 subq.w #$1, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FD8 subq.w #$1, d1 */
L_001FDA:
    push_long(m, r, r->a[0]);                                        /* 0x001FDA move.l a0, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x001FDC move.w d0, -(a7) */
L_001FDE:
    r->a[0] -= 2u;                                                   /* 0x001FDE move.w d7, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[7]);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001FE0 dbra d0, $1fde */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_001FDE;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                   /* 0x001FE4 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x001FE6 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[0] = r->a[0] - 0x80u;                                       /* 0x001FE8 lea.l -$80(a0), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FEC dbra d1, $1fda */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_001FDA;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                   /* 0x001FF0 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x001FF2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0025F2(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61CED0u;                                             /* 0x0025F2 lea.l $61ced0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x28u);                              /* 0x0025F8 move.w #$28, d0 */
    r->d[1] = set_word(r->d[1], 0x1Cu);                              /* 0x0025FC move.w #$1c, d1 */
    CALL(sub_001FD2, 0x001FD2u, 0x002604u);                           /* 0x002600 jsr $1fd2(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x002604 rts */
    r->a[7] += 4u;
    return 0;
}
