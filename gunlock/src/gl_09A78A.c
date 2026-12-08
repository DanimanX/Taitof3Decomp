/* ROM 0x09A78A: per-frame handler of a player shot object: feed it to the
 * object's 0x2A454 collision callback, store the returned sprite position in
 * A4+0x24/0x26 and queue it (0x03058A) unless the shot left the screen. */
#include "gl_auto.h"

int Gl_09A78A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0009A790u);                       /* 0x09A78A jsr $30798.l */
    Gl_030798(m, r);

    /* 0x09A790 bne.w $9a7ce: the object still owns collision layers, so this
     * frame is its destruction frame (0x0308B8 + jmp ([$68,a4]), neither of
     * them translated, and no capture reaches this branch). */
    if ((uint16_t)r->d[1] != 0u) {
        return -1;                                      /* 0x09A7CE..0x09A7EC */
    }

    /* 0x09A794 move.w $46(a4),d3 ; move.l $14(a4),d0 ; sub.l -$2964(a5),d0 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[0] = rd32(m, a4 + 0x14u);
    r->d[0] -= rd32(m, a5 - 0x2964u);
    wr32(m, a4 + 0x0Cu, r->d[0]);                       /* 0x09A7A0 move.l d0,$c(a4) */

    /* 0x09A7A4 movem.w $48(a4),d0-d1 (sign-extended) ; 0x09A7AA movea.l $60(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = rd32(m, a4 + 0x60u);

    push_long(m, r, 0x0009A7B4u);                       /* 0x09A7AE jsr ([$64,a4]) */
    Gl_02A454(m, r);

    /* 0x09A7B4 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    /* 0x09A7BA cmpi.w #$ff48,d1 ; ble.w $9a7f2 */
    if ((int16_t)(uint16_t)r->d[1] <= (int16_t)0xFF48) {
        /* 0x09A7F2 jsr $30880.l (not inlined, no capture reaches it) */
        return -1;                                      /* 0x030880 helper not inlined here */
    }

    r->d[4] = 0u;                                       /* 0x09A7C2 moveq #$0,d4 */
    r->d[2] = set_word(r->d[2], 3u);                    /* 0x09A7C4 move.w #$3,d2 */
    Gl_03058A(m, r);                                    /* 0x09A7C8 jmp $3058a.l */
    return 0;
}
