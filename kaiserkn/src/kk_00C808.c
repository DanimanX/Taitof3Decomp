/* ROM 0x00C808: player 1 fighter task: set up the struct popped from the stack and go to its control routine after one frame. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00C808(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00C816u: goto L_00C816;
    case 0x00C88Au: goto L_00C88A;
    default: break;
    }
    r->a[2] = rd32(m, r->a[7]);                                      /* 0x00C808 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Au));           /* 0x00C80A move.w $1a(a2), d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_00C816;                      /* 0x00C80E beq.b $c816 */
    r->pc = 0x00CCC0u; return 0;                                     /* 0x00C810 jmp $ccc0.l */
L_00C816:
    wr16(m, r->a[2] + 0x14u, 6u);                                    /* 0x00C816 move.w #$6, $14(a2) */
    wr16(m, r->a[2] + 8u, 0u);                                       /* 0x00C81C move.w #$0, $8(a2) */
    wr16(m, r->a[2] + 0xCu, 0x300u);                                 /* 0x00C822 move.w #$300, $c(a2) */
    wr16(m, r->a[2] + 0x12u, 0x10u);                                 /* 0x00C828 move.w #$10, $12(a2) */
    r->a[0] = r->a[5] + 0x33CCu;                                     /* 0x00C82E lea.l $33cc(a5), a0 */
    wr32(m, r->a[2] + 0x6Cu, r->a[0]);                               /* 0x00C832 move.l a0, $6c(a2) */
    r->a[0] = r->a[5] + 0x35D0u;                                     /* 0x00C836 lea.l $35d0(a5), a0 */
    wr32(m, r->a[2] + 0x70u, r->a[0]);                               /* 0x00C83A move.l a0, $70(a2) */
    r->a[0] = r->a[5] + 0x378Cu;                                     /* 0x00C83E lea.l $378c(a5), a0 */
    wr32(m, r->a[2] + 0x74u, r->a[0]);                               /* 0x00C842 move.l a0, $74(a2) */
    r->a[0] = r->a[5] + 0x3948u;                                     /* 0x00C846 lea.l $3948(a5), a0 */
    wr32(m, r->a[2] + 0x2Cu, r->a[0]);                               /* 0x00C84A move.l a0, $2c(a2) */
    wr32(m, r->a[0], 0u);                                            /* 0x00C84E clr.l (a0) */
    r->a[0] = r->a[5] + 0x3A20u;                                     /* 0x00C850 lea.l $3a20(a5), a0 */
    wr32(m, r->a[2] + 0x30u, r->a[0]);                               /* 0x00C854 move.l a0, $30(a2) */
    wr32(m, r->a[0], 0u);                                            /* 0x00C858 clr.l (a0) */
    r->a[0] = r->a[5] + 0x3AF8u;                                     /* 0x00C85A lea.l $3af8(a5), a0 */
    wr32(m, r->a[2] + 0xC0u, r->a[0]);                               /* 0x00C85E move.l a0, $c0(a2) */
    wr32(m, r->a[0], 0u);                                            /* 0x00C862 clr.l (a0) */
    r->a[0] = r->a[5] + 0x3BD0u;                                     /* 0x00C864 lea.l $3bd0(a5), a0 */
    wr32(m, r->a[2] + 0xAAu, r->a[0]);                               /* 0x00C868 move.l a0, $aa(a2) */
    if (rd8(m, r->a[5] + 0x13CBu) == 0u) goto L_00C882;              /* 0x00C86C tst.b $13cb(a5) ; 0x00C870 beq.b $c882 */
    push_long(m, r, 0xC9A6u);                                        /* 0x00C872 move.l #$c9a6, -(a7) */
    push_word(m, r, 3u);                                             /* 0x00C878 move.w #$3, -(a7) */
    CALL(Kk_000C56, 0x000C56u, 0x00C880u);                           /* 0x00C87C jsr $c56.w */
    r->a[7] += 6u;                                                   /* 0x00C880 addq.l #$6, a7 */
L_00C882:
    push_word(m, r, 1u);                                             /* 0x00C882 move.w #$1, -(a7) */
    push_long(m, r, 0x00C88Au);                                      /* 0x00C886 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00C88A:
    r->a[7] += 2u;                                                   /* 0x00C88A addq.l #$2, a7 */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00C88C movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00C890 jmp (a0) */
    return 0;
}
