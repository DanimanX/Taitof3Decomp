/* ROM 0x00A6E6: part of 0x00A650: with D1 coins missing blink "INSERT n COINS TO START" and "GAME OVER" by turns, 0x1E frames each. */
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

/* 0x0022F8: print the low byte of D0 as 3 decimal digits before A0 */
static int sub_0022F8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);                                        /* 0x0022F8 movem.l d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    r->d[4] = r->d[0];                                               /* 0x0022FC move.l d0, d4 */
    r->d[4] &= 0xFFu;                                                /* 0x0022FE andi.l #$ff, d4 */
    r->d[5] = set_word(r->d[5], 0x20u);                              /* 0x002304 move.w #$20, d5 */
    r->pc = 0x00232Cu; return Kk_00232C(m, r);                       /* 0x002308 bra.b $232c */
}

int Kk_00A6E6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00A72Eu: goto L_00A72E;
    case 0x00A766u: goto L_00A766;
    default: break;
    }
L_00A6E6:
    r->d[7] = set_word(r->d[7], 0x1Du);                              /* 0x00A6E6 move.w #$1d, d7 */
L_00A6EA:
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x00A6EA move.w #$8300, d6 */
    r->a[0] = 0x61C536u;                                             /* 0x00A6EE lea.l $61c536.l, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                  /* 0x00A6F4 move.w d1, d0 */
    CALL(sub_0022F8, 0x0022F8u, 0x00A6FAu);                           /* 0x00A6F6 jsr $22f8.w */
    r->a[0] = 0x61C540u;                                             /* 0x00A6FA lea.l $61c540.l, a0 */
    print_text(m, r, 0x00A704u);                              /* DATA 0x00A704-0x00A70B: inline text "INSERT" read by 0x0022B2 */ /* 0x00A700 jsr $22b2.w */
    r->a[0] = 0x61C530u;                                             /* 0x00A70C lea.l $61c530.l, a0 */
    print_text(m, r, 0x00A716u);                              /* DATA 0x00A716-0x00A725: inline text " COINS TO START" read by 0x0022B2 */ /* 0x00A712 jsr $22b2.w */
    push_word(m, r, 1u);                                             /* 0x00A726 move.w #$1, -(a7) */
    push_long(m, r, 0x00A72Eu);                                      /* 0x00A72A jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00A72E:
    r->a[7] += 2u;                                                   /* 0x00A72E addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00A730 dbra d7, $a6ea */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00A6EA;
    r->d[7] = set_word(r->d[7], 0x1Du);                              /* 0x00A734 move.w #$1d, d7 */
L_00A738:
    r->d[6] = set_word(r->d[6], 0x8900u);                            /* 0x00A738 move.w #$8900, d6 */
    r->a[0] = 0x61C540u;                                             /* 0x00A73C lea.l $61c540.l, a0 */
    print_text(m, r, 0x00A746u);                              /* DATA 0x00A746-0x00A75D: inline text "       GAME OVER       " read by 0x0022B2 */ /* 0x00A742 jsr $22b2.w */
    push_word(m, r, 1u);                                             /* 0x00A75E move.w #$1, -(a7) */
    push_long(m, r, 0x00A766u);                                      /* 0x00A762 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00A766:
    r->a[7] += 2u;                                                   /* 0x00A766 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00A768 dbra d7, $a738 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00A738;
    goto L_00A6E6;                                                   /* 0x00A76C bra.w $a6e6 */
}
