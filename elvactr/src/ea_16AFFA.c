/* ROM 0x16AFFA: release the "{11} on hold" flag — if the pending bit is set on
 * the object at A4, clear it and drop the global counter at A5+0x4E02:
 *
 *   16AFFA  bftst   $5e(a4){11:1}
 *   16B000  beq.b   $16b00c
 *   16B002  bfclr   $5e(a4){11:1}
 *   16B008  subq.w  #$1, $4e02(a5)
 *   16B00C  rts
 *
 * The {11:1} field starts at byte A4+0x5E + (11>>3) = A4+0x5F with mask
 * 0x80>>(11&7) = 0x10 (confirmed against MAME: the byte that comes back cleared
 * is A4+0x5F, bit 4). No other RAM byte changes; every register but SP is
 * preserved. Counterpart of 0x16AFE8, which sets the same bit and adds 1. */
#include "ea_auto.h"

int Ea_16AFFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if ((rd8(m, a4 + 0x5Fu) & 0x10u) != 0u) {          /* 0x16AFFA bftst / 16B000 beq */
        wr8(m, a4 + 0x5Fu,                             /* 0x16B002 bfclr */
            (uint8_t)(rd8(m, a4 + 0x5Fu) & ~0x10u));
        wr16(m, a5 + 0x4E02u,                          /* 0x16B008 subq.w */
             (uint16_t)(rd16(m, a5 + 0x4E02u) - 1u));
    }

    r->a[7] = sp + 4u;                                 /* 0x16B00C rts */
    return 0;
}
