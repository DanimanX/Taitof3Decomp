/* ROM 0x0637C4: compute clamped/scaled 7-bit value at A5-0x7E18 from A5-0x7F2A, A5-0x7E1C, and A5-0x7E1A. */
#include "pb_auto.h"

int Pb_0637C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t raw = rd16(m, a5 - 0x7F2Au);
    uint16_t diff = (uint16_t)(raw - 0x0020u);
    uint16_t v = rd16(m, a5 - 0x7E1Au);
    int n_flag = (diff & 0x8000u) != 0u;
    int v_flag = (((raw ^ 0x0020u) & (raw ^ diff) & 0x8000u) != 0u);
    int z_flag = diff == 0u;
    uint16_t d0w;

    r->a[7] = sp - 4u;                          /* 0x0637C4 movem.l d0, -(a7) */
    wr32(m, r->a[7], r->d[0]);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {          /* 0x0637CE..0x0637D2 tst.w -$7e1c(a5) ; beq.b $637e6 */
        if (n_flag == v_flag) {                 /* 0x0637D4..0x0637D8 subi.w #$20, d0 ; bge.b $637fa */
            d0w = v;                            /* 0x0637FA move.w -$7e1a(a5), d0 */
        } else {
            int32_t prod = (int32_t)(int16_t)diff * (int32_t)(int16_t)v; /* 0x0637DA muls.w -$7e1a(a5), d0 */
            int16_t scaled = (int16_t)((int16_t)prod >> 8); /* 0x0637DE asr.w #$8, d0 */
            d0w = (uint16_t)((uint16_t)scaled + v); /* 0x0637E0 add.w -$7e1a(a5), d0 */
        }
    } else {
        if (z_flag || (n_flag != v_flag)) {     /* 0x0637E6..0x0637EA subi.w #$20, d0 ; ble.b $637fa */
            d0w = v;                            /* 0x0637FA move.w -$7e1a(a5), d0 */
        } else {
            int32_t prod = (int32_t)(int16_t)diff * (int32_t)(int16_t)v; /* 0x0637EC muls.w -$7e1a(a5), d0 */
            int16_t scaled = (int16_t)((int16_t)prod >> 8); /* 0x0637F0 asr.w #$8, d0 */
            d0w = (uint16_t)(-(int16_t)scaled + (int16_t)v); /* 0x0637F2..0x0637F4 neg.w d0 ; add.w -$7e1a(a5), d0 */
        }
    }

    wr8(m, a5 - 0x7E18u, (uint8_t)(d0w & 0x7Fu)); /* 0x0637FE..0x063802 andi.b #$7f, d0 ; move.b d0, -$7e18(a5) */

    r->d[0] = rd32(m, r->a[7]);                 /* 0x063806 movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                          /* 0x06380A rts */
    return 0;
}
