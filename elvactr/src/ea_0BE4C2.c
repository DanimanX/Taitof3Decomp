/* ROM 0x0BE4C2: advance the A4+0x836 display list pointer.  When the current
 * record (a long, at A4+0x836) is non-null and its first long is positive, the
 * record's A4+0x83A/0x83C position, offset by A5+0x1BC4/0x1BC6 and by its own
 * +4 word, is emitted as an 18-byte entry (tag 6) through the A5+0x1D00 queue
 * and the pointer steps on by 8.  A null record clears the field. */
#include "ea_auto.h"

int Ea_0BE4C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1 = r->d[1];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    d0 = rd32(m, a4 + 0x836u);                       /* 0x0BE4C2 move.l $836(a4),d0 */
    if ((int32_t)d0 <= 0)                            /* 0x0BE4C6 ble $0BE520 */
        goto done;

    a1 = d0;                                         /* 0x0BE4C8 movea.l d0,a1 */
    if ((int32_t)rd32(m, a1) <= 0) {                 /* 0x0BE4CA tst.l (a1) ; ble */
        wr32(m, a4 + 0x836u, 0u);                    /* 0x0BE51C clr.l $836(a4) */
        goto done;
    }

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x83Au); /* 0x0BE4CE move.w */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x83Cu); /* 0x0BE4D2 move.w */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x0BE4D6 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u))); /* 0x0BE4DA */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a1 + 4u)));      /* 0x0BE4DE */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x000Fu));               /* 0x0BE4E2 */

    if (rd16(m, a5 + 0x1CF0u) != 0u) {               /* 0x0BE4E6 tst/beq $0BE512 */
        /* 0x0BE4EC..0x0BE508: 18-byte record pushed backwards by A0. */
        a0 = rd32(m, a5 + 0x1D00u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, rd16(m, a1 + 6u));
        a0 -= 2u; wr16(m, a0, 0x0006u);
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 4u; wr32(m, a0, rd32(m, a1));
        wr16(m, a5 + 0x1CF0u,
             (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x0BE50A subq.w #1 */
        wr32(m, a5 + 0x1D00u, a0);                   /* 0x0BE50E */
    }

    a1 += 8u;                                        /* 0x0BE512 lea $8(a1),a1 */
    wr32(m, a4 + 0x836u, a1);                        /* 0x0BE516 */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                               /* 0x0BE51A / 0x0BE520 rts */
    return 0;
}
