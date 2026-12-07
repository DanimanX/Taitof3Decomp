/* ROM 0x0A6776: walk the 96 0x18-byte "cursor box" slots at A5-0x1568 and
 * let 0x0A67CC pick the first live one that contains (D0.w, D1.w); on a hit
 * flag the slot (+0x10/+0x11 bits), copy its +0x12 byte to A2+0x1C and store
 * D0/D1 into the slot's +0x14/+0x16. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static void set_b(const f3mem_t *m, uint32_t addr, uint8_t bit)
{
    wr8(m, addr, (uint8_t)(rd8(m, addr) | (uint8_t)(1u << bit)));
}

static void clr_b(const f3mem_t *m, uint32_t addr, uint8_t bit)
{
    wr8(m, addr, (uint8_t)(rd8(m, addr) & (uint8_t)~(1u << bit)));
}

int Ea_0A6776(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d5 = r->d[5], d7 = r->d[7];
    uint32_t a0, a1 = r->a[1], a2 = r->a[2];
    uint16_t cnt;

    a0 = a5 - 0x1568u;                              /* 0x0A6776 lea.l -$1568(a5),a0 */
    d7 = 0x0000005Fu;                               /* 0x0A677A moveq #$5f,d7 */
    cnt = (uint16_t)d7;

    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0u) {             /* 0x0A677C tst.b $13(a0) */
            r->a[0] = a0;
            push_long(m, r, 0x000A6788u);           /* 0x0A6784 bsr.w $a67cc */
            Ea_0A67CC(m, r);
            d2 = r->d[2];
            if ((int16_t)d2 < 0)                    /* 0x0A6788 tst.w d2 ; blt */
                goto hit;
        }
        a0 += 0x18u;                                /* 0x0A678C lea.l $18(a0),a0 */
        cnt--;                                      /* 0x0A6790 dbra d7,$a677c */
        if (cnt == 0xFFFFu)
            break;
    }
    d7 = wset(d7, cnt);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x0A6794 rts */
    return 0;

hit:
    d7 = wset(d7, cnt);

    /* 0x0A6796..0x0A67BA */
    if (rd8(m, a2 + 0x1Du) != 0u) {
        set_b(m, a0 + 0x11u, 0);                    /* 0x0A679C bset.b #0 */
        clr_b(m, a0 + 0x11u, 1);                    /* 0x0A67A2 bclr.b #1 */
        a1 = d5;                                    /* 0x0A67A8 movea.l d5,a1 */
        if (rd16(m, a1 + 0x4Eu) == 0u)              /* 0x0A67AA tst.w $4e(a1) */
            set_b(m, a0 + 0x11u, 1);                /* 0x0A67B0 bset.b #1 */
        if ((int8_t)rd8(m, a2 + 0x1Du) <= 0)        /* 0x0A67B6 bgt $a67c2 */
            set_b(m, a0 + 0x10u, 7);                /* 0x0A67BC bset.b #7 */
    } else {
        set_b(m, a0 + 0x10u, 7);                    /* 0x0A67BC bset.b #7 */
    }

    wr16(m, a0 + 0x14u, (uint16_t)d0);              /* 0x0A67C2 move.w d0,$14(a0) */
    wr16(m, a0 + 0x16u, (uint16_t)d1);              /* 0x0A67C6 move.w d1,$16(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                              /* 0x0A67CA rts */
    return 0;
}
