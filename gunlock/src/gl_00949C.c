/* ROM 0x00949C: attract/bonus stage transition task; fade palette via 0x002C50, sweep sprite via 0x009560 across 11-frame intro and 0x609-frame hold, yielding via 0x0014F2. */
#include "gl_auto.h"

static int yield_val(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t ret_pc)
{
    push_word(m, r, frames);
    push_long(m, r, ret_pc);
    if (Gl_0014F2(m, r) < 0)
        return -1;
    return 0;
}

int Gl_00949C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint16_t d7w;

    push_long(m, r, r->a[6]);                            /* 0x00949C link.w a6, #$ffc0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x40u;

    wr16(m, a6 - 0x32u, 0u);                             /* 0x0094A0 clr.w -$32(a6) */

    if (yield_val(m, r, 0x021Cu, 0x000094AEu) < 0)       /* 0x0094A4..0x0094AE */
        return -1;
    if (r->pc != 0x000094AEu)
        return 0;
    r->a[7] += 2u;                                       /* 0x0094AE addq.l #$2, a7 */

    r->d[1] = 0x0Eu;                                     /* 0x0094B0 moveq #$e, d1 */
    r->a[0] = 0x00008F86u;                               /* 0x0094B2 lea.l $8f86(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6884u);                /* 0x0094B6 move.w #$6884, d0 */
    push_long(m, r, 0x000094C0u);                        /* 0x0094BA jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    if (yield_val(m, r, 1u, 0x000094CAu) < 0)            /* 0x0094C0..0x0094CA */
        return -1;
    if (r->pc != 0x000094CAu)
        return 0;
    r->a[7] += 2u;                                       /* 0x0094CA addq.l #$2, a7 */

    wr32(m, a6 - 0x40u, 0x000C0554u);                    /* 0x0094CC move.l #$c0554, -$40(a6) */
    d7w = 0u;                                            /* 0x0094D4 moveq #$0, d7 */
    r->d[7] = 0u;

    for (;;) {
        uint8_t d4b = rd8(m, 0x00009082u + (uint32_t)d7w); /* 0x0094D6..0x0094D8 */
        r->d[4] = (uint32_t)d4b;
        wr8(m, a6 - 0x37u, d4b);                         /* 0x0094DE move.b d4, -$37(a6) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d4b >> 1); /* 0x0094E2..0x0094E4 */
        wr8(m, a6 - 0x38u, (uint8_t)r->d[0]);            /* 0x0094E6 move.b d0, -$38(a6) */
        wr16(m, a6 - 0x36u, 0xFFB8u);                    /* 0x0094EA move.w #$ffb8, -$36(a6) */
        wr16(m, a6 - 0x34u, 0xFF98u);                    /* 0x0094F0 move.w #$ff98, -$34(a6) */

        push_long(m, r, 0x000094FAu);                    /* 0x0094F6 jsr $9560(pc) */
        if (Gl_009560(m, r) < 0)
            return -1;

        if (yield_val(m, r, 1u, 0x00009504u) < 0)        /* 0x0094FA..0x009504 */
            return -1;
        if (r->pc != 0x00009504u)
            return 0;
        r->a[7] += 2u;                                   /* 0x009504 addq.l #$2, a7 */

        d7w = (uint16_t)(d7w + 1u);                      /* 0x009506 addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w >= 0x000Bu)                              /* 0x009508..0x00950C cmpi.w #$b, d7 ; bcs.b $94d6 */
            break;
    }

    d7w = 0x0608u;                                       /* 0x00950E move.w #$608, d7 */
    r->d[7] = set_word(r->d[7], d7w);
    for (;;) {
        push_long(m, r, 0x00009516u);                    /* 0x009512 jsr $9560(pc) */
        if (Gl_009560(m, r) < 0)
            return -1;

        if (yield_val(m, r, 1u, 0x00009520u) < 0)        /* 0x009516..0x009520 */
            return -1;
        if (r->pc != 0x00009520u)
            return 0;
        r->a[7] += 2u;                                   /* 0x009520 addq.l #$2, a7 */

        d7w = (uint16_t)(d7w - 1u);                      /* 0x009522 dbra d7, $9512 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu)
            break;
    }

    /* 0x009526..0x00955E (no capture reaches past hold loop yet, not counted) */
    return -1;
}
