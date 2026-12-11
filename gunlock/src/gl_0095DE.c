/* ROM 0x0095DE: debug viewer initialization (clear sprite/tile/palette RAM, init stack vars, yield). */
#include "gl_auto.h"

/* ROM 0x00274A: clear palettes and scroll/clip RAM (0x61C000..0x61DFFF). */
static int sGl_00274A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;
    uint32_t a0;

    push_long(m, r, 0x0000274Eu);                       /* 0x00274A jsr $26aa(pc) */
    if (Gl_0026AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x00002752u);                       /* 0x00274E jsr $26c8(pc) */
    if (Gl_0026C8(m, r) < 0)
        return -1;
    push_long(m, r, 0x00002756u);                       /* 0x002752 jsr $26e6(pc) */
    if (Gl_0026E6(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000275Au);                       /* 0x002756 jsr $2710(pc) */
    if (Gl_002710(m, r) < 0)
        return -1;

    a0 = 0x0061C000u;                                   /* 0x00273A lea.l $61c000.l,a0 */
    r->d[1] = 0x00002000u;                              /* 0x002740 move.l #$2000,d1 */
    r->d[0] = set_word(r->d[0], 0u);                    /* 0x002914 clr.w d0 */
    r->d[1] >>= 1;                                      /* 0x002916 lsr.l #$1,d1 */
    d1w = (uint16_t)((uint16_t)r->d[1] - 1u);           /* 0x002918 subq.w #$1,d1 */
    do {
        wr16(m, a0, 0u);                                /* 0x00291A move.w d0,(a0)+ */
        a0 += 2u;
        d1w = (uint16_t)(d1w - 1u);                     /* 0x00291C dbra d1,$291a */
    } while (d1w != 0xFFFFu);
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                      /* 0x002920 rts */
    return 0;
}

/* ROM 0x009A16: reset scroll/palette fade state and tail-call Gl_009A6C. */
static int sGl_009A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x5CD0u, 0u);                           /* 0x009A16 sf.b */
    wr8(m, a5 - 0x5CCFu, 0u);                           /* 0x009A1A sf.b */
    wr8(m, a5 - 0x5CCEu, 0u);                           /* 0x009A1E sf.b */
    wr8(m, a5 - 0x5CCDu, 0u);                           /* 0x009A22 sf.b */
    wr16(m, a5 - 0x5CCCu, 0x0F00u);                     /* 0x009A26..0x009A2A */
    wr16(m, a5 - 0x5CCAu, 0x0F00u);                     /* 0x009A2E */
    wr16(m, a5 - 0x5CC8u, 0x0F00u);                     /* 0x009A32 */
    wr16(m, a5 - 0x5C9Cu, 0u);                          /* 0x009A36..0x009A38 */
    wr16(m, a5 - 0x5C9Au, 0u);                          /* 0x009A3C */
    wr16(m, a5 - 0x5C98u, 0x003Fu);                     /* 0x009A40..0x009A44 */
    wr16(m, a5 - 0x5C96u, 0x003Fu);                     /* 0x009A48 */
    wr16(m, a5 - 0x5C94u, 0x003Fu);                     /* 0x009A4C */
    wr16(m, a5 - 0x5C92u, 0x003Fu);                     /* 0x009A50 */
    r->d[0] = 0x00000080u;                              /* 0x009A54 move.w #$80,d0 (after moveq #0) */
    wr16(m, a5 - 0x7F34u, 0x0080u);                     /* 0x009A58 */
    wr16(m, a5 - 0x7F32u, 0x0080u);                     /* 0x009A5C */
    wr16(m, a5 - 0x7F30u, 0x0080u);                     /* 0x009A60 */
    wr16(m, a5 - 0x7F2Eu, 0x0080u);                     /* 0x009A64 */
    return Gl_009A6C(m, r);                             /* 0x009A68 bra.w $9a6c */
}

/* ROM 0x00275C: clear VRAM/scroll/palette state and reset display buffers. */
static int sGl_00275C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00002760u);                       /* 0x00275C jsr $274a(pc) */
    if (sGl_00274A(m, r) < 0)
        return -1;
    push_long(m, r, 0x00002766u);                       /* 0x002760 jsr $9a16.l */
    if (sGl_009A16(m, r) < 0)
        return -1;
    return Gl_0028D0(m, r);                             /* 0x002766 bra.w $28d0 */
}

/* ROM 0x00269C: fill 16 * (d0.w + 1) bytes at A0 with D1. */
static int sGl_00269C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];

    do {
        wr32(m, a0, d1); a0 += 4u;                      /* 0x00269C */
        wr32(m, a0, d1); a0 += 4u;                      /* 0x00269E */
        wr32(m, a0, d1); a0 += 4u;                      /* 0x0026A0 */
        wr32(m, a0, d1); a0 += 4u;                      /* 0x0026A2 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0026A4 dbra d0,$269c */
    } while (d0w != 0xFFFFu);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[7] += 4u;                                      /* 0x0026A8 rts */
    return 0;
}

/* ROM 0x002678: zero sprite RAM banks 0x600000 and 0x608000, then call Gl_00083E. */
static int sGl_002678(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 0u;                                       /* 0x002678 moveq #$0,d1 */
    r->a[0] = 0x00600000u;                              /* 0x00267A */
    r->d[0] = set_word(r->d[0], 0x03FFu);               /* 0x002680 */
    push_long(m, r, 0x00002688u);                       /* 0x002684 */
    sGl_00269C(m, r);

    r->a[0] = 0x00608000u;                              /* 0x002688 */
    r->d[0] = set_word(r->d[0], 0x03FFu);               /* 0x00268E */
    push_long(m, r, 0x00002696u);                       /* 0x002692 */
    sGl_00269C(m, r);

    return Gl_00083E(m, r);                             /* 0x002696 jmp $83e.l */
}

int Gl_0095DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    push_long(m, r, r->a[6]);                           /* 0x0095DE link.w a6,#$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x20u;

    push_long(m, r, 0x000095E6u);                       /* 0x0095E2 jsr $275c.w */
    if (sGl_00275C(m, r) < 0)
        return -1;

    push_long(m, r, 0x000095EAu);                       /* 0x0095E6 jsr $2678.w */
    if (sGl_002678(m, r) < 0)
        return -1;

    wr16(m, a6 - 0x20u, 0x0000u);                       /* 0x0095EA */
    wr16(m, a6 - 0x1Eu, 0x0001u);                       /* 0x0095F0 */
    wr16(m, a6 - 0x1Cu, 0x000Eu);                       /* 0x0095F6 */
    wr16(m, a6 - 0x0Eu, 0x0001u);                       /* 0x0095FC */
    r->d[0] = 0xFF00FF00u;                              /* 0x009602 */
    wr32(m, a6 - 0x1Au, 0xFF00FF00u);                   /* 0x009608 */
    wr32(m, a6 - 0x16u, 0xFF00FF00u);                   /* 0x00960C */
    wr32(m, a6 - 0x12u, 0xFF00FF00u);                   /* 0x009610 */

    push_word(m, r, 1u);                                /* 0x009614 move.w #$1,-(a7) */
    push_long(m, r, 0x0000961Eu);                       /* 0x009618 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x0000961Eu)                           /* yielded to scheduler */
        return 0;

    /* 0x00961E..0x009940 (no capture reaches past yield, not counted) */
    return -1;
}
