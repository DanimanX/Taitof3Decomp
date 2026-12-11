/* ROM 0x09DBF2: queue two sprite/object tiles: A0=&0xB4214 with D0=0x4104,
 * then A0=&0xB4254 with D0=0x4184, each through 0x002C50; the second call is
 * a tail `jmp 0x2C50` so it consumes our return address. */
#include "gl_auto.h"

int Gl_09DBF2(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 0x0000000Eu;                        /* 0x09DBF2 moveq #$e,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4104u;  /* 0x09DBF4 move.w #$4104,d0 */
    r->a[0] = 0x000B4214u;                        /* 0x09DBF8 lea $b4214.l,a0 */
    push_long(m, r, 0x09DC02u);                   /* 0x09DBFE jsr $2c50.w */
    Gl_002C50(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4184u;  /* 0x09DC02 move.w #$4184,d0 */
    r->a[0] = 0x000B4254u;                        /* 0x09DC06 lea $b4254.l,a0 */
    Gl_002C50(m, r);                              /* 0x09DC0C jmp $2c50.w */
    return 0;                                     /* its rts pops our caller PC */
}
