/* ROM 0x003742: service switch credit 1 handler; on rising edge (-$5D7E(A5) == 0), increments credits (-$5D9C(A5) up to 9), coin counter, and queues sound 0xE5/0xFF. */
#include "gl_auto.h"

/* ROM 0x0B54F2: append byte arg at SP+4 to the 128-byte sound command ring buffer at A5-0x7F02; returns D0=1 on success or D0=0 if full. */
static int sGl_0B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7F02u;                 /* 0x0B54F2 lea.l -$7f02(a5), a0 */
    uint16_t d0 = rd16(m, a5 - 0x7E80u);        /* 0x0B54F6 move.w -$7e80(a5), d0 */

    r->a[0] = a0;
    wr8(m, a0 + (uint32_t)(int16_t)d0, rd8(m, r->a[7] + 4u)); /* 0x0B54FA move.b $4(a7), (a0, d0.w) */
    d0 = (uint16_t)(d0 + 1u);                   /* 0x0B5500 addq.w #$1, d0 */
    if (d0 == 0x0080u) {                        /* 0x0B5502..0x0B5506 */
        d0 = 0u;                                /* 0x0B5508 moveq #$0, d0 */
        r->d[0] = 0u;
    } else {
        r->d[0] = set_word(r->d[0], d0);
    }

    if (d0 == rd16(m, a5 - 0x7E7Eu)) {          /* 0x0B550A..0x0B550E (no capture reaches it yet, not counted) */
        r->d[0] = 0u;                           /* 0x0B5510 moveq #$0, d0 */
    } else {
        wr16(m, a5 - 0x7E80u, d0);              /* 0x0B5514 move.w d0, -$7e80(a5) */
        r->d[0] = 1u;                           /* 0x0B5518 moveq #$1, d0 */
    }

    r->a[7] += 4u;                              /* 0x0B551A rts */
    return 0;
}

/* ROM 0x0B53F4: queue two-byte sound command 0xE5, 0xFF via 0x0B54F2. */
static int sGl_0B53F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                              /* 0x0B53F4 move.b #$e5, -(a7) */
    wr8(m, r->a[7], 0xE5u);
    push_long(m, r, 0x000B53FCu);               /* 0x0B53F8 bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                              /* 0x0B53FC addq.l #$2, a7 */

    r->a[7] -= 2u;                              /* 0x0B53FE move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000B5406u);               /* 0x0B5402 bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                              /* 0x0B5406 addq.l #$2, a7 */

    r->a[7] += 4u;                              /* 0x0B5408 rts */
    return 0;
}

int Gl_003742(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5D7Eu) == 0u) {          /* 0x003742..0x003748 */
        uint16_t credits = rd16(m, a5 - 0x5D9Cu);
        if (credits < 9u) {                     /* 0x00374A..0x003750 cmpi.w #$9 ; bcc */
            wr16(m, a5 - 0x5D9Cu, (uint16_t)(credits + 1u)); /* 0x003752 */
            wr8(m, a5 - 0x5D60u, (uint8_t)(rd8(m, a5 - 0x5D60u) + 1u)); /* 0x003756 */
            push_long(m, r, 0x00003760u);       /* 0x00375A jsr $b53f4.l */
            sGl_0B53F4(m, r);
        }
    }

    r->a[7] += 4u;                              /* 0x003760 rts */
    return 0;
}
