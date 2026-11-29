/* ROM 0x0004D2: text-debug helper. Emits a char (arg1 | 0xB8), then the long
 * arg2 formatted with 5 digits, then arg3 (word, sign-extended) with 2 digits,
 * then a 0xFF terminator, all through the 0x77C ring-buffer writer.
 *
 *   0004D2  link.w A6,#0
 *   0004D6  D0.b = (8,A6) | 0xB8 ; push.b ; bsr 0x77C ; A7 += 2
 *   0004E6  push.w #5 ; push.l (0xA,A6) ; bsr 0x722 ; A7 += 6
 *   0004F4  D0 = sign-extended (0xE,A6) ; push.w #2 ; push.l D0 ; bsr 0x722 ; A7 += 6
 *   000506  push.b #$FF ; bsr 0x77C ; A7 += 2 ; unlk A6 ; rts
 *
 * 0x000722 (Ea_000722) is already translated for this game. */
#include "ea_auto.h"

/* ROM 0x00077C: append the byte argument (4,A7) to the 0x80-byte ring at
 * A5-0x8000 = 0x400000. The index at A5-0x7F80 wraps at 0x80 and is left
 * untouched when it would collide with the reader at A5-0x7F7E; D0 = 1 when
 * the byte was accepted, 0 when it was dropped. */
static void s_00077C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;
    uint16_t d0 = rd16(m, a5 - 0x7F80u);

    wr8(m, a0 + d0, rd8(m, r->a[7] + 4u));           /* 0x000784 */
    d0 = (uint16_t)(d0 + 1u);                        /* 0x00078A */
    if (d0 == 0x0080u)                               /* 0x00078C cmpi ; bne */
        d0 = 0u;                                     /* 0x000792 */
    if (d0 == rd16(m, a5 - 0x7F7Eu)) {               /* 0x000794 cmp ; bne */
        r->d[0] = 0u;                                /* 0x00079A moveq #0 */
    } else {
        wr16(m, a5 - 0x7F80u, d0);                   /* 0x00079E */
        r->d[0] = 1u;                                /* 0x0007A2 moveq #1 */
    }
    r->a[0] = a0;                                    /* the leaf leaves A0 at the ring */
    r->a[7] += 4u;                                   /* 0x0007A4 rts */
}

/* 0x000722 call: push.w count ; push.l value ; jsr */
static void call_722(const f3mem_t *m, f3regs_t *r, uint16_t count, uint32_t value,
                     uint32_t ret)
{
    push_word(m, r, count);
    push_long(m, r, value);
    push_long(m, r, ret);
    Ea_000722(m, r);
}

int Ea_0004D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a6_in = r->a[6];
    uint32_t d0;

    wr32(m, a6, a6_in);                              /* 0x0004D2 link.w A6,#0 */
    r->a[7] = a6;

    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a6 + 0x0008u);      /* 0x0004D6 */
    d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) | 0xB8u);         /* 0x0004DA ori.b */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)((d0 & 0xFFu) << 8));           /* 0x0004DE move.b d0,-(a7) */
    push_long(m, r, 0x000004E4u);                             /* 0x0004E0 bsr 0x77C */
    s_00077C(m, r);
    r->a[7] += 2u;                                            /* 0x0004E4 addq.l #2 */

    call_722(m, r, 0x0005u, rd32(m, a6 + 0x000Au), 0x000004F2u); /* 0x0004E6..0x0004EE */
    r->a[7] += 6u;                                            /* 0x0004F2 addq.l #6 */

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x000Eu);     /* 0x0004F4 */
    d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);          /* 0x0004F8 ext.l */
    r->d[0] = d0;
    call_722(m, r, 0x0002u, d0, 0x00000504u);                 /* 0x0004FA..0x000500 */
    r->a[7] += 6u;                                            /* 0x000504 addq.l #6 */

    push_word(m, r, 0xFF00u);                                 /* 0x000506 move.b #$ff,-(a7) */
    push_long(m, r, 0x0000050Eu);                             /* 0x00050A bsr 0x77C */
    s_00077C(m, r);
    r->a[7] += 2u;                                            /* 0x00050E addq.l #2 */

    r->a[6] = a6_in;                                          /* 0x000510 unlk a6 */
    r->a[7] = a6 + 4u;
    r->a[7] += 4u;                                            /* 0x000512 rts */
    return 0;
}
