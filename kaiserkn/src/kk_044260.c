/* ROM 0x044260: sound-repeat task that plays sound command 0x01BA three times with 20-frame pauses via 0x000A86, then terminates via 0x000CFE. */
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

int Kk_044260(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x044260u: break;
    case 0x044274u: goto L_044274;
    case 0x04428Au: goto L_04428A;
    default: return -1;
    }

    push_word(m, r, 0x01BAu);                          /* 0x044260 move.w #$1ba, -(a7) */
    push_long(m, r, 0x0004426Au);                      /* 0x044264 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x04426A addq.l #$2, a7 */
    push_word(m, r, 0x0014u);                          /* 0x04426C move.w #$14, -(a7) */
    push_long(m, r, 0x00044274u);                      /* 0x044270 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_044274:
    r->a[7] += 2u;                                     /* 0x044274 addq.l #$2, a7 */
    push_word(m, r, 0x01BAu);                          /* 0x044276 move.w #$1ba, -(a7) */
    push_long(m, r, 0x00044280u);                      /* 0x04427A jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x044280 addq.l #$2, a7 */
    push_word(m, r, 0x0014u);                          /* 0x044282 move.w #$14, -(a7) */
    push_long(m, r, 0x0004428Au);                      /* 0x044286 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04428A:
    r->a[7] += 2u;                                     /* 0x04428A addq.l #$2, a7 */
    push_word(m, r, 0x01BAu);                          /* 0x04428C move.w #$1ba, -(a7) */
    push_long(m, r, 0x00044296u);                      /* 0x044290 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x044296 addq.l #$2, a7 */
    push_long(m, r, 0x0004429Cu);                      /* 0x044298 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
