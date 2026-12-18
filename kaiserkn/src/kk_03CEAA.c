/* ROM 0x03CEAA: accumulate object byte stream into A2+0x8A and counter A2+0x86 until exceeding A2+0x94, latching checksum in A2+0x88. */
#include "kk_auto.h"

int Kk_03CEAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint8_t flags = rd8(m, a2 + 2u);
    uint16_t cnt;

    if ((flags & 0x10u) != 0u) {                                  /* 0x03CEAA..0x03CEB0 bclr.b #$4,$2(a2) ; beq.b $3cec0 */
        /* 0x03CEB2 (no capture reaches it yet, not counted) */
        wr8(m, a2 + 2u, (uint8_t)(flags & ~0x10u));
        wr16(m, a2 + 0x86u, 0xFFA6u);                              /* 0x03CEB2 move.w #$ffa6,$86(a2) */
        wr16(m, a2 + 0x88u, 0u);                                   /* 0x03CEB8 clr.w $88(a2) */
        wr32(m, a2 + 0x8Au, 0u);                                   /* 0x03CEBC clr.l $8a(a2) */
    }

    d0 = rd32(m, a2 + 0x8Au);                                      /* 0x03CEC0 move.l $8a(a2),d0 */
    d1 = (d0 << 8) | (uint32_t)rd8(m, a0 + 0x17u);                 /* 0x03CEC4..0x03CEC8 move.l d0,d1 ; lsl.l #$8,d1 ; move.b $17(a0),d1 */
    wr32(m, a2 + 0x8Au, d1);                                       /* 0x03CECC move.l d1,$8a(a2) */

    cnt = rd16(m, a2 + 0x86u);                                     /* 0x03CED0 tst.w $86(a2) */
    if ((int16_t)cnt >= 0) {                                       /* 0x03CED4 bmi.b $3cee0 */
        d1 = (uint32_t)rd8(m, a4 + 0x16u);                         /* 0x03CED6..0x03CED8 moveq #0,d1 ; move.b $16(a4),d1 */
        cnt = (uint16_t)(cnt + (uint16_t)d1);                      /* 0x03CEDC add.w d1,$86(a2) */
        wr16(m, a2 + 0x86u, cnt);
    }

    d1 = set_word(d1, cnt);                                        /* 0x03CEE0 move.w $86(a2),d1 */
    if ((int16_t)cnt <= (int16_t)rd16(m, a2 + 0x94u)) {            /* 0x03CEE4..0x03CEE8 cmp.w $94(a2),d1 ; ble.b $3cf16 */
        r->d[0] = 0u;                                              /* 0x03CF16 moveq #0,d0 */
        r->d[1] = d1;
        r->a[7] += 4u;                                             /* 0x03CF18 rts */
        return 0;
    }

    /* 0x03CEEA (no capture reaches it yet, not counted) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x10u));
    d1 = rd32(m, a2 + 0x8Au);
    d0 &= 0x00FF00FFu;
    d1 &= 0x00FF00FFu;
    d1 += d0;
    d0 = set_word(d0, (uint16_t)d1);
    d1 = (d1 << 16) | (d1 >> 16);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1));
    wr16(m, a2 + 0x88u, (uint16_t)d0);
    wr16(m, a2 + 0x86u, 0u);
    r->d[0] = 0xFFFF0000u;                                         /* moveq #$ff,d0 ; addq.w #1,d0 */
    r->d[1] = d1;
    r->a[7] += 4u;
    return 0;
}
