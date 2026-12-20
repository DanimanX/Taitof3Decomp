/* ROM 0x02FFF8: AI spacing check (mid-function entry at bne.b $2ff90 after 0x02FFF4 tst.w $1a(a3)): check D2 range [0xAC, 0xD0] (or call Kk_02AC2E if D2 > 0xD0 unsigned), roll PRNG (0x001FFA), and exit to 0x02FDDE when negative. */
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

int Kk_02FFF8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)r->d[2];

    if ((r->sr & 0x0004u) == 0u) {                                 /* 0x02FFF8 bne.b $2ff90 (tests Z flag from 0x02FFF4) */
        /* 0x02FF90 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (d2w < 0x00ACu) {                                           /* 0x02FFFA..0x02FFFE cmpi.w #$ac, d2 ; bcc.b $30012 */
        /* 0x030000..0x030010 (no capture reaches it yet, not counted) */
        r->d[0] = 0x012000ACu;
        push_long(m, r, 0x0003000Cu);
        if (Kk_02AC20(m, r) < 0) {
            return -1;
        }
        if ((uint16_t)r->d[0] == 0u) {
            return 0;
        }
    } else if (d2w > 0x00D0u) {                                    /* 0x030012..0x030016 cmpi.w #$d0, d2 ; bls.b $30028 */
        r->d[0] = 0x012000D0u;                                     /* 0x030018 move.l #$12000d0, d0 */
        push_long(m, r, 0x00030024u);                              /* 0x03001E jsr $2ac2e.l */
        if (Kk_02AC2E(m, r) < 0) {
            return -1;
        }
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x030024 beq.w $2fdde */
            /* 0x030024 (no capture reaches it yet, not counted) */
            return 0;
        }
    }

    push_long(m, r, 0x0003002Cu);                                  /* 0x030028 jsr $1ffa.w */
    helper_001FFA(m, r);
    if ((int16_t)r->d[0] < 0) {                                    /* 0x03002C bmi.w $2fdde */
        return 0;                                                  /* exits to 0x02FDDE (stack untouched) */
    }

    /* 0x030030..0x030070 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield) */
    return -1;
}
