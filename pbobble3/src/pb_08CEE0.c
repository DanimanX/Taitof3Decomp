/* ROM 0x08CEE0: draw RLE-compressed tilemap layer 2 into playfield RAM at 0x612000 via Pb_0053A0 and clear bit 2 of D3. */
#include "pb_auto.h"

int Pb_08CEE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t col = rd16(m, a0 + 6u);                /* 0x08CEE0 move.w $6(a0),d0 */
    uint16_t row = rd16(m, a0 + 8u);                /* 0x08CEE4 move.w $8(a0),d1 */
    uint16_t attr = (uint16_t)((rd16(m, a0 + 0xCu) | rd16(m, a0 + 0xAu)) ^ (uint16_t)r->d[4]); /* 0x08CEE8..0x08CEF0 */
    uint32_t d0 = set_word(r->d[0], col);
    uint32_t d1 = set_word(r->d[1], row);
    uint32_t d2 = set_word(r->d[2], attr);
    uint32_t dst;

    r->a[7] = sp - 8u;                              /* 0x08CEF2 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);

    push_word(m, r, rd16(m, a0 + 0x12u));           /* 0x08CEF6 move.w $12(a0),-(a7) */
    push_word(m, r, rd16(m, a0 + 0x10u));           /* 0x08CEFA move.w $10(a0),-(a7) */
    push_word(m, r, rd16(m, a0 + 0x0Eu));           /* 0x08CEFE move.w $e(a0),-(a7) */
    push_word(m, r, attr);                          /* 0x08CF02 move.w d2,-(a7) */

    col = (uint16_t)(col << 2);                     /* 0x08CF04 asl.w #$2,d0 */
    row = (uint16_t)(row << 7);                     /* 0x08CF06 asl.w #$7,d1 */
    dst = 0x00612000u + (uint32_t)(int32_t)(int16_t)(uint16_t)(col + row); /* 0x08CF08..0x08CF0C */
    push_long(m, r, dst);                           /* 0x08CF12 move.l d0,-(a7) */
    push_long(m, r, rd32(m, a0));                   /* 0x08CF14 move.l (a0),-(a7) */

    r->d[0] = dst;
    r->d[1] = set_word(d1, row);
    r->d[2] = d2;
    push_long(m, r, 0x0008CF1Cu);                   /* 0x08CF16 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }

    r->a[7] += 16u;                                 /* 0x08CF1C lea.l $10(a7),a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08CF20 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[3] &= ~(1u << 2);                          /* 0x08CF24 bclr.b #$2,d3 */
    r->a[7] = sp + 4u;                              /* 0x08CF28 rts */
    return 0;
}
