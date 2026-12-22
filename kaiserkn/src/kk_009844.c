/* ROM 0x009844: tile viewer: print code and colour of D0 and width D1. */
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

int Kk_009844(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                        /* 0x009844 move.l d0, -(a7) */
    r->a[0] = 0x61CEC8u;                                             /* 0x009846 lea.l $61cec8.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8100u);                            /* 0x00984C move.w #$8100, d6 */
    print_text(m, r, 0x009854u);                              /* DATA 0x009854-0x009859: inline text "CODE:" read by 0x0022B2 */ /* 0x009850 jsr $22b2.w */
    CALL(Kk_002370, 0x002370u, 0x00985Eu);                           /* 0x00985A jsr $2370.w */
    r->a[0] = 0x61CEB2u;                                             /* 0x00985E lea.l $61ceb2.l, a0 */
    print_text(m, r, 0x009868u);                              /* DATA 0x009868-0x00986F: inline text "COLOR:" read by 0x0022B2 */ /* 0x009864 jsr $22b2.w */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x009870 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x009872 andi.w #$ff, d0 */
    CALL(Kk_002370, 0x002370u, 0x00987Au);                           /* 0x009876 jsr $2370.w */
    r->a[0] = 0x61CE9Au;                                             /* 0x00987A lea.l $61ce9a.l, a0 */
    print_text(m, r, 0x009884u);                              /* DATA 0x009884-0x00988B: inline text "WIDTH:" read by 0x0022B2 */ /* 0x009880 jsr $22b2.w */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                  /* 0x00988C move.w d1, d0 */
    CALL(Kk_002370, 0x002370u, 0x009892u);                           /* 0x00988E jsr $2370.w */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x009892 move.l (a7)+, d0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x009894 rts */
    r->a[7] += 4u;
    return 0;
}
