/* ROM 0x03FFDC: task-body cleanup sequence after 0x000B56; deactivates gameplay tasks via 0x00505C, resets tilemap/sprite/scroll state via 0x0026BA/0x00262A/0x00268E, yields at 0x000A86, then calls 0x0003D2/0x0055D4 and yields again. */
#include "kk_auto.h"

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    r->d[0] = set_word(r->d[0], 0xFE00u);                          /* 0x0025CA move.w #$fe00, d0 */
    r->d[1] >>= 1;                                                 /* 0x0025CE lsr.l #$1, d1 */
    cnt = (uint16_t)((uint16_t)r->d[1] - 1u);                      /* 0x0025D0 subq.w #$1, d1 */
    do {
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0xFE00u));  /* 0x0025D2 and.w d0, (a0)+ */
        r->a[0] += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0025D4 dbra d1, $25d2 */
    } while (cnt != 0xFFFFu);
    r->d[1] = set_word(r->d[1], cnt);
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* ROM 0x0024D6: clear 0x1000 bytes at 0x610000 and fill 0x200 bytes at 0x62A000 with 0x003F. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear 0x1000 bytes at 0x611000 and fill 0x200 bytes at 0x62A200 with 0x003F. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear 0x1000 bytes at 0x612000, fill 0x62A400 with 0x3F, mask 0x624400, fill 0x628400+(A5-0x7EF8) with 0x80. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000, d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f, d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200, d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    if (sKk_0025CA(m, r) < 0) {
        return -1;
    }
    r->a[0] = (uint32_t)((int32_t)0x00628400u + (int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0, d1 */
    return Kk_001FC6(m, r);                                        /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x00262A: clear tilemap/layer buffers via 0x0024D6, 0x0024FE, 0x002526, 0x002578, 0x0025DA. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);                                  /* 0x00262A jsr $24d6(pc) */
    if (sKk_0024D6(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00002632u);                                  /* 0x00262E jsr $24fe(pc) */
    if (sKk_0024FE(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00002636u);                                  /* 0x002632 jsr $2526(pc) */
    if (sKk_002526(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Au);                                  /* 0x002636 jsr $2578(pc) */
    if (Kk_002578(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000263Eu);                                  /* 0x00263A jsr $25da(pc) */
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c -> rts */
    return 0;
}

/* ROM 0x00505C: deactivate gameplay tasks and lock persistent tasks, then call 0x00276A. */
static int sKk_00505C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t id;
        uint8_t is_b98;
        uint32_t ret;
    } calls[] = {
        { 0x03u, 0u, 0x00005064u }, { 0x04u, 0u, 0x0000506Eu },
        { 0x06u, 0u, 0x00005078u }, { 0x07u, 0u, 0x00005082u },
        { 0x08u, 0u, 0x0000508Cu }, { 0x0Au, 0u, 0x00005096u },
        { 0x0Bu, 0u, 0x000050A0u }, { 0x0Cu, 1u, 0x000050AAu },
        { 0x0Du, 1u, 0x000050B4u }, { 0x0Eu, 0u, 0x000050BEu },
        { 0x10u, 0u, 0x000050C8u }, { 0x1Du, 0u, 0x000050D2u },
        { 0x1Eu, 0u, 0x000050DCu }, { 0x28u, 0u, 0x000050E6u },
        { 0x29u, 0u, 0x000050F0u }, { 0x2Du, 0u, 0x000050FAu },
        { 0x2Eu, 0u, 0x00005104u }, { 0x2Fu, 0u, 0x0000510Eu },
        { 0x30u, 0u, 0x00005118u }, { 0x31u, 0u, 0x00005122u },
        { 0x32u, 0u, 0x0000512Cu }, { 0x33u, 0u, 0x00005136u },
        { 0x34u, 0u, 0x00005140u }, { 0x35u, 0u, 0x0000514Au },
        { 0x36u, 0u, 0x00005154u }, { 0x37u, 0u, 0x0000515Eu },
        { 0x38u, 0u, 0x00005168u }, { 0x3Eu, 0u, 0x00005172u },
        { 0x4Au, 0u, 0x0000517Cu }, { 0x4Eu, 1u, 0x00005186u },
        { 0x4Bu, 1u, 0x00005190u }, { 0x52u, 1u, 0x0000519Au },
        { 0x53u, 1u, 0x000051A4u }, { 0x54u, 1u, 0x000051AEu },
        { 0x57u, 1u, 0x000051B8u }, { 0x58u, 0u, 0x000051C2u },
        { 0x59u, 0u, 0x000051CCu }, { 0x5Au, 1u, 0x000051D6u },
        { 0x5Du, 0u, 0x000051E0u }, { 0x5Eu, 0u, 0x000051EAu },
        { 0x60u, 0u, 0x000051F4u }, { 0x65u, 0u, 0x000051FEu },
        { 0x6Au, 0u, 0x00005208u }, { 0x6Bu, 0u, 0x00005212u },
        { 0x6Cu, 0u, 0x0000521Cu },
    };
    unsigned i;

    for (i = 0; i < sizeof(calls) / sizeof(calls[0]); i++) {       /* 0x00505C..0x00521C */
        push_word(m, r, calls[i].id);
        push_long(m, r, calls[i].ret);
        if ((calls[i].is_b98 ? Kk_000B98(m, r) : Kk_000B56(m, r)) < 0) {
            return -1;
        }
        r->a[7] += 2u;
    }

    push_long(m, r, 0x00005224u);                                  /* 0x00521E jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x005224 rts */
    return 0;
}

int Kk_03FFDC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003FFDCu:
        goto L_03FFDC;
    case 0x0003FFF8u:
        goto L_03FFF8;
    default:
        return -1;
    }

L_03FFDC:
    r->a[7] += 2u;                                                 /* 0x03FFDC addq.l #$2, a7 */
    push_long(m, r, 0x0003FFE4u);                                  /* 0x03FFDE jsr $505c.l */
    if (sKk_00505C(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003FFE8u);                                  /* 0x03FFE4 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003FFECu);                                  /* 0x03FFE8 jsr $262a.w */
    if (sKk_00262A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0003FFF0u);                                  /* 0x03FFEC jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x03FFF0 move.w #$1, -(a7) */
    push_long(m, r, 0x0003FFF8u);                                  /* 0x03FFF4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_03FFF8:
    /* 0x03FFF8..0x04000C (not run in this copy, not counted here: validated in another file) */
    r->a[7] += 2u;                                                 /* 0x03FFF8 addq.l #$2, a7 */
    push_long(m, r, 0x0003FFFEu);                                  /* 0x03FFFA jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00040004u);                                  /* 0x03FFFE jsr $55d4.l */
    if (Kk_0055D4(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x040004 move.w #$1, -(a7) */
    push_long(m, r, 0x0004000Cu);                                  /* 0x040008 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
