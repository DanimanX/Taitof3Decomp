/* ROM 0x15ABF0: turn the actor position (0x46/0x4A(a4)) into a map cell nibble
 * (0x0BDE8C), index the PC-relative 8-word table at 0x15AC24 with it and play
 * the resulting sound id 0x15 + table[nibble] through 0x002F3A:
 *
 *   15ABF0  movem.l d0-d1/a0,-(a7)
 *   15ABF4  d1 = word 0x4A(a4) ; d0 = word 0x46(a4) ; jsr $0BDE8C
 *   15AC02  d1 = 0x15 ; a0 = 0x15AC24 ; d0 = word (a0,d0.w*2)
 *   15AC10  d1 += d0 ; move.w d1,-(SP) ; jsr $2F3A ; SP += 2
 *   15AC1E  movem.l (a7)+,d0-d1/a0 ; rts
 *
 * The movem at the end restores D0/D1/A0, so only the sound queue changes. */
#include "ea_auto.h"

static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* ROM 0x0BDE8C: map-cell nibble at (D0.w,D1.w). D1 becomes the row
 * ((D1.w - A5+0x9A6) asr 3, rejected at A5+0x9AA) and D0 the column
 * ((D0.w - A5+0x9A4) asr 3, rejected at A5+0x9A8); the column is
 * sign-extended and scaled by 4 to form the SIGNED bit offset of a 4-bit
 * BFEXTU from the strip byte reached through the pointer table at A5+0x9A0
 * (memory-indirect indexed). Off-map returns D0 = 0. */
static void h_0BDE8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1, d0;

    d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x09A6u)); /* 0x0BDE8C */
    d1 = asr_w(d1, 3);                                          /* 0x0BDE90 */
    r->d[1] = set_word(r->d[1], d1);
    if (d1 >= rd16(m, a5 + 0x09AAu)) {                          /* 0x0BDE92 bcc */
        r->d[0] = 0u;                                           /* 0x0BDEB4 */
        r->a[7] += 4u;
        return;
    }
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x09A4u)); /* 0x0BDE98 */
    d0 = asr_w(d0, 3);                                          /* 0x0BDE9C */
    if (d0 >= rd16(m, a5 + 0x09A8u)) {                          /* 0x0BDE9E bcc */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)d0;                    /* 0x0BDEA4 ext.l */
    r->d[0] <<= 2;                                              /* 0x0BDEA6 lsl.l #2 */

    {
        /* 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0 -- memory indirect post-indexed:
         * the long at A5+0x9A0 is the row-pointer table, D1.w*4 indexes it. */
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x09A0u)
                          + (uint32_t)(int32_t)(int16_t)d1 * 4u);
        /* 0x0BDEAE bfextu (a0){d0:4},d0: signed bit offset, 4 bits from the
         * MSB of the long at the adjusted address. */
        int32_t off = (int32_t)r->d[0];
        uint32_t ea = a0 + (uint32_t)(off / 8);
        uint32_t data;

        off %= 8;
        if (off < 0) {
            off += 8;
            ea -= 1u;
        }
        data = rd32(m, ea) << off;
        if (off + 4 > 32)
            data |= (uint32_t)(rd8(m, ea + 4u) << off) >> 8;
        r->a[0] = a0;
        r->d[0] = data >> 28;
    }
    r->a[7] += 4u;                                              /* 0x0BDEB2 rts */
}

static int ea_15abf0_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x15ABF0 movem.l d0-d1/a0,-(a7), stored A0 first so D0 lands at SP+0 */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x15ABF4 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x15ABF8 */
    push_long(m, r, 0x15AC02u);                        /* 0x15ABFC jsr $bde8c.l */
    h_0BDE8C(m, r);

    r->d[1] = 0x00000015u;                             /* 0x15AC02 move.w #$15,d1 */
    r->a[0] = 0x0015AC24u;                             /* 0x15AC06 lea $15ac24(pc),a0 */
    /* 0x15AC0A nop */
    r->d[0] = set_word(r->d[0],                        /* 0x15AC0C move.w (a0,d0.w*2),d0 */
                       rd16(m, 0x0015AC24u
                            + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0])); /* 0x15AC10 */

    push_word(m, r, (uint16_t)r->d[1]);                /* 0x15AC12 move.w d1,-(a7) */
    push_long(m, r, 0x15AC1Au);                        /* 0x15AC14 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                     /* 0x15AC1A lea 2(a7),a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x15AC1E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 4u;                                     /* pops + rts */
    return 0;
}

/* 0x15ABF0 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15ABF0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15abf0_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
