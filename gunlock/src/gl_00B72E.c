/* ROM 0x00B72E: index a byte table at (A0 + signed word index built from D2/D3) and
 * return its negated low byte in D0 (D2/D3 are rewritten as the index). */
#include "gl_auto.h"

int Gl_00B72E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint16_t w2, w3;
    uint8_t  b;

    /* 0x00B72E  addq.w #$4,D2   (word op: only the low word changes) */
    w2 = (uint16_t)(d2 + 4u);
    /* 0x00B730  addq.w #$4,D3 */
    w3 = (uint16_t)(d3 + 4u);
    /* 0x00B732  lsl.w #$4,D3 */
    w3 = (uint16_t)(w3 << 4);
    /* 0x00B734  andi.w #$FF80,D3 */
    w3 = (uint16_t)(w3 & 0xFF80u);
    /* 0x00B738  lsr.w #$2,D2 */
    w2 = (uint16_t)(w2 >> 2);
    /* 0x00B73A  andi.w #$FFFE,D2 */
    w2 = (uint16_t)(w2 & 0xFFFEu);
    /* 0x00B73E  add.w D3,D2 */
    w2 = (uint16_t)(w2 + w3);

    r->d[2] = (d2 & 0xFFFF0000u) | w2;             /* 0x00B73E */
    r->d[3] = (d3 & 0xFFFF0000u) | w3;             /* 0x00B734 */

    /* 0x00B740  move.b (A0,D2.W),D0  -- D2.W is a signed displacement */
    b = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)w2);
    /* 0x00B744  neg.b D0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(uint8_t)(-(int8_t)b);

    r->a[7] = sp + 4u;                             /* 0x00B746 rts pops the caller's PC */
    return 0;
}
