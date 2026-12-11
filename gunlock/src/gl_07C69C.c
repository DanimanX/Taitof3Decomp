/* ROM 0x07C69C: Enemy/turret dual-part update (animation script, lock-on & body hits, sprite draw). */
#include "gl_auto.h"

/* ROM 0x03A3B8: Allocate an object slot from alternating scan directions. */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);
    wr8(m, a5 + 0x6209u, nb);

    if ((nb & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        d7 = 0x002Fu;
        do {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
        } while (--d7 != 0xFFFFu);
    } else {
        a1 = 0x00414208u;
        d7 = 0x002Fu;
        do {
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x180u;
        } while (--d7 != 0xFFFFu);
    }

    if (found) {
        wr16(m, a1, d3);
        wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    } else {
        a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    r->a[1] = a1;
}

int Gl_07C69C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;
    uint32_t d0, d1, d2;

    wr32(m, a4 + 0x04u, 0x0007C6B0u);              /* 0x07C69C move.l #$7c6b0, $4(a4) */
    wr32(m, a4 + 0x70u, 0x0007C6F6u);              /* 0x07C6A4 move.l #$7c6f6, $70(a4) */
    wr16(m, a4 + 0x6Eu, 0u);                       /* 0x07C6AC clr.w $6e(a4) */

    if ((int16_t)rd16(m, a4 + 0x78u) < 0) {        /* 0x07C6B0 tst.w $78(a4); bmi.b $7c708 */
        /* 0x07C708 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x04u, 0x0007C710u);
    } else {
        w = (uint16_t)(rd16(m, a4 + 0x6Eu) - 1u);  /* 0x07C6B6 subq.w #$1, $6e(a4) */
        wr16(m, a4 + 0x6Eu, w);
        if ((int16_t)w < 0) {                      /* 0x07C6BA bpl.b $7c710 */
            uint32_t a0 = rd32(m, a4 + 0x70u);     /* 0x07C6BC movea.l $70(a4), a0 */
            w = rd16(m, a0);                       /* 0x07C6C0 move.w (a0)+, $6e(a4) */
            a0 += 2u;
            wr16(m, a4 + 0x6Eu, w);
            if ((int16_t)w < 0) {                  /* 0x07C6C4 bmi.b $7c708 */
                r->a[0] = a0;
                wr32(m, a4 + 0x04u, 0x0007C710u);
            } else {
                wr16(m, a4 + 0x6Cu, rd16(m, a0));  /* 0x07C6C6 move.w (a0)+, $6c(a4) */
                a0 += 2u;
                r->a[0] = a0;
                wr32(m, a4 + 0x70u, a0);           /* 0x07C6CA move.l a0, $70(a4) */
            }
        }
    }

    r->a[0] = a4 + 0x7Cu;                          /* 0x07C710 lea.l $7c(a4), a0 */
    push_long(m, r, 0x0007C71Au);                  /* 0x07C714 jsr $3079c.l */
    if (Gl_03079C(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {                 /* 0x07C71A beq.b $7c770 */
        /* 0x07C71C (no capture reaches it yet, not counted) */
        w = (uint16_t)(rd16(m, a4 + 0x78u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x78u, w);
        if ((int16_t)w < 0) {
            r->d[0] = 0x200u;
            push_long(m, r, 0x0007C72Eu);
            if (Gl_0308BC(m, r) < 0) return -1;
            wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));
            r->d[3] = 0xBu;
            r->d[4] = rd32(m, a4 + 0x46u);
            r->d[4] = set_word(r->d[4], (uint16_t)((rd16(m, a5 - 0x7F0Au) & 3u) + 0xFF00u));
            push_long(m, r, 0x0007C74Au);
            sub_03A3B8(m, r);
            if (r->a[1] != 0u) {
                r->a[0] = a4 + 0x80u;
                wr32(m, r->a[1] + 0x60u, r->a[0]);
                wr32(m, r->a[1] + 0x64u, 0x0007C8FAu);
            }
        } else {
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0 && (int16_t)rd16(m, a4 + 0x7Au) < 0) {
                wr16(m, a4 + 0x7Au, 1u);
            }
        }
    }

    r->a[0] = a4 + 0x3Cu;                          /* 0x07C770 jsr $307f4.l */
    push_long(m, r, 0x0007C776u);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {                 /* 0x07C776 beq.b $7c792 */
        /* 0x07C778 (no capture reaches it yet, not counted) */
        w = (uint16_t)r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], w);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {
            r->d[0] = 0x500u;
            push_long(m, r, 0x0007C8A2u);
            if (Gl_001F24(m, r) < 0) return -1;
            r->a[0] = a4 + 0x3Cu;
            push_long(m, r, 0x0007C8A8u);
            if (Gl_030884(m, r) < 0) return -1;
            r->a[0] = a4 + 0x7Cu;
            push_long(m, r, 0x0007C8B2u);
            if (Gl_030884(m, r) < 0) return -1;
            wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u));
            wr32(m, a4 + 0x04u, 0x0007C792u);
            wr16(m, a4 + 0x64u, 4u);
            wr16(m, a4 + 0x78u, 0xFFFFu);
            r->d[3] = 0xBu;
            r->d[4] = rd32(m, a4 + 0x46u);
            r->d[4] = set_word(r->d[4], (uint16_t)((rd16(m, a5 - 0x7F0Au) & 1u) + 0xFF00u));
            push_long(m, r, 0x0007C8E2u);
            sub_03A3B8(m, r);
            if (r->a[1] != 0u) {
                r->a[0] = a4 + 8u;
                wr32(m, r->a[1] + 0x60u, r->a[0]);
                wr32(m, r->a[1] + 0x64u, 0x0007C93Eu);
            }
            goto label_07C792;
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
            wr16(m, a4 + 0x3Au, 1u);
        }
    }

