/* ROM 0x008374: test menu: print "n CREDIT" of coin slot 2 (0x00837A: slot 1). */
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

/* 0x008468: print the credit number of (A1) (low digit), first change it when its line is selected (Z) */
static int sub_008468(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)(r->sr & 0x1Fu));          /* 0x008468 move.w ccr, d0 */
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[1])));         /* 0x00846A move.b (a1), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)(r->d[3] & 0xFu));          /* 0x00846C andi.b #$f, d3 */
    r->d[2] = 6u;                                                    /* 0x008470 moveq #$6, d2 */
    r->sr = (r->sr & ~0x1Fu) | (r->d[0] & 0x1Fu);                    /* 0x008472 move.w d0, ccr */
    CALL(Kk_008498, 0x008498u, 0x008476u);                           /* 0x008474 bsr.b $8498.l */
    wr8(m, r->a[1], rd8(m, r->a[1]) & 0xF0u);                        /* 0x008476 andi.b #$f0, (a1) */
    wr8(m, r->a[1], rd8(m, r->a[1]) | (uint8_t)r->d[3]);             /* 0x00847A or.b d3, (a1) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00847C rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_008374(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00837Au: goto L_00837A;          /* slot 1 */
    default: break;
    }
    r->a[1] = r->a[5] + 0x3159u;                                     /* 0x008374 lea.l $3159(a5), a1 */
    goto L_00837E;                                                   /* 0x008378 bra.b $837e */
L_00837A:
    r->a[1] = r->a[5] + 0x3158u;                                     /* 0x00837A lea.l $3158(a5), a1 */
L_00837E:
    r->a[0] = r->a[0] - 0xEu;                                        /* 0x00837E lea.l -$e(a0), a0 */
    CALL(sub_008468, 0x008468u, 0x008386u);                           /* 0x008382 jsr $8468(pc) */
    print_text(m, r, 0x00838Au);                              /* DATA 0x00838A-0x008391: inline text " CREDIT" read by 0x0022B2 */ /* 0x008386 jsr $22b2.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x008392 rts */
    r->a[7] += 4u;
    return 0;
}
