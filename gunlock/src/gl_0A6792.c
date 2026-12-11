/* ROM 0x0A6792: queue five palette-copy commands through Gl_002C50 */
#include "gl_auto.h"

int Gl_0A6792(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0404u;   /* 0x0A6792 move.w #$404, d0 */
    r->d[1] = 0x0000000Eu;                         /* 0x0A6796 moveq #$e, d1 */
    r->a[0] = 0x000A6C68u;                         /* 0x0A6798 lea.l $a6c68.l, a0 */
    push_long(m, r, 0x000A67A4u);                  /* 0x0A679E jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4804u;   /* 0x0A67A4 move.w #$4804, d0 */
    r->d[1] = 0x0000001Eu;                         /* 0x0A67A8 moveq #$1e, d1 */
    r->a[0] = 0x000A69BEu;                         /* 0x0A67AA lea.l $a69be.l, a0 */
    push_long(m, r, 0x000A67B6u);                  /* 0x0A67B0 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4884u;   /* 0x0A67B6 move.w #$4884, d0 */
    r->d[1] = 0x0000001Eu;                         /* 0x0A67BA moveq #$1e, d1 */
    r->a[0] = 0x000A6C2Au;                         /* 0x0A67BC lea.l $a6c2a.l, a0 */
    push_long(m, r, 0x000A67C8u);                  /* 0x0A67C2 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2004u;   /* 0x0A67C8 move.w #$2004, d0 */
    r->d[1] = 0x0000001Eu;                         /* 0x0A67CC moveq #$1e, d1 */
    r->a[0] = 0x000A6C2Au;                         /* 0x0A67CE lea.l $a6c2a.l, a0 */
    push_long(m, r, 0x000A67DAu);                  /* 0x0A67D4 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2084u;   /* 0x0A67DA move.w #$2084, d0 */
    r->d[1] = 0x0000001Eu;                         /* 0x0A67DE moveq #$1e, d1 */
    r->a[0] = 0x000A6BECu;                         /* 0x0A67E0 lea.l $a6bec.l, a0 */
    push_long(m, r, 0x000A67ECu);                  /* 0x0A67E6 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;

    r->a[7] = sp + 4u;                             /* 0x0A67EC rts */
    return 0;
}
