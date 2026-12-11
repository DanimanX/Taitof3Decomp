/* ROM 0x090BC2: queue nine palette-load commands (0x4904..0x4D84, RGB555
 * source tables at 0x90DA4..0x90F18) through the palette queue routine. */
#include "gl_auto.h"

int Gl_090BC2(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00090DA4u;                     /* 0x090BC2 lea $90da4(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4904u;   /* 0x090BC8 move.w #$4904,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090BCC move.w #$e,d1 */
    push_long(m, r, 0x00090BD6u);              /* 0x090BD0 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090DC2u;                     /* 0x090BD6 lea $90dc2(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4984u;   /* 0x090BDC move.w #$4984,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090BE0 move.w #$e,d1 */
    push_long(m, r, 0x00090BEAu);              /* 0x090BE4 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090DE0u;                     /* 0x090BEA lea $90de0(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4A04u;   /* 0x090BF0 move.w #$4a04,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090BF4 move.w #$e,d1 */
    push_long(m, r, 0x00090BFEu);              /* 0x090BF8 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090DFEu;                     /* 0x090BFE lea $90dfe(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4A84u;   /* 0x090C04 move.w #$4a84,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090C08 move.w #$e,d1 */
    push_long(m, r, 0x00090C12u);              /* 0x090C0C jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090E1Cu;                     /* 0x090C12 lea $90e1c(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4B04u;   /* 0x090C18 move.w #$4b04,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090C1C move.w #$e,d1 */
    push_long(m, r, 0x00090C26u);              /* 0x090C20 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090E3Au;                     /* 0x090C26 lea $90e3a(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4B84u;   /* 0x090C2C move.w #$4b84,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090C30 move.w #$e,d1 */
    push_long(m, r, 0x00090C3Au);              /* 0x090C34 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090EB2u;                     /* 0x090C3A lea $90eb2(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4C44u;   /* 0x090C40 move.w #$4c44,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0005u;   /* 0x090C44 move.w #$5,d1 */
    push_long(m, r, 0x00090C4Eu);              /* 0x090C48 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090EFAu;                     /* 0x090C4E lea $90efa(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4C04u;   /* 0x090C54 move.w #$4c04,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;   /* 0x090C58 move.w #$e,d1 */
    push_long(m, r, 0x00090C62u);              /* 0x090C5C jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[0] = 0x00090F18u;                     /* 0x090C62 lea $90f18(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4D84u;   /* 0x090C68 move.w #$4d84,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0005u;   /* 0x090C6C move.w #$5,d1 */
    push_long(m, r, 0x00090C76u);              /* 0x090C70 jsr $2c50.l */
    Gl_002C50(m, r);

    r->a[7] += 4u;                             /* 0x090C76 rts */
    return 0;
}
