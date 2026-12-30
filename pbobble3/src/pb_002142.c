/* ROM 0x002142: enqueue serial packet (0xA0 | byte_arg), 4-digit BCD word_arg, and 0xFF terminator to ring buffer. */
#include "pb_auto.h"

int Pb_002142(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint8_t b;
    int32_t val;

    push_long(m, r, r->a[6]);                       /* 0x002142 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    b = (uint8_t)(rd8(m, a6 + 8u) | 0xA0u);         /* 0x002146-0x00214A move.b 8(a6),d0 ; ori.b #$a0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->a[7] -= 2u;                                  /* 0x00214E move.b d0, -(a7) */
    wr8(m, r->a[7], b);
    push_long(m, r, 0x002154u);                     /* 0x002150 bsr.w $2488 */
    if (Pb_002488(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x002154 addq.l #$2, a7 */

    val = (int32_t)(int16_t)rd16(m, a6 + 10u);      /* 0x002156-0x00215A move.w $a(a6),d0 ; ext.l d0 */
    r->d[0] = (uint32_t)val;
    push_word(m, r, 0x0002u);                       /* 0x00215C move.w #$2, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x002160 move.l d0, -(a7) */
    push_long(m, r, 0x002166u);                     /* 0x002162 bsr.w $242e */
    if (Pb_00242E(m, r) < 0) return -1;
    r->a[7] += 6u;                                  /* 0x002166 addq.l #$6, a7 */

    r->a[7] -= 2u;                                  /* 0x002168 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x002170u);                     /* 0x00216C bsr.w $2488 */
    if (Pb_002488(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x002170 addq.l #$2, a7 */

    r->a[7] = a6;                                   /* 0x002172 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x002174 rts */
    return 0;
}
