/* ROM 0x0A8238: check and clear bit 13 of the byte at A4+0x5E, decrement counter at A5-0x60B4, clear word at A4+0x52 */
#include "ea_auto.h"

int Ea_0A8238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t cnt;
    uint8_t byte_val;

    /* 0x0A8238 bftst $5e(a4){13:1}
     * Bit field test on memory: bit offset is counted from the MSB of the base byte (A4+0x5E).
     * Byte 0 (A4+0x5E): bits 0-7 (MSB=0x80 to LSB=0x01).
     * Byte 1 (A4+0x5F): bits 8-15 (MSB=0x80 to LSB=0x01).
     * Bit 13 is in Byte 1 (offset 1 from base) at offset 13 - 8 = 5 from MSB -> 0x80 >> 5 = 0x04.
     */
    byte_val = rd8(m, a4 + 0x5Eu + 1u); /* Byte at A4+0x5F */
    if ((byte_val & 0x04u) == 0) {
        /* 0x0A823E beq.b $a824a */
        goto skip_clear_and_decrement;
    }

    /* 0x0A8240 bfclr $5e(a4){13:1}
     * Clear bit 13 (mask 0x04 in byte at A4+0x5F).
     */
    byte_val &= (uint8_t)~0x04u;
    wr8(m, a4 + 0x5Eu + 1u, byte_val);

    /* 0x0A8246 subq.w #$1, -$60b4(a5)
     * A5 = 0x408000. Offset -0x60B4 is signed.
     * Address = 0x408000 - 0x60B4 = 0x401F4C.
     * Decrement word at this address.
     */
    cnt = rd16(m, a5 - 0x60B4u);
    cnt -= 1;
    wr16(m, a5 - 0x60B4u, cnt);

skip_clear_and_decrement:
    /* 0x0A824A clr.w $52(a4)
     * Clear word at A4+0x52.
     */
    wr16(m, a4 + 0x52u, 0u);

    /* 0x0A824E rts */
    r->a[7] = sp + 4u;
    return 0;
}
