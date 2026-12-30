/* ROM 0x0A5F26: step 8 animated HUD/UI slots at 0x41CEF0 using ROM delta tables. */
#include "pb_auto.h"

int Pb_0A5F26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x0041CEF0u;                      /* 0x0A5F26 lea.l $41cef0.l, a0 */
    uint16_t d0w = 7u;                              /* 0x0A5F2C move.w #$7, d0 */

    for (;;) {
        uint32_t save_sp = sp - 8u;
        r->a[7] = save_sp;                          /* 0x0A5F30 movem.l d0/a0, -(a7) */
        wr32(m, save_sp + 0u, (r->d[0] & 0xFFFF0000u) | d0w);
        wr32(m, save_sp + 4u, a0);

        if (rd8(m, a0 + 1u) != 0u) {                /* 0x0A5F34..0x0A5F38 tst.b $1(a0) ; beq.b $a5f44 */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) - 1u)); /* 0x0A5F3A subi.b #$1, $1(a0) */
        } else {
            uint32_t a1, a2;
            uint8_t d1b;

            wr8(m, a0, 1u);                         /* 0x0A5F44 move.b #$1, (a0) */
            if (rd8(m, a0 + 8u) == 0u) {            /* 0x0A5F48..0x0A5F4C */
                a2 = 0x000A5FE6u;                   /* 0x0A5F4E */
                a1 = 0x000A60A8u;                   /* 0x0A5F54 */
            } else {
                a2 = 0x000A60DCu;                   /* 0x0A5F5C */
                a1 = 0x000A60AAu;                   /* 0x0A5F62 */
            }
            r->a[2] = a2;
            r->a[1] = a1;

            for (;;) {                              /* 0x0A5F68 */
                uint8_t idx = rd8(m, a0 + 0x0Bu);   /* 0x0A5F6A move.b $b(a0), d1 */
                d1b = rd8(m, a2 + (uint32_t)idx);   /* 0x0A5F6E move.b (a2, d1.w), d1 */
                r->d[1] = (uint32_t)d1b;
                if (d1b == 0x41u) {                 /* 0x0A5F72..0x0A5F76 */
                    break;
                }
                if (d1b == 0x40u) {                 /* 0x0A5F7A..0x0A5F7E */
                    wr8(m, a0 + 0x0Bu, (rd8(m, a0 + 8u) == 0u) ? 0x24u : 0u); /* 0x0A5F80..0x0A5F92 */
                    continue;
                }
                wr8(m, a0 + 0x0Bu, (uint8_t)(idx + 1u)); /* 0x0A5F94 addi.b #$1, $b(a0) */
                wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (int16_t)(int8_t)d1b)); /* 0x0A5F9A..0x0A5F9C */
                break;
            }

            for (;;) {                              /* 0x0A5FA0 */
                uint8_t idx = rd8(m, a0 + 9u);      /* 0x0A5FA2 move.b $9(a0), d1 */
                d1b = rd8(m, a1 + (uint32_t)idx);   /* 0x0A5FA6 move.b (a1, d1.w), d1 */
                r->d[1] = (uint32_t)d1b;
                if (d1b == 0x41u) {                 /* 0x0A5FAA..0x0A5FAE */
                    break;
                }
                if (d1b == 0x40u) {                 /* 0x0A5FB2..0x0A5FB6 */
                    wr8(m, a0 + 9u, 0u);            /* 0x0A5FB8..0x0A5FC8 */
                    continue;
                }
                wr8(m, a0 + 9u, (uint8_t)(idx + 1u)); /* 0x0A5FCA addi.b #$1, $9(a0) */
                wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (int16_t)(int8_t)d1b)); /* 0x0A5FD0..0x0A5FD2 */
                break;
            }
        }

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A5FD6 movem.l (a7)+, d0/a0 */
        a0 = rd32(m, save_sp + 4u);
        r->a[7] = sp;
        a0 += 0x10u;                                /* 0x0A5FDA adda.l #$10, a0 */
        d0w = (uint16_t)((r->d[0] & 0xFFFFu) - 1u); /* 0x0A5FE0 dbra d0, $a5f30 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x0A5FE4 rts */
    return 0;
}
