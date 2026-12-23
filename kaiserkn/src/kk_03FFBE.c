/* ROM 0x03FFBE: task body resume sequence clearing tasks via 0x000B56/0x00505C, clearing playfields/layers, calling 0x0003D2/0x0055D4, running transition setup 0x03F374 and 0x050682, yielding via 0x000A86, and setting A5+0x45B6 before returning at 0x04003E. */
#include "kk_auto.h"

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;                                       /* 0x0025CA move.w #$fe00,d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x0025CE lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);                /* 0x0025D0 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));               /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0025D4 dbra d1,$25d2 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and line scroll 0 (0x62A000). */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear playfield 1 (0x611000) and line scroll 1 (0x62A200). */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear playfield 2 (0x612000), line scroll 2 (0x62A400), and line RAM (0x624400/0x628400). */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000,d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f,d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) return -1;
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200,d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    if (sKk_0025CA(m, r) < 0) return -1;
    r->a[0] = (uint32_t)(0x00628400 + (int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80,d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0,d1 */
    return Kk_001FC6(m, r);                                        /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x00262A: clear playfields 0..3 and text layer. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);                                  /* 0x00262A jsr $24d6(pc) */
    if (sKk_0024D6(m, r) < 0) return -1;
    push_long(m, r, 0x00002632u);                                  /* 0x00262E jsr $24fe(pc) */
    if (sKk_0024FE(m, r) < 0) return -1;
    push_long(m, r, 0x00002636u);                                  /* 0x002632 jsr $2526(pc) */
    if (sKk_002526(m, r) < 0) return -1;
    push_long(m, r, 0x0000263Au);                                  /* 0x002636 jsr $2578(pc) */
    if (Kk_002578(m, r) < 0) return -1;
    push_long(m, r, 0x0000263Eu);                                  /* 0x00263A jsr $25da(pc) */
    if (Kk_0025DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c ; 0x00265C rts */
    return 0;
}

static int s_call_w(const f3mem_t *m, f3regs_t *r, uint16_t arg, uint32_t ret_pc, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_word(m, r, arg);
    push_long(m, r, ret_pc);
    if (fn(m, r) < 0) return -1;
    r->a[7] += 2u;
    return 0;
}

/* ROM 0x00505C: stop/pause a list of task IDs, then call 0x00276A. */
static int sKk_00505C(const f3mem_t *m, f3regs_t *r)
{
    static const struct { uint8_t pause; uint16_t id; uint32_t ret; } tbl[] = {
        { 0, 0x0003u, 0x00005064u }, /* 0x00505C */
        { 0, 0x0004u, 0x0000506Eu }, /* 0x005066 */
        { 0, 0x0006u, 0x00005078u }, /* 0x005070 */
        { 0, 0x0007u, 0x00005082u }, /* 0x00507A */
        { 0, 0x0008u, 0x0000508Cu }, /* 0x005084 */
        { 0, 0x000Au, 0x00005096u }, /* 0x00508E */
        { 0, 0x000Bu, 0x000050A0u }, /* 0x005098 */
        { 1, 0x000Cu, 0x000050AAu }, /* 0x0050A2 */
        { 1, 0x000Du, 0x000050B4u }, /* 0x0050AC */
        { 0, 0x000Eu, 0x000050BEu }, /* 0x0050B6 */
        { 0, 0x0010u, 0x000050C8u }, /* 0x0050C0 */
        { 0, 0x001Du, 0x000050D2u }, /* 0x0050CA */
        { 0, 0x001Eu, 0x000050DCu }, /* 0x0050D4 */
        { 0, 0x0028u, 0x000050E6u }, /* 0x0050DE */
        { 0, 0x0029u, 0x000050F0u }, /* 0x0050E8 */
        { 0, 0x002Du, 0x000050FAu }, /* 0x0050F2 */
        { 0, 0x002Eu, 0x00005104u }, /* 0x0050FC */
        { 0, 0x002Fu, 0x0000510Eu }, /* 0x005106 */
        { 0, 0x0030u, 0x00005118u }, /* 0x005110 */
        { 0, 0x0031u, 0x00005122u }, /* 0x00511A */
        { 0, 0x0032u, 0x0000512Cu }, /* 0x005124 */
        { 0, 0x0033u, 0x00005136u }, /* 0x00512E */
        { 0, 0x0034u, 0x00005140u }, /* 0x005138 */
        { 0, 0x0035u, 0x0000514Au }, /* 0x005142 */
        { 0, 0x0036u, 0x00005154u }, /* 0x00514C */
        { 0, 0x0037u, 0x0000515Eu }, /* 0x005156 */
        { 0, 0x0038u, 0x00005168u }, /* 0x005160 */
        { 0, 0x003Eu, 0x00005172u }, /* 0x00516A */
        { 0, 0x004Au, 0x0000517Cu }, /* 0x005174 */
        { 1, 0x004Eu, 0x00005186u }, /* 0x00517E */
        { 1, 0x004Bu, 0x00005190u }, /* 0x005188 */
        { 1, 0x0052u, 0x0000519Au }, /* 0x005192 */
        { 1, 0x0053u, 0x000051A4u }, /* 0x00519C */
        { 1, 0x0054u, 0x000051AEu }, /* 0x0051A6 */
        { 1, 0x0057u, 0x000051B8u }, /* 0x0051B0 */
        { 0, 0x0058u, 0x000051C2u }, /* 0x0051BA */
        { 0, 0x0059u, 0x000051CCu }, /* 0x0051C4 */
        { 1, 0x005Au, 0x000051D6u }, /* 0x0051CE */
        { 0, 0x005Du, 0x000051E0u }, /* 0x0051D8 */
        { 0, 0x005Eu, 0x000051EAu }, /* 0x0051E2 */
        { 0, 0x0060u, 0x000051F4u }, /* 0x0051EC */
        { 0, 0x0065u, 0x000051FEu }, /* 0x0051F6 */
        { 0, 0x006Au, 0x00005208u }, /* 0x005200 */
        { 0, 0x006Bu, 0x00005212u }, /* 0x00520A */
        { 0, 0x006Cu, 0x0000521Cu }, /* 0x005214 */
    };
    unsigned i;
    for (i = 0; i < sizeof(tbl) / sizeof(tbl[0]); i++) {
        if (s_call_w(m, r, tbl[i].id, tbl[i].ret, tbl[i].pause ? Kk_000B98 : Kk_000B56) < 0)
            return -1;
    }
    push_long(m, r, 0x00005224u);                                  /* 0x00521E jsr $276a.l */
    if (Kk_00276A(m, r) < 0) return -1;
    r->a[7] += 4u;                                                 /* 0x005224 rts */
    return 0;
}

/* ROM 0x03F374: stop task 0x15 and clear fighter timers/flags. */
static int sKk_03F374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    if (s_call_w(m, r, 0x0015u, 0x0003F37Cu, Kk_000B56) < 0) return -1; /* 0x03F374..0x03F37C */
    wr8(m, a5 + 0x139Au, 0u);                                      /* 0x03F37E sf.b $139a(a5) */
    wr8(m, a5 + 0x13A2u, 0u);                                      /* 0x03F382 sf.b $13a2(a5) */
    a0 = a5 + 0x31CCu;                                             /* 0x03F386 lea.l $31cc(a5), a0 */
    a1 = a5 + 0x33CCu;                                             /* 0x03F38A lea.l $33cc(a5), a1 */
    r->a[0] = a0;
    r->a[1] = a1;
    wr16(m, a0 + 0xE4u, 0u);                                       /* 0x03F38E clr.w $e4(a0) */
    wr16(m, a1 + 0xE4u, 0u);                                       /* 0x03F392 clr.w $e4(a1) */
    wr16(m, a0 + 0xEAu, 0u);                                       /* 0x03F396 clr.w $ea(a0) */
    wr16(m, a1 + 0xEAu, 0u);                                       /* 0x03F39A clr.w $ea(a1) */
    wr16(m, a0 + 0xECu, 0u);                                       /* 0x03F39E clr.w $ec(a0) */
    wr16(m, a1 + 0xECu, 0u);                                       /* 0x03F3A2 clr.w $ec(a1) */
    wr16(m, a5 - 0x1E96u, 0u);                                     /* 0x03F3A6 clr.w -$1e96(a5) */
    wr16(m, a5 - 0x1E90u, 0u);                                     /* 0x03F3AA clr.w -$1e90(a5) */
    r->a[7] += 4u;                                                 /* 0x03F3AE rts */
    return 0;
}

