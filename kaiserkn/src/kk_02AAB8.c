/* ROM 0x02AAB8: start the jump command in the high word of D0, wait in the air for the range box in D1/D4 to hold the opponent, then go to 0x02AA96 to press the attack in the low word. */
#include "kk_auto.h"
int Kk_02AA22(const f3mem_t *m, f3regs_t *r);

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02AAB8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AAC4u: goto L_02AAC4;
    case 0x02AAD0u: goto L_02AAD0;
    default: break;
    }
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x02AAB8 move.w d0, -(a7) */
    push_long(m, r, r->d[1]);                                        /* 0x02AABA move.l d1, -(a7) */
    push_long(m, r, r->d[4]);                                        /* 0x02AABC move.l d4, -(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02AABE swap d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02AAC4u);                           /* 0x02AAC0 jsr $2aa22(pc) */
L_02AAC4:
    if (r->d[0] == 0u) goto L_02A4E4;                                /* 0x02AAC4 beq.w $2a4e4 */
    r->d[4] = rd32(m, r->a[7]);                                      /* 0x02AAC8 move.l (a7)+, d4 */
    r->a[7] += 4u;
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                     /* 0x02AACA swap d4 */
L_02AACC:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AAD0u);                           /* 0x02AACC jsr $2a8a2(pc) */
L_02AAD0:
    if (rd16(m, r->a[2] + 0x5Au) == 0x47u) goto L_02AACC;            /* 0x02AAD0 cmpi.w #$47, $5a(a2) ; 0x02AAD6 beq.b $2aacc */
    if ((r->d[7] & 0x80000000u) == 0u) goto L_02A4EE;                /* 0x02AAD8 btst.b #$1f, d7 ; 0x02AADC beq.w $2a4ee */
    if ((r->d[7] & 4u) == 0u) goto L_02AACC;                         /* 0x02AAE0 btst.b #$2, d7 ; 0x02AAE4 beq.b $2aacc */
    if ((r->d[6] & 0x80000000u) != 0u) goto L_02AB02;                /* 0x02AAE6 btst.b #$1f, d6 ; 0x02AAEA bne.b $2ab02 */
    if ((int16_t)rd16(m, r->a[2] + 0x3Cu) >= 0) goto L_02AACC;       /* 0x02AAEC tst.w $3c(a2) ; 0x02AAF0 bpl.b $2aacc */
    if ((uint16_t)r->d[2] > (uint16_t)r->d[4]) goto L_02AACC;        /* 0x02AAF2 cmp.w d4, d2 ; 0x02AAF4 bhi.b $2aacc */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                     /* 0x02AAF6 swap d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                  /* 0x02AAF8 move.w d4, d1 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                     /* 0x02AAFA swap d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[3]));      /* 0x02AAFC add.w d3, d1 */
    if ((uint16_t)r->d[1] >= (uint16_t)r->d[3]) goto L_02AACC;       /* 0x02AAFE bcc.b $2aacc */
    r->pc = 0x02AA96u; return 0;                                     /* 0x02AB00 bra.b $2aa96 */
L_02AB02:
    if ((uint16_t)r->d[2] > rd16(m, r->a[7])) goto L_02AACC;         /* 0x02AB02 cmp.w (a7), d2 ; 0x02AB04 bhi.b $2aacc */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 2u));              /* 0x02AB06 move.w $2(a7), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                  /* 0x02AB0A move.w d3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[0]));      /* 0x02AB0C add.w d0, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02AB0E add.w d0, d0 */
    if ((uint16_t)r->d[1] > (uint16_t)r->d[0]) goto L_02AACC;        /* 0x02AB10 cmp.w d0, d1 ; 0x02AB12 bhi.b $2aacc */
    r->pc = 0x02AA96u; return 0;                                     /* 0x02AB14 bra.b $2aa96 */
L_02A4E4:
    r->a[7] += 0xAu;                                                 /* 0x02A4E4 adda.l #$a, a7 */
    r->d[0] = 0u;                                                    /* 0x02A4EA moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A4EC rts */
    r->a[7] += 4u;
    return 0;
L_02A4EE:
    r->a[7] += 6u;                                                   /* 0x02A4EE addq.l #$6, a7 */
    r->d[0] = 0u;                                                    /* 0x02A4F0 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A4F2 rts */
    r->a[7] += 4u;
    return 0;
}
