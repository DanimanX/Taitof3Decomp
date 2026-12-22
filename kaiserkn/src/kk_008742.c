/* ROM 0x008742: test menu: two screens for the monitor: cross-hatch, then colour bars (table at 0x0088F0) with a sprite grid; a button goes on. */
#include "kk_auto.h"
int Kk_0025F2(const f3mem_t *m, f3regs_t *r);
int Kk_00891A(const f3mem_t *m, f3regs_t *r);
int Kk_009226(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x0088BE: a row of 16 sprites at y = D2 from tile D3 */
static int sub_0088BE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0xFu;                                                  /* 0x0088BE moveq #$f, d0 */
    r->d[1] = 0x30u;                                                 /* 0x0088C0 moveq #$30, d1 */
L_0088C2:
    wr16(m, r->a[0], 0xFFFFu);                                       /* 0x0088C2 move.w #$ffff, (a0) */
    wr16(m, r->a[0] + 2u, 0u);                                       /* 0x0088C6 clr.w $2(a0) */
    wr16(m, r->a[0] + 4u, (uint16_t)r->d[1]);                        /* 0x0088CA move.w d1, $4(a0) */
    wr16(m, r->a[0] + 6u, (uint16_t)r->d[2]);                        /* 0x0088CE move.w d2, $6(a0) */
    wr16(m, r->a[0] + 8u, (uint16_t)r->d[3]);                        /* 0x0088D2 move.w d3, $8(a0) */
    wr16(m, r->a[0] + 0xAu, 1u);                                     /* 0x0088D6 move.w #$1, $a(a0) */
    r->a[0] = r->a[0] + 0x10u;                                       /* 0x0088DC lea.l $10(a0), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x10u));        /* 0x0088E0 addi.w #$10, d1 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 2u));           /* 0x0088E4 addq.w #$2, d3 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0088E6 dbra d0, $88c2 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0088C2;
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 0xEu));         /* 0x0088EA subi.w #$e, d2 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0088EE rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_008742(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00881Cu: goto L_00881C;          /* after the wait */
    case 0x0088B4u: goto L_0088B4;          /* after the wait */
    default: break;
    }
L_008742:
    r->a[0] = 0x440000u;                                             /* 0x008742 lea.l $440000.l, a0 */
    r->d[2] = 0x1Fu;                                                 /* 0x008748 moveq #$1f, d2 */
    r->d[3] = 0x1Fu;                                                 /* 0x00874A moveq #$1f, d3 */
    r->d[4] = 0x1Fu;                                                 /* 0x00874C moveq #$1f, d4 */
    CALL(Kk_009226, 0x009226u, 0x008752u);                           /* 0x00874E jsr $9226(pc) */
    r->d[2] = 0x1Fu;                                                 /* 0x008752 moveq #$1f, d2 */
    r->d[3] = 0u;                                                    /* 0x008754 moveq #$0, d3 */
    r->d[4] = 0u;                                                    /* 0x008756 moveq #$0, d4 */
    CALL(Kk_009226, 0x009226u, 0x00875Cu);                           /* 0x008758 jsr $9226(pc) */
    r->a[0] = 0x61C100u;                                             /* 0x00875C movea.l #$61c100, a0 */
    r->a[2] = r->a[0];                                               /* 0x008762 movea.l a0, a2 */
    r->d[1] = 0xDu;                                                  /* 0x008764 moveq #$d, d1 */
L_008766:
    r->d[0] = 0x1Fu;                                                 /* 0x008766 moveq #$1f, d0 */
    r->a[1] = r->a[0];                                               /* 0x008768 movea.l a0, a1 */
L_00876A:
    wr16(m, r->a[0], 0x101u);                                        /* 0x00876A move.w #$101, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 1u);                                            /* 0x00876E move.w #$1, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x008772 dbra d0, $876a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00876A;
    r->a[0] = r->a[1] + 0x80u;                                       /* 0x008776 lea.l $80(a1), a0 */
    r->d[0] = 0x1Fu;                                                 /* 0x00877A moveq #$1f, d0 */
