/* ROM 0x002230: common part of the fatal errors: sound 1, print PC, SR and IA of the exception frame at SP; stops at 0x00229E for ever. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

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

int Kk_002230(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00222Eu: goto L_00222E;          /* padding nop, nothing goes there */
    case 0x00229Eu: return 0;       /* 0x00229E bra.b $229e: for ever, the state does not change */
    default: break;
    }
L_002230:
    push_word(m, r, 1u);                                             /* 0x002230 move.w #$1, -(a7) */
    CALL(sub_096D0A, 0x096D0Au, 0x00223Au);                           /* 0x002234 jsr $96d0a.l */
    r->a[7] += 2u;                                                   /* 0x00223A addq.l #$2, a7 */
    r->a[0] = 0x61C93Eu;                                             /* 0x00223C lea.l $61c93e.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8100u);                            /* 0x002242 move.w #$8100, d6 */
    print_text(m, r, 0x00224Au);                              /* DATA 0x00224A-0x00224D: inline text "PC=" read by 0x0022B2 */ /* 0x002246 jsr $22b2.w */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 2u));              /* 0x00224E move.w $2(a7), d0 */
    CALL(Kk_002370, 0x002370u, 0x002258u);                           /* 0x002252 jsr $2370.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));              /* 0x002258 move.w $4(a7), d0 */
    CALL(Kk_002370, 0x002370u, 0x002262u);                           /* 0x00225C jsr $2370.l */
    r->a[0] = 0x61C8BEu;                                             /* 0x002262 lea.l $61c8be.l, a0 */
    print_text(m, r, 0x00226Cu);                              /* DATA 0x00226C-0x002273: inline text "SR=    " read by 0x0022B2 */ /* 0x002268 jsr $22b2.w */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                   /* 0x002274 move.w (a7), d0 */
    CALL(Kk_002370, 0x002370u, 0x00227Cu);                           /* 0x002276 jsr $2370.l */
    r->a[0] = 0x61C83Eu;                                             /* 0x00227C lea.l $61c83e.l, a0 */
    print_text(m, r, 0x002286u);                              /* DATA 0x002286-0x002289: inline text "IA=" read by 0x0022B2 */ /* 0x002282 jsr $22b2.w */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 8u));              /* 0x00228A move.w $8(a7), d0 */
    CALL(Kk_002370, 0x002370u, 0x002294u);                           /* 0x00228E jsr $2370.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0xAu));            /* 0x002294 move.w $a(a7), d0 */
    CALL(Kk_002370, 0x002370u, 0x00229Eu);                           /* 0x002298 jsr $2370.l */
    r->pc = 0x00229Eu;                                               /* the endless loop */
    return 0;
L_00222E:
    goto L_002230;
}
