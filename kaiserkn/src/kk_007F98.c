/* ROM 0x007F98: sound test: send the volume (A1) and balance 1(A1) to the sound CPU. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x007FCC: limit D0.b to 0..0x3F */
static int sub_007FCC(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)r->d[0] < 0) goto L_007FDA;                          /* 0x007FCC tst.b d0 ; 0x007FCE bmi.b $7fda */
    if ((uint8_t)r->d[0] <= 0x3Fu) goto L_007FD8;                    /* 0x007FD0 cmpi.b #$3f, d0 ; 0x007FD4 bls.b $7fd8 */
    r->d[0] = 0x3Fu;                                                 /* 0x007FD6 moveq #$3f, d0 */
L_007FD8:
    r->pc = rd32(m, r->a[7]);                                        /* 0x007FD8 rts */
    r->a[7] += 4u;
    return 0;
L_007FDA:
    r->d[0] = 0u;                                                    /* 0x007FDA moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007FDC rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_007F98(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[1])));         /* 0x007F98 move.b (a1), d0 */
    wr8(m, 0xC007F8u, (uint8_t)r->d[0]);                             /* 0x007F9A move.b d0, $c007f8.l */
    wr8(m, 0xC007F9u, (uint8_t)r->d[0]);                             /* 0x007FA0 move.b d0, $c007f9.l */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x007FA6 ext.w d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[1] + 1u)));    /* 0x007FA8 move.b $1(a1), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]); /* 0x007FAC ext.w d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1] * (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x007FAE muls.w d0, d1 */
    { int32_t v = (int32_t)r->d[1]; r->d[1] = ((uint32_t)(v % 63) << 16) | (uint16_t)(v / 63); }  /* never overflows here */ /* 0x007FB0 divs.w #$3f, d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] - r->d[1]));       /* 0x007FB4 sub.b d1, d0 */
    CALL(sub_007FCC, 0x007FCCu, 0x007FB8u);                           /* 0x007FB6 bsr.b $7fcc.l */
    wr8(m, 0xC007FAu, (uint8_t)r->d[0]);                             /* 0x007FB8 move.b d0, $c007fa.l */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] + rd8(m, r->a[1]))); /* 0x007FBE add.b (a1), d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)r->d[1]);                   /* 0x007FC0 move.b d1, d0 */
    CALL(sub_007FCC, 0x007FCCu, 0x007FC4u);                           /* 0x007FC2 bsr.b $7fcc.l */
    wr8(m, 0xC007FBu, (uint8_t)r->d[0]);                             /* 0x007FC4 move.b d0, $c007fb.l */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007FCA rts */
    r->a[7] += 4u;
    return 0;
}
