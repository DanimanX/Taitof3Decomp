/* ROM 0x0C993A: gate the byte flag A5+0x1BDA on the scroll position.  Below
 * 0x670 it clears the flag; between 0x1B0 and 0x670 nothing more happens.
 * Below 0x1B0 with the state word A5+0x1BD4 == 4 it raises the flag and drops
 * it again when either player (A5-0x840 / A5+0x9C marked live) has already
 * scrolled past 0xE8. */
#include "ea_auto.h"

int Ea_0C993A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0C993A cmpi.w #$670,$1bac(a5) ; 0x0C9940 bge */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x0670) {
        wr16(m, a5 + 0x1BDAu, 0u);                    /* 0x0C9942 clr.w */
        /* 0x0C9946 cmpi.w #$1b0,$1bac(a5) ; 0x0C994C bge */
        if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x01B0) {
            /* 0x0C994E cmpi.w #$4,$1bd4(a5) ; 0x0C9954 bne */
            if (rd16(m, a5 + 0x1BD4u) == 4u) {
                wr8(m, a5 + 0x1BDAu, 0xFFu);          /* 0x0C9958 st.b */

                /* 0x0C995C tst.w -$840(a5) ; 0x0C9960 beq */
                if (rd16(m, a5 - 0x0840u) != 0u) {
                    /* 0x0C9962 cmpi.w #$e8,-$7dc(a5) ; 0x0C9968 blt */
                    if ((int16_t)rd16(m, a5 - 0x07DCu) < 0x00E8)
                        goto done;
                }
                /* 0x0C996A tst.w $9c(a5) ; 0x0C996E beq */
                if (rd16(m, a5 + 0x009Cu) != 0u) {
                    /* 0x0C9970 cmpi.w #$e8,$100(a5) ; 0x0C9976 blt */
                    if ((int16_t)rd16(m, a5 + 0x0100u) < 0x00E8)
                        goto done;
                }
                wr8(m, a5 + 0x1BDAu, 0u);             /* 0x0C9978 sf.b */
            }
        }
    }
done:
    r->a[7] += 4u;                                    /* 0x0C997C rts */
    return 0;
}
