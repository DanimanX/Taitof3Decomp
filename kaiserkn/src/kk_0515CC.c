/* ROM 0x0515CC: draw debug menu cursor (0x05187A), redraw selected entry text in color 0x12 (0x051854), then draw header "[ MENU ]" (0x05189A) up to the first per-character frame wait at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x051A14: wait A5+0x6310 frames. Returns 1 when it yields (arrival at 0x000A86). */
static int sub_051A14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t n;

    push_long(m, r, r->d[0]);                                      /* 0x051A14 movem.l d0,-(a7) */
    n = rd16(m, r->a[5] + 0x6310u);                                /* 0x051A18 move.w $6310(a5),d0 */
    r->d[0] = set_word(r->d[0], n);
    if (n != 0u) {
        push_word(m, r, 1u);                                       /* 0x051A22 move.w #$1,-(a7) */
        push_long(m, r, 0x00051A2Au);                              /* 0x051A26 jsr $a86.w */
        r->pc = 0x000A86u;
        return 1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x051A34 movem.l (a7)+,d0 */
    r->a[7] += 8u;                                                 /* 0x051A38 rts (pop d0 + return addr) */
    return 0;
}

/* ROM 0x051984: draw string A0, or clear A5+0x6314 words of the text layer. */
static int sub_051984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a1;

    r->a[7] -= 16u;                                                /* 0x051984 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x051988 move.b #$ff,$6313(a5) */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x630Cu));                 /* 0x05198E move.w $630c(a5),d0 */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x630Eu));                 /* 0x051992 move.w $630e(a5),d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 1));              /* 0x051996 lsl.w #$1,d0 */
    d1 = (uint32_t)((int32_t)(int16_t)d1 * 0x80);                  /* 0x051998 muls.w #$80,d1 */
    a1 = 0x0061CECEu;                                              /* 0x05199C movea.l #$61cece,a1 */
    a1 -= (uint32_t)(int32_t)(int16_t)d0;                          /* 0x0519A2 suba.w d0,a1 */
    a1 -= (uint32_t)(int32_t)(int16_t)d1;                          /* 0x0519A4 suba.w d1,a1 */
    r->d[1] = d1;

    if ((int16_t)rd16(m, a5 + 0x6314u) < 0) {                      /* 0x0519A6 tst.w $6314(a5) */
        r->d[0] = (uint32_t)((rd8(m, a5 + 0x6312u) & 0x7Eu) | 0x81u); /* 0x0519AE..0x0519BC */
        for (;;) {
            wr8(m, a1, (uint8_t)r->d[0]);                          /* 0x0519C0 move.b d0,(a1) */
            wr8(m, a1 + 1u, rd8(m, r->a[0]));                      /* 0x0519C2 move.b (a0)+,$1(a1) */
            r->a[0] += 1u;
            if (rd8(m, r->a[0]) == 0u) {                           /* 0x0519C6..0x0519C8 tst.b (a0) ; beq.w $519dc */
                break;
            }
            a1 -= 2u;                                              /* 0x0519CC adda.w #$fffe,a1 */
            r->a[1] = a1;
            push_long(m, r, 0x000519D6u);                          /* 0x0519D0 jsr $51a14.l */
            if (sub_051A14(m, r)) {
                return 1;
            }
        }
    } else {
        /* 0x0519E8..0x051A0E (not counted: impossible, the texts drawn before have set $6314 to FFFF) */
        return -1;
    }

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x0519DC move.b #$ff,$6313(a5) */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0519E2 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;                                                /* 0x0519E6 rts (pop regs + return addr) */
    return 0;
}

int Kk_0515CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0515DCu: goto L_0515DC;
    case 0x0515CCu: break;
    case 0x0515E8u: goto L_0515E8;
    default: return -1;
    }

    r->a[1] = 0x004161A6u;                                         /* 0x0515CC lea.l $4161a6.l, a1 */
    r->a[0] = 0x00051978u;                                         /* 0x0515D2 lea.l $51978(pc), a0 */
    push_long(m, r, 0x000515DCu);                                  /* 0x0515D6 jsr $5187a.l */
    if (Kk_05187A(m, r) < 0) {
        return -1;
    }
L_0515DC:
    wr8(m, a5 + 0x6312u, 0x12u);                                   /* 0x0515DC move.b #$12, $6312(a5) */
    push_long(m, r, 0x000515E8u);                                  /* 0x0515E2 jsr $51854.l */
    if (Kk_051854(m, r) < 0) {
        return -1;
    }

L_0515E8:                                                          /* 0x0515E8 jmp $5189a.l */
    wr16(m, a5 + 0x630Cu, 0x000Au);                                /* 0x05189A move.w #$a, $630c(a5) */
    wr16(m, a5 + 0x630Eu, 0x0002u);                                /* 0x0518A0 move.w #$2, $630e(a5) */
    wr16(m, a5 + 0x6310u, 0x0004u);                                /* 0x0518A6 move.w #$4, $6310(a5) */
    wr8(m, a5 + 0x6312u, 0x10u);                                   /* 0x0518AC move.b #$10, $6312(a5) */
    r->a[0] = 0x0005197Au;                                         /* 0x0518B2 lea.l $5197a(pc), a0 */
    push_long(m, r, 0x000518BCu);                                  /* 0x0518B6 jsr $51984.l */
    {
        int q = sub_051984(m, r);
        if (q != 0) {
            return q < 0 ? -1 : 0;                                 /* 1: yielded in 0x051A14 */
        }
    }
    /* 0x0518BC jmp $515ee.l (not counted: impossible, the text is longer than one letter, so drawing it yields) */
    return -1;
}
