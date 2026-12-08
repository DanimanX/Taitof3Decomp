/* ROM 0x098B20: clear the "active" flag byte at +0x4B of four 0x50-byte slots
 * starting at A4+0xC0 (A4+0x10B, 0x15B, 0x1AB, 0x1FB); A3 is saved/restored. */
#include "gl_auto.h"

int Gl_098B20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t sp = r->a[7];
    uint32_t i;

    r->a[7] = sp - 4u;                              /* 0x098B20 move.l a3,-(a7) */
    wr32(m, r->a[7], a3);

    for (i = 0; i < 4u; i++) {                      /* 0x098B26 .. 0x098B3E */
        a3 = a4 + 0x00C0u + (i * 0x0050u);          /* 0x098B22/2A/32/3A lea.l $50(a3),a3 */
        wr8(m, a3 + 0x004Bu, 0u);                   /* 0x098B26/2E/36/3E clr.b $4b(a3) */
    }

    a3 = rd32(m, r->a[7]);                          /* 0x098B42 movea.l (a7)+,a3 */
    r->a[3] = a3;
    r->a[7] = sp + 4u;                              /* 0x098B44 rts */
    return 0;
}
