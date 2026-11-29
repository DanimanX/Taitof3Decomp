/* ROM 0x0C9318: refresh the flag byte at A5+0x1BDA.  After the tick at
 * 0x0C934E it clears the byte, then sets it (0xFF) once A5+0x1BAC exceeds
 * 0x6C0 unless a live carrier at A5-0x840 / A5+0x9C already sits past 0xFC1A;
 * in that case the byte is cleared again. */
#include "ea_auto.h"

int Ea_0C9318(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x000C931Cu);                  /* 0x0C9318 bsr.w $c934e */
    Ea_0C934E(m, r);

    wr16(m, a5 + 0x1BDAu, 0x0000u);                /* 0x0C931C clr.w (also byte 0) */
    if ((int16_t)rd16(m, a5 + 0x1BACu) <= 0x6C0)   /* 0x0C9320 cmpi.w / ble */
        goto done;

    wr8(m, a5 + 0x1BDAu, 0xFFu);                   /* 0x0C9328 st.b */

    if (rd16(m, a5 - 0x840u) != 0) {               /* 0x0C932C tst.w / beq */
        if ((int16_t)rd16(m, a5 - 0x7DCu) > (int16_t)0xFC1Au) /* 0x0C9332 bgt */
            goto done;
    }
    if (rd16(m, a5 + 0x009Cu) != 0) {              /* 0x0C933A tst.w / beq */
        if ((int16_t)rd16(m, a5 + 0x0100u) > (int16_t)0xFC1Au) /* 0x0C9340 bgt */
            goto done;
    }
    wr8(m, a5 + 0x1BDAu, 0x00u);                   /* 0x0C9348 sf.b */

done:
    r->a[7] += 4u;                                 /* 0x0C934C rts */
    return 0;
}
