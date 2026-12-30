/* ROM 0x0A5DF4: initialize 8 control/button descriptor slots at 0x41CEF0..0x41CF6F from ROM tables 0x0A5EE6 and 0x0A5EC6/0x0A5ED6. */
#include "pb_auto.h"

int Pb_0A5DF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041CEF0u;                          /* 0x0A5DF4 lea.l $41cef0.l, a0 */
    uint32_t a1 = 0x000A5EE6u;                          /* 0x0A5DFA lea.l $a5ee6.l, a1 */
    uint32_t a2;
    uint16_t d0_w, d1_w;
    uint8_t d2_b;

    if ((rd8(m, 0x0041F83Cu) & 0x10u) == 0u) {          /* 0x0A5E00..0x0A5E08 btst #4,$41f83c ; bne $a5e16 */
        a2 = 0x000A5ED6u;                               /* 0x0A5E0A lea.l $a5ed6.l, a2 */
        d2_b = 1u;                                      /* 0x0A5E10 move.b #$1, d2 */
    } else {
        a2 = 0x000A5EC6u;                               /* 0x0A5E16 lea.l $a5ec6.l, a2 */
        d2_b = 0u;                                      /* 0x0A5E1C move.b #$0, d2 */
    }

    d0_w = 3u;                                          /* 0x0A5E20 move.w #$3, d0 */
    d1_w = 0u;                                          /* 0x0A5E24 clr.w d1 */
    do {                                                /* 0x0A5E26..0x0A5E5E */
        wr8(m, a0 + 8u, d2_b);                          /* 0x0A5E26 move.b d2, $8(a0) */
        wr8(m, a0 + 10u, 0u);                           /* 0x0A5E2A clr.b $a(a0) */
        wr8(m, a0 + 9u, 0u);                            /* 0x0A5E2E clr.b $9(a0) */
        wr8(m, a0 + 11u, 0u);                           /* 0x0A5E32 clr.b $b(a0) */
        wr16(m, a0 + 2u, rd16(m, a1));                  /* 0x0A5E36 move.w (a1)+, $2(a0) */
        a1 += 2u;
        wr16(m, a0 + 12u, rd16(m, a1));                 /* 0x0A5E3A move.w (a1)+, $c(a0) */
        a1 += 2u;
        wr16(m, a0 + 14u, rd16(m, a1));                 /* 0x0A5E3E move.w (a1)+, $e(a0) */
        a1 += 2u;
        if (d2_b != 0u) {                               /* 0x0A5E42..0x0A5E44 tst.b d2 ; beq $a5e4c */
            wr16(m, a0 + 14u, 0x0050u);                 /* 0x0A5E46 move.w #$50, $e(a0) */
        }
        wr16(m, a0, rd16(m, a1));                       /* 0x0A5E4C move.w (a1)+, (a0) */
        a1 += 2u;
        wr32(m, a0 + 4u, rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d1_w * 4u)); /* 0x0A5E4E */
        d1_w = (uint16_t)(d1_w + 1u);                   /* 0x0A5E54 addi.w #$1, d1 */
        a0 += 0x10u;                                    /* 0x0A5E58 adda.l #$10, a0 */
    } while (d0_w-- != 0u);                             /* 0x0A5E5E dbra d0, $a5e26 */

    if ((rd8(m, 0x0041F83Du) & 0x10u) == 0u) {          /* 0x0A5E62..0x0A5E6A btst #4,$41f83d ; bne $a5e78 */
        a2 = 0x000A5ED6u;                               /* 0x0A5E6C lea.l $a5ed6.l, a2 */
        d2_b = 1u;                                      /* 0x0A5E72 move.b #$1, d2 */
    } else {
        a2 = 0x000A5EC6u;                               /* 0x0A5E78 lea.l $a5ec6.l, a2 */
        d2_b = 0u;                                      /* 0x0A5E7E move.b #$0, d2 */
    }

    d0_w = 3u;                                          /* 0x0A5E82 move.w #$3, d0 */
    d1_w = 0u;                                          /* 0x0A5E86 clr.w d1 */
    do {                                                /* 0x0A5E88..0x0A5EC0 */
        wr8(m, a0 + 8u, d2_b);                          /* 0x0A5E88 move.b d2, $8(a0) */
        wr8(m, a0 + 10u, 0u);                           /* 0x0A5E8C clr.b $a(a0) */
        wr8(m, a0 + 9u, 0u);                            /* 0x0A5E90 clr.b $9(a0) */
        wr8(m, a0 + 11u, 0u);                           /* 0x0A5E94 clr.b $b(a0) */
        wr16(m, a0 + 2u, rd16(m, a1));                  /* 0x0A5E98 move.w (a1)+, $2(a0) */
        a1 += 2u;
        wr16(m, a0 + 12u, rd16(m, a1));                 /* 0x0A5E9C move.w (a1)+, $c(a0) */
        a1 += 2u;
        wr16(m, a0 + 14u, rd16(m, a1));                 /* 0x0A5EA0 move.w (a1)+, $e(a0) */
        a1 += 2u;
        if (d2_b != 0u) {                               /* 0x0A5EA4..0x0A5EA6 tst.b d2 ; beq $a5eae */
            wr16(m, a0 + 14u, 0x0050u);                 /* 0x0A5EA8 move.w #$50, $e(a0) */
        }
        wr16(m, a0, rd16(m, a1));                       /* 0x0A5EAE move.w (a1)+, (a0) */
        a1 += 2u;
        wr32(m, a0 + 4u, rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d1_w * 4u)); /* 0x0A5EB0 */
        d1_w = (uint16_t)(d1_w + 1u);                   /* 0x0A5EB6 addi.w #$1, d1 */
        a0 += 0x10u;                                    /* 0x0A5EBA adda.l #$10, a0 */
    } while (d0_w-- != 0u);                             /* 0x0A5EC0 dbra d0, $a5e88 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], d0_w);
    r->d[1] = set_word(r->d[1], d1_w);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2_b;
    r->a[7] += 4u;                                      /* 0x0A5EC2 rts */
    return 0;
}
