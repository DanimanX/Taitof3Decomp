/* ROM 0x002076: few free tasks: sound 1 and the text "TCB WARNING". */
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

int Kk_002076(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                             /* 0x002076 move.w #$1, -(a7) */
    CALL(sub_096D0A, 0x096D0Au, 0x002080u);                           /* 0x00207A jsr $96d0a.l */
    r->a[7] += 2u;                                                   /* 0x002080 addq.l #$2, a7 */
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x002082 move.w #$8500, d6 */
    r->a[0] = 0x61C8B4u;                                             /* 0x002086 lea.l $61c8b4.l, a0 */
    print_text(m, r, 0x002090u);                              /* DATA 0x002090-0x00209B: inline text "TCB WARNING" read by 0x0022B2 */ /* 0x00208C jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00209C rts */
    r->a[7] += 4u;
    return 0;
}
