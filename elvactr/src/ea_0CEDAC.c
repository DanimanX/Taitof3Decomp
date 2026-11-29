/* ROM 0x0CEDAC: two-sided gate for the object at A4. D0 holds the address of a
 * two-word signed limits (A1 = D0); D2 comes from (A0+4) while A0 is still
 * the caller's object pointer. When the flag word A4+0xA is
 * negative the code re-arms it to -1 and flips it to 1 once A4+0x10 -
 * A5+0x1BCA rises above the first limit; otherwise it arms 1 and flips to -1
 * once the value drops below the second limit. Every exit falls into the
 * shared tail 0x0CEC4E, which pushes the flag and D2 and calls 0x0CEDF6 with
 * A0 = A4:
 *
 *   0CEDAC  movea.l d0,a1 ; move.w $4(a0),d2
 *   0CEDB2  tst.w $a(a4) ; bpl -> 0CEDD6
 *   0CEDB8  $a(a4) = -1 ; d0 = $10(a4) - $1bca(a5) ; cmp.w (a1),d0
 *   0CEDC8  bgt -> tail ; $a(a4) = 1 ; bra tail
 *   0CEDD6  $a(a4) = 1 ; d0 = $10(a4) - $1bca(a5) ; cmp.w $2(a1),d0
 *   0CEDE8  blt -> tail ; $a(a4) = -1
 *   tail 0CEC4E: push $a(a4) ; push d2 ; a0 = a4 ; bsr 0cedf6 ; a7 += 4 ; rts */
#include "ea_auto.h"

/* ROM 0x0CEDF6: the floor-contact handler, entered by bsr with A0 = the
 * object and two words on the stack. It returns at once while the object's
 * +0x1E word is set; the rest (0x0D0C38 / 0x0CE834) is not translated. */
static int Sub_CEDF6(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[0] + 0x001Eu) != 0u) {        /* 0x0CEDF6 tst.w ; bne.w */
        r->a[7] += 4u;                             /* 0x0CEF0E rts */
        return 0;
    }
    return -1;                                     /* 0x0CEDFE.. body not translated */
}

int Ea_0CEDAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a4 = r->a[4], a5 = r->a[5];
    int rc;

    a1 = r->d[0];                                  /* 0x0CEDAC movea.l d0,a1 */
    r->a[1] = a1;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 0x0004u)); /* 0x0CEDAE move.w $4(a0),d2 */

    if ((int16_t)rd16(m, a4 + 0x000Au) < 0) {      /* 0x0CEDB2 tst.w $a(a4) ; bpl */
        wr16(m, a4 + 0x000Au, 0xFFFFu);            /* 0x0CEDB8 move.w #$ffff */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0010u));      /* 0x0CEDBE */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                               - rd16(m, a5 + 0x1BCAu))); /* 0x0CEDC2 */
        if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a1)) /* 0x0CEDC6 bgt.w */
            goto tail;
        wr16(m, a4 + 0x000Au, 1u);                 /* 0x0CEDCC move.w #$1 */
    } else {
        wr16(m, a4 + 0x000Au, 1u);                 /* 0x0CEDD6 move.w #$1 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0010u));      /* 0x0CEDDC */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                               - rd16(m, a5 + 0x1BCAu))); /* 0x0CEDE0 */
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a1 + 0x2u)) /* 0x0CEDE4 blt.w */
            goto tail;
        wr16(m, a4 + 0x000Au, 0xFFFFu);            /* 0x0CEDEC move.w #$ffff */
    }

tail:                                              /* 0x0CEC4E */
    push_word(m, r, rd16(m, a4 + 0x000Au));        /* 0x0CEC4E move.w $a(a4),-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0CEC52 move.w d2,-(a7) */
    r->a[0] = a4;                                  /* 0x0CEC54 movea.l a4,a0 */
    push_long(m, r, 0x000CEC5Au);                  /* 0x0CEC56 bsr.w $cedf6 */
    rc = Sub_CEDF6(m, r);
    r->a[7] += 4u;                                 /* 0x0CEC5A addq.w #$4,a7 */
    r->a[7] += 4u;                                 /* 0x0CEC5C rts */
    return rc;
}
