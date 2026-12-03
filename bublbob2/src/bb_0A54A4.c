/* ROM 0x0A54A4: shake the credit sprite during its rise, then launch four slots. */
#include "bb_auto.h"

int Bb_0A54A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t phase_addr = a5 + 0x6986u;
    uint32_t rise_addr = a5 - 0x7D64u;
    uint8_t flags = rd8(m, a5 + 0x698Cu);
    uint16_t next_phase = 0;
    uint16_t rise = rd16(m, rise_addr);        /* 0x0A54B0 */

    if (rd8(m, a5 + 0x698Au) != 0u) {         /* 0x0A54A8 / 0x0A54AE */
        if ((int16_t)rise < 0) {              /* 0x0A54B6 */
            uint32_t sprite = a5 - 0x6B78u;   /* 0x0A54B8 */
            uint16_t phase = rd16(m, phase_addr); /* 0x0A54CE */
            uint32_t offset = (uint32_t)((int32_t)(int16_t)phase * 2);
            uint16_t dx = rd16(m, 0x0A5900u + offset); /* 0x0A54BC / 0x0A54D2 */

            wr16(m, rise_addr, (uint16_t)(rise + 1u)); /* 0x0A54C2 */
            wr16(m, sprite + 0xAu, (uint16_t)(rd16(m, sprite + 0xAu) - 1u)); /* 0x0A54C6 */
            wr16(m, a5 - 0x7D78u, dx);        /* 0x0A54D2 */
            wr16(m, sprite + 6u, (uint16_t)(0x40u + dx)); /* 0x0A54CA / 0x0A54D8 / 0x0A54DC */
            next_phase = (uint16_t)(phase + 1u); /* 0x0A54E0 */
            if (next_phase == 4u)            /* 0x0A54E4 / 0x0A54EA */
                next_phase = 0;
        } else if ((flags & 1u) == 0u) {      /* 0x0A54FC / 0x0A5502 */
            uint32_t sprite = a5 - 0x6B38u;   /* 0x0A5504 */

            for (unsigned i = 0; i < 4u; i++, sprite += 0x20u) { /* 0x0A5524 / 0x0A5544 / 0x0A5564 */
                wr8(m, sprite, 0x84u);       /* 0x0A5508 / 0x0A5528 / 0x0A5548 / 0x0A5568 */
                wr16(m, sprite + 4u, (uint16_t)(0xE2Fu + i)); /* 0x0A550C / 0x0A552C / 0x0A554C / 0x0A556C */
                wr16(m, sprite + 6u, (uint16_t)(0x260u + 0x70u * i)); /* 0x0A5512 / 0x0A5532 / 0x0A5552 / 0x0A5572 */
                wr16(m, sprite + 0xAu, 0x95u); /* 0x0A5518 / 0x0A5538 / 0x0A5558 / 0x0A5578 */
                wr16(m, sprite + 0x12u, 0xFFFDu); /* 0x0A551E / 0x0A553E / 0x0A555E / 0x0A557E */
            }
            wr8(m, a5 + 0x698Cu, (uint8_t)(flags | 1u)); /* 0x0A5588 */
        }
    }
    wr16(m, phase_addr, next_phase);          /* 0x0A54E0 / 0x0A54F2 / 0x0A5584 */
    r->a[7] += 4u;                            /* 0x0A54F0 / 0x0A54FA / 0x0A5592 */
    return 0;
}
