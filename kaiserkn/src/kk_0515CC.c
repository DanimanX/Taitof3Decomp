/* ROM 0x0515CC: draw debug menu cursor (0x05187A), redraw selected entry text in color 0x12 (0x051854), then draw header "[ MENU ]" (0x05189A) up to the first per-character frame wait at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x051984: draw string A0, or clear A5+0x6314 words of the text layer. */
static int sub_051984(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x051984u;
    if (Kk_051984(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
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
