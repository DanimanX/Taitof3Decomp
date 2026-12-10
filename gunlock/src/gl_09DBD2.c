/* ROM 0x09DBD2: Copy two fixed tile runs to the display. */
#include "gl_auto.h"

int Gl_09DBD2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09DBD2 moveq #$8, d2 */
    r->d[2] = 0x8u;
    /* 0x09DBD4 moveq #$e, d1 */
    r->d[1] = 0xEu;
    /* 0x09DBD6 move.w #$4104, d0 */
    r->d[0] = set_word(r->d[0], 0x4104u);
    /* 0x09DBDA lea.l $b4214.l, a0 */
    r->a[0] = 0xB4214u;
    /* 0x09DBE0 jsr $2cca.w */
    push_long(m, r, 0x9DBE4u);
    if (Gl_002CCA(m, r) < 0) {
        return -1;
    }
    /* 0x09DBE4 move.w #$4184, d0 */
    r->d[0] = set_word(r->d[0], 0x4184u);
    /* 0x09DBE8 lea.l $b4254.l, a0 */
    r->a[0] = 0xB4254u;
    /* 0x09DBEE jmp $2cca.w */
    return Gl_002CCA(m, r);
}
