/* ROM 0x050E4A: when (A6).b != 0, format debug camera/scroll/zoom/XPOS/YPOS values as tilemap text into 0x61C3A0..0x61CB20. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated string at (SP) backward into -(A0) with high byte D6[15:8], then advance return PC. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];
    uint32_t next_pc;

    for (;;) {
        uint8_t ch = rd8(m, a1);                                   /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    next_pc = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C2 exg d6,a1 ; addq.l #1,d6 ; bclr #0,d6 */
    wr32(m, r->a[7], next_pc);                                     /* 0x0022C4 move.l d6,(a7) */
    r->a[0] = a0;
    r->a[1] = next_pc;                                             /* 0x0022C6 exg d6,a1 */
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

static int s_print_hex16(const f3mem_t *m, f3regs_t *r, uint16_t val, uint32_t ret_pc)
{
    r->d[0] = set_word(r->d[0], val);
    push_long(m, r, ret_pc);
    return Kk_002370(m, r);
}

static int s_print_label_pair(const f3mem_t *m, f3regs_t *r, uint32_t a0_dst,
                              uint32_t str_ret_pc, uint32_t addr1, uint32_t ret1,
                              uint32_t addr2, uint32_t ret2, int sep_d5, uint16_t d5w)
{
    r->a[0] = a0_dst;
    push_long(m, r, str_ret_pc);
    sKk_0022B2(m, r);
    if (s_print_hex16(m, r, rd16(m, addr1), ret1) < 0) {
        return -1;
    }
    if (sep_d5) {
        r->a[0] -= 2u;
        wr16(m, r->a[0], d5w);
    }
    return s_print_hex16(m, r, rd16(m, addr2), ret2);
}

