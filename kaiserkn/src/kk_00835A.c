/* ROM 0x00835A: test menu: print "n COIN" of coin slot 2 (0x008360: slot 1). */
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

/* 0x00847E: print the coin number of (A1) (high digit), first change it when its line is selected (Z) */
static int sub_00847E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)(r->sr & 0x1Fu));          /* 0x00847E move.w ccr, d0 */
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[1])));         /* 0x008480 move.b (a1), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)((uint8_t)r->d[3] >> 4));   /* 0x008482 lsr.b #$4, d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)(r->d[3] & 0xFu));          /* 0x008484 andi.b #$f, d3 */
    r->d[2] = 4u;                                                    /* 0x008488 moveq #$4, d2 */
    r->sr = (r->sr & ~0x1Fu) | (r->d[0] & 0x1Fu);                    /* 0x00848A move.w d0, ccr */
    CALL(Kk_008498, 0x008498u, 0x00848Eu);                           /* 0x00848C bsr.b $8498.l */
    r->d[3] = set_byte(r->d[3], (uint8_t)(r->d[3] << 4));            /* 0x00848E lsl.b #$4, d3 */
    wr8(m, r->a[1], rd8(m, r->a[1]) & 0xFu);                         /* 0x008490 andi.b #$f, (a1) */
    wr8(m, r->a[1], rd8(m, r->a[1]) | (uint8_t)r->d[3]);             /* 0x008494 or.b d3, (a1) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x008496 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00835A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x008360u: goto L_008360;          /* slot 1 */
    default: break;
    }
    r->a[1] = r->a[5] + 0x3159u;                                     /* 0x00835A lea.l $3159(a5), a1 */
    goto L_008364;                                                   /* 0x00835E bra.b $8364 */
L_008360:
    r->a[1] = r->a[5] + 0x3158u;                                     /* 0x008360 lea.l $3158(a5), a1 */
L_008364:
    CALL(sub_00847E, 0x00847Eu, 0x008368u);                           /* 0x008364 jsr $847e(pc) */
    print_text(m, r, 0x00836Cu);                              /* DATA 0x00836C-0x008371: inline text " COIN" read by 0x0022B2 */ /* 0x008368 jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x008372 rts */
    r->a[7] += 4u;
    return 0;
}
