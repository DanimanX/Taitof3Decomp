/* ROM 0x000514: queue a command byte for the 68k->sound ring buffer.  It takes
 * the byte argument at 8(a6), ORs in $C0 and queues it, then queues $FF:
 *
 *   000514  link.w a6,#0
 *   000518  move.b $8(a6),d0 ; ori.b #$c0,d0 ; move.b d0,-(a7) ; bsr $77C
 *   000526  addq.l #2,a7
 *   000528  move.b #$ff,-(a7) ; bsr $77C ; addq.l #2,a7
 *   000532  unlk a6 ; rts
 *
 * 0x00077C (static helper) stores the byte at A5-$8000 (0x400000) indexed by
 * the write cursor word at A5-$7F80, advances it modulo $80, and refuses to
 * publish the cursor when it would collide with the word at A5-$7F7E. */
#include "ea_auto.h"

/* 0x00077C: queue byte $4(a7) at 0x400000[cursor]; D0 = 1 on success, 0 when
 * the cursor was not advanced.  Clobbers A0 and D0, pops its return address. */
static void sub_00077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                      /* 0x00077C lea -$8000(a5),a0 */
    uint16_t d0 = rd16(m, a5 - 0x7F80u);             /* 0x000780 */
    uint8_t b = rd8(m, r->a[7] + 4u);                /* 0x000784 $4(a7) = arg byte */

    wr8(m, a0 + (uint32_t)(int16_t)d0, b);           /* 0x000784 move.b $4(a7),(a0,d0.w) */
    r->a[0] = a0;
    d0 = (uint16_t)(d0 + 1u);                        /* 0x00078A addq.w #1,d0 */
    if (d0 == 0x0080u) {                             /* 0x00078C cmpi.w #$80 */
        d0 = 0u;                                     /* 0x000792 moveq #0,d0 */
    }
    if (d0 == rd16(m, a5 - 0x7F7Eu)) {               /* 0x000794 cmp.w -$7f7e(a5) */
        r->d[0] = 0u;                                /* 0x00079A moveq #0,d0 (full reg) */
    } else {
        wr16(m, a5 - 0x7F80u, d0);                   /* 0x00079E */
        r->d[0] = 1u;                                /* 0x0007A2 moveq #1,d0 */
    }
    r->a[7] += 4u;                                   /* 0x0007A4 rts */
}

int Ea_000514(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint8_t cmd;

    push_long(m, r, r->a[6]);                        /* 0x000514 link.w a6,#0 */
    r->a[6] = r->a[7];                               /* A6 = frame, 8(a6) = arg */

    cmd = (uint8_t)(rd8(m, r->a[6] + 8u) | 0xC0u);   /* 0x000518 / 0x00051C */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)cmd;
    r->a[7] -= 2u;                                   /* 0x000520 move.b d0,-(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x000526u);                      /* 0x000522 bsr.w $77C */
    sub_00077C(m, r);
    r->a[7] += 2u;                                   /* 0x000526 addq.l #2,a7 */

    r->a[7] -= 2u;                                   /* 0x000528 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000530u);                      /* 0x00052C bsr.w $77C */
    sub_00077C(m, r);
    r->a[7] += 2u;                                   /* 0x000530 addq.l #2,a7 */

    r->a[7] = r->a[6];                               /* 0x000532 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;                               /* 0x000534 rts */
    return 0;
}
