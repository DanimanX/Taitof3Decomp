/* ROM 0x042FB8: 2P versus portrait/banner slide-in, zoom-in, and ready task. */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

/* Check whether a DMA queue slot is free at A5-0x28C (stride 0x12, 16 slots). */
static int dma_slot_free(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = a5 - 0x028Cu;
    for (int i = 0; i < 16; ++i) {
        if (rd32(m, a0) == 0u) {
            return 1;
        }
        a0 += 0x12u;
    }
    return 0;
}

/* ROM 0x040E46: call Kk_0027FA; if Z=0 (queue full) yield one frame at 0x040E50, else return 0. */
static int sKk_040E46(const f3mem_t *m, f3regs_t *r)
{
    int ok = dma_slot_free(m, r->a[5]);
    push_long(m, r, 0x00040E4Au);                                  /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }
    if (!ok) {                                                     /* 0x040E4A beq.b $40e58 */
        push_word(m, r, 1u);                                       /* 0x040E4C move.w #$1,-(a7) */
        push_long(m, r, 0x00040E54u);                              /* 0x040E50 jsr $a86.w */
        r->pc = 0x000A86u;
        return 1;
    }
    r->a[7] += 4u;                                                 /* 0x040E58 rts */
    return 0;
}

/* ROM 0x040E5A: call Kk_002812; if Z=0 (queue full) yield one frame at 0x040E64, else return 0. */
static int sKk_040E5A(const f3mem_t *m, f3regs_t *r)
{
    int ok = dma_slot_free(m, r->a[5]);
    push_long(m, r, 0x00040E5Eu);                                  /* 0x040E5A jsr $2812.w */
    if (Kk_002812(m, r) < 0) {
        return -1;
    }
    if (!ok) {                                                     /* 0x040E5E beq.b $40e6c */
        push_word(m, r, 1u);                                       /* 0x040E60 move.w #$1,-(a7) */
        push_long(m, r, 0x00040E68u);                              /* 0x040E64 jsr $a86.w */
        r->pc = 0x000A86u;
        return 1;
    }
    r->a[7] += 4u;                                                 /* 0x040E6C rts */
    return 0;
}

int Kk_042FB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d6, a0;
    uint16_t d0w, d2w, d3w, d6w, d7w;
    int32_t s6;
    int rc;

    switch (r->pc) {
    case 0x04317Eu: goto L_04317E;
    case 0x043140u: goto L_043140;
    case 0x04312Cu: goto L_04312C;
    case 0x04306Eu: goto L_04306E;
    case 0x043056u: goto L_043056;
    case 0x042FB8u: goto L_042FB8;
    case 0x040E68u: goto L_040E68;                                 /* retry of a queued upload */
    case 0x042FC0u: goto L_042FC0;
    case 0x042FE6u: goto L_042FE6;
    case 0x043096u: goto L_043096;
    case 0x043148u: goto L_043148;
    case 0x04318Au: goto L_04318A;
    case 0x0431B0u: goto L_0431B0;
    case 0x043212u: goto L_043212;
    case 0x043230u: goto L_043230;
    default: return -1;
    }

L_040E68:
    r->a[7] += 2u;                                                 /* 0x040E68 addq.l #$2,a7 */
    d0 = rd32(m, r->a[7]);
    rc = sKk_040E5A(m, r);                                         /* 0x040E6A bra.b $40e5a */
    if (rc != 0) {
        return rc > 0 ? 0 : -1;
    }
    if (d0 == 0x00043056u) goto L_043056;
    if (d0 == 0x00043140u) goto L_043140;
    return -1; /* not counted: impossible, 040E5A is called from these two places only */

