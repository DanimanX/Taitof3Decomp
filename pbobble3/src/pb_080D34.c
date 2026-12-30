/* ROM 0x080D34: check button 0x10 on input pointer A5-0x458 with A5-0x45C neutral, advancing or resetting step A5-0x448. */
#include "pb_auto.h"

int Pb_080D34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 - 0x0458u);            /* 0x080D34 movea.l -$458(a5),a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);            /* 0x080D38 movea.l -$45c(a5),a1 */
    uint8_t b;

    r->a[0] = a0;
    r->a[1] = a1;
    b = rd8(m, a1);                                 /* 0x080D3C move.b (a1),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x080D3E bne.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                  /* 0x080B24 clr.w -$448(a5) */
        r->a[7] = sp + 4u;                          /* 0x080B28 rts */
        return 0;
    }

    b = rd8(m, a0);                                 /* 0x080D42 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x080D44 beq.w $80d54 */
        if (b != 0x10u) {                           /* 0x080D48..0x080D4C cmpi.b #$10,d0 ; bne.w $80b24 */
            wr16(m, a5 - 0x0448u, 0u);              /* 0x080B24 clr.w -$448(a5) */
        } else {                                    /* 0x080D50 bra.w $80b2a */
            /* 0x080B2A addq.w #$1,-$448(a5) */
            wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u));
        }
    }

    r->a[7] = sp + 4u;                              /* 0x080D54 / 0x080B28 / 0x080B2E rts */
    return 0;
}
