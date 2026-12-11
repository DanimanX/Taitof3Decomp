/* ROM 0x012A78: initialize lock-on target state (A5-0x3D20/3D1C via 0x01327A), clear 5 lock-on slots at A5-0x4724 (stride 0x200), and jump via 0x012AC4[A5-0x5CEE]. */
#include "gl_auto.h"

int Gl_012A78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint16_t d7, d0w;
    uint32_t target;

    wr32(m, a5 - 0x3D20u, 0u);                     /* 0x012A78 move.l #$0, -$3d20(a5) */
    wr32(m, a5 - 0x3D1Cu, 0x7000u);                /* 0x012A80 move.l #$7000, -$3d1c(a5) */

    push_long(m, r, 0x00012A8Cu);                  /* 0x012A88 jsr $1327a(pc) */
    if (Gl_01327A(m, r) < 0)
        return -1;

    d7 = 0u;                                       /* 0x012A8C moveq #$0, d7 */
    a4 = a5 - 0x4724u;                             /* 0x012A8E lea.l -$4724(a5), a4 */
    do {
        wr32(m, a4, 0u);                           /* 0x012A92 clr.l (a4) */
        wr8(m, a4 + 0x30u, 0u);                    /* 0x012A94 sf.b $30(a4) */
        wr16(m, a4 + 4u, d7);                      /* 0x012A98 move.w d7, $4(a4) */
        wr32(m, a4 + 0x38u, 0u);                   /* 0x012A9C clr.l $38(a4) */
        wr32(m, a4 + 0x3Cu, 0u);                   /* 0x012AA0 clr.l $3c(a4) */
        wr8(m, a4 + 0x36u, 0u);                    /* 0x012AA4 clr.b $36(a4) */
        wr8(m, a4 + 0x37u, 0x80u);                 /* 0x012AA8 move.b #$80, $37(a4) */
        a4 += 0x200u;                              /* 0x012AAE lea.l $200(a4), a4 */
        d7 = (uint16_t)(d7 + 1u);                  /* 0x012AB2 addq.w #$1, d7 */
    } while (d7 < 5u);                             /* 0x012AB4..0x012AB8 cmpi.w #$5, d7 ; bcs */

    d0w = rd16(m, a5 - 0x5CEEu);                   /* 0x012ABA move.w -$5cee(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = (uint32_t)d7;
    r->a[4] = a4;

    target = rd32(m, 0x00012AC4u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x012ABE jmp ([$12ac4, pc, d0.w * 4]) */
    r->pc = target & 0xFFFFFFu;
    return 0;
}