L_042FB8:
    push_word(m, r, 1u);                                           /* 0x042FB8 move.w #$1,-(a7) */
    push_long(m, r, 0x00042FC0u);                                  /* 0x042FBC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_042FC0:
    r->a[7] += 2u;                                                 /* 0x042FC0 addq.l #$2,a7 */
    if (rd8(m, a5 + 0x455Au) == 0u) {                              /* 0x042FC2..0x042FC6 */
        goto L_042FB8;
    }
    if (rd16(m, a5 + 0x13A6u) == 0x0Cu) {                          /* 0x042FC8..0x042FCE */
        /* 0x042FD0 */
        wr8(m, a5 + 0x4556u, 0u);                                  /* 0x042FD0 sf.b $4556(a5) */
        r->pc = 0x042A7Eu;                                         /* 0x042FD4 bra.w $42a7e */
        return 0;
    }
    wr8(m, a5 + 0x4561u, 1u);                                      /* 0x042FD8 move.b #$1,$4561(a5) */
    push_word(m, r, 0x28u);                                        /* 0x042FDE move.w #$28,-(a7) */
    push_long(m, r, 0x00042FE6u);                                  /* 0x042FE2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_042FE6:
    r->a[7] += 2u;                                                 /* 0x042FE6 addq.l #$2,a7 */
    push_long(m, r, r->a[6]);                                      /* 0x042FE8 link.w a6,#$ff60 */
    r->a[6] = r->a[7];
    r->a[7] -= 0xA0u;
    wr32(m, r->a[6] - 0x0Cu, 0x00070000u);                         /* 0x042FEC move.l #$70000,-$c(a6) */
    wr8(m, r->a[6] - 0x02u, 0xFFu);                                /* 0x042FF4 st.b -$2(a6) */
    wr16(m, r->a[6] - 0x20u, 1u);                                  /* 0x042FF8 move.w #$1,-$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x004140EAu);                         /* 0x042FFE move.l #$4140ea,-$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00613620u);                         /* 0x043006 move.l #$613620,-$18(a6) */
    wr16(m, r->a[6] - 0x14u, 0xC6C4u);                             /* 0x04300E move.w #$c6c4,-$14(a6) */
    if (rd8(m, a5 + 0x4560u) != 0u) {                              /* 0x043014..0x043018 */
        push_long(m, r, 0x0004301Eu);                              /* 0x04301A jsr $cfe.w */
        return sKk_000CFE(m, r);
    }
    d0w = rd16(m, r->a[6] - 0x20u);                                /* 0x04301E move.w -$20(a6),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[6] - 0x1Eu, rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x043022 */
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x10u);                       /* 0x04302A move.b #$10,([$ffe4,a6]) */
    d6w = rd16(m, r->a[6] - 0x20u);                                /* 0x043032 move.w -$20(a6),d6 */
    d6w = rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d6w * 2u); /* 0x043036 */
    r->d[6] = set_word(r->d[6], d6w);
    r->a[3] = rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)d6w * 4u); /* 0x04303C */
    d0w = (uint16_t)((rd16(m, r->a[6] - 0x14u) & 0x01FFu) << 4);   /* 0x043042..0x04304A */
    r->d[0] = ((uint32_t)d0w << 16) | 0x001Fu;                     /* 0x04304C..0x04304E */
    push_long(m, r, 0x00043056u);                                  /* 0x043052 jsr $40e5a(pc) */
    rc = sKk_040E5A(m, r);
    if (rc != 0) {
        return rc > 0 ? 0 : -1;
    }
L_043056:
    d0w = (uint16_t)((rd16(m, r->a[6] - 0x20u) << 5) + 0x1200u);   /* 0x043056..0x04305C */
    r->d[0] = ((uint32_t)d0w << 16) | 0x001Fu;                     /* 0x043060..0x043062 */
    r->a[0] = 0x0003F16Cu;                                         /* 0x043066 lea.l $3f16c(pc),a0 */
    push_long(m, r, 0x0004306Eu);                                  /* 0x04306A jsr $40e46(pc) */
    rc = sKk_040E46(m, r);
    if (rc != 0) {
        return rc > 0 ? 0 : -1;
    }
