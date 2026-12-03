/* ROM 0x00D18E: finish the background setup, save the map and layer pointers
 * when applicable, and redraw the block map. */
#include "bb_auto.h"

/* ROM 0x00385A: clear the 64 KiB pivot tile RAM. */
static void clear_pivot_tiles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, sp - 12u, r->d[0]); /* 0x00385A movem.l d0-d1/a0,-(a7) */
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 4u, r->a[0]);
    for (uint32_t addr = 0x00630000u; addr < 0x00640000u; addr += 4u)
        wr32(m, addr, 0u); /* 0x00385E-0x00386C lea/move/dbra */
    r->a[7] = sp + 4u;    /* 0x003870-0x003874 movem.l (a7)+,d0-d1/a0 ; rts */
}

int Bb_00D18E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t state = rd8(m, a5 - 0x326Bu); /* 0x00D190 cmpi.b #3,-$326b(a5) */

    r->a[7] += 2u; /* 0x00D18E addq.l #2,a7 */
    if (state != 3u) { /* 0x00D196 beq */
        wr32(m, a5 + 0x348u, r->a[1]); /* 0x00D198 */
        wr32(m, a5 + 0x34Cu, r->a[3]); /* 0x00D19C */
        if (rd8(m, a5 + 0x205u) != 0u && /* 0x00D1A0-0x00D1A4 */
            (state != 2u || rd8(m, a5 - 0x3268u) == 0u)) { /* 0x00D1A6-0x00D1B2 */
            /* 0x00D1D6-0x00D1E8 (no capture reaches it yet, not counted): Line-A $A011. */
            return -1;
        }
    }

    push_long(m, r, 0x0000D1BAu); /* 0x00D1B4 jsr $385a */
    clear_pivot_tiles(m, r);
    push_long(m, r, r->a[1]); /* 0x00D1BA pea (a1) */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0u); /* 0x00D1BC */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 2u); /* 0x00D1C0 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0u); /* 0x00D1C4 */
    push_long(m, r, 0x0000D1CEu); /* 0x00D1C8 jsr $1c24 */
    if (Bb_001C24(m, r) < 0)
        return -1;
    r->a[7] += 10u; /* 0x00D1CE lea $a(a7),a7 */
    r->a[7] += 4u;  /* 0x00D1D2 bra ; 0x00D1EA rts */
    return 0;
}
