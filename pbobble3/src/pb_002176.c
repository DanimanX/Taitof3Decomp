/* ROM 0x002176: enqueue serial packet (0xA8 | byte_arg), 4-digit BCD word_arg, and 0xFF terminator to ring buffer. */
#include "pb_auto.h"

int Pb_002176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint8_t b;
    int32_t val;

    push_long(m, r, r->a[6]);                       /* 0x002176 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    b = (uint8_t)(rd8(m, a6 + 8u) | 0xA8u);         /* 0x00217A-0x00217E move.b 8(a6),d0 ; ori.b #$a8,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->a[7] -= 2u;                                  /* 0x002182 move.b d0, -(a7) */
    wr8(m, r->a[7], b);
    push_long(m, r, 0x002188u);                     /* 0x002184 bsr.w $2488 */
    if (Pb_002488(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x002188 addq.l #$2, a7 */

    val = (int32_t)(int16_t)rd16(m, a6 + 10u);      /* 0x00218A-0x00218E move.w $a(a6),d0 ; ext.l d0 */
    r->d[0] = (uint32_t)val;
    push_word(m, r, 0x0002u);                       /* 0x002190 move.w #$2, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x002194 move.l d0, -(a7) */
    push_long(m, r, 0x00219Au);                     /* 0x002196 bsr.w $242e */
    if (Pb_00242E(m, r) < 0) return -1;
    r->a[7] += 6u;                                  /* 0x00219A addq.l #$6, a7 */

    r->a[7] -= 2u;                                  /* 0x00219C move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0021A4u);                     /* 0x0021A0 bsr.w $2488 */
    if (Pb_002488(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x0021A4 addq.l #$2, a7 */

    r->a[7] = a6;                                   /* 0x0021A6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0021A8 rts */
    return 0;
}
