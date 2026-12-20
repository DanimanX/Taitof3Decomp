/* ROM 0x042F4E: 1P portrait/banner slide-in, zoom-in, and ready task (twin of 0x042FB8). */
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

int Kk_042F4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d6w;
    int rc;

    switch (r->pc) {
    case 0x042F4Eu: goto L_042F4E;
    case 0x042F56u: goto L_042F56;
    case 0x042F7Cu: goto L_042F7C;
    default: return -1;
    }

L_042F4E:
    push_word(m, r, 1u);                                           /* 0x042F4E move.w #$1,-(a7) */
    push_long(m, r, 0x00042F56u);                                  /* 0x042F52 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_042F56:
    r->a[7] += 2u;                                                 /* 0x042F56 addq.l #$2,a7 */
    if (rd8(m, a5 + 0x455Bu) == 0u) {                              /* 0x042F58..0x042F5C tst.b $455b(a5) ; beq.b $42f4e */
        goto L_042F4E;
    }
    if (rd16(m, a5 + 0x13A6u) == 0x0Cu) {                          /* 0x042F5E..0x042F64 cmpi.w #$c,$13a6(a5) ; bne.b $42f6e */
        /* 0x042F66 (no capture reaches it yet, not counted) */
        wr8(m, a5 + 0x4556u, 0u);                                  /* 0x042F66 sf.b $4556(a5) */
        r->pc = 0x042A10u;                                         /* 0x042F6A bra.w $42a10 */
        return 0;
    }
    wr8(m, a5 + 0x4561u, 1u);                                      /* 0x042F6E move.b #$1,$4561(a5) */
    push_word(m, r, 0x28u);                                        /* 0x042F74 move.w #$28,-(a7) */
    push_long(m, r, 0x00042F7Cu);                                  /* 0x042F78 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_042F7C:
    r->a[7] += 2u;                                                 /* 0x042F7C addq.l #$2,a7 */
    push_long(m, r, r->a[6]);                                      /* 0x042F7E link.w a6,#$ff60 */
    r->a[6] = r->a[7];
    r->a[7] -= 0xA0u;
    wr32(m, r->a[6] - 0x0Cu, 0x00070000u);                         /* 0x042F82 move.l #$70000,-$c(a6) */
    wr8(m, r->a[6] - 0x02u, 0xFFu);                                /* 0x042F8A st.b -$2(a6) */
    wr16(m, r->a[6] - 0x20u, 0u);                                  /* 0x042F8E clr.w -$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x004140E6u);                         /* 0x042F92 move.l #$4140e6,-$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00611650u);                         /* 0x042F9A move.l #$611650,-$18(a6) */
    wr16(m, r->a[6] - 0x14u, 0xC6C2u);                             /* 0x042FA2 move.w #$c6c2,-$14(a6) */
    wr8(m, a5 + 0x40E7u, 0x08u);                                   /* 0x042FA8 move.b #$8,$40e7(a5) */
    wr8(m, a5 + 0x40EBu, 0x06u);                                   /* 0x042FAE move.b #$6,$40eb(a5) */
    /* 0x042FB4 bra.w $43014 */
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
    d0w = (uint16_t)((rd16(m, r->a[6] - 0x20u) << 5) + 0x1200u);   /* 0x043056..0x04305C */
    r->d[0] = ((uint32_t)d0w << 16) | 0x001Fu;                     /* 0x043060..0x043062 */
    r->a[0] = 0x0003F16Cu;                                         /* 0x043066 lea.l $3f16c(pc),a0 */
    push_long(m, r, 0x0004306Eu);                                  /* 0x04306A jsr $40e46(pc) */
    rc = sKk_040E46(m, r);
    if (rc != 0) {
        return rc > 0 ? 0 : -1;
    }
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
}
