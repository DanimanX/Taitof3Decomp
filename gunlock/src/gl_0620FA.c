/* ROM 0x0620FA: draw the object at A4 as one 0x0C30A6 part: pick the depth
 * frame through 0x2DA84 (D2 == 0) or 0x29B76 (D2 = A4+0x10 - 0x100), then
 * queue the sprite with 0x2BC2C. */
#include "gl_auto.h"

int Gl_0620FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xA0u); /* 0x0620FA move.w $a0(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x0620FE */
    r->d[1] = rd32(m, a4 + 0x0Cu);                      /* 0x062102 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x158u); /* 0x062106 */
    r->a[0] = 0x000C30A6u;                              /* 0x06210A lea $c30a6.l,a0 */
    r->d[2] = rd32(m, a4 + 0x10u);                      /* 0x062110 */
    if (r->d[2] != 0u) {                                /* 0x062114 bne */
        r->d[2] -= 0x100u;                              /* 0x06211E subi.l #$100,d2 */
        push_long(m, r, 0x06212Au);                     /* 0x062124 jsr 0x29B76 */
        if (Gl_029B76(m, r) < 0) {
            return -1;
        }
    } else {
        push_long(m, r, 0x06211Cu);                     /* 0x062116 jsr 0x2DA84 */
        if (Gl_02DA84(m, r) < 0) {
            return -1;
        }
    }
    /* 0x06212A */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->a[0] = 0x000C30A6u;                              /* 0x062136 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x06213C */
    r->a[0] = 0x000C30A6u;                              /* 0x062140 */
    push_long(m, r, 0x06214Cu);                         /* 0x062146 jsr 0x2BC2C */
    if (Gl_02BC2C(m, r) < 0) {
        return -1;
    }
    r->a[7] = sp + 4u;                                  /* 0x06214C rts */
    return 0;
}
