/* ROM 0x0098F6: tile viewer: print code D0, colour D2 and width D1. */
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

int Kk_0098F6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                        /* 0x0098F6 move.l d0, -(a7) */
    r->a[0] = 0x61CEC8u;                                             /* 0x0098F8 lea.l $61cec8.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8100u);                            /* 0x0098FE move.w #$8100, d6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu));      /* 0x009902 andi.w #$3fff, d0 */
    print_text(m, r, 0x00990Au);                              /* DATA 0x00990A-0x00990F: inline text "CODE:" read by 0x0022B2 */ /* 0x009906 jsr $22b2.w */
    CALL(Kk_002370, 0x002370u, 0x009916u);                           /* 0x009910 jsr $2370.l */
    r->a[0] = 0x61CEB2u;                                             /* 0x009916 lea.l $61ceb2.l, a0 */
    print_text(m, r, 0x009920u);                              /* DATA 0x009920-0x009927: inline text "COLOR:" read by 0x0022B2 */ /* 0x00991C jsr $22b2.w */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                  /* 0x009928 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x00992A andi.w #$ff, d0 */
    CALL(Kk_002370, 0x002370u, 0x009934u);                           /* 0x00992E jsr $2370.l */
    r->a[0] = 0x61CE9Au;                                             /* 0x009934 lea.l $61ce9a.l, a0 */
    print_text(m, r, 0x00993Eu);                              /* DATA 0x00993E-0x009945: inline text "WIDTH:" read by 0x0022B2 */ /* 0x00993A jsr $22b2.w */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                  /* 0x009946 move.w d1, d0 */
    CALL(Kk_002370, 0x002370u, 0x00994Eu);                           /* 0x009948 jsr $2370.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00994E move.l (a7)+, d0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x009950 rts */
    r->a[7] += 4u;
    return 0;
}
