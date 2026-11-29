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
     * Bit field test: offset 0x5E from A4, bit 13, width 1.
     * A4+0x5E is a byte address. Bit 13 of a byte field starting at byte offset 0x5E?
     * In 68k bf* instructions on memory, the bit numbering is from the MSB of the first byte.
     * {13:1} means start at bit 13, width 1.
     * However, bf* on memory operates on bytes. The bit offset is relative to the MSB of the byte at the address.
     * Wait, the syntax $5e(a4){13:1} usually implies a bit field within a larger structure or just a bit test.
     * Actually, for 68020, bf* on memory: the address points to the first byte of the field.
     * The bit offset is 0-7 for the first byte, 8-15 for the second, etc? No.
     * Motorola 68020 Bit Field instructions:
     * When the effective address is memory, the bit offset is relative to the most significant bit of the first byte accessed.
     * So bit 0 is the MSB of the byte at (A4)+0x5E. Bit 7 is the LSB of that byte.
     * Bit 8 is the MSB of the byte at (A4)+0x5F.
     * Here we have bit 13. 13 = 8 + 5. So it is bit 5 of the byte at A4+0x5F.
     * Wait, let's re-read the pitfall: "bfins/bfextu/bfset on a data register count the offset from bit 31; on memory from the MSB of the first byte ({2:1} at A5+0x30EE = bit 5 of that byte = word mask 0x2000)."
     * This implies the bit numbering continues across bytes.
     * Byte 0: bits 0-7 (MSB to LSB).
     * Byte 1: bits 8-15.
     * Bit 13 is in Byte 1 (offset 1 from base). 13 - 8 = 5. So it is bit 5 of the byte at A4+0x5E+1 = A4+0x5F.
     * Mask for bit 5 is 1<<5 = 0x20.
     */
    byte_val = rd8(m, a4 + 0x5Eu + 1u); /* Byte at A4+0x5F */
    if ((byte_val & 0x20u) == 0) {
        /* 0x0A823E beq.b $a824a */
        goto skip_clear_and_decrement;
    }

    /* 0x0A8240 bfclr $5e(a4){13:1}
     * Clear bit 13. Same location: bit 5 of byte at A4+0x5F.
     * Clear bit 5: byte_val &= ~0x20;
     */
    byte_val &= ~0x20u;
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
