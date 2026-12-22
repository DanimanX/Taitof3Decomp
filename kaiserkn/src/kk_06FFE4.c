/* ROM 0x06FFE4: read the map byte pair at (D2 + 1, D3 + 1): D0.b = first + 0x80, D1 = second << 1 */
#include "kk_auto.h"



int Kk_06FFE4(const f3mem_t *m, f3regs_t *r)
{

    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x06FFE4 addq.w #$1, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x06FFE6 addq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] << 6));   /* 0x06FFE8 lsl.w #$6, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF80u)); /* 0x06FFEA andi.w #$ff80, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFFEu)); /* 0x06FFEE andi.w #$fffe, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3])); /* 0x06FFF2 add.w d3, d2 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[2];                    /* 0x06FFF4 adda.w d2, a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x06FFF6 move.b (a0)+, d0 */
    r->a[0] += 1u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x06FFF8 addi.b #$80, d0 */
    r->d[1] = 0u;                                                      /* 0x06FFFC moveq #$0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x06FFFE move.b (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x070000 add.w d1, d1 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x070002 rts  */
    return 0;
}
