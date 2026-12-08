/* ROM 0x05F6FE: pick the next part index from A4+0xD6 (0..15) and draw one
 * more piece of the object: either through the ROM frame table at 0x05F774 /
 * 0x05F814 and 0x2DB44, or (D2/A4+0x10 set) through 0x29BD8 at a -0x100
 * offset, plus the 0x03A606 hit test on the low 3 bits of A4+0xE0. */
#include "gl_auto.h"

int Gl_05F6FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->d[2] = 0u;                                       /* 0x05F6FE moveq #0,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05F700 move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x08u) - 0x1A00u;            /* 0x05F704..0x05F70C */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1800u;            /* 0x05F708..0x05F712 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0Bu); /* 0x05F718 move.b $b(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x0Fu); /* 0x05F71C move.b $f(a4),d1 */
    r->a[0] = 0x000C2DF4u;                              /* 0x05F720 lea $c2df4.l,a0 */

    if (rd8(m, a4 + 0x136u) == 0u) {                    /* 0x05F726 tst.b $136(a4) */
        if (rd8(m, a4 + 0x84u) != 0u) {                 /* 0x05F72C tst.b $84(a4) */
            /* 0x05F898 (no capture reaches it yet, not counted) */
            if (rd8(m, a4 + 0x85u) != 0u) {
                return -1;                              /* 0x05F8F8 block, not translated */
            }
            if (((uint16_t)rd16(m, a4 + 0xD2u) - 0x3Fu) & 0x8000u) { /* 0x05F89E cmpi.w #$3f */
                r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0xD2u); /* 0x05F8B6 */
                wr16(m, a4 + 0xD2u, (uint16_t)(rd16(m, a4 + 0xD2u) + 1u)); /* 0x05F8BA */
                if (((uint16_t)r->d[5] - 0x30u) & 0x8000u) { /* 0x05F8BE cmpi.w #$30 ; bpl */
                    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x05F794u + ((uint16_t)r->d[5] & 0xFFFFu) * 2u);
                } else {
                    r->d[5] = (r->d[5] & 0xFFFF0000u)
                              | rd16(m, 0x05F7F4u + ((uint16_t)r->d[5] & 0xFu) * 2u); /* 0x05F8CC..0x05F8D0 */
                }
                if (r->d[5] & 0x8000u) {                /* 0x05F8D6 tst.w d5 ; bpl */
                    r->a[0] = 0x000C2F24u;              /* 0x05F8DA */
                    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0u; /* 0x05F8E0 moveq #0,d5 */
                    push_long(m, r, 0x05F8E8u);         /* 0x05F8E2 jsr 0x2D9C4 */
                    if (Gl_02D9C4(m, r) < 0) {
                        return -1;
                    }
                    r->a[7] = sp + 4u;                  /* 0x05F8E8 rts */
                    return 0;
                }
                r->a[0] = 0x000C2DF4u;                  /* 0x05F8EA */
                push_long(m, r, 0x05F8F6u);             /* 0x05F8F0 jsr 0x2DB44 */
                if (Gl_02DB44(m, r) < 0) {
                    return -1;
                }
                r->a[7] = sp + 4u;                      /* 0x05F8F6 rts */
                return 0;
            }
            /* 0x05F8A6 move.w #$38,-(a7) ; jsr 0x0B562A -- not translated */
            return -1;
        }
    }
    /* 0x05F734 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (rd16(m, a4 + 0xD6u) & 0xFu); /* 0x05F734..0x05F738 */
    wr16(m, a4 + 0xD6u, (uint16_t)(rd16(m, a4 + 0xD6u) + 1u)); /* 0x05F73C addq.w #1,$d6(a4) */
    if (rd8(m, a4 + 0x26Cu) != 0u) {                    /* 0x05F740 tst.b $26c(a4) */
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                  | rd16(m, 0x05F814u + ((uint16_t)r->d[5] & 0xFu) * 2u); /* 0x05F746 */
        if (r->d[5] & 0x8000u) {                        /* 0x05F74C bmi */
            r->a[7] = sp + 4u;                          /* 0x05F772 rts */
            return 0;
        }
        push_long(m, r, 0x05F754u);                     /* 0x05F74E jsr 0x2DB44 */
        if (Gl_02DB44(m, r) < 0) {
            return -1;
        }
        r->a[7] = sp + 4u;                              /* 0x05F754 rts */
        return 0;
    }
    /* 0x05F756 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
              | rd16(m, 0x05F774u + ((uint16_t)r->d[5] & 0xFu) * 2u);
    r->d[2] = rd32(m, a4 + 0x10u);                      /* 0x05F75C move.l $10(a4),d2 */
    if (r->d[2] != 0u) {                                /* 0x05F760 bne.w $5f834 */
        r->d[2] -= 0x100u;                              /* 0x05F834 subi.l #$100,d2 */
        push_long(m, r, 0x05F840u);                     /* 0x05F83A jsr 0x29BD8 */
        if (Gl_029BD8(m, r) < 0) {
            return -1;
        }
        if (rd8(m, a4 + 0x136u) == 0u) {                /* 0x05F840 tst.b $136(a4) */
            r->a[7] = sp + 4u;                          /* 0x05F846 rts */
            return 0;
        }
    } else {
        push_long(m, r, 0x05F76Au);                     /* 0x05F764 jsr 0x2DB44 */
        if (Gl_02DB44(m, r) < 0) {
            return -1;
        }
        if (rd8(m, a4 + 0x136u) == 0u) {                /* 0x05F76A tst.b $136(a4) */
            r->a[7] = sp + 4u;                          /* 0x05F772 rts */
            return 0;
        }
    }
    /* 0x05F848 */
    if ((rd16(m, a4 + 0xE0u) & 7u) != 0u) {             /* 0x05F848..0x05F850 */
        r->a[7] = sp + 4u;                              /* 0x05F896 rts */
        return 0;
    }
    r->d[0] = rd32(m, a4 + 0x08u) - 0x1A00u;            /* 0x05F852..0x05F85A */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1800u;            /* 0x05F856..0x05F860 */
    r->d[2] = rd32(m, a4 + 0x10u) - 0x100u;             /* 0x05F866..0x05F86A */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05F870 move.w $46(a4),d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);        /* 0x05F874 swap d4 */
    r->d[4] &= 0xFFFF0000u;                             /* 0x05F876 clr.w d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x42u;          /* 0x05F878 move.w #$42,d3 */
    /* 0x05F87C jsr 0x03A606 -- not translated (no capture reaches it yet) */
    return -1;
}
