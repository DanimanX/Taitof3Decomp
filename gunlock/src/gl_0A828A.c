/* ROM 0x0A828A: stage three 0x120-sized descriptor blocks (0xC6472 / 0xC64B2 / 0xC64C6)
 * with a count from $40F052, an index from $40F05A and a flag from bit0 of $40F04D,
 * uploading each one through the 0x02EC78 helper. */
#include "gl_auto.h"

int Gl_0A828A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp   = r->a[7];
    uint32_t base;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t v;

    /* 0x0A828A  movem.l d0-d5,-(a7) */
    base = sp - 24u;
    r->a[7] = base;
    wr32(m, base + 0u,  d0);
    wr32(m, base + 4u,  d1);
    wr32(m, base + 8u,  d2);
    wr32(m, base + 12u, d3);
    wr32(m, base + 16u, d4);
    wr32(m, base + 20u, d5);

    /* 0x0A828E  move.w $40F052,d0   (word, sign-extended into D0) */
    v = (uint32_t)(int32_t)(int16_t)rd16(m, 0x0040F052u);
    r->d[0] = v;

    /* 0x0A8294  move.w #$120,d2 */
    r->d[2] = 0x00000120u;

    /* 0x0A8298  move.w $40F05A,d1   (word, sign-extended into D1) */
    v = (uint32_t)(int32_t)(int16_t)rd16(m, 0x0040F05Au);
    r->d[1] = v;

    /* 0x0A829E  lea.l $C6472,a0 */
    r->a[0] = 0x000C6472u;

    /* 0x0A82A4  move.w #$120,d3 */
    r->d[3] = 0x00000120u;

    /* 0x0A82A8  move.w #0,d5 */
    r->d[5] = 0u;

    /* 0x0A82AC  jsr $2EC78 */
    push_long(m, r, 0x000A82B2u);
    Gl_02EC78(m, r);

    /* 0x0A82B2  move.w d2,d7   (low word only; sets Z from that word) */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[2] & 0x0000FFFFu);

    /* 0x0A82B4  beq.w $A82F8  (taken only if d2's word is zero) */
    if ((r->d[2] & 0x0000FFFFu) == 0u)
        goto restore;

    /* 0x0A82B8  addq.w #1,d2   (low word only) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | ((r->d[2] + 1u) & 0x0000FFFFu);

    /* 0x0A82BA  move.w #$120,d3 */
    r->d[3] = 0x00000120u;

    /* 0x0A82BE  lea.l $C64B2,a0 */
    r->a[0] = 0x000C64B2u;

    /* 0x0A82C4  btst.b #0,$40F04D  ->  0x0A82D0 / 0x0A82D8 */
    if (rd8(m, 0x0040F04Du) & 1u) {
        r->d[5] = 1u;              /* 0x0A82D0 move.w #1,d5 */
    } else {
        r->d[5] = 0u;              /* 0x0A82D8 move.w #0,d5 */
    }

    /* 0x0A82DC  jsr $2EC78 */
    push_long(m, r, 0x000A82E2u);
    Gl_02EC78(m, r);

    /* 0x0A82E2  move.w d2,d7   (low word only; sets N from that word) */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[2] & 0x0000FFFFu);

    /* 0x0A82E4  bmi.w $A82F8  (taken when d2's word is negative) */
    if ((int16_t)(r->d[2] & 0x0000FFFFu) < 0)
        goto restore;

    /* 0x0A82E8  move.w #$120,d3 */
    r->d[3] = 0x00000120u;

    /* 0x0A82EC  lea.l $C64C6,a0 */
    r->a[0] = 0x000C64C6u;

    /* 0x0A82F2  jsr $2EC78 */
    push_long(m, r, 0x000A82F8u);
    Gl_02EC78(m, r);

restore:
    /* 0x0A82F8  movem.l (a7)+,d0-d5 */
    r->d[0] = rd32(m, base + 0u);
    r->d[1] = rd32(m, base + 4u);
    r->d[2] = rd32(m, base + 8u);
    r->d[3] = rd32(m, base + 12u);
    r->d[4] = rd32(m, base + 16u);
    r->d[5] = rd32(m, base + 20u);

    r->a[7] = sp + 4u;             /* 0x0A82FC rts pops the caller's PC */
    return 0;
}
