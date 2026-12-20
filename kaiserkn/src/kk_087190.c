/* ROM 0x087190: ending sequence task entry; clears layers/scroll, fills 0x626200 table, calls 0x029DA8, spawns 0x086ACE task, and yields via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x0024D6: clear tilemap/VRAM at 0x610000 and palette/scroll RAM at 0x62A000. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear tilemap/VRAM at 0x611000 and RAM at 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x0025CA: mask words at A0 with 0xFE00 for D1/2 words. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w = 0xFE00u;                                        /* 0x0025CA move.w #$fe00,d0 */
    uint16_t d1w = (uint16_t)((r->d[1] >> 1) - 1u);                /* 0x0025CE..0x0025D0 lsr.l #$1,d1 ; subq.w #$1,d1 */
    r->d[0] = set_word(r->d[0], d0w);
    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & d0w));                /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
    } while (d1w-- != 0u);                                         /* 0x0025D4 dbra d1,$25d2 */
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* ROM 0x002526: clear tilemap/VRAM at 0x612000 and associated RAM ranges. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000,d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f,d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200,d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    sKk_0025CA(m, r);
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80,d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0,d1 */
    return Kk_001FC6(m, r);                                        /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x00262A: clear all tilemaps and playfield control RAM. */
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
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c ; 0x00265C rts */
    return 0;
}

int Kk_087190(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a5 = r->a[5];
    uint16_t d1w;

    if (r->pc != 0x00087190u) {
        /* 0x0871E6..0x087270 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x00087194u);                                  /* 0x087190 jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 - 0x7EA0u, 0u);                                      /* 0x087194 sf.b -$7ea0(a5) */
    push_long(m, r, 0x0008719Cu);                                  /* 0x087198 jsr $262a.w */
    if (sKk_00262A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000871A0u);                                  /* 0x08719C jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000871A4u);                                  /* 0x0871A0 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }
    r->d[0] = 0x00F000F0u;                                         /* 0x0871A4 move.l #$f000f0,d0 */
    d1w = 0x006Fu;                                                 /* 0x0871AA move.w #$6f,d1 */
    a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x0871AE..0x0871B4 */
    do {
        wr32(m, a0, 0x00F000F0u);                                  /* 0x0871B8 move.l d0,(a0)+ */
        a0 += 4u;
    } while (d1w-- != 0u);                                         /* 0x0871BA dbra d1,$871b8 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[0] = 0x00620400u;                                         /* 0x0871BE lea.l $620400.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                          /* 0x0871C4 move.w #$2,d0 */
    push_long(m, r, 0x000871CEu);                                  /* 0x0871C8 jsr $29da8.l */
    if (Kk_029DA8(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00086ACEu);                                  /* 0x0871CE move.l #$86ace,-(a7) */
    push_word(m, r, 0x0014u);                                      /* 0x0871D4 move.w #$14,-(a7) */
    push_long(m, r, 0x000871DCu);                                  /* 0x0871D8 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x0871DC addq.l #$6,a7 */
    push_word(m, r, 0x0001u);                                      /* 0x0871DE move.w #$1,-(a7) */
    push_long(m, r, 0x000871E6u);                                  /* 0x0871E2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
