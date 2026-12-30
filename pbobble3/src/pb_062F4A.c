/* ROM 0x062F4A: copy a length-prefixed packet from A5-0x7E2C into the 0x400-byte ring buffer at A1 indexed by D1.w. */
#include "pb_auto.h"

int Pb_062F4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x7E2Cu;                     /* 0x062F4A lea.l -$7e2c(a5),a2 */
    uint32_t d1 = r->d[1];
    uint32_t d0 = rd8(m, a2++);                     /* 0x062F4E..0x062F50 moveq #$0,d0 ; move.b (a2)+,d0 */

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, (uint8_t)d0); /* 0x062F52 move.b d0,(a1,d1.w) */

    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x062F56 subq.w #$1,d0 */
    for (;;) {                                      /* 0x062F58 bra.b $62f5e */
        uint16_t cnt;
        d1 = set_word(d1, (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu)); /* 0x062F5E..0x062F60 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        cnt = (uint16_t)(d0 - 1u);                  /* 0x062F64 dbra d0,$62f5a */
        d0 = set_word(d0, cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a2++)); /* 0x062F5A move.b (a2)+,(a1,d1.w) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x062F68 rts */
    return 0;
}
