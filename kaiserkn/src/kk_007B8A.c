/* ROM 0x007B8A: play the sounds of the list A2+0xB8 (count, then frame.w and sound.w) that belong to the current frame A2+0x62. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x096D0A: play sound: nothing while the sound is off (gate), else 0x096D1A */
static int sub_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D0A tst.b $1398(a5) ; 0x096D0E bmi.b $96d1a */
    if ((rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D10 btst.b #$6, $3156(a5) ; 0x096D16 bne.b $96d1a */
    r->pc = rd32(m, r->a[7]);                                        /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_007B8A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[2] + 0xB8u);                              /* 0x007B8A movea.l $b8(a2), a0 */
    r->d[0] = r->a[0];                                               /* 0x007B8E move.l a0, d0 */
    if (r->d[0] != 0u) goto L_007B94;                                /* 0x007B90 bne.b $7b94 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007B92 rts */
    r->a[7] += 4u;
    return 0;
L_007B94:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                   /* 0x007B94 move.w (a0)+, d1 */
    r->a[0] += 2u;
L_007B96:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x007B96 move.w (a0), d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_007BBA;                      /* 0x007B98 beq.b $7bba */
    if ((uint16_t)r->d[0] != rd16(m, r->a[2] + 0x62u)) goto L_007BBA; /* 0x007B9A cmp.w $62(a2), d0 ; 0x007B9E bne.b $7bba */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u));              /* 0x007BA0 move.w $2(a0), d0 */
    if (rd16(m, r->a[2] + 0x14u) == 6u) goto L_007BB0;               /* 0x007BA4 cmpi.w #$6, $14(a2) ; 0x007BAA beq.b $7bb0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xF0u));        /* 0x007BAC addi.w #$f0, d0 */
L_007BB0:
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x007BB0 move.w d0, -(a7) */
    CALL(sub_096D0A, 0x096D0Au, 0x007BB8u);                           /* 0x007BB2 jsr $96d0a.l */
    r->a[7] += 2u;                                                   /* 0x007BB8 addq.l #$2, a7 */
L_007BBA:
    r->a[0] += 4u;                                                   /* 0x007BBA addq.l #$4, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x007BBC subq.w #$1, d1 */
    if ((uint16_t)r->d[1] != 0u) goto L_007B96;                      /* 0x007BBE bne.b $7b96 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007BC0 rts */
    r->a[7] += 4u;
    return 0;
}
