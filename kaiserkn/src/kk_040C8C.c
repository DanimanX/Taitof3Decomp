/* ROM 0x040C8C: cutscene/screen transition task: wait 90 frames, unpack tilemaps via Kk_003FBE, fade via 0x040DAC, clear VRAM via Kk_001FC4, and kill task 3 via Kk_000B56. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t ret_pc)
{
    push_word(m, r, frames);
    push_long(m, r, ret_pc);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x040DAC: fade the mix register $40dc(a5) in 8 steps of D5 frames; returns 1 at its rts, 0 when it yields. */
static int fade_040DAC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00040DD6u) goto L_040DD6;
    r->d[7] = 7u;                                                       /* 0x040DAC moveq #$7,d7 */
L_040DAE:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x40DCu));            /* 0x040DAE move.w $40dc(a5),d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0xF0F0u)); /* 0x040DB2 andi.w #$f0f0,d6 */
    r->d[0] = 0x0000000Fu;                                              /* 0x040DB6 moveq #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7])); /* 0x040DB8 sub.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8));    /* 0x040DBA lsl.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0F00u)); /* 0x040DBC andi.w #$f00,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x040DC0 or.w d0,d6 */
    r->d[0] = 7u;                                                       /* 0x040DC2 moveq #$7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x040DC4 add.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x040DC6 andi.w #$f,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x040DCA or.w d0,d6 */
    wr16(m, r->a[5] + 0x40DCu, (uint16_t)r->d[6]);                      /* 0x040DCC move.w d6,$40dc(a5) */
    push_word(m, r, (uint16_t)r->d[5]);                                 /* 0x040DD0 move.w d5,-(a7) */
    push_long(m, r, 0x00040DD6u); r->pc = 0x00000A86u; return 0;        /* 0x040DD2 jsr $a86.w */
L_040DD6:
    r->a[7] += 2u;                                                      /* 0x040DD6 addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x040DD8 dbra d7,$40dae */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_040DAE;                    /* dbra taken */
    r->a[7] += 4u; return 1;                                            /* 0x040DDC rts */
}

int Kk_040C8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x040C88u: goto L_040C88;
    case 0x040D68u: goto L_040D68;
    case 0x040CC4u: goto L_040CC4;
    case 0x040C82u: goto L_040C82;
    case 0x040C8Cu: goto L_040C8C;
    case 0x040C94u: goto L_040C94;
    case 0x040CBCu: goto L_040CBC;
    case 0x040DD6u: goto L_fade;                                   /* resumes inside the fade */
    case 0x040CDCu: goto L_040CDC;
    case 0x040CF6u: goto L_040CF6;
    case 0x040D1Au: goto L_040D1A;
    case 0x040D3Eu: goto L_040D3E;
    case 0x040D4Cu: goto L_040D4C;
    case 0x040D5Au: goto L_040D5A;
    case 0x040D76u: goto L_040D76;
    case 0x040DA4u: goto L_040DA4;
    default: return -1;
    }

L_040C82:                                                               /* task started at 0x040BF2 */
    r->d[5] = 4u;                                                       /* 0x040C82 moveq #$4,d5 */
    push_long(m, r, 0x00040C88u); goto L_040D7A;                        /* 0x040C84 jsr $40d7a(pc) */
L_040C88:
    push_long(m, r, 0x00040C8Cu); r->pc = 0x00000CFEu; return 0;        /* 0x040C88 jsr $cfe.w */

L_040C8C:
    return yield_frame(m, r, 0x005Au, 0x00040C94u);                /* 0x040C8C..0x040C90 */

L_040C94:
    r->a[7] += 2u;                                                 /* 0x040C94 addq.l #$2, a7 */
    wr8(m, a5 + 0x45BAu, 0u);                                      /* 0x040C96 sf.b $45ba(a5) */
    push_word(m, r, 0xC474u);                                      /* 0x040C9A move.w #$c474, -(a7) */
    push_long(m, r, 0x00612750u);                                  /* 0x040C9E pea.l $612750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x040CA4 pea.l $10a472.l */
    push_long(m, r, 0x00040CAEu);                                  /* 0x040CAA jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                                /* 0x040CAE adda.l #$a, a7 */
    return yield_frame(m, r, 1u, 0x00040CBCu);                     /* 0x040CB4..0x040CB8 */

L_040CBC:
    r->a[7] += 2u;                                                 /* 0x040CBC addq.l #$2, a7 */
    r->d[5] = 2u;                                                  /* 0x040CBE moveq #$2, d5 */
    push_long(m, r, 0x00040CC4u);                                  /* 0x040CC0 jsr $40dac(pc) */
L_fade:
    if (fade_040DAC(m, r) == 0) return 0;
