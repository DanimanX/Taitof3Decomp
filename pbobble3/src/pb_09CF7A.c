/* ROM 0x09CF7A: draw 1- or 2-digit countdown seconds (D0.w / 60) at (0x90, 0xC0) when A5+0x3104 and A5+0x30FE are both 0. */
#include "pb_auto.h"

static int draw_timer_digit(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    int16_t idx = (int16_t)(uint16_t)r->d[0];
    int rc;

    push_word(m, r, 0u);
    push_word(m, r, 0x01A2u);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, 0u);
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)idx * 4)));
    push_long(m, r, ret_pc);
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;
    return 0;
}

int Pb_09CF7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t q, tens, rem;
    int rc;

    if (rd8(m, a5 + 0x3104u) != 0u) {               /* 0x09CF7A..0x09CF7E tst.b $3104(a5) ; bne.w $9cfea */
        goto done;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09CF82..0x09CF86 tst.b $30fe(a5) ; bne.w $9cfea */
        goto done;
    }

    r->d[1] = set_word(r->d[1], 0x0090u);           /* 0x09CF8A move.w #$90, d1 */
    r->d[2] = set_word(r->d[2], 0x00C0u);           /* 0x09CF8E move.w #$c0, d2 */
    r->a[0] = 0x0009CFECu;                          /* 0x09CF92 lea.l $9cfec.l, a0 */

    d0 = (uint32_t)(int32_t)(int16_t)r->d[0];       /* 0x09CF98 ext.l d0 */
    q = (uint16_t)(d0 / 0x3Cu);                     /* 0x09CF9A divu.w #$3c, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)q;             /* 0x09CF9E ext.l d0 */
    tens = (uint16_t)(d0 / 0x0Au);                  /* 0x09CFA0 divu.w #$a, d0 */
    rem = (uint16_t)(d0 % 0x0Au);
    d0 = ((uint32_t)rem << 16) | tens;
    r->d[0] = d0;

    if (tens != 0u) {                               /* 0x09CFA4..0x09CFA6 tst.w d0 ; beq.b $9cfca */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 4u)); /* 0x09CFA8 subq.w #$4, d1 */
        if ((rc = draw_timer_digit(m, r, 0x0009CFC4u)) < 0) { /* 0x09CFAA..0x09CFC4 */
            return rc;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u)); /* 0x09CFC8 addq.w #$8, d1 */
    }

    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);    /* 0x09CFCA swap d0 */
    if ((rc = draw_timer_digit(m, r, 0x0009CFE6u)) < 0) { /* 0x09CFCC..0x09CFE6 */
        return rc;
    }

done:
    r->a[7] += 4u;                                  /* 0x09CFEA rts */
    return 0;
}
