/* ROM 0x07C5E0: queue four turret/pod sprite projections via Gl_02AA14 and continue through the 0x07C710 boss-part update and lock-on submission. */
#include "gl_auto.h"

/* ROM 0x07C710: check hitboxes via Gl_03079C/Gl_0307F8, update positions/sprites via Gl_02A4D4, and submit lock-on entries via Gl_030446. */
static int sub_7C710(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d1w, d2w, d3w;
    int16_t w;

    r->a[0] = a4 + 0x7Cu;                               /* 0x07C710 lea.l $7c(a4), a0 */
    push_long(m, r, 0x0007C71Au);                       /* 0x07C714 jsr $3079c.l */
    if (Gl_03079C(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                    /* 0x07C71A beq.b $7c770 */
        /* 0x07C71C..0x07C76E (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = a4 + 0x3Cu;                               /* 0x07C770 -> 0x0307F4 lea.l $3c(a4), a0 */
    push_long(m, r, 0x0007C776u);                       /* 0x07C770 jsr $307f4.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                    /* 0x07C776 beq.b $7c792 */
        /* 0x07C778..0x07C790 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x07C792..0x07C796 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                       /* 0x07C79A move.l d0, $c(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x07C79E movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu) + 0x00002000u;        /* 0x07C7A4 addi.l #$2000, d1 */
    r->d[2] = rd32(m, a4 + 0x10u);
    wr32(m, a4 + 0x80u, r->d[0]);                       /* 0x07C7AA movem.l d0-d2, $80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);
    wr32(m, a4 + 0x88u, r->d[2]);

    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {            /* 0x07C7B0..0x07C7B4 */
        wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) - 1u)); /* 0x07C7B6 subq.w #$1, $3a(a4) */
    }

    if ((int16_t)rd16(m, a4 + 0x78u) >= 0) {            /* 0x07C7BA..0x07C7BE */
        int flash = 0;
        d3w = rd16(m, a4 + 0x46u);                      /* 0x07C7C0 move.w $46(a4), d3 */
        w = (int16_t)rd16(m, a4 + 0x7Au);               /* 0x07C7C4 tst.w $7a(a4) */
        if (w >= 0) {
            w = (int16_t)(w - 1);                       /* 0x07C7CA subq.w #$1, $7a(a4) */
            wr16(m, a4 + 0x7Au, (uint16_t)w);
            if (w >= 0)                                 /* 0x07C7CE bpl.b $7c7d6 */
                flash = 1;
        }
        if (!flash && (int16_t)rd16(m, a4 + 0x3Au) >= 0) { /* 0x07C7D0..0x07C7D4 */
            flash = 1;
        }
        if (flash) {
            d3w = (uint16_t)((d3w & 0x00C0u) + 2u);     /* 0x07C7D6..0x07C7DA */
        }
        r->d[3] = set_word(r->d[3], d3w);

        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07C7DE movem.w $48(a4), d0-d1 */
        d1w = (uint16_t)(rd16(m, a4 + 0x4Au) + 0x0010u); /* 0x07C7E4 addi.w #$10, d1 */
        r->d[1] = set_word((uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au), d1w);
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x6Cu)); /* 0x07C7E8 move.w $6c(a4), d5 */
        r->a[0] = 0x000C3BD4u;                          /* 0x07C7EC lea.l $c3bd4.l, a0 */
        push_long(m, r, 0x0007C7F8u);                   /* 0x07C7F2 jsr $2a4d4.l */
        if (Gl_02A4D4(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x74u, (uint16_t)r->d[0]);         /* 0x07C7F8 movem.w d0-d1, $74(a4) */
        wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);
    }

    d3w = rd16(m, a4 + 0x46u);                          /* 0x07C7FE move.w $46(a4), d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {            /* 0x07C802..0x07C806 */
        d3w = (uint16_t)((d3w & 0x00C0u) + 2u);         /* 0x07C808..0x07C80C */
    }
    r->d[3] = set_word(r->d[3], d3w);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07C810 movem.w $48(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x64u));   /* 0x07C816 move.w $64(a4), d5 */
    r->a[0] = 0x000C3BBEu;                              /* 0x07C81A lea.l $c3bbe.l, a0 */
    push_long(m, r, 0x0007C826u);                       /* 0x07C820 jsr $2a4d4.l */
    if (Gl_02A4D4(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x07C826 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF40u) { /* 0x07C82C..0x07C832 */
        r->a[0] = a4 + 0x7Cu;                           /* 0x07C834 lea.l $7c(a4), a0 */
        push_long(m, r, 0x0007C83Eu);                   /* 0x07C838 jsr $30884.l */
        if (Gl_030884(m, r) < 0)
            return -1;
        r->a[0] = a4 + 0x3Cu;                           /* 0x07C83E -> 0x030880 lea.l $3c(a4), a0 */
        push_long(m, r, 0x0007C844u);                   /* 0x07C83E jsr $30880.l */
        if (Gl_030884(m, r) < 0)
            return -1;
        wr16(m, a4, 0u);                                /* 0x07C844 clr.w (a4) */
        r->a[7] += 4u;                                  /* 0x07C846 rts */
        return 0;
    }

    d2w = rd16(m, a4 + 0x78u);                          /* 0x07C848 move.w $78(a4), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((int16_t)d2w >= 0) {                            /* 0x07C84C bmi.b $7c86e */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x74u); /* 0x07C84E movem.w $74(a4), d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x76u);
        r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);    /* 0x07C854 swap d2 */
        r->d[2] = set_word(r->d[2], 0x0001u);           /* 0x07C856 move.w #$1, d2 */
        r->d[3] = 0x00000001u;                          /* 0x07C85A moveq #$1, d3 */
        r->d[4] = 0u;                                   /* 0x07C85C moveq #$0, d4 */
        r->d[5] = rd32(m, a4 + 0x80u);                  /* 0x07C85E movem.l $80(a4), d5-d7 */
        r->d[6] = rd32(m, a4 + 0x84u);
        r->d[7] = rd32(m, a4 + 0x88u);
        r->a[0] = a4 + 0x7Cu;                           /* 0x07C864 lea.l $7c(a4), a0 */
        push_long(m, r, 0x0007C86Eu);                   /* 0x07C868 jsr $30446.l */
        if (Gl_030446(m, r) < 0)
            return -1;
    }

    d2w = rd16(m, a4 + 0x36u);                          /* 0x07C86E move.w $36(a4), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((int16_t)d2w < 0) {                             /* 0x07C872 bmi.b $7c894 */
        /* 0x07C894 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x07C874 movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);        /* 0x07C87A swap d2 */
    r->d[2] = set_word(r->d[2], 0x0003u);               /* 0x07C87C move.w #$3, d2 */
    r->d[3] = 0x00000006u;                              /* 0x07C880 moveq #$6, d3 */
    r->d[4] = 0u;                                       /* 0x07C882 moveq #$0, d4 */
    r->d[5] = rd32(m, a4 + 0x08u);                      /* 0x07C884 movem.l $8(a4), d5-d7 */
    r->d[6] = rd32(m, a4 + 0x0Cu);
    r->d[7] = rd32(m, a4 + 0x10u);
    r->a[0] = a4 + 0x3Cu;                               /* 0x07C88A lea.l $3c(a4), a0 */
    return Gl_030446(m, r);                             /* 0x07C88E jmp $30446.l */
}

static int queue_pod(const f3mem_t *m, f3regs_t *r, uint32_t tbl_addr, uint32_t ret_pc)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl_addr);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl_addr + 2u);
    d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x8Cu));
    d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x8Eu));
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = set_word(r->d[3], 0x0014u);
    r->d[4] = 0x00000078u;
    r->d[5] = 0x00000003u;
    r->a[0] = 0x000C1A58u;
    push_long(m, r, ret_pc);
    return Gl_02AA14(m, r);
}

int Gl_07C5E0(const f3mem_t *m, f3regs_t *r)
{
    if (queue_pod(m, r, 0x0007C698u, 0x0007C602u) < 0)  /* 0x07C5E0..0x07C5FC */
        return -1;
    if (queue_pod(m, r, 0x0007C694u, 0x0007C624u) < 0)  /* 0x07C602..0x07C61E */
        return -1;
    if (queue_pod(m, r, 0x0007C690u, 0x0007C646u) < 0)  /* 0x07C624..0x07C640 */
        return -1;
    if (queue_pod(m, r, 0x0007C68Cu, 0x0007C668u) < 0)  /* 0x07C646..0x07C662 */
        return -1;
    return sub_7C710(m, r);                             /* 0x07C668 bra.w $7c710 */
}