L_04306E:
    wr32(m, r->a[6] - 0x10u, 0x00C00000u);                         /* 0x04306E move.l #$c00000,-$10(a6) */
    d0w = rd16(m, r->a[6] - 0x20u);                                /* 0x043076 move.w -$20(a6),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, r->a[6] - 0x04u, rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x04307A */
    wr32(m, r->a[6] - 0x08u, 0x00C00000u);                         /* 0x043082 move.l #$c00000,-$8(a6) */
    push_long(m, r, 0x0004308Eu);                                  /* 0x04308A jsr $43260(pc) */
    if (Kk_043260(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x04308E move.w #$1,-(a7) */
    push_long(m, r, 0x00043096u);                                  /* 0x043092 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_043096:
    r->a[7] += 2u;                                                 /* 0x043096 addq.l #$2,a7 */
    push_long(m, r, 0x0004309Cu);                                  /* 0x043098 jsr $42f0a(pc) */
    if (Kk_042F0A(m, r) < 0) {
        return -1;
    }
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x30u);                       /* 0x04309C move.b #$30,([$ffe4,a6]) */
    if (rd8(m, a5 + 0x4560u) != 0u) {                              /* 0x0430A4..0x0430A8 */
        goto L_043250;
    }
    goto L_0430AC;

L_043148:
    r->a[7] += 2u;                                                 /* 0x043148 addq.l #$2,a7 */
    if (rd8(m, a5 + 0x4560u) != 0u) {                              /* 0x04314A..0x04314E */
        goto L_043250;
    }
    if (rd32(m, r->a[6] - 0x08u) == 0u) {                          /* 0x043152..0x043156 */
        goto L_04315A;
    }

L_0430AC:
    push_long(m, r, 0x000430B0u);                                  /* 0x0430AC jsr $43260(pc) */
    if (Kk_043260(m, r) < 0) {
        return -1;
    }
    s6 = (int32_t)rd32(m, r->a[6] - 0x08u) - 0x00020000;           /* 0x0430B0..0x0430B4 */
    if (s6 < 0) {                                                  /* 0x0430BA bpl.b $430be */
        s6 = 0;                                                    /* 0x0430BC moveq #$0,d6 */
    }
    wr32(m, r->a[6] - 0x08u, (uint32_t)s6);                        /* 0x0430BE move.l d6,-$8(a6) */
    d6 = (uint32_t)(s6 << 2);                                      /* 0x0430C2 asl.l #$2,d6 */
    d6 = (d6 >> 16) | (d6 << 16);                                  /* 0x0430C4 swap d6 */
    d0 = (uint16_t)d6;                                             /* 0x0430C6..0x0430C8 moveq #0,d0 ; move.w d6,d0 */
    {
        uint16_t q = (uint16_t)(d0 / 3u);                          /* 0x0430CA divu.w #$3,d0 */
        uint16_t rem = (uint16_t)(d0 % 3u);
        d0 = ((uint32_t)rem << 16) | q;
        d6w = (uint16_t)((uint16_t)d6 - q);                        /* 0x0430CE sub.w d0,d6 */
    }
    r->d[6] = set_word(d6, d6w);
    r->d[0] = set_word(d0, d6w);                                   /* 0x0430D0 move.w d6,d0 */
    push_long(m, r, 0x000430D8u);                                  /* 0x0430D2 jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) {
        return -1;
    }
    d0 = (uint32_t)((int32_t)r->d[0] << 7);                        /* 0x0430D8 asl.l #$7,d0 */
    if (rd16(m, r->a[6] - 0x20u) == 0u) {                          /* 0x0430DA..0x0430DE */
        wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + d0);         /* 0x0430E0 add.l d0,-$7ed4(a5) ; 0x0430E4 bra.b $430f0 */
    } else {
        d0 -= 0x0000FFFFu;                                         /* 0x0430E6 subi.l #$ffff,d0 */
        wr32(m, a5 - 0x7EB4u, rd32(m, a5 - 0x7EB4u) - d0);         /* 0x0430EC sub.l d0,-$7eb4(a5) */
    }
    r->d[0] = d0;
    d3w = rd16(m, r->a[6] - 0x08u);                                /* 0x0430F0 move.w -$8(a6),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w < 0x0040u) {                                           /* 0x0430F4..0x0430F8 cmpi.w #$40,d3 ; bcc.b $43140 */
        d3w >>= 1;                                                 /* 0x0430FA lsr.w #$1,d3 */
        r->d[3] = set_word(r->d[3], d3w);
        d0w = (uint16_t)(((rd16(m, r->a[6] - 0x14u) & 0x01FFu) << 4) + d3w); /* 0x0430FC..0x043106 */
        d0 = ((uint32_t)d0w << 16);                                /* 0x043108..0x04310A swap d0 ; move.w #0,d0 */
        d2w = rd16(m, r->a[6] - 0x20u);                            /* 0x04310E move.w -$20(a6),d2 */
        d2w = rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d2w * 2u); /* 0x043112 */
        a0 = rd32(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)d2w * 4u) + 8u); /* 0x043118 */
        a0 += (uint32_t)d3w * 2u;                                  /* 0x043120 lea.l (a0,d3.w*2),a0 */
        r->d[0] = d0;
        r->d[2] = set_word(r->d[2], d2w);
        r->a[0] = a0;
        push_long(m, r, r->d[3]);                                  /* 0x043124 movem.l d0/d3,-(a7) */
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x0004312Cu);                              /* 0x043128 jsr $40e46(pc) */
        rc = sKk_040E46(m, r);
        if (rc != 0) {
            return rc > 0 ? 0 : -1;
        }
