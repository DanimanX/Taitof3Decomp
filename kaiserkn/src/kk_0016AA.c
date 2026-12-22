/* ROM 0x0016AA: coin slot 3: count a coin of A3 and, when the coins of a credit (A4) are complete, add the credits to (A2), 9 at most. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x001A78: coin 3 stuck: count the frames that the switch is held; at 0x1E the error screen 0x001B56 */
static int sub_001A78(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x1E72u) != 2u) goto L_001A90;             /* 0x001A78 cmpi.w #$2, -$1e72(a5) ; 0x001A7E bne.b $1a90 */
    wr8(m, r->a[5] - 0x1E5Eu, rd8(m, r->a[5] - 0x1E5Eu) + 1u);       /* 0x001A80 addq.b #$1, -$1e5e(a5) */
    if (rd8(m, r->a[5] - 0x1E5Eu) == 0x1Eu) { r->pc = 0x001B56u; return 0; } /* 0x001A84 cmpi.b #$1e, -$1e5e(a5) ; 0x001A8A beq.w $1b56 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001A8E rts */
    r->a[7] += 4u;
    return 0;
L_001A90:
    wr8(m, r->a[5] - 0x1E5Eu, 0u);                                   /* 0x001A90 clr.b -$1e5e(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001A94 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0016AA(const f3mem_t *m, f3regs_t *r)
{
    CALL(sub_001A78, 0x001A78u, 0x0016AEu);                           /* 0x0016AA jsr $1a78(pc) */
    if (r->pc == 0x001B56u) return 0;                                /* the error screen never comes back */
    if (rd16(m, r->a[5] - 0x1E72u) != 0u) goto L_0016E0;             /* 0x0016AE cmpi.w #$0, -$1e72(a5) ; 0x0016B4 bne.b $16e0 */
    wr8(m, r->a[5] - 0x1E5Au, rd8(m, r->a[5] - 0x1E5Au) + 1u);       /* 0x0016B6 addq.b #$1, -$1e5a(a5) */
    wr8(m, r->a[5] - 0x1E50u, rd8(m, r->a[5] - 0x1E50u) + 1u);       /* 0x0016BA addq.b #$1, -$1e50(a5) */
    CALL(Kk_097672, 0x097672u, 0x0016C4u);                           /* 0x0016BE jsr $97672.l */
    wr16(m, r->a[3], rd16(m, r->a[3]) + 1u);                         /* 0x0016C4 addq.w #$1, (a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                   /* 0x0016C6 move.w (a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, r->a[3])) goto L_0016E0;        /* 0x0016C8 cmp.w (a3), d0 ; 0x0016CA bne.b $16e0 */
    wr16(m, r->a[3], 0u);                                            /* 0x0016CC clr.w (a3) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                   /* 0x0016CE move.w (a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[4] + 2u))); /* 0x0016D0 add.w $2(a4), d0 */
    if ((int16_t)r->d[0] <= 9) goto L_0016DE;                        /* 0x0016D4 cmpi.w #$9, d0 ; 0x0016D8 ble.b $16de */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x0016DA move.w #$9, d0 */
L_0016DE:
    wr16(m, r->a[2], (uint16_t)r->d[0]);                             /* 0x0016DE move.w d0, (a2) */
L_0016E0:
    r->pc = rd32(m, r->a[7]);                                        /* 0x0016E0 rts */
    r->a[7] += 4u;
    return 0;
}
