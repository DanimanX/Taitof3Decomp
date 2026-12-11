/* ROM 0x0B5296: append one byte (argument at 4(SP), forced to 0xC0 bits set)
 * and then 0xFF to the 0x80-byte ring buffer at 0x4000FE, via the queue
 * helper 0x0B54F2 whose write index lives at 0x400180 and whose read index
 * lives at 0x400182; returns 1 when the byte was queued, 0 when the ring is
 * full. */
#include "gl_auto.h"

/* ROM 0x0B54F2: queue the byte at 4(SP) into the ring at A5-0x7F02. D0 = 1
 * when written, 0 when the ring wrapped onto the read index. */
static int s0B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7F02u;
    uint16_t d;
    uint16_t rdw;

    r->a[0] = a0;                                       /* 0x0B54F2 lea -$7f02(a5),a0 */
    d = rd16(m, a5 - 0x7E80u);                          /* 0x0B54F6 move.w -$7e80(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d;
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d, rd8(m, r->a[7] + 4u));
                                                        /* 0x0B54FA move.b $4(a7),(a0,d0.w) */
    d = (uint16_t)(d + 1u);                             /* 0x0B5500 addq.w #$1,d0 */
    if (d == 0x0080u) {                                 /* 0x0B5502 cmpi.w #$80,d0 */
        d = 0u;                                         /* 0x0B5508 (no capture reaches it yet, not counted) */
        r->d[0] = 0u;
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d;
    }

    rdw = rd16(m, a5 - 0x7E7Eu);                        /* 0x0B550A cmp.w -$7e7e(a5),d0 */
    if ((uint16_t)r->d[0] == rdw) {                     /* 0x0B550E bne $b5514 */
        r->d[0] = 0u;                                   /* 0x0B5510 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                  /* 0x0B551A rts */
        return 0;
    }
    wr16(m, a5 - 0x7E80u, (uint16_t)r->d[0]);           /* 0x0B5514 move.w d0,-$7e80(a5) */
    r->d[0] = 1u;                                       /* 0x0B5518 moveq #$1,d0 */
    r->a[7] += 4u;                                      /* 0x0B551A rts */
    return 1;
}

int Gl_0B5296(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                  /* 0x0B5296 link.w a6,#$0 */
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[6] + 8u); /* 0x0B529A move.b $8(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] | 0xC0u);
                                                        /* 0x0B529E ori.b #$c0,d0 */

    r->a[7] -= 2u;                                      /* 0x0B52A2 move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)r->d[0]);
    push_long(m, r, 0x0B52A8u);                         /* 0x0B52A4 bsr.w $b54f2 */
    s0B54F2(m, r);
    r->a[7] += 2u;                                      /* 0x0B52A8 addq.l #$2,a7 */

    r->a[7] -= 2u;                                      /* 0x0B52AA move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0B52B2u);                         /* 0x0B52AE bsr.w $b54f2 */
    s0B54F2(m, r);
    r->a[7] += 2u;                                      /* 0x0B52B2 addq.l #$2,a7 */

    r->a[7] = r->a[6];                                  /* 0x0B52B4 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B52B6 rts */
    return 0;
}
