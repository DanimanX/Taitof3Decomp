/* ROM 0x015BF4: check charge/dash inputs via 0x007864 and Kk_00786A, else play sound 0xAB via Kk_007C16, set animation index 0x2E on fighter A2, and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_015BF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x015BF4 move.w #$3c,d0 */
    push_long(m, r, 0x00015BFCu);                                  /* 0x015BF8 jsr $7864.w */
    if (Kk_007864(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015BFC..0x015BFE tst.w d0 ; bpl.w $16956 */
        r->pc = 0x016956u;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0050u);                          /* 0x015C02 move.w #$50,d0 */
    push_long(m, r, 0x00015C0Au);                                  /* 0x015C06 jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015C0A..0x015C0C tst.w d0 ; bpl.w $167b2 */
        r->pc = 0x0167B2u;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x015C10 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x015C14 move.w #$ab,d0 */
    push_long(m, r, 0x00015C1Eu);                                  /* 0x015C18 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015C1E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x002Eu);                                  /* 0x015C22 move.w #$2e,$5a(a2) */
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x015C28 jmp $5bf0.w */
}
