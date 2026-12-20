/* ROM 0x00C51C: fighter input-poll task segment; clamps $58(a2) to 0 when outside 0x25..0x28, yields via 0x000A86, updates input history (0x00C7B0), and re-checks state. */
#include "kk_auto.h"

int Kk_00C51C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00C51Cu:
        goto L_00C51C;
    case 0x00C538u:
        goto L_00C538;
    default:
        return -1;
    }

L_00C51C:
    {
        int16_t s = (int16_t)rd16(m, a2 + 0x58u);
        if (s < 0x25 || s > 0x28) {                                /* 0x00C51C..0x00C52A */
            wr16(m, a2 + 0x58u, 0u);                               /* 0x00C52C clr.w $58(a2) */
        }
    }
    push_word(m, r, 1u);                                           /* 0x00C530 move.w #$1,-(a7) */
    push_long(m, r, 0x0000C538u);                                  /* 0x00C534 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00C538:
    r->a[7] += 2u;                                                 /* 0x00C538 addq.l #$2,a7 */
    if ((rd8(m, a2 + 0u) & 0x80u) == 0u &&                         /* 0x00C506..0x00C50C btst.b #$7,$0(a2) ; bne.b $c4de */
        rd32(m, a2 + 0x08u) == 0u &&                               /* 0x00C50E..0x00C512 tst.l $8(a2) ; bne.b $c4de */
        (rd8(m, a2 + 3u) & 0x10u) == 0u) {                         /* 0x00C514..0x00C51A btst.b #$4,$3(a2) ; bne.b $c4de */
        /* 0x00C51C..0x00C534 (no capture reaches it yet, not counted) */
        goto L_00C51C;
    }
    push_word(m, r, 1u);                                           /* 0x00C4DE move.w #$1,-(a7) */
    push_long(m, r, 0x0000C4E6u);                                  /* 0x00C4E2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
