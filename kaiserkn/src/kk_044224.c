/* ROM 0x044224: sound-repeat task that plays sound command 0x00CA three times with 20-frame pauses via 0x000A86, then terminates via 0x000CFE. */
#include "kk_auto.h"

/* ROM 0x096D0A: play sound command if A5+0x1398 < 0 or bit 6 of A5+0x3156 is set; otherwise return immediately. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 &&           /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {        /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
        /* 0x096D18 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }
    return Kk_096D1A(m, r);                            /* 0x096D1A */
}

int Kk_044224(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x044224u: break;
    case 0x044238u: goto L_044238;
    case 0x04424Eu: goto L_04424E;
    default: return -1;
    }

    push_word(m, r, 0x00CAu);                          /* 0x044224 move.w #$ca, -(a7) */
    push_long(m, r, 0x0004422Eu);                      /* 0x044228 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x04422E addq.l #$2, a7 */
    push_word(m, r, 0x0014u);                          /* 0x044230 move.w #$14, -(a7) */
    push_long(m, r, 0x00044238u);                      /* 0x044234 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_044238:
    r->a[7] += 2u;                                     /* 0x044238 addq.l #$2, a7 */
    push_word(m, r, 0x00CAu);                          /* 0x04423A move.w #$ca, -(a7) */
    push_long(m, r, 0x00044244u);                      /* 0x04423E jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x044244 addq.l #$2, a7 */
    push_word(m, r, 0x0014u);                          /* 0x044246 move.w #$14, -(a7) */
    push_long(m, r, 0x0004424Eu);                      /* 0x04424A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04424E:
    r->a[7] += 2u;                                     /* 0x04424E addq.l #$2, a7 */
    push_word(m, r, 0x00CAu);                          /* 0x044250 move.w #$ca, -(a7) */
    push_long(m, r, 0x0004425Au);                      /* 0x044254 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x04425A addq.l #$2, a7 */
    push_long(m, r, 0x00044260u);                      /* 0x04425C jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
