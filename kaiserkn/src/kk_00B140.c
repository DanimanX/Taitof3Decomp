/* ROM 0x00B140: time bonus: 100 points per second left (a full clock gives more on late stages); prints it through task 0x5E. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00B140(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x60u));           /* 0x00B140 move.w $60(a2), d0 */
    if ((uint16_t)r->d[0] != 0x64u) goto L_00B16C;                   /* 0x00B144 cmpi.w #$64, d0 ; 0x00B148 bne.b $b16c */
    r->d[0] = set_word(r->d[0], 0x12Cu);                             /* 0x00B14A move.w #$12c, d0 */
    if (rd8(m, r->a[3] + 0xE9u) == 0u) goto L_00B16C;                /* 0x00B14E tst.b $e9(a3) ; 0x00B152 beq.b $b16c */
    if (rd16(m, r->a[5] + 0x13A6u) < 0xAu) goto L_00B16C;            /* 0x00B154 cmpi.w #$a, $13a6(a5) ; 0x00B15A bcs.b $b16c */
    r->d[0] = set_word(r->d[0], 0x1F4u);                             /* 0x00B15C move.w #$1f4, d0 */
    if (rd16(m, r->a[5] + 0x13A6u) < 0xCu) goto L_00B16C;            /* 0x00B160 cmpi.w #$c, $13a6(a5) ; 0x00B166 bcs.b $b16c */
    r->d[0] = set_word(r->d[0], 0x3E8u);                             /* 0x00B168 move.w #$3e8, d0 */
L_00B16C:
    r->d[0] = (uint16_t)r->d[0] * 0x64u;                             /* 0x00B16C mulu.w #$64, d0 */
    r->d[7] += r->d[0];                                              /* 0x00B170 add.l d0, d7 */
    r->a[1] = 0x00B12Cu;                                             /* 0x00B172 lea.l $b12c(pc), a1 */
    r->a[0] = r->a[5] + 0x30C4u;                                     /* 0x00B176 lea.l $30c4(a5), a0 */
    r->d[1] = 9u;                                                    /* 0x00B17A moveq #$9, d1 */
L_00B17C:
    wr16(m, r->a[0], rd16(m, r->a[1]));                              /* 0x00B17C move.w (a1)+, (a0)+ */
    r->a[1] += 2u;
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x00B17E dbra d1, $b17c */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_00B17C;
    CALL(Kk_00B496, 0x00B496u, 0x00B186u);                           /* 0x00B182 jsr $b496(pc) */
    push_long(m, r, 0x4130C4u);                                      /* 0x00B186 move.l #$4130c4, -(a7) */
    push_word(m, r, 0x5Eu);                                          /* 0x00B18C move.w #$5e, -(a7) */
    CALL(Kk_000C3E, 0x000C3Eu, 0x00B194u);                           /* 0x00B190 jsr $c3e.w */
    r->a[7] += 6u;                                                   /* 0x00B194 addq.l #$6, a7 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00B196 rts */
    r->a[7] += 4u;
    return 0;
}
