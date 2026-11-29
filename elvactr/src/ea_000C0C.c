/* ROM 0x000C0C: run the queued colour/palette upload. The word at 0x417242
 * holds a signed byte-table offset (only ever stored as 2 by the queue routine
 * at 0x000C58, or cleared to 0 by the upload itself); it is loaded into D0 and
 * the routine tail-jumps into the table at 0xC16:
 *
 *   000C0C  move.w $417242.l,d0
 *   000C12  jmp    $c16(pc,d0.w)          ; base = ext word 0xC14 + disp 2
 *
 *   0x0000 -> 0x000C16, a bare rts (nothing queued): only SP is popped.
 *   0x0002 -> 0x000C18, the record upload (Ea_000C18, already verified); being
 *             a tail jump, its own rts returns straight to our caller. */
#include "ea_auto.h"

int Ea_000C0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = set_word(r->d[0], rd16(m, 0x00417242u)); /* 0x000C0C move.w */
    int16_t off = (int16_t)(uint16_t)d0;

    r->d[0] = d0;                                  /* 0x000C12 jmp $c16(pc,d0.w) */

    switch (off) {
    case 0x0000:
        break;                                     /* 0x000C16 rts: queue empty */
    case 0x0002:
        return Ea_000C18(m, r);                    /* 0x000C18 tail jump */
    default:
        /* No other offset is ever stored to 0x417242; the ROM would jump into
         * whatever code sits at 0xC16+off, which never happens. */
        break;
    }

    r->a[7] += 4u;                                 /* rts pops the caller's PC */
    return 0;
}
