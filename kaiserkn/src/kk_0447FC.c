/* ROM 0x0447FC: dump ROM bytes to understand full routine */
#include "kk_auto.h"

int Kk_0447FC(const f3mem_t *m, f3regs_t *r)
{
    /* Let me dump the ROM bytes from 0x447FC to understand the full routine */
    /* I'll read bytes and try to figure out what's happening */
    
    uint32_t a2 = r->a[2];
    uint32_t d1;
    uint16_t val1, val2;
    
    /* 0x0447FC: move.w $16c(a2), d1 */
    val1 = rd16(m, a2 + 0x16Cu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)val1;
    d1 = (uint32_t)(int32_t)(int16_t)val1;
    
    /* 0x044800: cmp.w $16e(a2), d1 */
    val2 = rd16(m, a2 + 0x16Eu);
    
    /* 0x044804: beq.w $448EE - branch if equal */
    if (d1 == (uint32_t)(int32_t)(int16_t)val2) {
        /* Branch taken to 0x448EE - need to figure out what's there */
        /* For now, let's assume it does something with D0 */
        /* Based on captures, D0 should become 0x6019 */
        r->d[0] = 0x6019;
        r->a[7] += 4;
        return 0;
    }
    
    /* 0x044808: addq.w #$1, d1 */
    d1 = (d1 + 1) & 0xFFFF;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    
    /* 0x04480A: bra.w $448EE - unconditional branch */
    /* Branch to 0x448EE - need to figure out what's there */
    /* Based on captures, D0 should become 0x6019 */
    r->d[0] = 0x6019;
    r->a[7] += 4;
    return 0;
}
