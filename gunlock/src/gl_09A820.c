/* ROM 0x09A820: per-frame handler of a shot-like object, same shape as
 * 0x09A78A: run the 0x2A454 callback, store its position in A4+0x24/0x26 and
 * queue the sprite (0x03058A, d2 = 4) unless A4+0x26 is above the cutoff. */
#include "gl_auto.h"

int Gl_09A820(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0009A826u);                       /* 0x09A820 jsr $30798.l */
    Gl_030798(m, r);

    /* 0x09A826 bne.b $9a7ce: destruction frame, 0x0308B8 + jmp ([$68,a4])
     * are not translated and no capture reaches this branch. */
    if ((uint16_t)r->d[1] != 0u) {
        return -1;                                      /* 0x09A7CE..0x09A7EC */
    }

    /* 0x09A828 move.w $46(a4),d3 ; move.l $14(a4),d0 ; sub.l -$2964(a5),d0 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[0] = rd32(m, a4 + 0x14u);
    r->d[0] -= rd32(m, a5 - 0x2964u);
    wr32(m, a4 + 0x0Cu, r->d[0]);                       /* 0x09A834 move.l d0,$c(a4) */

    /* 0x09A838 movem.w $48(a4),d0-d1 (sign-extended) ; 0x09A83E movea.l $60(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = rd32(m, a4 + 0x60u);

    push_long(m, r, 0x0009A848u);                       /* 0x09A842 jsr ([$64,a4]) */
    Gl_02A454(m, r);

    /* 0x09A848 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    /* 0x09A84E cmpi.w #$ff28,$26(a4) ; ble.b $9a7f2 */
    if ((int16_t)rd16(m, a4 + 0x26u) <= (int16_t)0xFF28) {
        return -1;                                      /* 0x09A7F2 jsr $30880 ; clr.w (a4) ; rts */
    }

    r->d[4] = 0u;                                       /* 0x09A856 moveq #$0,d4 */
    r->d[2] = set_word(r->d[2], 4u);                    /* 0x09A858 move.w #$4,d2 */
    Gl_03058A(m, r);                                    /* 0x09A85C jmp $3058a.l */
    return 0;
}
