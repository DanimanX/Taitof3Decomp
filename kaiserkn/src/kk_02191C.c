/* ROM 0x02191C: convert angle D2.w to cosine/sine offsets in D2.w/D3.w via 0x000DCE/Kk_000DD2 and draw via Kk_022156. */
#include "kk_auto.h"

/* ROM 0x000DCE: add 0xC0 to D0.b (90-degree phase shift) and fall through to Kk_000DD2. */
static int sub_000DCE(const f3mem_t *m, f3regs_t *r)
{
    uint8_t lo = (uint8_t)((r->d[0] & 0xFFu) + 0xC0u);             /* 0x000DCE addi.b #$c0, d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | lo;
    return Kk_000DD2(m, r);
}

int Kk_02191C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t angle = (uint16_t)(r->d[2] & 0xFFFFu);
    int16_t dx, dy;

    r->d[0] = set_word(r->d[0], angle);                            /* 0x02191C move.w d2, d0 */
    r->d[3] = set_word(r->d[3], angle);                            /* 0x02191E move.w d2, d3 */

    push_long(m, r, 0x00021924u);                                  /* 0x021920 jsr $dce.w */
    sub_000DCE(m, r);
    dx = (int16_t)(((int16_t)(r->d[0] & 0xFFFFu)) >> 10);          /* 0x021924..0x021926 asr.w #$8, d0 ; asr.w #$2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)dx);
    r->d[2] = set_word(r->d[2], (uint16_t)dx);                     /* 0x021928 move.w d0, d2 */

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[3] & 0xFFFFu));    /* 0x02192A move.w d3, d0 */
    push_long(m, r, 0x00021930u);                                  /* 0x02192C jsr $dd2.w */
    Kk_000DD2(m, r);
    dy = (int16_t)(((int16_t)(r->d[0] & 0xFFFFu)) >> 11);          /* 0x021930..0x021932 asr.w #$8, d0 ; asr.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)dy);
    r->d[3] = set_word(r->d[3], (uint16_t)dy);                     /* 0x021934 move.w d0, d3 */

    return Kk_022156(m, r);                                        /* 0x021936 bra.w $22156 */
}
