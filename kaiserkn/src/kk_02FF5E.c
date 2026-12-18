/* ROM 0x02FF5E: check AI active low bits, approach within 0xA0 via Kk_02AC20, roll PRNG & 7, and exit to 0x02FDDE or yield via 0x030100. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5), d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02FF5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t d0b;
    uint16_t d0w;

    d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);                      /* 0x02FF5E..0x02FF62 move.b $1(a2),d0 ; andi.b #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                               /* 0x02FF66 bne.w $2fdde */
        return 0;                                                  /* exits to 0x02FDDE (stack untouched) */
    }

    r->d[0] = 0x003C00A0u;                                         /* 0x02FF6A..0x02FF70 move.w #$3c,d0 ; swap d0 ; move.w #$a0,d0 */
    push_long(m, r, 0x0002FF7Au);                                  /* 0x02FF74 jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02FF7A beq.w $2fdde */
        /* 0x02FF7A (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002FF82u);                                  /* 0x02FF7E jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x0007u);                           /* 0x02FF82 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x02FF86 bne.w $2fdde */
        return 0;                                                  /* exits to 0x02FDDE (stack untouched) */
    }

    /* 0x02FF8A (no capture reaches it yet, not counted) jsr $30100(pc) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield) */
    return -1;
}
