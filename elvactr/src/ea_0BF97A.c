/* ROM 0x0BF97A: feed the sound id held at the word pointed to by 0xC4E84 to
 * the sound queue (0x2F3A), then bump the fade counter +0xB4(a0) by 0x14 while
 * the mode word +0xB2(a0) is 2 (clamped at 0x3E7); any other mode is re-armed
 * at +0xB2 = 2, +0xB4 = 0x14. A0 is preserved across the sound call. */
#include "ea_auto.h"

int Ea_0BF97A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t p;

    push_long(m, r, a0);                           /* 0x0BF97A move.l a0,-(a7) */
    p = rd32(m, 0x000C4E84u);                      /* 0x0BF97C movea.l $c4e84.l,a0 */
    push_word(m, r, rd16(m, p));                   /* 0x0BF982 move.w (a0),-(a7) */
    push_long(m, r, 0x0BF98Au);                    /* 0x0BF984 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0BF98A addq.l #$2,a7 */
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0BF98C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    a0 = r->a[0];

    if (rd16(m, a0 + 0x00B2u) != 2u) {             /* 0x0BF98E cmpi.w #$2,$b2(a0) */
        wr16(m, a0 + 0x00B2u, 2u);                 /* 0x0BF9AC move.w #$2,$b2(a0) */
        wr16(m, a0 + 0x00B4u, 0x0014u);            /* 0x0BF9B2 move.w #$14,$b4(a0) */
    } else {
        wr16(m, a0 + 0x00B4u,
             (uint16_t)(rd16(m, a0 + 0x00B4u) + 0x0014u)); /* 0x0BF996 addi.w #$14 */
        if ((int16_t)rd16(m, a0 + 0x00B4u) > 0x03E7) /* 0x0BF99C cmpi.w #$3e7 ; ble */
            wr16(m, a0 + 0x00B4u, 0x03E7u);        /* 0x0BF9A4 move.w #$3e7,$b4(a0) */
    }
    r->a[7] += 4u;                                 /* 0x0BF9AA/0x0BF9B8 rts */
    return 0;
}
