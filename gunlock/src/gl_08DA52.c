/* ROM 0x08DA52: run two independent 8-slot countdown timers held in the object
 * block at A4: each timer has a "slot" byte (+0x1F6 / +0x1F8) and a "remaining"
 * byte (+0x1F7 / +0x1F9).  When the remaining byte is zero the slot byte is
 * advanced (clamped: values >= 7 wrap to 3), the remaining byte is reloaded from
 * the 8-byte table at 0x08DAa4 indexed by the slot, and then both remaining
 * bytes are decremented.  No registers other than D0 change. */
#include "gl_auto.h"

int Gl_08DA52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* ---- timer 1: slot $1F6, remaining $1F7 ---- */
    if (rd8(m, a4 + 0x01f7u) != 0u)
        goto t1_dec;                                  /* 0x08DA56 bne.b $8DA76 */

    wr8(m, a4 + 0x01f6u, (uint8_t)(rd8(m, a4 + 0x01f6u) + 1u)); /* 0x08DA58 addq.b #1,$1f6(a4) */

    r->d[0] = rd8(m, a4 + 0x01f6u);                   /* 0x08DA5C moveq #0,d0 ; 0x08DA5E move.b $1f6(a4),d0 */

    if ((int8_t)(uint8_t)r->d[0] >= 7) {              /* 0x08DA62 cmpi.b #7,d0 ; 0x08DA66 blt.b $8DA70 */
        r->d[0] = 3u;                                 /* 0x08DA68 move.b #$3,d0 */
        wr8(m, a4 + 0x01f6u, 3u);                     /* 0x08DA6C move.b d0,$1f6(a4) */
    }
    /* 0x08DA70 move.b $8DAa4(pc,d0.w),$1f7(a4)  (table base = ext word addr + disp) */
    wr8(m, a4 + 0x01f7u, rd8(m, 0x08daa4u + (r->d[0] & 0xffu)));

t1_dec:
    wr8(m, a4 + 0x01f7u, (uint8_t)(rd8(m, a4 + 0x01f7u) - 1u)); /* 0x08DA76 subq.b #1,$1f7(a4) */

    /* ---- timer 2: slot $1F8, remaining $1F9 ---- */
    if (rd8(m, a4 + 0x01f9u) != 0u)
        goto t2_dec;                                  /* 0x08DA7E bne.b $8DA9E */

    wr8(m, a4 + 0x01f8u, (uint8_t)(rd8(m, a4 + 0x01f8u) + 1u)); /* 0x08DA80 addq.b #1,$1f8(a4) */

    r->d[0] = rd8(m, a4 + 0x01f8u);                   /* 0x08DA84 moveq #0,d0 ; 0x08DA86 move.b $1f8(a4),d0 */

    if ((int8_t)(uint8_t)r->d[0] >= 7) {              /* 0x08DA8A cmpi.b #7,d0 ; 0x08DA8E blt.b $8DA98 */
        r->d[0] = 3u;                                 /* 0x08DA90 move.b #$3,d0 */
        wr8(m, a4 + 0x01f8u, 3u);                     /* 0x08DA94 move.b d0,$1f8(a4) */
    }
    wr8(m, a4 + 0x01f9u, rd8(m, 0x08daa4u + (r->d[0] & 0xffu))); /* 0x08DA98 move.b $8DAa4(pc,d0.w),$1f9(a4) */

t2_dec:
    wr8(m, a4 + 0x01f9u, (uint8_t)(rd8(m, a4 + 0x01f9u) - 1u)); /* 0x08DA9E subq.b #1,$1f9(a4) */

    r->a[7] = sp + 4u;                                /* 0x08DAA2 rts */
    return 0;
}
