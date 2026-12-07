/* ROM 0x003662: coin chute 1 handler; monitors coin jam via 0x003A50 and on rising edge (-$5D86(A5) == 0) increments meter/counter, queues sound 0xE4/0xFF, and adds credits to (A2) up to 9. */
#include "gl_auto.h"

/* ROM 0x003A50: coin chute 1 jam timer; increments -$5D70(A5) while -$5D86(A5) == 2 (error at 0x1E), else clears it. */
static int sGl_003A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5D86u) == 2u) {          /* 0x003A50..0x003A56 (no capture reaches it yet, not counted) */
        uint8_t t = (uint8_t)(rd8(m, a5 - 0x5D70u) + 1u); /* 0x003A58 */
        wr8(m, a5 - 0x5D70u, t);
        if (t == 0x1Eu) {                       /* 0x003A5C..0x003A62 */
            return -1;                          /* 0x003AD0 coin 1 error (no capture reaches it yet, not counted) */
        }
    } else {
        wr8(m, a5 - 0x5D70u, 0u);               /* 0x003A68 clr.b -$5d70(a5) */
    }

    r->a[7] += 4u;                              /* 0x003A66 / 0x003A6C rts */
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

int Gl_003662(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x00003666u);               /* 0x003662 jsr $3a50(pc) */
    if (sGl_003A50(m, r) < 0) {
        return -1;
    }

    if (rd16(m, a5 - 0x5D86u) == 0u) {          /* 0x003666..0x00366C */
        uint16_t cnt, need;
        wr8(m, a5 - 0x5D6Cu, (uint8_t)(rd8(m, a5 - 0x5D6Cu) + 1u)); /* 0x00366E */
        wr8(m, a5 - 0x5D60u, (uint8_t)(rd8(m, a5 - 0x5D60u) + 1u)); /* 0x003672 */
        push_long(m, r, 0x0000367Cu);           /* 0x003676 jsr $b53de.l */
        sGl_0B53DE(m, r);

        cnt = (uint16_t)(rd16(m, a3) + 1u);     /* 0x00367C addq.w #$1, (a3) */
        wr16(m, a3, cnt);
        need = rd16(m, a4);                     /* 0x00367E move.w (a4), d0 */
        r->d[0] = set_word(r->d[0], need);
        if (cnt == need) {                      /* 0x003680..0x003682 */
            int16_t cred;
            wr16(m, a3, 0u);                    /* 0x003684 clr.w (a3) */
            cred = (int16_t)(rd16(m, a2) + rd16(m, a4 + 2u)); /* 0x003686..0x003688 */
            if (cred > 9) {                     /* 0x00368C..0x003690 */
                cred = 9;                       /* 0x003692 move.w #$9, d0 */
            }
            r->d[0] = set_word(r->d[0], (uint16_t)cred);
            wr16(m, a2, (uint16_t)cred);        /* 0x003696 move.w d0, (a2) */
        }
    }

    r->a[7] += 4u;                              /* 0x003698 rts */
    return 0;
}
