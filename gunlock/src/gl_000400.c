/* ROM 0x000400: Reset video and I/O, clear graphics RAM and prepare the boot continuation. */
#include "gl_auto.h"

int Gl_000400(const f3mem_t *m, f3regs_t *r)
{
    r->sr |= 0x700u;                           /* 0x000400 */
    wr16(m, 0x4C0000u, 0);                     /* 0x000404 */
    for (unsigned i = 0x4A0004u; i <= 0x4A0014u; i += 16)
        wr8(m, i, rd8(m, i) & 0xF0u);          /* 0x00040A, 0x000412 */
    wr16(m, 0x4A0000u, 0);                     /* 0x00041A */
    wr16(m, 0xC80100u, 0);                     /* 0x000420 */
    wr16(m, 0x4A0006u, 0x8800u);               /* 0x000426, 0x00042C */
    wr16(m, 0x4A0016u, 0xFF00u);               /* 0x000432 */
    wr16(m, 0x4A0002u, 0x88u);                 /* 0x000438 */
    for (unsigned i = 0; i < 32; i += 2)       /* 0x00043E..0x00044A */
        wr16(m, 0x660000u + i, 0);
    wr16(m, 0x66001Eu, 0x80u);                 /* 0x00044E */
    for (unsigned i = 0; i < 0x40000; i += 4) /* 0x000456..0x000464 */
        wr32(m, 0x600000u + i, 0);
    wr16(m, 0x4A0000u, 0);                     /* 0x000468..0x000474 watchdog and delay to D0=0 */
    for (unsigned i = 0; i < 0x2000; i += 4)  /* 0x000476..0x00048A */
        wr32(m, 0x61C000u + i, 0x01000100u);
    wr16(m, 0x4A0000u, 0);                     /* 0x00048C..0x000498 */
    wr16(m, 0x621000u, 0xF0u);                 /* 0x00049A, 0x0004A0 */
    for (unsigned i = 0; i <= 0x1000; i += 2) /* 0x0004A4..0x0004AC */
        wr16(m, 0x621002u + i, 0);
    for (unsigned pass = 0; pass < 2; ++pass) {
        /* 0x0004B0..0x0004C0, 0x0004D2..0x0004E0 */
        r->a[0] = 0x620000u;
        for (unsigned i = 0; i < 0x800; ++i) {
            wr16(m, r->a[0], pass ? 0 : 0x040Fu);
            r->a[0] += 2u;
        }
        r->d[1] = 0xFFFFu;
        wr16(m, 0x4A0000u, 0);                 /* 0x0004C4..0x0004D0, 0x0004E4..0x0004F0 */
        r->d[0] = 0;
    }
    r->a[5] = 0x408000u;                       /* 0x0004F2 */
    wr8(m, r->a[5] - 0x5D51u, 0);              /* 0x0004F8 */
    r->a[4] = 0x000504u;                       /* 0x0004FC */
    r->pc = 0x0008D8u;                         /* 0x000500 */
    return 0;
}