L_00877C:
    wr16(m, r->a[0], 0x8101u);                                       /* 0x00877C move.w #$8101, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], 0x8001u);                                       /* 0x008780 move.w #$8001, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x008784 dbra d0, $877c */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00877C;
    r->a[0] = r->a[1] + 0x100u;                                      /* 0x008788 lea.l $100(a1), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x00878C dbra d1, $8766 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_008766;
    wr16(m, r->a[2], 0x501u);                                        /* 0x008790 move.w #$501, (a2) */
    wr16(m, r->a[2] + 2u, 0x401u);                                   /* 0x008794 move.w #$401, $2(a2) */
    wr16(m, r->a[2] + 0x80u, 0x8501u);                               /* 0x00879A move.w #$8501, $80(a2) */
    wr16(m, r->a[2] + 0x82u, 0x8401u);                               /* 0x0087A0 move.w #$8401, $82(a2) */
    wr16(m, r->a[2] + 0x4Cu, 0x501u);                                /* 0x0087A6 move.w #$501, $4c(a2) */
    wr16(m, r->a[2] + 0x4Eu, 0x401u);                                /* 0x0087AC move.w #$401, $4e(a2) */
    wr16(m, r->a[2] + 0xCCu, 0x8501u);                               /* 0x0087B2 move.w #$8501, $cc(a2) */
    wr16(m, r->a[2] + 0xCEu, 0x8401u);                               /* 0x0087B8 move.w #$8401, $ce(a2) */
    wr16(m, r->a[2] + 0xD00u, 0x501u);                               /* 0x0087BE move.w #$501, $d00(a2) */
    wr16(m, r->a[2] + 0xD02u, 0x401u);                               /* 0x0087C4 move.w #$401, $d02(a2) */
    wr16(m, r->a[2] + 0xD80u, 0x8501u);                              /* 0x0087CA move.w #$8501, $d80(a2) */
    wr16(m, r->a[2] + 0xD82u, 0x8401u);                              /* 0x0087D0 move.w #$8401, $d82(a2) */
    wr16(m, r->a[2] + 0xD4Cu, 0x501u);                               /* 0x0087D6 move.w #$501, $d4c(a2) */
    wr16(m, r->a[2] + 0xD4Eu, 0x401u);                               /* 0x0087DC move.w #$401, $d4e(a2) */
    wr16(m, r->a[2] + 0xDCCu, 0x8501u);                              /* 0x0087E2 move.w #$8501, $dcc(a2) */
    wr16(m, r->a[2] + 0xDCEu, 0x8401u);                              /* 0x0087E8 move.w #$8401, $dce(a2) */
    r->d[6] = set_word(r->d[6], 0x8F00u);                            /* 0x0087EE move.w #$8f00, d6 */
    r->a[0] = 0x61C2C4u;                                             /* 0x0087F2 lea.l $61c2c4.l, a0 */
    print_text(m, r, 0x0087FCu);                              /* DATA 0x0087FC-0x008817: inline text "PUSH TEST SW RETURN TO MENU" read by 0x0022B2 */ /* 0x0087F8 jsr $22b2.w */
    CALL(Kk_00891A, 0x00891Au, 0x00881Cu);                           /* 0x008818 jsr $891a(pc) */
L_00881C:
    CALL(Kk_0025F2, 0x0025F2u, 0x008822u);                           /* 0x00881C jsr $25f2.l */
    wr8(m, r->a[5] - 0x7EA0u, 0xFFu);                                /* 0x008822 st.b -$7ea0(a5) */
    wr16(m, 0x60002Au, rd16(m, 0x60002Au) & 0xFFFEu);                /* 0x008826 andi.w #$fffe, $60002a.l */
    r->a[0] = 0x444000u;                                             /* 0x00882E lea.l $444000.l, a0 */
    r->a[2] = 0x0088F0u;                                             /* 0x008834 lea.l $88f0(pc), a2 */
    push_word(m, r, 7u);                                             /* 0x008838 move.w #$7, -(a7) */
