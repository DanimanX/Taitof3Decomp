/* ROM 0x0A93E8: object/anim init stub - zeroes D0/D1, writes the low word of D2/D3
 * (0x010F / 0x0128, high words untouched), tests the signed word at (A3) (skipping
 * the 0xC653E init when negative), then runs the 0x2EC78 helper on 0xC653E and on
 * 0xC6548 with the word at 2(A3). */
#include "gl_auto.h"

int Gl_0A93E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];

    r->d[0] = 0u;                                  /* 0x0A93E8 moveq #$0,d0 (whole reg) */
    r->d[1] = 0u;                                  /* 0x0A93EA moveq #$0,d1 (whole reg) */

    /* 0x0A93EC move.w #$10f,d2 : only the LOW word changes, high word survives
     * (capture: D2 0x000D03FF -> 0x000D010F) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)(int32_t)(int16_t)0x010F;
    /* 0x0A93F0 move.w #$128,d3 : same, low word only (0x0000012A -> 0x00000128) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(int32_t)(int16_t)0x0128;

    /* 0x0A93F4 move.w (a3),d5 ; 0x0A93F6 bmi.w $a9406 (move.w zero-extends D5) */
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a3);
    if ((int16_t)r->d[5] >= 0) {
        r->a[0] = 0x000C653Eu;                     /* 0x0A93FA lea.l $c653e.l,a0 */
        push_long(m, r, 0x000A9406u);              /* 0x0A9400 jsr $2ec78.l */
        Gl_02EC78(m, r);
    }

    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 2u); /* 0x0A9406 move.w $2(a3),d5 */
    r->a[0] = 0x000C6548u;                         /* 0x0A940A lea.l $c6548.l,a0 */
    push_long(m, r, 0x000A9416u);                  /* 0x0A9410 jsr $2ec78.l */
    Gl_02EC78(m, r);

    (void)rd8(m, 0x0040F04Du);                     /* 0x0A9416 btst.b #$0,$40f04d.l */
                                                   /* 0x0A941E beq.w $a9422 -> falls through to rts */
    r->a[7] = sp + 4u;                             /* 0x0A9422 rts */
    return 0;
}
