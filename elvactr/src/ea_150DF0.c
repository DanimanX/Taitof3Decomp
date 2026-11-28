/* ROM 0x150DF0: fill a row of the word array (arg0 + A5-0x7EC0) with the value
 * in the word argument at A6+0x10, between the two indices at A6+0xC and
 * A6+0xE clamped to the ROM range 0x150E6E..0x150E70 (0..0xE7). Does nothing
 * while A5+0x1C36 is set. Frame: link A6 / save D5-D7. */
#include "ea_auto.h"

int Ea_150DF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a6, a0 = r->a[0], d0 = r->d[0], d5 = r->d[5], d6 = r->d[6];
    uint32_t d7 = r->d[7], t;
    uint16_t lo, hi;

    /* 0x150DF0 link.w a6,#0 */
    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    /* 0x150DF4 movem.l d5-d7,-(a7) */
    push_movem(m, r, 0x00E0u);

    if (rd16(m, a5 + 0x1C36u) == 0u) {                  /* 0x150DF8 bne.w */
        lo = rd16(m, 0x00150E6Eu);                      /* the cmp2 bounds */
        hi = rd16(m, 0x00150E70u);

        a0 = rd32(m, a6 + 0x0008u);                     /* 0x150E00 */
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u); /* 0x150E04 */
        d7 = set_word(r->d[7], rd16(m, a6 + 0x000Cu));  /* 0x150E08 */
        d6 = set_word(r->d[6], rd16(m, a6 + 0x000Eu));  /* 0x150E0C */
        d0 = set_word(r->d[0], rd16(m, a6 + 0x0010u));  /* 0x150E10 */
        d5 = 0u;                                        /* 0x150E14 moveq #0,d5 */

        if (!( (int16_t)(uint16_t)d6 >= (int16_t)lo
               && (int16_t)(uint16_t)d6 <= (int16_t)hi )) { /* 0x150E16 bcc */
            d5 = 1u;                                    /* 0x150E1E moveq #1,d5 */
            if ((int16_t)(uint16_t)d6 > (int16_t)lo)    /* 0x150E20 bgt */
                d6 = set_word(d6, hi);                  /* 0x150E2C */
            else
                d6 = set_word(d6, lo);                  /* 0x150E26 */
        }

        if (!( (int16_t)(uint16_t)d7 >= (int16_t)lo
               && (int16_t)(uint16_t)d7 <= (int16_t)hi )) { /* 0x150E30 bcc */
            if (d5 != 0u)                               /* 0x150E38 bne.w */
                goto done;
            if ((uint16_t)d7 == (uint16_t)d6)           /* 0x150E40 beq.w */
                goto done;
            if ((int16_t)(uint16_t)d7 > (int16_t)lo)    /* 0x150E44 bgt */
                d7 = set_word(d7, hi);                  /* 0x150E50 */
            else
                d7 = set_word(d7, lo);                  /* 0x150E4A */
        }

        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) { /* 0x150E56 ble */
            t = d6; d6 = d7; d7 = t;                    /* 0x150E5A exg.l d6,d7 */
        }
        for (;;) {
            /* 0x150E5C move.w d0,(a0,d7.w*2) ; 0x150E60 addq.w #1,d7 */
            wr16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d7 * 2u,
                 (uint16_t)d0);
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u));
            if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) /* 0x150E64 ble */
                break;
        }
    }
done:
    /* 0x150E66 movem.l (a7)+,d5-d7 ; 0x150E6A unlk a6 ; 0x150E6C rts */
    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[6] = rd32(m, r->a[7] + 0u);
    r->a[7] += 4u;
    r->d[0] = d0;                                       /* D0 is not saved */
    r->a[0] = a0;                                       /* nor is A0 */
    r->a[7] = sp + 4u;
    return 0;
}
