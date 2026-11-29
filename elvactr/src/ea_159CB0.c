/* ROM 0x159CB0: advance the object's vertical offset A4+0xDC. When the
 * pointer A4+0xC6 is set it adds the word at p+0x1A (via the memory-indirect
 * ([0xC6,A4],0x1A) EA), then adds the camera delta A5+0x1BC6 - A4+0xD6 when
 * that is non-zero; D0 ends as that delta. */
#include "ea_auto.h"

int Ea_159CB0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t p = rd32(m, a4 + 0x00C6u);       /* 0x159CB0 tst.l 0xC6(a4) */
    uint32_t d0;
    uint16_t dy;

    if (p != 0u) {                                  /* 0x159CB4 beq 0x159CCE */
        /* 0x159CB8 move.w ([0xC6,A4],0x18),d0 ; add.w d0,d0 is dead: the next
         * move overwrites D0 */
        wr16(m, a4 + 0x00DCu,
             (uint16_t)(rd16(m, a4 + 0x00DCu) + rd16(m, p + 0x001Au))); /* 0x159CC2/CA */
    }

    d0 = set_word(r->d[0],
                  (uint16_t)(rd16(m, r->a[5] + 0x1BC6u) - rd16(m, a4 + 0x00D6u)));
    dy = (uint16_t)d0;                              /* 0x159CCE..0x159CD6 */
    if (dy != 0u) {                                 /* 0x159CD6 tst.w ; beq */
        wr16(m, a4 + 0x00DCu,
             (uint16_t)(rd16(m, a4 + 0x00DCu) + dy)); /* 0x159CDC */
    }

    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x159CE0 rts */
    return 0;
}
