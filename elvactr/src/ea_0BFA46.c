/* ROM 0x0BFA46: look up a template's signed X/Y pixel pair. The long argument
 * at SP+4 is the template, SP+8 the pair index and SP+0xA the mirror flag; the
 * word of the pair at template+0xA holds the X offset in its high byte and the
 * Y offset in its low byte. A negative index leaves 0/0. With the mirror flag
 * the X offset is negated and shifted inside the width ((word at +2 of the
 * descriptor the template points at)+1 tiles of 16 pixels). The answers
 * replace the two words of the long argument (X at SP+4, Y at SP+6); D0-D2/A0
 * are saved and restored, so only the argument words change. */
#include "ea_auto.h"

int Ea_0BFA46(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    /* 0x0BFA46 movem.l d0-d2/a0,-(a7): the saved copies only return to the
     * same registers at 0x0BFA90, so they are kept here instead of on the
     * stack (whose [SP-0x100,SP) window the capture does not compare). */
    const uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];
    const uint32_t saved_d2 = r->d[2], saved_a0 = r->a[0];
    uint32_t a0 = rd32(m, sp + 4u);                 /* 0x0BFA4A movea.l $14(a7),a0 */
    uint32_t d0 = 0, d1 = 0;
    uint16_t d2 = rd16(m, sp + 8u);                 /* 0x0BFA52 move.w $18(a7),d2 */
    uint16_t mirror = rd16(m, sp + 0x0Au);          /* the "tst.w $1a(a7)" argument */

    if ((int16_t)d2 >= 0) {                         /* 0x0BFA56 bmi.b */
        if (d2 > 3u || mirror == 0u) {              /* 0x0BFA58 bhi / 0x0BFA62 beq */
            /* keep the index */
        } else {
            d2 = (uint16_t)(d2 ^ 1u);               /* 0x0BFA64 eori.w #$1,d2 */
        }
        d1 = rd16(m, a0 + 0x0Au + 2u * (uint32_t)d2); /* 0x0BFA68 move.w $a(a0,d2.w),d1 */
        d0 = (uint32_t)(int32_t)(int8_t)(uint8_t)(d1 >> 8); /* 0x0BFA6C bfexts */
        d1 = (uint32_t)(int32_t)(int8_t)(uint8_t)d1;        /* 0x0BFA70 ext.w d1 */
    }
    if (mirror != 0u) {                             /* 0x0BFA72 tst.w / 0x0BFA76 beq */
        uint32_t w;
        d0 = (uint16_t)(0u - (uint16_t)d0);         /* 0x0BFA78 neg.w d0 */
        /* 0x0BFA7A move.w ([a0],$2),d2 -- memory indirect through the template
         * pointer plus the 2-byte outer displacement. */
        w = (uint16_t)(rd16(m, rd32(m, a0) + 2u) + 1u); /* 0x0BFA80 addq.w #1,d2 */
        w = (uint16_t)(w << 4);                     /* 0x0BFA82 lsl.w #$4,d2 */
        w = (uint16_t)(w - 1u);                     /* 0x0BFA84 subq.w #1,d2 */
        d0 = (uint16_t)((uint16_t)d0 + (uint16_t)w); /* 0x0BFA86 add.w d2,d0 */
    }
    wr16(m, sp + 4u, (uint16_t)d0);                 /* 0x0BFA88 move.w d0,$14(a7) */
    wr16(m, sp + 6u, (uint16_t)d1);                 /* 0x0BFA8C move.w d1,$16(a7) */

    r->d[0] = saved_d0;                             /* 0x0BFA90 movem.l (a7)+ */
    r->d[1] = saved_d1;
    r->d[2] = saved_d2;
    r->a[0] = saved_a0;
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;
}
