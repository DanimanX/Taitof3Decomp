/* ROM 0x03A2C4: AI movement/attack selector: roll PRNG (0x001FFA) to pick one of 4 ranges, check distance via 0x02ABAA, then enter 0x03A514/0x03A526 (0x02AAB8) or 0x02AA3C until task yield at 0x000A86. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* ROM 0x02ABAA: walk until the opponent is at the distance D0.w (Kk_02ABB0; that one waits at 0x000A86). */
static int s_02ABAA(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0)                                        /* 0x02ABAA tst.w d2 ; 0x02ABAC bpl.b $2abb0 */
        r->d[2] = set_word(r->d[2], (uint16_t)-(int32_t)r->d[2]);    /* 0x02ABAE neg.w d2 */
    r->pc = 0x02ABB0u;
    return Kk_02ABB0(m, r);
}

/* ROM 0x03A514 / 0x03A526: jump forward (command 0x22) with the range box in D1/D4, through Kk_02AAB8. */
static int jump_box(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t d4)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x03A536 swap d0 */
    r->d[0] = set_word(r->d[0], 0x22u);                              /* 0x03A538 move.w #$22, d0 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x03A53C move.b #$ff, $67(a2) */
    r->pc = 0x02AAB8u;                                               /* 0x03A542 jmp $2aab8.l */
    return Kk_02AAB8(m, r);
}

static int s_03A514(const f3mem_t *m, f3regs_t *r)
{
    return jump_box(m, r, 6u, 0x00700030u, 0x00680038u);             /* 0x03A514 move.w #$6, d0 ; 0x03A518 move.l #$700030, d1 ; 0x03A51E move.l #$680038, d4 ; 0x03A524 bra.b $3a536 */
}

static int s_03A526(const f3mem_t *m, f3regs_t *r)
{
    return jump_box(m, r, 4u, 0x00800030u, 0x007A0038u);             /* 0x03A526 move.w #$4, d0 ; 0x03A52A move.l #$800030, d1 ; 0x03A530 move.l #$7a0038, d4 */
}

int Kk_03A2C4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A526u: return s_03A526(m, r);                          /* it always ends with a yield */
    case 0x03A2EEu: goto L_03A2EE;
    case 0x03A2F2u: goto L_03A2F2;
    case 0x03A304u: goto L_03A304;
    case 0x03A308u: goto L_03A308;
    case 0x03A31Au: goto L_03A31A;
    case 0x03A336u: goto L_03A336;
    case 0x03A35Cu: goto L_03A35C;
    default: break;
    }
    r->d[0] = 0x7Fu;                                                 /* 0x03A2C4 moveq #$7f, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x03A2C6 swap d0 */
    CALL(Kk_001FFA, 0x001FFAu, 0x03A2CCu);                           /* 0x03A2C8 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x3A83u));      /* 0x03A2CC subi.w #$3a83, d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - 0x3A83u) goto L_03A2E0;        /* 0x03A2D0 bcs.b $3a2e0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x1D41u));      /* 0x03A2D2 subi.w #$1d41, d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - 0x1D41u) goto L_03A2F6;        /* 0x03A2D6 bcs.b $3a2f6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x3A83u));      /* 0x03A2D8 subi.w #$3a83, d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - 0x3A83u) goto L_03A30C;        /* 0x03A2DC bcs.b $3a30c */
    goto L_03A31E;                                                   /* 0x03A2DE bra.b $3a31e */
L_03A2E0:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x03A2E0 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x80u));        /* 0x03A2E4 addi.w #$80, d0 */
    CALL(s_02ABAA, 0x02ABAAu, 0x03A2EEu);                           /* 0x03A2E8 jsr $2abaa.l */
L_03A2EE:
    CALL(s_03A514, 0x03A514u, 0x03A2F2u);                           /* 0x03A2EE jsr $3a514(pc) */
L_03A2F2:
    r->pc = 0x03A5C4u; return 0;                                     /* 0x03A2F2 bra.w $3a5c4 */
L_03A2F6:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x03A2F6 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x80u));        /* 0x03A2FA addi.w #$80, d0 */
    CALL(s_02ABAA, 0x02ABAAu, 0x03A304u);                           /* 0x03A2FE jsr $2abaa.l */
L_03A304:
    CALL(s_03A514, 0x03A514u, 0x03A308u);                           /* 0x03A304 jsr $3a514(pc) */
L_03A308:
    r->pc = 0x03A5CCu; return 0;                                     /* 0x03A308 bra.w $3a5cc */
L_03A30C:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x03A30C andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x80u));        /* 0x03A310 addi.w #$80, d0 */
    CALL(s_02ABAA, 0x02ABAAu, 0x03A31Au);                           /* 0x03A314 jsr $2abaa.l */
L_03A31A:
    return s_03A514(m, r);                                    /* 0x03A31A bra.w $3a514 */
L_03A31E:
    CALL(Kk_001FFA, 0x001FFAu, 0x03A322u);                           /* 0x03A31E jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x03A322 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x6Eu));        /* 0x03A326 addi.w #$6e, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x03A32A swap d0 */
    r->d[0] = set_word(r->d[0], 0x80u);                              /* 0x03A32C move.w #$80, d0 */
    CALL(s_02ABAA, 0x02ABAAu, 0x03A336u);                           /* 0x03A330 jsr $2abaa.l */
L_03A336:
    CALL(Kk_001FFA, 0x001FFAu, 0x03A33Au);                           /* 0x03A336 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x9999u));      /* 0x03A33A subi.w #$9999, d0 */
    if ((uint16_t)r->d[0] <= 0xFFFFu - 0x9999u) return s_03A526(m, r); /* 0x03A33E bcc.w $3a526 */
    r->d[0] = set_word(r->d[0], 4u);                                 /* 0x03A342 move.w #$4, d0 */
    r->pc = 0x02AA3Cu; return Kk_02AA3C(m, r);                                    /* 0x03A346 jmp $2aa3c.l */
L_03A35C:
    CALL(Kk_001FFA, 0x001FFAu, 0x03A360u);                           /* 0x03A35C jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xCu));         /* 0x03A360 andi.w #$c, d0 */
    /* DATA 0x03A34C-0x03A35B: 4 jump targets (0003A36A 0003A380 0003A39E 0003A3D8) read by 0x03A364 */
    r->pc = rd32(m, 0x03A34Cu + (uint32_t)(int16_t)r->d[0]); return 0; /* 0x03A364 jmp ([$4a34c, pc, d0.w]) */
}
