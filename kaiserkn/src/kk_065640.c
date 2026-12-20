/* ROM 0x065640: select layer entry from table (A0 + (D0&0xFF)*10), optionally clear layer VRAM, and draw tilemap via 0x003FBE/0x003F94 */
#include "kk_auto.h"

/* ROM 0x0025CA: mask words at A0 with 0xFE00 for D1 bytes (D1>>1 words) */
static int kk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    /* 0x0025CA: move.w #$fe00, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFE00u;
    /* 0x0025CE: lsr.l #1, d1 */
    r->d[1] >>= 1;
    /* 0x0025D0: subq.w #1, d1 */
    cnt = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);
    /* 0x0025D2: and.w d0, (a0)+ ; 0x0025D4: dbra d1, $25d2 */
    for (;;) {
        uint16_t v = rd16(m, r->a[0]);
        wr16(m, r->a[0], (uint16_t)(v & (r->d[0] & 0xFFFFu)));
        r->a[0] += 2u;
        if (cnt == 0u) {
            break;
        }
        cnt--;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    /* 0x0025D8: rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0024D6: clear tilemap layer 0 ($610000) and fill $62A000 with $003F */
static int kk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0024D6: lea.l $610000.l, a0 */
    r->a[0] = 0x00610000u;
    /* 0x0024DC: move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x0024E2: jsr $1fc4.l */
    push_long(m, r, 0x0024E8u);
    Kk_001FC4(m, r);
    /* 0x0024E8: lea.l $62a000.l, a0 */
    r->a[0] = 0x0062A000u;
    /* 0x0024EE: move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x0024F4: move.w #$3f, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Fu;
    /* 0x0024F8: jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* ROM 0x0024FE: clear tilemap layer 1 ($611000) and fill $62A200 with $003F */
static int kk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0024FE: lea.l $611000.l, a0 */
    r->a[0] = 0x00611000u;
    /* 0x002504: move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x00250A: jsr $1fc4.l */
    push_long(m, r, 0x002510u);
    Kk_001FC4(m, r);
    /* 0x002510: lea.l $62a200.l, a0 */
    r->a[0] = 0x0062A200u;
    /* 0x002516: move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x00251C: move.w #$3f, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Fu;
    /* 0x002520: jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* ROM 0x002526: clear tilemap layer 2 ($612000) and related row/scroll buffers */
static int kk_002526(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002526: lea.l $612000.l, a0 */
    r->a[0] = 0x00612000u;
    /* 0x00252C: move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x002532: jsr $1fc4.l */
    push_long(m, r, 0x002538u);
    Kk_001FC4(m, r);
    /* 0x002538: lea.l $62a400.l, a0 */
    r->a[0] = 0x0062A400u;
    /* 0x00253E: move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x002544: move.w #$3f, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Fu;
    /* 0x002548: jsr $1fc6.l */
    push_long(m, r, 0x00254Eu);
    Kk_001FC6(m, r);
    /* 0x00254E: lea.l $624400.l, a0 */
    r->a[0] = 0x00624400u;
    /* 0x002554: move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x00255A: jsr $25ca(pc) */
    push_long(m, r, 0x00255Eu);
    kk_0025CA(m, r);
    /* 0x00255E: lea.l $628400.l, a0 */
    r->a[0] = 0x00628400u;
    /* 0x002564: adda.w -$7ef8(a5), a0 */
    r->a[0] = (uint32_t)((int32_t)r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    /* 0x002568: move.w #$80, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0080u;
    /* 0x00256C: move.l #$1c0, d1 */
    r->d[1] = 0x000001C0u;
    /* 0x002572: jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

int Kk_065640(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1_w;
    uint32_t off;
    uint32_t layer;
    uint32_t handler;

    /* 0x065640: movem.l d0-d1/a0-a1, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x065644: move.w d0, d1 */
    d1_w = r->d[0] & 0xFFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;

    /* 0x065646: andi.w #$ff, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);

    /* 0x06564A: muls.w #$a, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 10);

    /* 0x06564E: adda.w d0, a0 */
    r->a[0] = (uint32_t)((int32_t)r->a[0] + (int16_t)(r->d[0] & 0xFFFFu));

    /* 0x065650: tst.w d1 ; 0x065652: bmi.b $6566c */
    if ((d1_w & 0x8000u) == 0u) {
        /* 0x065654: move.b (a0), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]);
        /* 0x065656: andi.w #$ff, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
        /* 0x06565A: add.w d0, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (((r->d[0] & 0xFFFFu) << 1) & 0xFFFFu);
        /* 0x06565C: add.w d0, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (((r->d[0] & 0xFFFFu) << 1) & 0xFFFFu);
        /* 0x06565E: movea.l $656ba(pc, d0.w), a1 */
        off = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
        handler = rd32(m, 0x0656BAu + off);
        r->a[1] = handler;
        /* 0x065662: movem.l a0, -(a7) */
        push_long(m, r, r->a[0]);
        /* 0x065666: jsr (a1) */
        push_long(m, r, 0x065668u);
        switch (handler) {
        case 0x000024D6u:
            kk_0024D6(m, r);
            break;
        case 0x000024FEu:
            kk_0024FE(m, r);
            break;
        case 0x00002526u:
            kk_002526(m, r);
            break;
        case 0x00002578u:
            Kk_002578(m, r);
            break;
        default:
            return -1;
        }
        /* 0x065668: movem.l (a7)+, a0 */
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }

    /* 0x06566C: lea.l $610000.l, a1 */
    r->a[1] = 0x00610000u;
    /* 0x065672: move.b (a0), d0 */
    layer = rd8(m, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | layer;
    /* 0x065674: andi.w #$ff, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    /* 0x065678: muls.w #$1000, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 0x1000);
    /* 0x06567C: adda.w d0, a1 */
    r->a[1] = (uint32_t)((int32_t)r->a[1] + (int16_t)(r->d[0] & 0xFFFFu));
    /* 0x06567E: move.w $2(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[0] + 2u);
    /* 0x065682: move.w d0, -(a7) */
    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu));
    /* 0x065684: moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x065686: move.w $4(a0), d0 */
    r->d[0] = rd16(m, r->a[0] + 4u);
    /* 0x06568A: adda.w d0, a1 */
    r->a[1] = (uint32_t)((int32_t)r->a[1] + (int16_t)(r->d[0] & 0xFFFFu));
    /* 0x06568C: move.l a1, -(a7) */
    push_long(m, r, r->a[1]);
    /* 0x06568E: move.l $6(a0), d0 */
    r->d[0] = rd32(m, r->a[0] + 6u);
    /* 0x065692: move.l d0, -(a7) */
    push_long(m, r, r->d[0]);

    /* 0x065694: tst.b $1(a0) ; 0x065698: bne.b $656aa */
    if (rd8(m, r->a[0] + 1u) == 0u) {
        /* 0x06569A: jsr $3fbe.l */
        push_long(m, r, 0x0656A0u);
        Kk_003FBE(m, r);
        /* 0x0656A0: lea.l $a(a7), a7 */
        r->a[7] += 10u;
    } else {
        /* 0x0656AA: jsr $3f94.l */
        push_long(m, r, 0x0656B0u);
        Kk_003F94(m, r);
        /* 0x0656B0: lea.l $a(a7), a7 */
        r->a[7] += 10u;
    }

    /* 0x0656A4/0x0656B4: movem.l (a7)+, d0-d1/a0-a1 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x0656A8/0x0656B8: rts */
    r->a[7] += 4u;
    return 0;
}
