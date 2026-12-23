/* ROM 0x02A620: debug input toggle/command check using 0x02A5A2 (toggles A2+0x112/0x113 or branches to state-change helpers). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02A620(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02A6E4u: goto L_02A6E4;
    case 0x02A6EAu:                                                  /* 0x02A6EA rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    default: break;
    }
    push_long(m, r, r->a[1]);                                        /* 0x02A620 movem.l d0-d1/a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    CALL(Kk_02A5A2, 0x02A5A2u, 0x02A628u);                           /* 0x02A624 jsr $2a5a2(pc) */
    push_long(m, r, 0x02A65Au);                                      /* 0x02A628 pea.l $2a65a(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x02A62C move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] ^ 0x70u));        /* 0x02A62E eori.w #$70, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x70u));        /* 0x02A632 andi.w #$70, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_02A6A4;                      /* 0x02A636 beq.w $2a6a4 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x02A63A move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] ^ 0x700u));       /* 0x02A63C eori.w #$700, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x700u));       /* 0x02A640 andi.w #$700, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_02A6B4;                      /* 0x02A644 beq.w $2a6b4 */
    if ((r->d[0] & 0x100000u) != 0u) goto L_02A660;                  /* 0x02A648 btst.b #$14, d0 ; 0x02A64C bne.w $2a660 */
    if ((r->d[0] & 0x800000u) != 0u) goto L_02A664;                  /* 0x02A650 btst.b #$17, d0 ; 0x02A654 bne.w $2a664 */
    r->a[7] += 4u;                                                   /* 0x02A658 rts */
    goto L_02A65A;
L_02A65A:
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x02A65A movem.l (a7)+, d0-d1/a0-a1 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A65E rts */
    r->a[7] += 4u;
    return 0;
L_02A660:
    wr8(m, r->a[2] + 0x113u, (uint8_t)~rd8(m, r->a[2] + 0x113u));    /* 0x02A660 not.b $113(a2) */
L_02A664:
    wr8(m, r->a[2] + 0x112u, (uint8_t)~rd8(m, r->a[2] + 0x112u));    /* 0x02A664 not.b $112(a2) */
    r->a[7] += 4u;                                                   /* 0x02A668 rts */
    goto L_02A65A;
L_02A6A4:
    wr16(m, r->a[2] + 0x60u, 1u);                                    /* 0x02A6A4 move.w #$1, $60(a2) */
    wr8(m, r->a[2] + 0x112u, 0u);                                    /* 0x02A6AA sf.b $112(a2) */
    r->a[0] = 0x02A674u;                                             /* 0x02A6AE lea.l $2a674(pc), a0 */
    goto L_02A6C6;                                                   /* 0x02A6B2 bra.b $2a6c6 */
L_02A6B4:
    wr16(m, r->a[2] + 0x86u, 0x1000u);                               /* 0x02A6B4 move.w #$1000, $86(a2) */
    wr32(m, r->a[2] + 0x8Au, 0xFFFFFFFFu);                           /* 0x02A6BA move.l #$ffffffff, $8a(a2) */
    r->a[0] = 0x02A68Cu;                                             /* 0x02A6C2 lea.l $2a68c(pc), a0 */
L_02A6C6:
    wr16(m, r->a[2] + 0x54u, 0u);                                    /* 0x02A6C6 clr.w $54(a2); DATA 0x02A66A-0x02A6A3: the two records passed in A0 (0x02A674, 0x02A68C) and the word list 0x02A66A that they point to */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) ^ 0x40u);              /* 0x02A6CA bchg.b #$6, $1(a2) */
    CALL(Kk_03C5DE, 0x03C5DEu, 0x02A6D6u);                           /* 0x02A6D0 jsr $3c5de.l */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) ^ 0x40u);              /* 0x02A6D6 bchg.b #$6, $1(a2) */
    push_word(m, r, 1u);                                             /* 0x02A6DC move.w #$1, -(a7) */
    push_long(m, r, 0x02A6E4u);                                      /* 0x02A6E0 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_02A6E4:
    r->a[7] += 2u;                                                   /* 0x02A6E4 addq.l #$2, a7 */
    wr16(m, r->a[2] + 0x54u, 0u);                                    /* 0x02A6E6 clr.w $54(a2) */
    r->pc = 0x02A6EAu; return 0;
}