L_040CC4:
    r->a[0] = 0x00611000u;                                              /* 0x040CC4 lea $611000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x040CCA move.l #$1000,d1 */
    push_long(m, r, 0x00040CD4u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x040CD0 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x040CD4 move.w #$1,-(a7) */
    push_long(m, r, 0x00040CDCu); r->pc = 0x00000A86u; return 0;        /* 0x040CD8 jsr $a86.w */

L_040CDC:
    r->a[7] += 2u;                                                 /* 0x040CDC addq.l #$2, a7 */
    r->a[0] = 0x00613000u;                                         /* 0x040CDE lea.l $613000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x040CE4 move.l #$1000, d1 */
    push_long(m, r, 0x00040CEEu);                                  /* 0x040CEA jsr $1fc4.w */
    if (Kk_001FC4(m, r) < 0)
        return -1;
    return yield_frame(m, r, 1u, 0x00040CF6u);                     /* 0x040CEE..0x040CF2 */

L_040CF6:
    r->a[7] += 2u;                                                 /* 0x040CF6 addq.l #$2, a7 */
    push_word(m, r, 0xC474u);                                      /* 0x040CF8 move.w #$c474, -(a7) */
    push_long(m, r, 0x00610750u);                                  /* 0x040CFC pea.l $610750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x040D02 pea.l $10a472.l */
    push_long(m, r, 0x00040D0Cu);                                  /* 0x040D08 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                                /* 0x040D0C adda.l #$a, a7 */
    push_word(m, r, 3u);                                           /* 0x040D12 move.w #$3, -(a7) */
    push_long(m, r, 0x00040D1Au);                                  /* 0x040D16 jsr $b56.w */
    {
        int rc = Kk_000B56(m, r);
        if (rc < 0) {
            /* 0x000B8E..0x000B94: Kk_000B56 replaced stack arg with 1 and jumped to 0x000A86 */
            r->pc = 0x000A86u;
            return 0;
        }
    }
    r->pc = 0x00040D1Au;                                           /* the segment stops here; it goes on at the case 0x040D1A */
    return 0;

L_040D1A:
    r->a[7] += 2u;                                                      /* 0x040D1A addq.l #2,a7 */
    push_word(m, r, 0x000Au);                                           /* 0x040D1C move.w #$a,-(a7) */
    push_long(m, r, 0x00040D24u); if (Kk_000BEA(m, r) < 0) return -1;   /* 0x040D20 jsr $bea.w */
    r->a[7] += 2u;                                                      /* 0x040D24 addq.l #2,a7 */
    push_long(m, r, 0x000413C8u);                                       /* 0x040D26 move.l #$413c8,-(a7) */
    push_word(m, r, 0x000Au);                                           /* 0x040D2C move.w #$a,-(a7) */
    push_long(m, r, 0x00040D34u); if (Kk_000C56(m, r) < 0) return -1;   /* 0x040D30 jsr $c56.w */
    r->a[7] += 6u;                                                      /* 0x040D34 addq.l #6,a7 */
    push_word(m, r, 0x0001u);                                           /* 0x040D36 move.w #$1,-(a7) */
    push_long(m, r, 0x00040D3Eu); r->pc = 0x00000A86u; return 0;        /* 0x040D3A jsr $a86.w */
L_040D3E:
    r->a[7] += 2u;                                                      /* 0x040D3E addq.l #2,a7 */
    wr8(m, r->a[5] + 0x45B9u, 0xFFu);                                   /* 0x040D40 st $45b9(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x040D44 move.w #$1,-(a7) */
    push_long(m, r, 0x00040D4Cu); r->pc = 0x00000A86u; return 0;        /* 0x040D48 jsr $a86.w */
L_040D4C:
    r->a[7] += 2u;                                                      /* 0x040D4C addq.l #2,a7 */
    wr8(m, r->a[5] + 0x45B9u, 0u);                                      /* 0x040D4E sf $45b9(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x040D52 move.w #$1,-(a7) */
    push_long(m, r, 0x00040D5Au); r->pc = 0x00000A86u; return 0;        /* 0x040D56 jsr $a86.w */
L_040D5A:
    r->a[7] += 2u;                                                      /* 0x040D5A addq.l #2,a7 */
    wr8(m, r->a[5] + 0x40E4u, 0x70u);                                   /* 0x040D5C move.b #$70,$40e4(a5) */
    r->d[5] = 2u;                                                       /* 0x040D62 moveq #$2,d5 */
    push_long(m, r, 0x00040D68u); goto L_040D7A;                 /* 0x040D64 jsr $40d7a(pc) */
L_040D68:
    wr8(m, r->a[5] + 0x40E8u, 0x50u);                                   /* 0x040D68 move.b #$50,$40e8(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x040D6E move.w #$1,-(a7) */
    push_long(m, r, 0x00040D76u); r->pc = 0x00000A86u; return 0;        /* 0x040D72 jsr $a86.w */
L_040D76:
    r->a[7] += 2u;                                                      /* 0x040D76 addq.l #2,a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                  /* 0x040D78 rts */
L_040D7A:                                                               /* second fade of $40dc(a5), 8 steps of D5 frames */
    r->d[7] = 7u;                                                       /* 0x040D7A moveq #$7,d7 */
L_040D7C:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x40DCu));            /* 0x040D7C move.w $40dc(a5),d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0xF0F0u)); /* 0x040D80 andi.w #$f0f0,d6 */
    r->d[0] = 0x0000000Fu;                                              /* 0x040D84 moveq #$f,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[7])); /* 0x040D86 sub.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x040D88 andi.w #$f,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x040D8C or.w d0,d6 */
    r->d[0] = 7u;                                                       /* 0x040D8E moveq #$7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7])); /* 0x040D90 add.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8));    /* 0x040D92 lsl.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0F00u)); /* 0x040D94 andi.w #$f00,d0 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] | (uint16_t)r->d[0])); /* 0x040D98 or.w d0,d6 */
    wr16(m, r->a[5] + 0x40DCu, (uint16_t)r->d[6]);                      /* 0x040D9A move.w d6,$40dc(a5) */
    push_word(m, r, (uint16_t)r->d[5]);                                 /* 0x040D9E move.w d5,-(a7) */
    push_long(m, r, 0x00040DA4u); r->pc = 0x00000A86u; return 0;        /* 0x040DA0 jsr $a86.w */
L_040DA4:
    r->a[7] += 2u;                                                      /* 0x040DA4 addq.l #2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x040DA6 dbra d7,$40d7c */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_040D7C;                    /* dbra taken */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                            /* 0x040DAA rts */
    if (r->pc == 0x00040D68u) goto L_040D68;
    if (r->pc == 0x00040C88u) goto L_040C88;
    return 0;
}
