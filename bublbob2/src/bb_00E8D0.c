/* ROM 0x00E8D0: initialize the 12 sprite slots at A5-0x34B8 (0x20 bytes apart)
 * from the ROM descriptor table at 0x00E960 until sentinel 0xFFFF. */
#include "bb_auto.h"

int Bb_00E8D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x0000E960u;                 /* 0x00E8D0 lea $e960(pc),a1 */
    uint32_t a0 = r->a[5] - 0x34B8u;           /* 0x00E8D4 lea -$34b8(a5),a0 */
    uint16_t d0;

    for (;;) {
        d0 = rd16(m, a1);                      /* 0x00E8D8 move.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)                     /* 0x00E8DA cmpi.w #$ffff,d0 ; beq */
            break;
        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x80u)); /* 0x00E8E0 bset #7,(a0) */
        wr16(m, a0 + 0x10u, 0u);               /* 0x00E8E4 */
        wr16(m, a0 + 6u, d0);                  /* 0x00E8EA */
        wr16(m, a0 + 0x0Au, rd16(m, a1));      /* 0x00E8EE */
        a1 += 2u;
        wr16(m, a0 + 4u, rd16(m, a1));         /* 0x00E8F2 */
        a1 += 2u;
        a1 += 1u;                              /* 0x00E8F6 adda.w #1,a1 */
        wr8(m, a0 + 0x0Eu, rd8(m, a1));        /* 0x00E8FA */
        a1 += 1u;
        wr16(m, a0 + 0x12u, (uint16_t)(rd16(m, a1) + 0xF800u)); /* 0x00E8FE-0x00E902 */
        a1 += 2u;
        a0 += 0x20u;                           /* 0x00E908 */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x00E90E rts */
    return 0;
}
