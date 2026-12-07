/* ROM 0x00369A: coin chute 2 handler; monitors coin jam via 0x003A6E and on rising edge (-$5D84(A5) == 0) increments meter/counter, queues sound 0xE4/0xFF, and adds credits to (A2) up to 9. */
#include "gl_auto.h"

/* ROM 0x003A6E: coin chute 2 jam timer; increments -$5D6F(A5) while -$5D84(A5) == 2 (error at 0x1E), else clears it. */
static int sGl_003A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5D84u) == 2u) {          /* 0x003A6E..0x003A74 (no capture reaches it yet, not counted) */
        uint8_t t = (uint8_t)(rd8(m, a5 - 0x5D6Fu) + 1u); /* 0x003A76 */
        wr8(m, a5 - 0x5D6Fu, t);
        if (t == 0x1Eu) {                       /* 0x003A7A..0x003A80 */
            return -1;                          /* 0x003B38 coin 2 error (no capture reaches it yet, not counted) */
        }
    } else {
        wr8(m, a5 - 0x5D6Fu, 0u);               /* 0x003A86 clr.b -$5d6f(a5) */
    }

    r->a[7] += 4u;                              /* 0x003A84 / 0x003A8A rts */
    return 0;
}

/* ROM 0x0B54F2: append byte arg at SP+4 to the 128-byte sound command ring buffer at A5-0x7F02. */
static int sGl_0B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7F02u;                 /* 0x0B54F2 lea.l -$7f02(a5), a0 */
    uint16_t d0 = rd16(m, a5 - 0x7E80u);        /* 0x0B54F6 move.w -$7e80(a5), d0 */

    r->a[0] = a0;
    wr8(m, a0 + (uint32_t)(int16_t)d0, rd8(m, r->a[7] + 4u)); /* 0x0B54FA */
    d0 = (uint16_t)(d0 + 1u);                   /* 0x0B5500 */
    if (d0 == 0x0080u) {                        /* 0x0B5502..0x0B5506 */
        d0 = 0u;                                /* 0x0B5508 */
        r->d[0] = 0u;
    } else {
        r->d[0] = set_word(r->d[0], d0);
    }

    if (d0 == rd16(m, a5 - 0x7E7Eu)) {          /* 0x0B550A..0x0B550E (no capture reaches it yet, not counted) */
        r->d[0] = 0u;                           /* 0x0B5510 */
    } else {
        wr16(m, a5 - 0x7E80u, d0);              /* 0x0B5514 */
        r->d[0] = 1u;                           /* 0x0B5518 */
    }

    r->a[7] += 4u;                              /* 0x0B551A rts */
    return 0;
}

/* ROM 0x0B53DE: queue two-byte sound command 0xE4, 0xFF via 0x0B54F2. */
static int sGl_0B53DE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                              /* 0x0B53DE move.b #$e4, -(a7) */
    wr8(m, r->a[7], 0xE4u);
    push_long(m, r, 0x000B53E6u);               /* 0x0B53E2 bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                              /* 0x0B53E6 addq.l #$2, a7 */

    r->a[7] -= 2u;                              /* 0x0B53E8 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000B53F0u);               /* 0x0B53EC bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                              /* 0x0B53F0 addq.l #$2, a7 */

    r->a[7] += 4u;                              /* 0x0B53F2 rts */
    return 0;
}

int Gl_00369A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0000369Eu);               /* 0x00369A jsr $3a6e(pc) */
    if (sGl_003A6E(m, r) < 0) {
        return -1;
    }

    if (rd16(m, a5 - 0x5D84u) == 0u) {          /* 0x00369E..0x0036A4 */
        uint16_t cnt, need;
        wr8(m, a5 - 0x5D6Bu, (uint8_t)(rd8(m, a5 - 0x5D6Bu) + 1u)); /* 0x0036A6 */
        wr8(m, a5 - 0x5D60u, (uint8_t)(rd8(m, a5 - 0x5D60u) + 1u)); /* 0x0036AA */
        push_long(m, r, 0x000036B4u);           /* 0x0036AE jsr $b53de.l */
        sGl_0B53DE(m, r);

        cnt = (uint16_t)(rd16(m, a3) + 1u);     /* 0x0036B4 addq.w #$1, (a3) */
        wr16(m, a3, cnt);
        need = rd16(m, a4);                     /* 0x0036B6 move.w (a4), d0 */
        r->d[0] = set_word(r->d[0], need);
        if (cnt == need) {                      /* 0x0036B8..0x0036BA */
            int16_t cred;
            wr16(m, a3, 0u);                    /* 0x0036BC clr.w (a3) */
            cred = (int16_t)(rd16(m, a2) + rd16(m, a4 + 2u)); /* 0x0036BE..0x0036C0 */
            if (cred > 9) {                     /* 0x0036C4..0x0036C8 */
                cred = 9;                       /* 0x0036CA move.w #$9, d0 */
            }
            r->d[0] = set_word(r->d[0], (uint16_t)cred);
            wr16(m, a2, (uint16_t)cred);        /* 0x0036CE move.w d0, (a2) */
        }
    }

    r->a[7] += 4u;                              /* 0x0036D0 rts */
    return 0;
}