int Kk_03FFBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0003FFBEu: goto L_03FFBE;
    case 0x0003FFF8u: goto L_03FFF8;
    case 0x0004000Cu: goto L_04000C;
    case 0x00040038u: goto L_040038;
    default: return -1;
    }

L_03FFBE:
    r->a[7] += 2u;                                                 /* 0x03FFBE addq.l #$2, a7 */
    if (s_call_w(m, r, 0x0061u, 0x0003FFC8u, Kk_000B56) < 0) return -1; /* 0x03FFC0..0x03FFC8 */
    if (s_call_w(m, r, 0x002Au, 0x0003FFD2u, Kk_000B56) < 0) return -1; /* 0x03FFCA..0x03FFD2 */
    if (s_call_w(m, r, 0x002Bu, 0x0003FFDCu, Kk_000B56) < 0) return -1; /* 0x03FFD4..0x03FFDC */
    push_long(m, r, 0x0003FFE4u);                                  /* 0x03FFDE jsr $505c.l */
    if (sKk_00505C(m, r) < 0) return -1;
    push_long(m, r, 0x0003FFE8u);                                  /* 0x03FFE4 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) return -1;
    push_long(m, r, 0x0003FFECu);                                  /* 0x03FFE8 jsr $262a.w */
    if (sKk_00262A(m, r) < 0) return -1;
    push_long(m, r, 0x0003FFF0u);                                  /* 0x03FFEC jsr $268e.w */
    if (Kk_00268E(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                      /* 0x03FFF0 move.w #$1, -(a7) */
    push_long(m, r, 0x0003FFF8u);                                  /* 0x03FFF4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_03FFF8:
    r->a[7] += 2u;                                                 /* 0x03FFF8 addq.l #$2, a7 */
    push_long(m, r, 0x0003FFFEu);                                  /* 0x03FFFA jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) return -1;
    push_long(m, r, 0x00040004u);                                  /* 0x03FFFE jsr $55d4.l */
    if (Kk_0055D4(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                      /* 0x040004 move.w #$1, -(a7) */
    push_long(m, r, 0x0004000Cu);                                  /* 0x040008 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_04000C:
    r->a[7] += 2u;                                                 /* 0x04000C addq.l #$2, a7 */
    wr8(m, a5 + 0x45B4u, 0u);                                      /* 0x04000E sf.b $45b4(a5) */
    push_long(m, r, 0x00040016u);                                  /* 0x040012 jsr $3f374(pc) */
    if (sKk_03F374(m, r) < 0) return -1;
    push_long(m, r, 0x0004001Cu);                                  /* 0x040016 jsr $50682.l */
    r->pc = 0x00050682u;
    if (Kk_050682(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    /* 0x04001C..0x040034 (not counted: impossible, 050682 always yields) */
    return -1;

L_040038:
    r->a[7] += 2u;                                                 /* 0x040038 addq.l #$2, a7 */
    wr8(m, a5 + 0x45B6u, 0xFFu);                                   /* 0x04003A st.b $45b6(a5) */
    r->pc = 0x0004003Eu;                                           /* 0x04003E rts */
    return 0;
}