/* DATA 0x050E7A-0x050E7F: inline string "XPOS=\0" printed by 0x050E76 jsr $22b2 (returns after it) */
int Kk_050E4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint16_t d5w;
    uint32_t i;

    static const struct {
        uint32_t a0_dst;
        uint32_t str_ret_pc;
        int32_t a5_off1;
        int32_t a5_off2;
        uint32_t ret1;
        uint32_t ret2;
    } k_rows[5] = {
        { 0x0061C820u, 0x00050EBAu,  0x615E,  0x6160, 0x00050EC8u, 0x00050ED0u }, /* 0x050EB0 "ScrH=" */
        { 0x0061C7A0u, 0x00050EDAu,  0x6162,  0x6164, 0x00050EE8u, 0x00050EF0u }, /* 0x050ED0 "ScrV=" */
        { 0x0061C71Eu, 0x00050EFAu, -0x7EC4, -0x7EC2, 0x00050F08u, 0x00050F10u }, /* 0x050EF0 "S2H="  */
        { 0x0061C69Eu, 0x00050F1Au, -0x7ED4, -0x7ED2, 0x00050F28u, 0x00050F30u }, /* 0x050F10 "S1H="  */
        { 0x0061C61Eu, 0x00050F3Au, -0x7EB4, -0x7EB2, 0x00050F48u, 0x00050F50u }, /* 0x050F30 "S3H="  */
    };
    static const struct {
        uint32_t a0_dst;
        uint32_t str_ret_pc;
        uint32_t a5_off1;
        uint32_t a5_off2;
        uint32_t ret1;
        uint32_t ret2;
    } k_zoom_rows[3] = {
        { 0x0061C4A0u, 0x00050F74u, 0x4656u, 0x465Au, 0x00050F80u, 0x00050F8Au }, /* 0x050F6A "S2-" */
        { 0x0061C420u, 0x00050F94u, 0x4672u, 0x4676u, 0x00050FA0u, 0x00050FAAu }, /* 0x050F8A "S1-" */
        { 0x0061C3A0u, 0x00050FB4u, 0x468Eu, 0x4692u, 0x00050FC0u, 0x00050FCAu }, /* 0x050FAA "S3-" */
    };

    if (rd8(m, r->a[6]) == 0u) {                                   /* 0x050E4A..0x050E4C tst.b (a6) ; beq.w $50fce */
        r->a[7] = sp + 4u;                                         /* 0x050FCE rts */
        return 0;
    }

    r->a[7] = sp - 8u;                                             /* 0x050E50 movem.l d5-d6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);

    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x050E54 move.w #$8500,d6 */
    r->a[0] = 0x0061CB20u;                                         /* 0x050E58 lea.l $61cb20.l,a0 */
    r->d[0] = (d2 >> 16) | (d2 << 16);                             /* 0x050E5E..0x050E60 move.l d2,d0 ; swap d0 */
    push_long(m, r, 0x00050E68u);                                  /* 0x050E62 jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00050E6Cu);                                  /* 0x050E68 jsr $2370.w */
    if (Kk_002370(m, r) < 0) {
        return -1;
    }

    r->d[6] = set_word(r->d[6], 0x9300u);                          /* 0x050E6C move.w #$9300,d6 */
    r->a[0] = 0x0061CA20u;                                         /* 0x050E70 lea.l $61ca20.l,a0 */
    push_long(m, r, 0x00050E7Au);                                  /* 0x050E76 jsr $22b2.w ("XPOS=") */
    sKk_0022B2(m, r);

    d2 = (d2 >> 16) | (d2 << 16);                                  /* 0x050E80 swap d2 */
    if (s_print_hex16(m, r, (uint16_t)d2, 0x00050E88u) < 0) {      /* 0x050E82..0x050E84 */
        return -1;
    }
    d2 = (d2 >> 16) | (d2 << 16);                                  /* 0x050E88 swap d2 */
    r->d[2] = d2;
    if (s_print_hex16(m, r, (uint16_t)d2, 0x00050E90u) < 0) {      /* 0x050E8A..0x050E8C */
        return -1;
    }

    r->a[0] = 0x0061C9A0u;                                         /* 0x050E90 lea.l $61c9a0.l,a0 */
    push_long(m, r, 0x00050E9Au);                                  /* 0x050E96 jsr $22b2.w ("YPOS=") */
    sKk_0022B2(m, r);

    d3 = (d3 >> 16) | (d3 << 16);                                  /* 0x050EA0 swap d3 */
    if (s_print_hex16(m, r, (uint16_t)d3, 0x00050EA8u) < 0) {      /* 0x050EA2..0x050EA4 */
        return -1;
    }
    d3 = (d3 >> 16) | (d3 << 16);                                  /* 0x050EA8 swap d3 */
    r->d[3] = d3;
    if (s_print_hex16(m, r, (uint16_t)d3, 0x00050EB0u) < 0) {      /* 0x050EAA..0x050EAC */
        return -1;
    }

    for (i = 0u; i < 5u; i++) {                                    /* 0x050EB0..0x050F50 */
        if (s_print_label_pair(m, r, k_rows[i].a0_dst, k_rows[i].str_ret_pc,
                               (uint32_t)((int32_t)a5 + k_rows[i].a5_off1), k_rows[i].ret1,
                               (uint32_t)((int32_t)a5 + k_rows[i].a5_off2), k_rows[i].ret2,
                               0, 0u) < 0) {
            return -1; /* passes on the failure of a callee */
        }
    }

    r->a[0] = 0x0061C51Au;                                         /* 0x050F50 lea.l $61c51a.l,a0 */
    d5w = (uint16_t)(((uint16_t)r->d[6] & 0xFF00u) | 0x003Au);     /* 0x050F56..0x050F58 move.w d6,d5 ; move.b #$3a,d5 */
    r->d[5] = set_word(r->d[5], d5w);
    push_long(m, r, 0x00050F60u);                                  /* 0x050F5C jsr $22b2.w ("ZOOM:OFFS") */
    sKk_0022B2(m, r);

    for (i = 0u; i < 3u; i++) {                                    /* 0x050F6A..0x050FCA */
        if (s_print_label_pair(m, r, k_zoom_rows[i].a0_dst, k_zoom_rows[i].str_ret_pc,
                               a5 + k_zoom_rows[i].a5_off1, k_zoom_rows[i].ret1,
                               a5 + k_zoom_rows[i].a5_off2, k_zoom_rows[i].ret2,
                               1, d5w) < 0) {
            return -1; /* passes on the failure of a callee */
        }
    }

    r->d[5] = rd32(m, r->a[7] + 0u);                               /* 0x050FCA movem.l (a7)+,d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x050FCE rts */
    return 0;
}