label_07C792:
    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x07C792..07C79A */
    wr32(m, a4 + 0x0Cu, d0);
    d0 = rd32(m, a4 + 0x08u);                      /* 0x07C79E movem.l $8(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x0Cu) + 0x2000u;            /* 0x07C7A4 addi.l #$2000, d1 */
    d2 = rd32(m, a4 + 0x10u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    wr32(m, a4 + 0x80u, d0);                       /* 0x07C7AA movem.l d0-d2, $80(a4) */
    wr32(m, a4 + 0x84u, d1);
    wr32(m, a4 + 0x88u, d2);

    w = rd16(m, a4 + 0x3Au);                       /* 0x07C7B0 tst.w $3a(a4) */
    if ((int16_t)w >= 0) {                         /* 0x07C7B4 bmi.b $7c7ba */
        wr16(m, a4 + 0x3Au, (uint16_t)(w - 1u));   /* 0x07C7B6 subq.w #$1, $3a(a4) */
    }

    if ((int16_t)rd16(m, a4 + 0x78u) >= 0) {       /* 0x07C7BA tst.w $78(a4); bmi.b $7c7fe */
        uint16_t d3w = rd16(m, a4 + 0x46u);        /* 0x07C7C0 move.w $46(a4), d3 */
        int flash = 0;
        w = rd16(m, a4 + 0x7Au);                   /* 0x07C7C4 tst.w $7a(a4) */
        if ((int16_t)w >= 0) {                     /* 0x07C7C8 bmi.b $7c7d0 */
            w = (uint16_t)(w - 1u);                /* 0x07C7CA subq.w #$1, $7a(a4) */
            wr16(m, a4 + 0x7Au, w);
            if ((int16_t)w >= 0) {                 /* 0x07C7CE bpl.b $7c7d6 */
                flash = 1;
            }
        }
        if (!flash && (int16_t)rd16(m, a4 + 0x3Au) >= 0) { /* 0x07C7D0 tst.w $3a(a4); bmi.b $7c7de */
            flash = 1;
        }
        if (flash) {
            d3w = (uint16_t)((d3w & 0xC0u) + 2u);  /* 0x07C7D6..07C7DA */
        }
        r->d[3] = set_word(r->d[3], d3w);
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07C7DE movem.w $48(a4), d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)(rd16(m, a4 + 0x4Au) + 0x10u); /* 0x07C7E4 addi.w #$10, d1 */
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x6Cu));          /* 0x07C7E8 move.w $6c(a4), d5 */
        r->a[0] = 0x000C3BD4u;                     /* 0x07C7EC lea.l $c3bd4.l, a0 */
        push_long(m, r, 0x0007C7F8u);              /* 0x07C7F2 jsr $2a4d4.l */
        if (Gl_02A4D4(m, r) < 0) return -1;
        wr16(m, a4 + 0x74u, (uint16_t)r->d[0]);    /* 0x07C7F8 movem.w d0-d1, $74(a4) */
        wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);
    }

    {
        uint16_t d3w = rd16(m, a4 + 0x46u);        /* 0x07C7FE move.w $46(a4), d3 */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {   /* 0x07C802 tst.w $3a(a4); bmi.b $7c810 */
            d3w = (uint16_t)((d3w & 0xC0u) + 2u);  /* 0x07C808..07C80C */
        }
        r->d[3] = set_word(r->d[3], d3w);
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07C810 movem.w $48(a4), d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x64u));          /* 0x07C816 move.w $64(a4), d5 */
        r->a[0] = 0x000C3BBEu;                     /* 0x07C81A lea.l $c3bbe.l, a0 */
        push_long(m, r, 0x0007C826u);              /* 0x07C820 jsr $2a4d4.l */
        if (Gl_02A4D4(m, r) < 0) return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);    /* 0x07C826 movem.w d0-d1, $24(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    }

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF40u) { /* 0x07C82C cmpi.w #$ff40, $26(a4); bge.b $7c848 */
        /* 0x07C834 (no capture reaches it yet, not counted) */
        r->a[0] = a4 + 0x7Cu;
        push_long(m, r, 0x0007C83Eu);
        if (Gl_030884(m, r) < 0) return -1;
        r->a[0] = a4 + 0x3Cu;
        push_long(m, r, 0x0007C844u);
        if (Gl_030884(m, r) < 0) return -1;
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    w = rd16(m, a4 + 0x78u);                       /* 0x07C848 move.w $78(a4), d2 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w >= 0) {                         /* 0x07C84C bmi.b $7c86e */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x74u); /* 0x07C84E movem.w $74(a4), d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x76u);
        r->d[2] = ((uint32_t)w << 16) | 1u;        /* 0x07C854 swap d2; move.w #$1, d2 */
        r->d[3] = 1u;                              /* 0x07C85A moveq #$1, d3 */
        r->d[4] = 0u;                              /* 0x07C85C moveq #$0, d4 */
        r->d[5] = rd32(m, a4 + 0x80u);             /* 0x07C85E movem.l $80(a4), d5-d7 */
        r->d[6] = rd32(m, a4 + 0x84u);
        r->d[7] = rd32(m, a4 + 0x88u);
        r->a[0] = a4 + 0x7Cu;                      /* 0x07C864 lea.l $7c(a4), a0 */
        push_long(m, r, 0x0007C86Eu);              /* 0x07C868 jsr $30446.l */
        if (Gl_030446(m, r) < 0) return -1;
    }

    w = rd16(m, a4 + 0x36u);                       /* 0x07C86E move.w $36(a4), d2 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w >= 0) {                         /* 0x07C872 bmi.b $7c894 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x07C874 movem.w $24(a4), d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
        r->d[2] = ((uint32_t)w << 16) | 3u;        /* 0x07C87A swap d2; move.w #$3, d2 */
        r->d[3] = 6u;                              /* 0x07C880 moveq #$6, d3 */
        r->d[4] = 0u;                              /* 0x07C882 moveq #$0, d4 */
        r->d[5] = rd32(m, a4 + 0x08u);             /* 0x07C884 movem.l $8(a4), d5-d7 */
        r->d[6] = rd32(m, a4 + 0x0Cu);
        r->d[7] = rd32(m, a4 + 0x10u);
        r->a[0] = a4 + 0x3Cu;                      /* 0x07C88A lea.l $3c(a4), a0 */
        return Gl_030446(m, r);                    /* 0x07C88E jmp $30446.l */
    }

    r->a[7] += 4u;                                 /* 0x07C894 rts */
    return 0;
}
