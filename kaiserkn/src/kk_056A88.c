/* ROM 0x056A88: draw sprite 0x144F at (A5+0x6352, A5+0x6350) via Kk_003E3C, plus a second copy at X=0x50 if (int8_t)A5[0x631B] > 3. */
#include "kk_auto.h"

static void save_regs_056A88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    int i;

    r->a[7] -= 44u;
    sp = r->a[7];
    for (i = 0; i < 6; i++) {
        wr32(m, sp + (uint32_t)(i * 4), r->d[i]);
    }
    for (i = 0; i < 5; i++) {
        wr32(m, sp + 24u + (uint32_t)(i * 4), r->a[i]);
    }
}

static void restore_regs_056A88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int i;

    for (i = 0; i < 6; i++) {
        r->d[i] = rd32(m, sp + (uint32_t)(i * 4));
    }
    for (i = 0; i < 5; i++) {
        r->a[i] = rd32(m, sp + 24u + (uint32_t)(i * 4));
    }
    r->a[7] = sp + 44u;
}

int Kk_056A88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    save_regs_056A88(m, r);                                        /* 0x056A88 movem.l d0-d5/a0-a4, -(a7) */
    r->d[0] = 0x0000144Fu;                                         /* 0x056A8C move.l #$144f, d0 */
    r->d[3] = set_word(r->d[3], rd16(m, a5 + 0x6350u));            /* 0x056A92 move.w $6350(a5), d3 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6352u));            /* 0x056A96 move.w $6352(a5), d2 */
    r->d[4] &= 0x00FF0000u;                                        /* 0x056A9A andi.l #$ff0000, d4 */
    r->d[5] = set_word(r->d[5], 0x0218u);                          /* 0x056AA0 move.w #$218, d5 */
    push_long(m, r, 0x00056AAAu);                                  /* 0x056AA4 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    restore_regs_056A88(m, r);                                     /* 0x056AAA movem.l (a7)+, d0-d5/a0-a4 */

    if ((int8_t)rd8(m, a5 + 0x631Bu) > 3) {                        /* 0x056AAE..0x056AB4 cmpi.b #$3, $631b(a5) ; ble.b $56adc */
        save_regs_056A88(m, r);                                    /* 0x056AB6 movem.l d0-d5/a0-a4, -(a7) */
        r->d[0] = 0x0000144Fu;                                     /* 0x056ABA move.l #$144f, d0 */
        r->d[3] = set_word(r->d[3], rd16(m, a5 + 0x6350u));        /* 0x056AC0 move.w $6350(a5), d3 */
        r->d[2] = set_word(r->d[2], 0x0050u);                      /* 0x056AC4 move.w #$50, d2 */
        r->d[4] &= 0x00FF0000u;                                    /* 0x056AC8 andi.l #$ff0000, d4 */
        r->d[5] = set_word(r->d[5], 0x0218u);                      /* 0x056ACE move.w #$218, d5 */
        push_long(m, r, 0x00056AD8u);                              /* 0x056AD2 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        restore_regs_056A88(m, r);                                 /* 0x056AD8 movem.l (a7)+, d0-d5/a0-a4 */
    }

    r->a[7] += 4u;                                                 /* 0x056ADC rts */
    return 0;
}
