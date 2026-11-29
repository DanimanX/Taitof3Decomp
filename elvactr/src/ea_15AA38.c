/* ROM 0x15AA38: advance the A4 object's depth counter A4+0xDC by the height
 * word of its linked spec record (pointer at A4+0xC6, +0x1A of it) and by the
 * difference between the camera depth A5+0x1BC6 and A4+0xD6. */
#include "ea_auto.h"

int Ea_15AA38(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint16_t d0;

    if (rd32(m, a4 + 0x00C6u) != 0u) {                  /* 0x15AA38 beq */
        uint32_t spec = rd32(m, a4 + 0x00C6u);

        d0 = rd16(m, spec + 0x0018u);                   /* 0x15AA40 ([$c6,a4],$18) */
        d0 = (uint16_t)(d0 + d0);                       /* 0x15AA48 add.w d0,d0 (dead) */
        d0 = rd16(m, spec + 0x001Au);                   /* 0x15AA4A ([$c6,a4],$1a) */
        wr16(m, a4 + 0x00DCu, (uint16_t)(rd16(m, a4 + 0x00DCu) + d0)); /* 0x15AA52 */
    }
    d0 = rd16(m, a5 + 0x1BC6u);                         /* 0x15AA56 */
    d0 = (uint16_t)(d0 - rd16(m, a4 + 0x00D6u));         /* 0x15AA5A */
    if (d0 != 0u)                                        /* 0x15AA60 beq */
        wr16(m, a4 + 0x00DCu, (uint16_t)(rd16(m, a4 + 0x00DCu) + d0)); /* 0x15AA64 */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                      /* 0x15AA68 rts */
    return 0;
}
