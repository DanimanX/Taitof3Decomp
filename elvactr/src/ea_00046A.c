/* ROM 0x00046A: append a byte-command 0xA8|arg to the 128-byte kernel ring
 * buffer at 0x400000 (head at 0x400080), format the word argument through
 * Ea_000722 (0x000722, the "print hex/decimal" helper) and close the record
 * with 0xFF:
 *
 *   00046A  link a6,#0
 *   00046E  d0.b = byte 8(a6) | 0xA8 ; move.b d0,-(SP) ; bsr 0x77C ; SP += 2
 *   00047E  d0.l = ext(word 0xA(a6)) ; push 2 ; push d0 ; bsr 0x722 ; SP += 6
 *   000490  move.b #$FF,-(SP) ; bsr 0x77C ; SP += 2
 *   00049A  unlk a6 ; rts
 *
 * Stack arguments: byte at SP+4, word at SP+6 (the caller pops them). */
#include "ea_auto.h"

/* ROM 0x00077C: push the byte at SP+4 into the 0x80-byte ring at 0x400000,
 * indexed by the head word 0x400080; the head wraps at 0x80 and is not
 * committed when it would equal the limit word 0x400082. D0 = 1 when the
 * index was stored, 0 when it collides with the limit; A0 = 0x400000. */
static void h_00077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                       /* 0x00077C lea -$8000(a5),a0 */
    uint16_t d0 = rd16(m, a5 - 0x7F80u);              /* 0x000780 move.w -$7f80(a5),d0 */

    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0,       /* 0x000784 move.b $4(a7),(a0,d0.w) */
        rd8(m, r->a[7] + 4u));
    d0 = (uint16_t)(d0 + 1u);                         /* 0x00078A addq.w #1,d0 */
    if (d0 == 0x0080u)                                /* 0x00078C/0x000790 bne */
        d0 = 0u;                                      /* 0x000792 moveq #0,d0 */
    if (d0 == rd16(m, a5 - 0x7F7Eu)) {                /* 0x000794 cmp.w -$7f7e(a5),d0 */
        r->d[0] = 0u;                                 /* 0x00079A moveq #0,d0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0);                    /* 0x00079E move.w d0,-$7f80(a5) */
        r->d[0] = 1u;                                 /* 0x0007A2 moveq #1,d0 */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                    /* 0x0007A4 rts */
}

int Ea_00046A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a6;
    uint32_t d0;

    /* 0x00046A link a6,#0 */
    wr32(m, sp0 - 4u, r->a[6]);
    a6 = sp0 - 4u;
    r->a[6] = a6;
    r->a[7] = a6;

    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a6 + 0x08u); /* 0x00046E move.b $8(a6),d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 | 0x00A8u); /* 0x000472 ori.b #$a8,d0 */
    r->d[0] = d0;
    r->a[7] -= 2u;                                     /* 0x000476 move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)d0);
    push_long(m, r, 0x00047Cu);                        /* 0x000478 bsr $77c */
    h_00077C(m, r);
    r->a[7] += 2u;                                     /* 0x00047C addq.l #2,a7 */

    d0 = set_word(r->d[0], rd16(m, a6 + 0x0Au));       /* 0x00047E move.w $a(a6),d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0x000482 ext.l d0 */
    r->d[0] = d0;
    r->a[7] -= 2u;                                     /* 0x000484 move.w #$2,-(a7) */
    wr16(m, r->a[7], 0x0002u);
    push_long(m, r, d0);                               /* 0x000488 move.l d0,-(a7) */
    push_long(m, r, 0x00048Eu);                        /* 0x00048A bsr $722 */
    Ea_000722(m, r);
    r->a[7] += 6u;                                     /* 0x00048E addq.l #6,a7 */

    r->a[7] -= 2u;                                     /* 0x000490 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000498u);                        /* 0x000494 bsr $77c */
    h_00077C(m, r);
    r->a[7] += 2u;                                     /* 0x000498 addq.l #2,a7 */

    r->a[6] = rd32(m, a6);                             /* 0x00049A unlk a6 */
    r->a[7] = a6 + 4u;
    r->a[7] += 4u;                                     /* 0x00049C rts */
    return 0;
}