L_04312C:
        r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                 /* 0x04312C movem.l (a7)+,d0/d3 */
        r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
        d3w = (uint16_t)r->d[3];
        if (d3w < 0x001Eu) {                                       /* 0x043130..0x043134 cmpi.w #$1e,d3 ; bcc.b $43140 */
            d0 = (r->d[0] >> 16) | (r->d[0] << 16);                /* 0x043136 swap d0 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 2u));      /* 0x043138 addq.w #$2,d0 */
            d0 = (d0 >> 16) | (d0 << 16);                          /* 0x04313A swap d0 */
            r->d[0] = d0;
            push_long(m, r, 0x00043140u);                          /* 0x04313C jsr $40e5a(pc) */
            rc = sKk_040E5A(m, r);
            if (rc != 0) {
                return rc > 0 ? 0 : -1;
            }
        }
    }
L_043140:
    push_word(m, r, 1u);                                           /* 0x043140 move.w #$1,-(a7) */
    push_long(m, r, 0x00043148u);                                  /* 0x043144 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04315A:
    wr32(m, r->a[6] - 0x08u, 0u);                                  /* 0x04315A clr.l -$8(a6) */
    push_long(m, r, 0x00043162u);                                  /* 0x04315E jsr $43260(pc) */
    if (Kk_043260(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)((rd16(m, r->a[6] - 0x14u) & 0x01FFu) << 4);   /* 0x043162..0x04316A */
    r->d[0] = ((uint32_t)d0w << 16) | 0x001Fu;                     /* 0x04316C..0x04316E */
    r->a[0] = 0x0003F16Cu;                                         /* 0x043172 lea.l $3f16c(pc),a0 */
    push_long(m, r, r->d[0]);                                      /* 0x043176 movem.l d0,-(a7) */
    push_long(m, r, 0x0004317Eu);                                  /* 0x04317A jsr $40e46(pc) */
    rc = sKk_040E46(m, r);
    if (rc != 0) {
        return rc > 0 ? 0 : -1;
    }
L_04317E:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x04317E movem.l (a7)+,d0 */
    push_word(m, r, 1u);                                           /* 0x043182 move.w #$1,-(a7) */
    push_long(m, r, 0x0004318Au);                                  /* 0x043186 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04318A:
    r->a[7] += 2u;                                                 /* 0x04318A addq.l #$2,a7 */
    r->d[1] = 0x40040010u;                                         /* 0x04318C move.l #$40040010,d1 */
    d2w = rd16(m, r->a[6] - 0x20u);                                /* 0x043192 move.w -$20(a6),d2 */
    d2w = rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d2w * 2u); /* 0x043196 */
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = rd32(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)d2w * 4u) + 8u); /* 0x04319C */
    push_long(m, r, 0x000431A8u);                                  /* 0x0431A4 jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x14u);                                        /* 0x0431A8 move.w #$14,-(a7) */
    push_long(m, r, 0x000431B0u);                                  /* 0x0431AC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0431B0:
    r->a[7] += 2u;                                                 /* 0x0431B0 addq.l #$2,a7 */
    d0w = (uint16_t)((rd16(m, r->a[6] - 0x20u) << 5) + 0x1200u);   /* 0x0431B2..0x0431B8 */
    r->d[0] = ((uint32_t)d0w << 16) | 0x001Fu;                     /* 0x0431BC..0x0431BE */
    r->d[1] = 0x0C160010u;                                         /* 0x0431C2 move.l #$c160010,d1 */
    d2w = rd16(m, r->a[6] - 0x20u);                                /* 0x0431C8 move.w -$20(a6),d2 */
    d2w = rd16(m, a5 + 0x454Cu + (uint32_t)(int32_t)(int16_t)d2w * 2u); /* 0x0431CC */
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = rd32(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)d2w * 4u) + 0x10u); /* 0x0431D2 */
    push_long(m, r, 0x000431DEu);                                  /* 0x0431DA jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    a0 = (rd16(m, r->a[6] - 0x20u) == 0u) ? 0x00041F06u : 0x00041F2Cu; /* 0x0431DE..0x0431E8 */
    r->a[0] = a0;
    push_long(m, r, a0);                                           /* 0x0431EC move.l a0,-(a7) */
    push_word(m, r, 0x0Au);                                        /* 0x0431EE move.w #$a,-(a7) */
    push_long(m, r, 0x000431F6u);                                  /* 0x0431F2 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x0431F6 addq.l #$6,a7 */
    wr8(m, a5 + 0x4556u, 0u);                                      /* 0x0431F8 sf.b $4556(a5) */
    r->d[7] = 0x00000013u;                                         /* 0x0431FC moveq #$13,d7 */
    goto L_0431FE;

