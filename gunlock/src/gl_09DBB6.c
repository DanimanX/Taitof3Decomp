/* ROM 0x09DBB6: Queue two palette fades from ROM color tables. */
#include "gl_auto.h"

int Gl_09DBB6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x09DBB6 moveq #$8, d2 */
    r->d[2] = 0x8u;
    /* 0x09DBB8 moveq #$e, d1 */
    r->d[1] = 0xEu;
    /* 0x09DBBA move.w #$4104, d0 */
    r->d[0] = set_word(r->d[0], 0x4104u);
    /* 0x09DBBE lea.l $9d9d4(pc), a0 */
    r->a[0] = 0x09D9D4u;
    /* 0x09DBC2 jsr $2cca.w */
    push_long(m, r, 0x09DBC6u);
    if (Gl_002CCA(m, r) < 0) {
        return -1;
    }
    /* 0x09DBC6 move.w #$4184, d0 */
    r->d[0] = set_word(r->d[0], 0x4184u);
    /* 0x09DBCA lea.l $9d9f2(pc), a0 */
    r->a[0] = 0x09D9F2u;
    /* 0x09DBCE jmp $2cca.w */
    return Gl_002CCA(m, r);
}
