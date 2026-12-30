/* ROM 0x0A9CD8: draw D3+1 characters of ASCII string at A1 using font 0 (palette 0x126) at (D1.w, D2.w) via Pb_0A9326 and Pb_002A70. */
#include "pb_auto.h"

int Pb_0A9CD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9CD8 clr.w d0 */

    for (;;) {
        uint8_t ch;
        uint16_t cnt;

        push_long(m, r, r->a[1]);                   /* 0x0A9CDA movem.l a1, -(a7) */
        r->a[7] -= 16u;                             /* 0x0A9CDE movem.l d0-d3, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x0A9CE2 move.b (a1, d0.w), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9CE6 (no capture reaches it yet, not counted) */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C5E (no capture reaches it yet, not counted) */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9C62 (no capture reaches it yet, not counted) */
            r->a[7] += 8u;                          /* 0x0A9C66 (no capture reaches it yet, not counted) */
            return 0;
        }

        if (ch == 0x20u) {                          /* 0x0A9CEA..0x0A9CEE cmpi.b #$20, d0 ; bne.b $a9cf6 */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9CF0 movem.l (a7)+, d0-d3 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        } else {
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9CF6 move.b #$0, d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9CFA movem.l d0, -(a7) */
            push_long(m, r, 0x000A9D02u);           /* 0x0A9CFE bsr.w $a9326 */
            if (Pb_0A9326(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9D02 movem.l (a7)+, d0 */
            r->a[7] += 4u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x0A9D06 move.b d0, d3 */

            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9D08 movem.l (a7)+, d0-d3 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;

            if ((uint8_t)r->d[3] == 0x29u) {        /* 0x0A9D0C (no capture reaches it yet, not counted) */
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 4u)); /* 0x0A9D12 (no capture reaches it yet, not counted) */
            }

            push_word(m, r, 0x0000u);               /* 0x0A9D16 move.w #$0, -(a7) */
            push_word(m, r, 0x0126u);               /* 0x0A9D1A move.w #$126, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0A9D1E move.w d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0A9D20 move.w d1, -(a7) */
            push_word(m, r, 0x0000u);               /* 0x0A9D22 move.w #$0, -(a7) */
            push_long(m, r, r->a[1]);               /* 0x0A9D26 move.l a1, -(a7) */
            push_long(m, r, 0x000A9D2Eu);           /* 0x0A9D28 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;                         /* 0x0A9D2E lea.l $e(a7), a7 */
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u)); /* 0x0A9D32 addi.w #$8, d1 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A9D36 addi.w #$1, d0 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9D3A movem.l (a7)+, a1 */
        r->a[7] += 4u;

        cnt = (uint16_t)((uint16_t)r->d[3] - 1u);   /* 0x0A9D3E dbra d3, $a9cda */
        r->d[3] = set_word(r->d[3], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[7] = sp + 4u;                              /* 0x0A9D42..0x0A9D4C bra.b $a9d4c ; rts */
    return 0;
}
