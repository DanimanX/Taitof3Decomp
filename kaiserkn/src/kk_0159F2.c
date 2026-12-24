/* ROM 0x0159F2: check charge inputs via 0x007864 and Kk_00786A, else play sound 0xAB via Kk_007C16, pick animation 0x24 or 0x1A by range (Kk_007722), and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_0159F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x0159F2 move.w #$3c,d0 */
    push_long(m, r, 0x000159FAu);                                  /* 0x0159F6 jsr $7864.w */
    if (Kk_007864(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x0159FA..0x0159FC tst.w d0 ; bpl.w $16956 */
        r->pc = 0x016956u;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0050u);                          /* 0x015A00 move.w #$50,d0 */
    push_long(m, r, 0x00015A08u);                                  /* 0x015A04 jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015A08..0x015A0A tst.w d0 ; bpl.w $167b2 */
        r->pc = 0x0167B2u;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x015A0E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x015A12 move.w #$ab,d0 */
    push_long(m, r, 0x00015A1Cu);                                  /* 0x015A16 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015A1C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015A24u);                                  /* 0x015A20 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00015A28u);                                  /* 0x015A24 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0043) {                     /* 0x015A28..0x015A2C cmpi.w #$43,d0 ; ble.b $15a38 */
        wr16(m, a2 + 0x5Au, 0x0024u);                              /* 0x015A2E move.w #$24,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Au);                              /* 0x015A38 move.w #$1a,$5a(a2) */
    }
    return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                       /* 0x015A34 / 0x015A3E jmp $5bf0.w */
}
