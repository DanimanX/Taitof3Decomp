/* ROM 0x0A8EA8: bounce flying bubble A0 off bounds via Pb_0B3A80, step via Pb_0B4E1C/Pb_0B4CDE, and snap into grid A4 when row <= target row A0+5. */
#include "pb_auto.h"

int Pb_0A8EA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d0, d1;
    uint8_t target_row;
    int rc;

    wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) ^ 0x80u)); /* 0x0A8EA8 bchg.b #$7, $8(a0) */
    push_long(m, r, 0x000A8EB4u);                   /* 0x0A8EAE jsr $b3a80.l */
    if ((rc = Pb_0B3A80(m, r)) < 0) {
        return rc;
    }

    if ((rd8(m, a0) & 0x80u) == 0u) {               /* 0x0A8EB4..0x0A8EB8 btst.b #$7, (a0) ; beq.w $a8f16 */
        r->a[7] += 4u;                              /* 0x0A8F16 rts */
        return 0;
    }

    push_long(m, r, 0x000A8EC2u);                   /* 0x0A8EBC jsr $b4e1c.l */
    if ((rc = Pb_0B4E1C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000A8EC8u);                   /* 0x0A8EC2 jsr $b4cde.l */
    if ((rc = Pb_0B4CDE(m, r)) < 0) {
        return rc;
    }

    target_row = rd8(m, a0 + 5u);                   /* 0x0A8EC8..0x0A8ECE cmp.b $5(a0), d1 ; beq.b $a8ed0 ; bcc.b $a8f16 */
    if ((uint8_t)r->d[1] > target_row) {
        r->a[7] += 4u;                              /* 0x0A8F16 rts */
        return 0;
    }

    d1 = 0u;                                        /* 0x0A8ED0 moveq #$0, d1 */
    d0 = (uint32_t)target_row;                      /* 0x0A8ED2..0x0A8ED4 moveq #$0, d0 ; move.b $5(a0), d0 */
    if (d0 != 0u) {                                 /* 0x0A8ED8 beq.b $a8ee8 */
        uint16_t cnt = (uint16_t)(d0 - 1u);         /* 0x0A8EDA subi.w #$1, d0 */
        uint8_t width = rd8(m, 0x0041F828u);
        do {                                        /* 0x0A8EDE..0x0A8EE4 add.b $41f828.l, d1 ; dbra d0, $a8ede */
            d1 = (d1 & 0xFFFFFF00u) | ((d1 + width) & 0xFFu);
            cnt--;
        } while (cnt != 0xFFFFu);
        d0 = set_word(d0, 0xFFFFu);
    }

    d1 = (d1 & 0xFFFFFF00u) | ((d1 + rd8(m, a0 + 4u)) & 0xFFu); /* 0x0A8EE8 add.b $4(a0), d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4)); /* 0x0A8EEC lsl.w #$4, d1 */
    a1 = r->a[4] + (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x0A8EEE..0x0A8EF0 movea.l a4, a1 ; adda.w d1, a1 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;

    if ((rd8(m, a1) & 0x80u) != 0u) {               /* 0x0A8EF2..0x0A8EF6 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr8(m, a1 + 0u, 0x80u);                         /* 0x0A8EF8 move.b #$80, (a1) */
    wr8(m, a1 + 1u, 0u);                            /* 0x0A8EFC clr.b $1(a1) */
    wr8(m, a1 + 3u, 0u);                            /* 0x0A8F00 clr.b $3(a1) */
    wr8(m, a1 + 6u, 0u);                            /* 0x0A8F04 clr.b $6(a1) */
    wr8(m, a1 + 7u, 0u);                            /* 0x0A8F08 clr.b $7(a1) */
    wr8(m, a1 + 2u, rd8(m, a0 + 2u));               /* 0x0A8F0C move.b $2(a0), $2(a1) */
    wr8(m, a0 + 0u, (uint8_t)(rd8(m, a0 + 0u) & 0x7Fu)); /* 0x0A8F12 bclr.b #$7, (a0) */

    r->a[7] += 4u;                                  /* 0x0A8F16 rts */
    return 0;
}
