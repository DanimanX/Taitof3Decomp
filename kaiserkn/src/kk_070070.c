/* ROM 0x070070: read the map byte pair at (D2 + 16, D3 + 16): D0.b = first + 0x80, D1 = second << 5 */
#include "kk_auto.h"



int Kk_070070(const f3mem_t *m, f3regs_t *r)
{

    r->d[1] = 0x10u;                                                   /* 0x070070 moveq #$10, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x070072 add.w d1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[1])); /* 0x070074 add.w d1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x070076 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x070078 add.w d3, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x07007A andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 4));   /* 0x07007E lsr.w #$4, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x070080 andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x070084 add.w d3, d2 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[2];                    /* 0x070086 adda.w d2, a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x070088 move.b (a0)+, d0 */
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x07008A addi.b #$80, d0 */
    r->d[1] = 0u;                                                      /* 0x07008E moveq #$0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x070090 move.b (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 5));   /* 0x070092 lsl.w #$5, d1 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x070094 rts  */
    return 0;
}
