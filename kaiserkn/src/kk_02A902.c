/* ROM 0x02A902: start an action (D0 = action/flag) on fighter A2 and wait one frame */
#include "kk_auto.h"

/* 0x02A8A2 up to its jsr $A86: yield one frame (the rest runs after the resume) */
static void sub_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                           /* 0x02A8A2 */
    push_long(m, r, 0x02A8AAu);                    /* 0x02A8A6 jsr $a86 */
    r->pc = 0x000A86u;
}

int Kk_02A902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc != 0x02A902u) return -1;
    push_long(m, r, r->d[0]);                      /* 0x02A902 */
    if (rd16(m, a2 + 0x5Au) == 0x47u) {            /* 0x02A906 (no capture reaches it yet) */
        push_long(m, r, 0x02A912u);                /* 0x02A90E */
        sub_02A8A2_yield(m, r);
        return 0;
    }
    r->d[0] = rd32(m, r->a[7]);                    /* 0x02A914 */
    r->a[7] += 4u;
    wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);        /* 0x02A918 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x02A91C */
    wr8(m, a2 + 0x67u, (uint8_t)r->d[0]);          /* 0x02A91E */
    r->d[1] = 7u;                                  /* 0x02A922 moveq #8 ; 0x02A924 subq */
    push_long(m, r, 0x02A92Eu);                    /* 0x02A92A */
    sub_02A8A2_yield(m, r);
    return 0;
}
