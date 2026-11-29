/* ROM 0x15BC2A: script-timed object step. It counts down the wait word at
 * A4+0xD8; while it is still non-zero it goes straight to the object's step
 * handler. On zero it advances the script pointer at A4+0xDA by 8, loads it in
 * A0, and when word (A0) is not negative copies it to A4+0x84, its second word
 * to the wait counter A4+0xD8 and adds its third word to A4+0x4A. A negative
 * opcode goes to 0x003B96 (clear (A4)); everything else tail-jumps through the
 * 0x003AA0 handler slots (A4+0x14, then A4+0x18).
 *
 *   15BC2A  subi.w #$1,$d8(a4) ; bne.w $15BC58
 *   15BC34  addi.l #$8,$da(a4) ; movea.l $da(a4),a0 ; tst.w (a0) ; bmi.w $15BC5E
 *   15BC46  move.w (a0),$84(a4) ; move.w $2(a0),$d8(a4) ; move.w $4(a0),d0
 *   15BC54  add.w d0,$4a(a4)
 *   15BC58  jmp $3AA0.l        15BC5E  jmp $3B96.l */
#include "ea_auto.h"

/* 0x003AA0/0x003AA6: the object's step-handler slot chain. A4+0x14 is either
 * the handler (0x3AAC, 0x3B96) or the 0x3AA6 relay, which jumps through
 * A4+0x18. A0 is loaded with each pointer it jumps to. */
static int tail_3aa0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t t = rd32(m, a4 + 0x14u);

    r->a[0] = t;                                      /* 0x003AA0 movea.l $14(a4),a0 */
    if (t == 0x00003AA6u) {
        t = rd32(m, a4 + 0x18u);
        r->a[0] = t;                                  /* 0x003AA6 movea.l $18(a4),a0 */
    }
    if (t == 0x00003AACu)
        return Ea_003AAC(m, r);                       /* the generic object step */
    if (t == 0x00003B96u)
        return Ea_003B96(m, r);                       /* 0x003B96 clr.l (a4) ; rts */
    return -1;
}

int Ea_15BC2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t wait;

    wait = (uint16_t)(rd16(m, a4 + 0x00D8u) - 1u);    /* 0x15BC2A subi.w #$1,$d8(a4) */
    wr16(m, a4 + 0x00D8u, wait);
    if (wait != 0u)                                   /* 0x15BC30 bne.w $15BC58 */
        return tail_3aa0(m, r);                       /* 0x15BC58 jmp $3aa0.l */

    wr32(m, a4 + 0x00DAu, rd32(m, a4 + 0x00DAu) + 8u); /* 0x15BC34 addi.l #$8,$da(a4) */
    r->a[0] = rd32(m, a4 + 0x00DAu);                  /* 0x15BC3C movea.l $da(a4),a0 */
    if ((int16_t)rd16(m, r->a[0]) < 0)                /* 0x15BC40 tst.w (a0) ; bmi.w */
        return Ea_003B96(m, r);                       /* 0x15BC5E jmp $3b96.l */

    wr16(m, a4 + 0x0084u, rd16(m, r->a[0]));          /* 0x15BC46 move.w (a0),$84(a4) */
    wr16(m, a4 + 0x00D8u, rd16(m, r->a[0] + 2u));     /* 0x15BC4A move.w $2(a0),$d8(a4) */
    d0 = set_word(r->d[0], rd16(m, r->a[0] + 4u));    /* 0x15BC50 move.w $4(a0),d0 */
    r->d[0] = d0;
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)d0)); /* 0x15BC54 */

    return tail_3aa0(m, r);                           /* 0x15BC58 jmp $3aa0.l */
}