L_00883C:
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[2])));         /* 0x00883C move.b (a2)+, d2 */
    r->a[2] += 1u;
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[2])));         /* 0x00883E move.b (a2)+, d3 */
    r->a[2] += 1u;
    r->d[4] = set_byte(r->d[4], (uint8_t)(rd8(m, r->a[2])));         /* 0x008840 move.b (a2)+, d4 */
    r->a[2] += 1u;
    r->d[2] = set_word(r->d[2], (uint16_t)(int16_t)(int8_t)r->d[2]); /* 0x008842 ext.w d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)r->d[3]); /* 0x008844 ext.w d3 */
    r->d[4] = set_word(r->d[4], (uint16_t)(int16_t)(int8_t)r->d[4]); /* 0x008846 ext.w d4 */
    r->d[5] = set_byte(r->d[5], (uint8_t)(rd8(m, r->a[2])));         /* 0x008848 move.b (a2)+, d5 */
    r->a[2] += 1u;
    r->d[6] = set_byte(r->d[6], (uint8_t)(rd8(m, r->a[2])));         /* 0x00884A move.b (a2)+, d6 */
    r->a[2] += 1u;
    r->d[7] = set_byte(r->d[7], (uint8_t)(rd8(m, r->a[2])));         /* 0x00884C move.b (a2)+, d7 */
    r->a[2] += 1u;
    push_word(m, r, 0x10u);                                          /* 0x00884E move.w #$10, -(a7) */
L_008852:
    CALL(Kk_009226, 0x009226u, 0x008856u);                           /* 0x008852 jsr $9226(pc) */
    r->d[2] = set_byte(r->d[2], (uint8_t)(r->d[2] + r->d[5]));       /* 0x008856 add.b d5, d2 */
    r->d[3] = set_byte(r->d[3], (uint8_t)(r->d[3] + r->d[6]));       /* 0x008858 add.b d6, d3 */
    r->d[4] = set_byte(r->d[4], (uint8_t)(r->d[4] + r->d[7]));       /* 0x00885A add.b d7, d4 */
    wr16(m, r->a[7], rd16(m, r->a[7]) - 1u);                         /* 0x00885C subq.w #$1, (a7) */
    if (rd16(m, r->a[7]) != 0u) goto L_008852;                       /* 0x00885E bne.b $8852 */
    r->a[7] += 2u;                                                   /* 0x008860 addq.l #$2, a7 */
    wr16(m, r->a[7], rd16(m, r->a[7]) - 1u);                         /* 0x008862 subq.w #$1, (a7) */
    if (rd16(m, r->a[7]) != 0u) goto L_00883C;                       /* 0x008864 bne.b $883c */
    r->a[7] += 2u;                                                   /* 0x008866 addq.l #$2, a7 */
    r->a[0] = 0x600400u;                                             /* 0x008868 lea.l $600400.l, a0 */
    r->d[2] = set_word(r->d[2], 0xE0u);                              /* 0x00886E move.w #$e0, d2 */
    r->d[3] = 0u;                                                    /* 0x008872 moveq #$0, d3 */
    r->d[7] = 6u;                                                    /* 0x008874 moveq #$6, d7 */
L_008876:
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[3]);                  /* 0x008876 move.w d3, d4 */
    CALL(sub_0088BE, 0x0088BEu, 0x00887Au);                           /* 0x008878 bsr.b $88be.l */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[4]);                  /* 0x00887A move.w d4, d3 */
    CALL(sub_0088BE, 0x0088BEu, 0x00887Eu);                           /* 0x00887C bsr.b $88be.l */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00887E dbra d7, $8876 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_008876;
    r->d[6] = set_word(r->d[6], 0x8F00u);                            /* 0x008882 move.w #$8f00, d6 */
    r->a[0] = 0x61C1C8u;                                             /* 0x008886 lea.l $61c1c8.l, a0 */
    print_text(m, r, 0x008890u);                              /* DATA 0x008890-0x0088AF: inline text "[ PUSH TEST SW RETURN TO MENU ]" read by 0x0022B2 */ /* 0x00888C jsr $22b2.w */
    CALL(Kk_00891A, 0x00891Au, 0x0088B4u);                           /* 0x0088B0 jsr $891a(pc) */
L_0088B4:
    CALL(Kk_0026BA, 0x0026BAu, 0x0088BAu);                           /* 0x0088B4 jsr $26ba.l */
    goto L_008742;                                                   /* 0x0088BA bra.w $8742 */
}
