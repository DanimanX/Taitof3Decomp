/* ROM 0x156E3C: arm the object's script $156EEE, then run one position update
 * and hand control to the common task entry $3A4A:
 *
 *   156E3C  move.l #$156eee,$1c(a4)
 *   156E44  lea $34(a4),a0 ; move.l a0,$20(a4) ; clr.w $44(a4)
 *   156E50  move.w #1,$56(a4) ; move.w #3,$54(a4) ; bra $156E7E
 *   156E7E  clr.w $5e(a4) ; move.w #3,$4e(a4) ; move.w #0,$52(a4)
 *   156E8E  D1 = $4a(a4) ; D0 = $46(a4) ; jsr $0BD642
 *   156E9C  move.w d0,$4a(a4)
 *   156EA0  jmp $3A4A
 *
 * 0x0BD642 (static helper) maps X/Y to a record in the table at A5+$988,
 * returning key $7FFF and pointer $0BD5AE out of range.  0x3A4A (static
 * helper, entered by tail jump) installs the per-frame handler set. */
#include "ea_auto.h"

/* asr.w #n on a 16-bit operand: arithmetic, rounds towards -inf. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;
    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended, used as an address delta. */
static int32_t sx16(uint16_t v)
{
    return (int32_t)(int16_t)v;
}

/* 0x0BD642: X in D0, Y in D1.  Same walk as 0x0BD5B6 but on the table at
 * A5+$988, with X scaled by 4 and Y by 2, and the record scan advancing while
 * D1 is ABOVE the record key. */
static void sub_0BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d1 = (uint16_t)r->d[1], d2, w;

    push_word(m, r, (uint16_t)r->d[2]);              /* 0x0BD642 move.w d2,-(a7) */
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)); /* 0x0BD644 */
    d0 = asr_w(d0, 2u);                              /* 0x0BD648 asr.w #2,d0 */
    if (d0 >= rd16(m, a5 + 0x099Cu)) {               /* 0x0BD64A/0x0BD64E bcc */
        r->d[0] = set_word(r->d[0], 0x7FFFu);        /* 0x0BD67C move.w #$7fff,d0 */
        r->a[0] = 0x000BD5AEu;                       /* 0x0BD680 movea.l #$bd5ae,a0 */
        goto restore;
    }
    d2 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));     /* 0x0BD652 sub.w $99a(a5),d2 */
    d2 = asr_w(d2, 1u);                              /* 0x0BD656 asr.w #1,d2 */
    if (d2 >= rd16(m, a5 + 0x099Eu)) {               /* 0x0BD658/0x0BD65C bcc */
        r->d[0] = set_word(r->d[0], 0x7FFFu);
        r->a[0] = 0x000BD5AEu;
        goto restore;
    }
    a0 = rd32(m, a5 + 0x0988u);                      /* 0x0BD65E movea.l $988(a5),a0 */

    w = rd16(m, a0 + (uint32_t)sx16(d0) * 2u);       /* 0x0BD662 move.w (a0,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], w);
    d0 = (uint16_t)(0u - w);                         /* 0x0BD666 neg.w d0 */
    a0 += (uint32_t)sx16(rd16(m, a0 + (uint32_t)sx16(d0) * 2u - 2u)); /* 0x0BD668 adda.w */

    /* 0x0BD66C subq.w #4,a0 ; 0x0BD66E addq.w #4,a0, then advance while D1 is
     * strictly above the record key. */
    do {
        a0 += 4u;                                    /* 0x0BD66E addq.w #4,a0 */
    } while ((int16_t)d1 > (int16_t)rd16(m, a0));    /* 0x0BD670/0x0BD672 bgt */

    w = rd16(m, a0);                                 /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    r->d[0] = set_word(r->d[0], w);
    a0 += (uint32_t)sx16(rd16(m, a0));               /* 0x0BD676 adda.w (a0),a0 */
    r->a[0] = a0;

restore:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));   /* 0x0BD678 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                   /* 0x0BD67A rts */
}

/* 0x3A4A: install the four per-frame handler pointers and the $3A7A dispatch
 * address, reset the script cursor, then return (pops the tail-jump's return
 * address). */
static void sub_003A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);                /* 0x3A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);                /* 0x3A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);                /* 0x3A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);                /* 0x3A62 */
    a0 = a4 + 0x34u;                                 /* 0x3A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, a0);                         /* 0x3A6E */
    r->a[0] = a0;
    r->a[6] = 0x00003A7Au;                           /* 0x3A72 lea $3a7a(pc),a6 */
    wr32(m, a4 + 0u, 0x00003A7Au);                   /* 0x3A76 move.l a6,(a4) */
    r->a[7] += 4u;                                   /* 0x3A78 rts */
}

int Ea_156E3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1Cu, 0x00156EEEu);                /* 0x156E3C */
    wr32(m, a4 + 0x20u, a4 + 0x34u);                 /* 0x156E44 lea / 0x156E48 */
    r->a[0] = a4 + 0x34u;
    wr16(m, a4 + 0x44u, 0u);                         /* 0x156E4C clr.w $44(a4) */
    wr16(m, a4 + 0x56u, 1u);                         /* 0x156E50 */
    wr16(m, a4 + 0x54u, 3u);                         /* 0x156E56 */
    /* 0x156E5C bra $156E7E */
    wr16(m, a4 + 0x5Eu, 0u);                         /* 0x156E7E clr.w $5e(a4) */
    wr16(m, a4 + 0x4Eu, 3u);                         /* 0x156E82 */
    wr16(m, a4 + 0x52u, 0u);                         /* 0x156E88 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));/* 0x156E8E move.w $4a(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));/* 0x156E92 move.w $46(a4),d0 */
    push_long(m, r, 0x156E9Cu);                      /* 0x156E96 jsr $0BD642 */
    sub_0BD642(m, r);
    a4 = r->a[4];
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[0]);          /* 0x156E9C move.w d0,$4a(a4) */
    /* 0x156EA0 jmp $3A4A: tail call, it pops our caller's return address */
    sub_003A4A(m, r);

    r->a[7] = sp + 4u;
    return 0;
}
