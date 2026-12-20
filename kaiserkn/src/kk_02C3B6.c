/* ROM 0x02C3B6: pop return address into A4, pick sound/action ID (0x43 or 0x38..0x3A) using A5+0x1398/0x13A6, A2+0x60 and RNG (0x001FFA), call Kk_02A96A, and jump to A4. */
#include "kk_auto.h"

int Kk_02C3B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];

    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02C3B6 movem.l (a7)+,a4 */
    r->a[7] += 4u;

    for (;;) {
        uint16_t d0w;

        if ((int8_t)rd8(m, a5 + 0x1398u) <= 0                        /* 0x02C3BA tst.b $1398(a5) ; 0x02C3BE bgt.b $2c3e6 */
            && rd16(m, a5 + 0x13A6u) != 0x0001u                      /* 0x02C3C0 cmpi.w #$1,$13a6(a5) ; 0x02C3C6 beq.b $2c3e6 */
            && (int16_t)rd16(m, a2 + 0x0060u) <= 0x0022) {           /* 0x02C3C8 cmpi.w #$22,$60(a2) ; 0x02C3CE bgt.b $2c3e6 */
            push_long(m, r, 0x0002C3D4u);                            /* 0x02C3D0 jsr $1ffa.w */
            if (Kk_001FFA(m, r) < 0) return -1;
            d0w = (uint16_t)(r->d[0] & 0x000Fu);                     /* 0x02C3D4 andi.w #$f,d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0u) {                                         /* 0x02C3D8 bne.b $2c3e6 */
                r->d[0] = set_word(r->d[0], 0x0043u);                /* 0x02C3DA move.w #$43,d0 */
                push_long(m, r, 0x0002C3E4u);                        /* 0x02C3DE jsr $2a96a.l */
                r->pc = 0x0002A96Au;
                return Kk_02A96A(m, r);
            }
        }

        push_long(m, r, 0x0002C3EAu);                                /* 0x02C3E6 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        d0w = (uint16_t)(r->d[0] & 0x0003u);                         /* 0x02C3EA andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0x0003u) {                                        /* 0x02C3EE cmpi.w #$3,d0 ; 0x02C3F2 beq.b $2c3ba */
            continue;
        }
        d0w = (uint16_t)(d0w + 0x0038u);                             /* 0x02C3F4 addi.w #$38,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0002C3FEu);                                /* 0x02C3F8 jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }
}
