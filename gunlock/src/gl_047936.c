/* ROM 0x047936: release the 0x238 collider, clear +0x212, retract +0x22C..+0x234, and run 0x04778A..0x0478AC. */
#include "gl_auto.h"

int Gl_047936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->a[0] = a4 + 0x238u;                                              /* 0x047936 lea.l $238(a4), a0 */
    push_long(m, r, 0x00047940u);                                       /* 0x04793A jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x212u, 0xFFFFu);                                      /* 0x047940 move.w #$ffff, $212(a4) */
    r->d[0] = rd32(m, a4 + 0x18u) + 0x180u;                             /* 0x047946 movem.l $18(a4), d0-d2 ; 0x04794C addi.l #$180, d0 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x22Cu, r->d[0]);                                      /* 0x047952 movem.l d0-d2, $22c(a4) */
    wr32(m, a4 + 0x230u, r->d[1]);
    wr32(m, a4 + 0x234u, r->d[2]);
    wr32(m, a4 + 0x214u, 0x00047966u);                                  /* 0x047958 move.l #$47966, $214(a4) */
    wr16(m, a4 + 0x23Cu, 0x0030u);                                      /* 0x047960 move.w #$30, $23c(a4) */

    wr16(m, a4 + 0x23Cu, 0x002Fu);                                      /* 0x047966 subq.w #$1, $23c(a4) ; 0x04796A bpl.w $4778a */

    /* 0x04778A */
    for (unsigned i = 0; i < 3u; ++i) {                                 /* 0x04778A movem.l $22c(a4), d0-d2 ; asr.l #4 ; sub.l */
        uint32_t v = rd32(m, a4 + 0x22Cu + 4u * i);
        v -= (uint32_t)((int32_t)v >> 4);
        wr32(m, a4 + 0x22Cu + 4u * i, v);
    }
    for (unsigned i = 0; i < 3u; ++i) {                                 /* 0x0477A2 movem.l $22c(a4), d0-d2 ; add.l */
        r->d[i] = rd32(m, a4 + 0x22Cu + 4u * i);
        wr32(m, a4 + 0x220u + 4u * i, rd32(m, a4 + 0x220u + 4u * i) + r->d[i]);
    }

    r->a[0] = a4 + 0x238u;                                              /* 0x0477B4 */
    push_long(m, r, 0x000477BEu);                                       /* 0x0477B8 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x0477BE beq.b $477e0 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x0477C0 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x0477C6..0x0477C8 */
            w = (uint16_t)(rd16(m, a4 + 0x212u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x212u, w);                                    /* 0x0477CC */
            if ((int16_t)w < 0)                                         /* 0x0477D0 */
                return -1;                                              /* 0x0478AE (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x218u) < 0)                          /* 0x0477D4 */
            wr16(m, a4 + 0x218u, 1u);                                   /* 0x0477DA */
    }

    r->d[3] = 0x2Au;                                                    /* 0x0477E0 */
    w = rd16(m, a4 + 0x218u);                                           /* 0x0477E2 */
    if ((int16_t)w >= 0) {                                              /* 0x0477E6 */
        w = (uint16_t)(w - 1u);                                         /* 0x0477E8 */
        wr16(m, a4 + 0x218u, w);
        if ((int16_t)w >= 0)                                            /* 0x0477EC */
            r->d[3] = 2u;                                               /* 0x0477EE */
    }

    r->d[0] = rd32(m, a4 + 0x220u) + 0x00001600u;                       /* 0x0477F0..0x0477F6 */
    r->d[1] = rd32(m, a4 + 0x224u) + 0x00000600u;                       /* 0x0477FC */
    r->d[2] = rd32(m, a4 + 0x228u) + 0xFFFFE800u;                       /* 0x047802 */
    r->a[0] = 0x000C1414u;                                              /* 0x047808 */
    push_long(m, r, 0x00047814u);                                       /* 0x04780E jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x220u) + 0x00001400u;                       /* 0x047814..0x04781A */
    r->d[1] = rd32(m, a4 + 0x224u) + 0x00000400u;                       /* 0x047820 */
    r->d[2] = rd32(m, a4 + 0x228u) + 0xFFFFF000u;                       /* 0x047826 */
    push_long(m, r, 0x00047832u);                                       /* 0x04782C jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x220u) + 0x00001200u;                       /* 0x047832..0x047838 */
    r->d[1] = rd32(m, a4 + 0x224u) + 0x00000200u;                       /* 0x04783E */
    r->d[2] = rd32(m, a4 + 0x228u) + 0xFFFFF800u;                       /* 0x047844 */
    push_long(m, r, 0x00047850u);                                       /* 0x04784A jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x220u) - 0x00002800u;                       /* 0x047850..0x047856 */
    r->d[1] = rd32(m, a4 + 0x224u);
    r->d[2] = rd32(m, a4 + 0x228u);
    r->a[0] = 0x000C1406u;                                              /* 0x04785C */
    push_long(m, r, 0x00047868u);                                       /* 0x047862 jsr $29b14.l */
    if (Gl_029B14(m, r) < 0)
        return -1;

    wr8(m, a4 + 0x21Bu, (uint8_t)r->d[4]);                              /* 0x047868 */
    w = (uint16_t)((r->d[4] & 0xFFu) << 6);                             /* 0x04786C..0x047870 */
    r->d[4] = set_word(r->d[4], w);
    r->a[0] = 0x00035050u;                                              /* 0x047872 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)w + 0x0Au))); /* 0x047878 */
    wr16(m, a4 + 0x21Cu, (uint16_t)r->d[0]);                            /* 0x04787C */
    wr16(m, a4 + 0x21Eu, (uint16_t)r->d[1]);

    w = rd16(m, a4 + 0x212u);                                           /* 0x047882 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w < 0) {                                               /* 0x047886 */
        r->a[7] += 4u;                                                  /* 0x0478AC rts */
        return 0;
    }

    r->a[0] = a4 + 0x238u;                                              /* 0x047888 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Cu);         /* 0x04788C */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Eu);
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                        /* 0x047892 swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                                    /* 0x047894 */
    r->d[3] = set_word(r->d[3], 4u);                                    /* 0x047898 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x21Bu);            /* 0x04789C */
    r->d[5] = rd32(m, a4 + 0x220u);                                     /* 0x0478A0 */
    r->d[6] = rd32(m, a4 + 0x224u);
    r->d[7] = rd32(m, a4 + 0x228u);
    push_long(m, r, 0x000478ACu);                                       /* 0x0478A6 jsr $30446.l */
    if (Gl_030446(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                      /* 0x0478AC rts */
    return 0;
}
