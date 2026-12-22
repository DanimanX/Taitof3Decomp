/* ROM 0x009978: pause: when a task slot of kind 0x39 is not there start it, else stop it and go on. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_009978(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00997Eu); r->pc = 0x0099B4u; if (Kk_0099B4(m, r) < 0) return -1; r->a[7] += 4u;/* 0x009978 jsr $99b4.l */
    if ((int16_t)r->d[0] >= 0) goto L_009996;                        /* 0x00997E bpl.b $9996 */
    CALL(Kk_000BC0, 0x000BC0u, 0x009986u);                           /* 0x009980 jsr $bc0.l */
    push_word(m, r, 0x39u);                                          /* 0x009986 move.w #$39, -(a7) */
    CALL(Kk_000C4C, 0x000C4Cu, 0x00998Eu);                           /* 0x00998A jsr $c4c.w */
    r->a[7] += 2u;                                                   /* 0x00998E addq.l #$2, a7 */
    wr8(m, r->a[5] - 0x7EA0u, 0xFFu);                                /* 0x009990 st.b -$7ea0(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009994 rts */
    r->a[7] += 4u;
    return 0;
L_009996:
    push_word(m, r, 0x39u);                                          /* 0x009996 move.w #$39, -(a7) */
    CALL(Kk_000B56, 0x000B56u, 0x00999Eu);                           /* 0x00999A jsr $b56.w */
    r->a[7] += 2u;                                                   /* 0x00999E addq.l #$2, a7 */
    CALL(Kk_009BBE, 0x009BBEu, 0x0099A4u);                           /* 0x0099A0 jsr $9bbe(pc) */
    CALL(Kk_000C16, 0x000C16u, 0x0099AAu);                           /* 0x0099A4 jsr $c16.l */
    wr8(m, r->a[5] - 0x7EA0u, 0u);                                   /* 0x0099AA sf.b -$7ea0(a5) */
    wr32(m, r->a[5] - 0x7EACu, 0u);                                  /* 0x0099AE clr.l -$7eac(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0099B2 rts */
    r->a[7] += 4u;
    return 0;
}
