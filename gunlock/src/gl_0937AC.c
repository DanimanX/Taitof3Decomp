/* ROM 0x0937AC: Emit sprite entries along the segment path. */
#include "gl_auto.h"

int Gl_0937AC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0937AC cmpa.l ([$6204, a5], $500), a0 */
    if ((int32_t)r->a[0] <= (int32_t)rd32(m, rd32(m, r->a[5] + 0x6204u) + 0x500u)) /* 0x0937B4 ble.w $9388e */
        goto done;
    wr16(m, r->a[4] + 0x80u, rd16(m, r->a[4] + 0x24u)); /* 0x0937B8 move.w $24(a4), $80(a4) */
    wr16(m, r->a[4] + 0x84u, rd16(m, r->a[4] + 0x26u)); /* 0x0937BE move.w $26(a4), $84(a4) */
    r->a[1] = 0xCF91Eu; /* 0x0937C4 lea.l $cf91e.l, a1 */
    r->a[2] = 0x93890u; /* 0x0937CA lea.l $93890(pc), a2 */
    r->a[3] = r->a[4] + 0xA0u; /* 0x0937CE lea.l $a0(a4), a3 */
    r->d[7] = set_word(r->d[7], 0x13u); /* 0x0937D2 move.w #$13, d7 */

next_segment:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[3])); /* 0x0937D6 move.w (a3), d6 */
    if ((int16_t)r->d[6] < 0) /* 0x0937D8 bmi.w $9388e */
        goto done;
    r->d[5] = set_word(r->d[5], r->d[6]); /* 0x0937DC move.w d6, d5 */
    r->d[5] = set_word(r->d[5], r->d[5] << 0x4u); /* 0x0937DE lsl.w #$4, d5 */
    r->a[0] = r->a[0] - 0x8u; /* 0x0937E0 lea.l -$8(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + (int16_t)r->d[5])); /* 0x0937E4 move.w (a2, d5.w), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x7400u); /* 0x0937E8 addi.w #$7400, d0 */
    wr16(m, r->a[0], r->d[0]); /* 0x0937EC move.w d0, (a0) */
    r->a[0] = r->a[0] - 0x8u; /* 0x0937EE lea.l -$8(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x2u + (int16_t)r->d[5])); /* 0x0937F2 move.w $2(a2, d5.w), d0 */
    wr16(m, r->a[0], rd16(m, r->a[1] + (int16_t)r->d[0])); /* 0x0937F6 move.w (a1, d0.w), (a0) */
    r->a[0] = r->a[0] - 0x8u; /* 0x0937FA lea.l -$8(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + (int16_t)r->d[5])); /* 0x0937FE move.w (a2, d5.w), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0xCC00u); /* 0x093802 addi.w #$cc00, d0 */
    wr16(m, r->a[0], r->d[0]); /* 0x093806 move.w d0, (a0) */
    r->a[0] = r->a[0] - 0x8u; /* 0x093808 lea.l -$8(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u + (int16_t)r->d[5])); /* 0x09380C move.w $4(a2, d5.w), d0 */
    wr16(m, r->a[0], rd16(m, r->a[1] + (int16_t)r->d[0])); /* 0x093810 move.w (a1, d0.w), (a0) */
    r->a[0] = r->a[0] - 0x8u; /* 0x093814 lea.l -$8(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + (int16_t)r->d[5])); /* 0x093818 move.w (a2, d5.w), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x7C00u); /* 0x09381C addi.w #$7c00, d0 */
    wr16(m, r->a[0], r->d[0]); /* 0x093820 move.w d0, (a0) */
    r->a[0] = r->a[0] - 0x8u; /* 0x093822 lea.l -$8(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x6u + (int16_t)r->d[5])); /* 0x093826 move.w $6(a2, d5.w), d0 */
    wr16(m, r->a[0], rd16(m, r->a[1] + (int16_t)r->d[0])); /* 0x09382A move.w (a1, d0.w), (a0) */
    r->a[0] = r->a[0] - 0x8u; /* 0x09382E lea.l -$8(a0), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x46u)); /* 0x093832 move.w $46(a4), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, r->a[2] + (int16_t)r->d[5])); /* 0x093836 add.w (a2, d5.w), d0 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x800u); /* 0x09383A addi.w #$800, d0 */
    wr16(m, r->a[0], r->d[0]); /* 0x09383E move.w d0, (a0) */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x80u)); /* 0x093840 move.w $80(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x84u)); /* 0x093844 move.w $84(a4), d3 */
    r->d[2] = set_word(r->d[2], r->d[2] + rd16(m, r->a[2] + 0xAu + (int16_t)r->d[5])); /* 0x093848 add.w $a(a2, d5.w), d2 */
    r->d[3] = set_word(r->d[3], r->d[3] + rd16(m, r->a[2] + 0xCu + (int16_t)r->d[5])); /* 0x09384C add.w $c(a2, d5.w), d3 */
    r->d[0] = set_word(r->d[0], r->d[2]); /* 0x093850 move.w d2, d0 */
    r->d[1] = set_word(r->d[1], r->d[3]); /* 0x093852 move.w d3, d1 */
    r->d[2] = set_word(r->d[2], r->d[2] + rd16(m, 0x93990u + 4u * (int16_t)r->d[6])); /* 0x093854 add.w $13a(a16, d6.w * 4), d2 */
    r->d[3] = set_word(r->d[3], r->d[3] + rd16(m, 0x93992u + 4u * (int16_t)r->d[6])); /* 0x09385A add.w $136(a16, d6.w * 4), d3 */
    wr16(m, r->a[4] + 0x80u, r->d[2]); /* 0x093860 move.w d2, $80(a4) */
    wr16(m, r->a[4] + 0x84u, r->d[3]); /* 0x093864 move.w d3, $84(a4) */
    r->d[0] = set_word(r->d[0], r->d[0] - 0x10u); /* 0x093868 subi.w #$10, d0 */
    r->d[1] = set_word(r->d[1], r->d[1] - 0x10u); /* 0x09386C subi.w #$10, d1 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFFu); /* 0x093870 andi.w #$fff, d0 */
    r->d[1] = set_word(r->d[1], r->d[1] & 0xFFFu); /* 0x093874 andi.w #$fff, d1 */
    r->a[0] -= 2u; /* 0x093878 move.w d0, -(a0) */
    wr16(m, r->a[0], r->d[0]);
    r->a[0] -= 2u; /* 0x09387A move.w d1, -(a0) */
    wr16(m, r->a[0], r->d[1]);
    r->a[0] -= 2u; /* 0x09387C clr.w -(a0) */
    wr16(m, r->a[0], 0);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x8u + (int16_t)r->d[5])); /* 0x09387E move.w $8(a2, d5.w), d0 */
    r->a[0] -= 2u; /* 0x093882 move.w (a1, d0.w), -(a0) */
    wr16(m, r->a[0], rd16(m, r->a[1] + (int16_t)r->d[0]));
    r->a[3] = r->a[3] + 0x2u; /* 0x093886 lea.l $2(a3), a3 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x09388A dbra d7, $937d6 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        goto next_segment;

done:
    r->a[7] += 4u; /* 0x09388E rts */
    return 0;
}
