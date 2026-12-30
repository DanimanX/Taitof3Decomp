/* ROM 0x0021DE: enqueue serial packet (0xB8 | byte_arg), 5-digit score/value, 2-digit word, and 0xFF terminator. */
#include "pb_auto.h"

int Pb_0021DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint8_t b;
    int32_t val;

    push_long(m, r, r->a[6]);                       /* 0x0021DE link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    b = (uint8_t)(rd8(m, a6 + 8u) | 0xB8u);         /* 0x0021E2-0x0021E6 move.b 8(a6),d0 ; ori.b #$b8,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->a[7] -= 2u;                                  /* 0x0021EA move.b d0, -(a7) */
    wr8(m, r->a[7], b);
    push_long(m, r, 0x0021F0u);                     /* 0x0021EC bsr.w $2488 */
    if (Pb_002488(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x0021F0 addq.l #$2, a7 */

    push_word(m, r, 0x0005u);                       /* 0x0021F2 move.w #$5, -(a7) */
    push_long(m, r, rd32(m, a6 + 10u));             /* 0x0021F6 move.l $a(a6), -(a7) */
    push_long(m, r, 0x0021FEu);                     /* 0x0021FA bsr.w $242e */
    if (Pb_00242E(m, r) < 0) return -1;
    r->a[7] += 6u;                                  /* 0x0021FE addq.l #$6, a7 */

    val = (int32_t)(int16_t)rd16(m, a6 + 14u);      /* 0x002200-0x002204 move.w $e(a6),d0 ; ext.l d0 */
    r->d[0] = (uint32_t)val;
    push_word(m, r, 0x0002u);                       /* 0x002206 move.w #$2, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x00220A move.l d0, -(a7) */
    push_long(m, r, 0x002210u);                     /* 0x00220C bsr.w $242e */
    if (Pb_00242E(m, r) < 0) return -1;
    r->a[7] += 6u;                                  /* 0x002210 addq.l #$6, a7 */

    r->a[7] -= 2u;                                  /* 0x002212 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x00221Au);                     /* 0x002216 bsr.w $2488 */
    if (Pb_002488(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x00221A addq.l #$2, a7 */

    r->a[7] = a6;                                   /* 0x00221C unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x00221E rts */
    return 0;
}
