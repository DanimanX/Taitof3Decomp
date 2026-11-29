/* ROM 0x171A44: concatenate five short ROM strings (0x1747F8, 0x17480E,
 * 0x174806, 0x174817, 0x17481D) into the 0x61CE10 word buffer through the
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

int Ea_171A44(const f3mem_t *m, f3regs_t *r)
{
    /* 0x171A44 move.l a3,-(a7) ; 0x171A46 movea.l #$69f4,a3 */
    push_long(m, r, r->a[3]);
    r->a[3] = 0x000069F4u;

    /* 0x171A4C move.w #$5,-(a7) ; 0x171A50 pea $61ce10 ; 0x171A56 pea $1747f8 */
    copy_str(m, r, 0x001747F8u, 0x0061CE10u, 0x00171A5Eu);
    r->d[0] += 2u;                                        /* 0x171A5E addq.l #2,d0 */

    /* 0x171A60..0x171A6C: dst = D0, src 0x17480e */
    copy_str(m, r, 0x0017480Eu, r->d[0], 0x00171A6Eu);
    r->d[0] += 2u;                                        /* 0x171A6E */

    /* 0x171A70..0x171A7C: dst = D0, src 0x174806 */
    copy_str(m, r, 0x00174806u, r->d[0], 0x00171A7Eu);
    r->d[0] += 2u;                                        /* 0x171A7E */

    /* 0x171A80..0x171A8C: dst = D0, src 0x174817 */
    copy_str(m, r, 0x00174817u, r->d[0], 0x00171A8Eu);
    r->d[0] += 2u;                                        /* 0x171A8E */

    /* 0x171A90..0x171A9C: dst = D0, src 0x17481d */
    copy_str(m, r, 0x0017481Du, r->d[0], 0x00171A9Eu);

    r->a[7] += 0x32u;                                     /* 0x171A9E lea $32(a7),a7 */
    r->a[3] = rd32(m, r->a[7]);                           /* 0x171AA2 movea.l (a7)+,a3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                        /* 0x171AA4 rts */
    return 0;
}
