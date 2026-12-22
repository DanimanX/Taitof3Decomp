/* ROM 0x00631A: pick facing width A2+0x1C from A1+0x08/0x0A vs camera center, load A0 = *(A2+0xAA), and tail-jump to Kk_0075F8. */
#include "kk_auto.h"

int Kk_00631A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x615Eu) + 0x00A0u);     /* 0x006328 or 0x006344 move.w $615e(a5), d0 ; 0x00632C or 0x006348 addi.w #$a0, d0 */

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x00631A..0x006320 btst.b #$0, $c(a2) ; beq.b $633e */
        wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                     /* 0x006322 move.w $8(a1), $1c(a2) */
        if ((int16_t)d0w > (int16_t)rd16(m, a2 + 4u)) {            /* 0x006330..0x006334 cmp.w $4(a2), d0 ; ble.b $6358 */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x006336 move.w $a(a1), $1c(a2) ; 0x00633C bra.b $6358 */
        }
    } else {
        wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                     /* 0x00633E move.w $8(a1), $1c(a2) */
        if ((int16_t)d0w <= (int16_t)rd16(m, a2 + 4u)) {           /* 0x00634C..0x006350 cmp.w $4(a2), d0 ; bgt.b $6358 */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x006352 move.w $a(a1), $1c(a2) */
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, a2 + 0xAAu);                                 /* 0x006358 movea.l $aa(a2), a0 */
    return Kk_0075F8(m, r);                                        /* 0x00635C jmp $75f8(pc) */
}
