/* ROM 0x00ACF6: grid-align the D2/D3 coordinates (D3 -> 128-unit row offset,
 * D2 -> 8-unit column offset, summed) and read two bytes from that table entry
 * pointed at by A0: D0 = byte[0] + 0x80 (byte add, upper 24 bits kept),
 * D1 = byte[1] << 4 (word shift); A0 ends past the first byte. */
#include "gl_auto.h"

int Gl_00ACF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];

    /* 0x00ACF6 addq.w #$8,D2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 8u);
    /* 0x00ACF8 addq.w #$8,D3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 8u);
    /* 0x00ACFA lsl.w #$3,D3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 << 3);
    /* 0x00ACFC andi.w #$FF80,D3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 & 0xFF80u);
    /* 0x00AD00 lsr.w #$3,D2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 >> 3);
    /* 0x00AD02 andi.w #$FFFE,D2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 & 0xFFFEu);
    /* 0x00AD06 add.w D3,D2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d3);
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x00AD08 adda.w D2,A0 (sign-extended word add) */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2;

    /* 0x00AD0A move.b (A0)+,D0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a0);
    r->a[0] = a0 + 1u;

    /* 0x00AD0C addi.b #$80,D0 (byte add, only low 8 bits change) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(uint8_t)((uint8_t)r->d[0] + 0x80u);

    /* 0x00AD10 moveq #0,D1 */
    r->d[1] = 0u;
    /* 0x00AD12 move.b (A0),D1 */
    r->d[1] = (uint32_t)rd8(m, r->a[0]);
    /* 0x00AD14 lsl.w #$4,D1 */
    r->d[1] = (uint32_t)(uint16_t)((uint16_t)r->d[1] << 4);

    /* 0x00AD16 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