L_043212:
    r->a[7] += 2u;                                                 /* 0x043212 addq.l #$2,a7 */
    d7w = (uint16_t)(r->d[7] - 1u);                                /* 0x043214 dbra d7,$431fe */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_0431FE;
    }
    d0w = rd16(m, r->a[6] - 0x20u);                                /* 0x043218 move.w -$20(a6),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a5 + 0x455Au + (uint32_t)(int32_t)(int16_t)d0w, 1u);    /* 0x04321C move.b #$1,$455a(a5,d0.w) */
    goto L_043224;

L_0431FE:
    push_long(m, r, r->d[7]);                                      /* 0x0431FE movem.l d7,-(a7) */
    push_long(m, r, 0x00043206u);                                  /* 0x043202 jsr $42e4c(pc) */
    if (Kk_042E4C(m, r) < 0) {
        return -1;
    }
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x043206 movem.l (a7)+,d7 */
    push_word(m, r, 1u);                                           /* 0x04320A move.w #$1,-(a7) */
    push_long(m, r, 0x00043212u);                                  /* 0x04320E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_043230:
    r->a[7] += 2u;                                                 /* 0x043230 addq.l #$2,a7 */
    if (rd8(m, a5 + 0x4562u) == 0x10u && rd16(m, r->a[6] - 0x20u) == 0u) { /* 0x043232..0x04323E */
        goto L_043254;
    }
    if (rd8(m, a5 + 0x4562u) == 0x11u && rd16(m, r->a[6] - 0x20u) != 0u) { /* 0x043240..0x04324C */
        goto L_043254;
    }

L_043224:                                                          /* 0x04324E bra.b $43224 (loop) */
    push_long(m, r, 0x00043228u);                                  /* 0x043224 jsr $42e4c(pc) */
    if (Kk_042E4C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x043228 move.w #$1,-(a7) */
    push_long(m, r, 0x00043230u);                                  /* 0x04322C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_043250:
    push_long(m, r, 0x00043254u);                                  /* 0x043250 jsr $cfe.w */
    return sKk_000CFE(m, r);

L_043254:
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x10u);                       /* 0x043254 move.b #$10,([$ffe4,a6]) */
    push_long(m, r, 0x00043260u);                                  /* 0x04325C jsr $cfe.w */
    return sKk_000CFE(m, r);
}
