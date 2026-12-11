/* ROM 0x060E4A: rebuild the availability byte of the eight 0x20-byte child
 * records at A4+0x160: count how many of the four words at +0x14..+0x1A are
 * negative into D5 (starting at 4), store it at +0x10, clamp the timer at
 * +0x1C to 0x68 and clear the flag byte at +0x11. */
#include "gl_auto.h"

int Gl_060E4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4] + 0x160u;                    /* 0x060E4A lea.l $160(a4),a2 */
    uint32_t a1;
    uint16_t d7w = 7u;                                 /* 0x060E4E moveq #$7,d7 */
    uint16_t d6w;
    uint16_t d5w;

    r->a[2] = a2;
    r->d[7] = set_word(r->d[7], d7w);
    /* 0x060E50 moveq #$0,d6 (immediately overwritten at 0x060E52) */
    r->d[6] = 0u;

    for (;;) {
        /* 0x060E52 moveq #$3,d6 ; 0x060E54 moveq #$4,d5 */
        d6w = 3u;
        d5w = 4u;
        a1 = a2 + 0x14u;                               /* 0x060E56 lea.l $14(a2),a1 */
        /* 0x060E5A tst.w (a1)+ ; 0x060E5C bpl.b $60e60 ; dbra d6,$60e5a */
        for (;;) {
            uint16_t w = rd16(m, a1);
            a1 += 2u;
            if ((w & 0x8000u) != 0u)
                d5w = (uint16_t)(d5w - 1u);            /* 0x060E5E subq.w #$1,d5 (no capture reaches it yet, not counted) */
            d6w = (uint16_t)(d6w - 1u);
            if (d6w == 0xFFFFu)
                break;
        }
        r->a[1] = a1;

        /* 0x060E64 move.b d5,$10(a2) */
        wr8(m, a2 + 0x10u, (uint8_t)d5w);
        /* 0x060E68 cmpi.w #$68,$1c(a2) ; 0x060E6E ble.b $60e76 */
        if ((int16_t)rd16(m, a2 + 0x1Cu) > 0x68) {
            wr16(m, a2 + 0x1Cu, 0x0068u);              /* 0x060E70 move.w #$68,$1c(a2) (no capture reaches it yet, not counted) */
        }
        /* 0x060E76 sf.b $11(a2) */
        wr8(m, a2 + 0x11u, 0u);

        a2 += 0x20u;                                   /* 0x060E7A adda.l #$20,a2 */
        r->a[2] = a2;
        /* 0x060E80 dbra d7,$60e52 */
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);

    r->a[7] += 4u;                                     /* 0x060E84 rts */
    return 0;
}
