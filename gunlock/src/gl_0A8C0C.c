/* ROM 0x0A8C0C: ending sequence task; enters 0x0A8C42, sets rotation angles and queues 0x0C6472/0x0C64BC/0x0C64D0 sprites via Gl_02E3AC/Gl_02EC78, and yields via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x0A8C42: ending scene phase 1 loop body (until first frame yield). */
static int sGl_0A8C42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x292Eu, 0x0120u);                     /* 0x0A8C42 move.w #$120, -$292e(a5) */
    wr16(m, a5 - 0x292Au, 0x0000u);                     /* 0x0A8C48 move.w #$0, -$292a(a5) */
    push_long(m, r, 0x000A8C54u);                       /* 0x0A8C4E jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;

    r->a[0] = 0x000C6472u;                              /* 0x0A8C54 lea.l $c6472.l, a0 */
    r->d[0] = 0x00000020u;                              /* 0x0A8C5A moveq #$20, d0 */
    r->d[1] = 0x00000000u;                              /* 0x0A8C5C moveq #$0, d1 */
    r->d[2] = set_word(r->d[2], 0x0114u);               /* 0x0A8C5E move.w #$114, d2 */
    r->d[3] = set_word(r->d[3], 0x0120u);               /* 0x0A8C62 move.w #$120, d3 */
    r->d[5] = set_word(r->d[5], 0x0001u);               /* 0x0A8C66 move.w #$1, d5 */
    push_long(m, r, 0x000A8C70u);                       /* 0x0A8C6A jsr $2ec78.l */
    if (Gl_02EC78(m, r) < 0)
        return -1;

    r->d[7] = set_word(r->d[7], (uint16_t)r->d[2]);     /* 0x0A8C70 move.w d2, d7 */
    if ((uint16_t)r->d[7] != 0u) {                      /* 0x0A8C72 beq.w $a8cb6 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u)); /* 0x0A8C76 addq.w #$1, d2 */
        r->d[3] = set_word(r->d[3], 0x0120u);           /* 0x0A8C78 move.w #$120, d3 */
        r->a[0] = 0x000C64BCu;                          /* 0x0A8C7C lea.l $c64bc.l, a0 */
        r->d[5] = set_word(r->d[5], (rd8(m, 0x0040F04Du) & 1u) != 0u ? 1u : 0u); /* 0x0A8C82..0x0A8C96 */
        push_long(m, r, 0x000A8CA0u);                   /* 0x0A8C9A jsr $2ec78.l */
        if (Gl_02EC78(m, r) < 0)
            return -1;
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[2]); /* 0x0A8CA0 move.w d2, d7 */
        if ((int16_t)(uint16_t)r->d[7] >= 0) {          /* 0x0A8CA2 bmi.w $a8cb6 */
            r->d[3] = set_word(r->d[3], 0x0120u);       /* 0x0A8CA6 move.w #$120, d3 */
            r->a[0] = 0x000C64D0u;                      /* 0x0A8CAA lea.l $c64d0.l, a0 */
            push_long(m, r, 0x000A8CB6u);               /* 0x0A8CB0 jsr $2ec78.l */
            if (Gl_02EC78(m, r) < 0)
                return -1;
        }
    }

    push_word(m, r, 1u);                                /* 0x0A8CB6 move.w #$1, -(a7) */
    push_long(m, r, 0x000A8CC0u);                       /* 0x0A8CBA jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A8CC0u)                           /* yielded to scheduler */
        return 0;

    return -1;                                          /* 0x0A8CC0.. (no capture resumes past yield) */
}

int Gl_0A8C0C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A8C12u);                       /* 0x0A8C0C jsr $a8c42.l */
    return sGl_0A8C42(m, r);
}
