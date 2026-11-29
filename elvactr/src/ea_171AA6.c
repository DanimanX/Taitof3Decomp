/* ROM 0x171AA6: concatenate five short ROM strings (0x1747F8, 0x17480E,
 * 0x174806, 0x174821, 0x174827) into the 0x61CE10 word buffer through the
 * indirect call A3 = 0x0069F4, advancing D0 by two bytes between entries.  A3
 * is saved and restored; the 0x32 bytes of stacked call arguments are released
 * by a single lea. */
#include "ea_auto.h"

/* 0x0069F4: copy the NUL-terminated bytes at arg0 to arg1, writing the doubled
 * count byte (arg2) before each character.  Returns the end destination in D0;
 * D7/A0/A1/A6 are restored.  Stack args are at SP+4/+8/+12. */
static void h_69F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 4u);
    uint32_t a1 = rd32(m, sp + 8u);
    uint16_t d7 = (uint16_t)(rd16(m, sp + 12u) << 1);   /* 0x006A04/0x006A08 */
    uint32_t c;

    for (;;) {
        c = rd8(m, a0);                                 /* 0x006A0A move.b (a0)+,d0 */
        a0++;
        if (c == 0)                                     /* 0x006A0C beq $6A14 */
            break;
        wr8(m, a1, (uint8_t)d7);                        /* 0x006A0E move.b d7,(a1)+ */
        a1++;
        wr8(m, a1, (uint8_t)c);                         /* 0x006A10 move.b d0,(a1)+ */
        a1++;
    }
    r->d[0] = a1;                                       /* 0x006A14 move.l a1,d0 */
    r->a[7] = sp + 4u;                                  /* 0x006A1C rts */
}

/* Push count/destination/source in ROM order and call 0x0069F4. */
static void copy_str(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst,
                     uint32_t ret)
{
    push_word(m, r, 5u);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret);
    h_69F4(m, r);
}

int Ea_171AA6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x171AA6 move.l a3,-(a7) ; 0x171AA8 movea.l #$69f4,a3 */
    push_long(m, r, r->a[3]);
    r->a[3] = 0x000069F4u;

    /* 0x171AAE move.w #$5,-(a7) ; 0x171AB2 pea $61ce10 ; 0x171AB8 pea $1747f8 */
    copy_str(m, r, 0x001747F8u, 0x0061CE10u, 0x00171AC0u);
    r->d[0] += 2u;                                        /* 0x171AC0 addq.l #2,d0 */

    /* 0x171AC2..0x171ACE: dst = D0, src 0x17480e */
    copy_str(m, r, 0x0017480Eu, r->d[0], 0x00171AD0u);
    r->d[0] += 2u;                                        /* 0x171AD0 */

    /* 0x171AD2..0x171ADE: dst = D0, src 0x174806 */
    copy_str(m, r, 0x00174806u, r->d[0], 0x00171AE0u);
    r->d[0] += 2u;                                        /* 0x171AE0 */

    /* 0x171AE2..0x171AEE: dst = D0, src 0x174821 */
    copy_str(m, r, 0x00174821u, r->d[0], 0x00171AF0u);
    r->d[0] += 2u;                                        /* 0x171AF0 */

    /* 0x171AF2..0x171AFE: dst = D0, src 0x174827 */
    copy_str(m, r, 0x00174827u, r->d[0], 0x00171B00u);

    r->a[7] += 0x32u;                                     /* 0x171B00 lea $32(a7),a7 */
    r->a[3] = rd32(m, r->a[7]);                           /* 0x171B04 movea.l (a7)+,a3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                        /* 0x171B06 rts */
    return 0;
}
