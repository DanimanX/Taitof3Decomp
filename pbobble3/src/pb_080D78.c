/* ROM 0x080D78: update step counter A5-0x0448 from input state bytes *(A5-0x045C) and *(A5-0x0458). */
#include "pb_auto.h"

int Pb_080D78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 - 0x0458u);            /* 0x080D78 movea.l -$458(a5), a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);            /* 0x080D7C movea.l -$45c(a5), a1 */
    uint8_t b;

    r->a[0] = a0;
    r->a[1] = a1;

    b = rd8(m, a1);                                 /* 0x080D80 move.b (a1), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x080D82 bne.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                  /* 0x080B24 clr.w -$448(a5) */
        r->a[7] = sp + 4u;                          /* 0x080B28 rts */
        return 0;
    }

    b = rd8(m, a0);                                 /* 0x080D86 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                  /* 0x080D88 beq.w $80d98 */
        r->a[7] = sp + 4u;                          /* 0x080D98 rts */
        return 0;
    }

    if (b != 0x10u) {                               /* 0x080D8C..0x080D90 cmpi.b #$10, d0 ; bne.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                  /* 0x080B24 clr.w -$448(a5) */
        r->a[7] = sp + 4u;                          /* 0x080B28 rts */
        return 0;
    }

    /* 0x080D94 bra.w $80b2a */
    wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080B2A addq.w #$1, -$448(a5) */
    r->a[7] = sp + 4u;                              /* 0x080B2E rts */
    return 0;
}
