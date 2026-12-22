/* ROM 0x047D60: reset stage scroll/parallax buffers via 0x047AFE and Kk_047B08, fill 128-entry perspective scale table at A5+0x5694..0x5792 from *(A6), and initialize stage table via Kk_04D3C0.
 * ROM 0x047DA8: Ghidra's separate entry for the rts after the jsr $4d3c0 inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x047AFE: disarm slot tick to 0x047AE0 and fill 0x110 words at A5+0x4E14 with 0x0080 and A5+0x5254 with 0x003F. */
static int sKk_047AFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x4E14u;                                    /* 0x047AFE lea.l $4e14(a5),a0 */
    uint32_t a1 = a5 + 0x5254u;                                    /* 0x047B02 lea.l $5254(a5),a1 ; 0x047B06 bra.b $47b10 */
    uint32_t d0 = 0x00800080u;                                     /* 0x047B18 move.l #$800080,d0 */
    uint32_t d1 = 0x003F003Fu;                                     /* 0x047B1E move.l #$3f003f,d1 */
    uint16_t d2w;

    wr32(m, r->a[2] - 0x0Cu, 0x00047AE0u);                         /* 0x047B10 move.l #$47ae0,-$c(a2) */
    if ((int16_t)rd16(m, a5 - 0x7EFAu) >= 0) {                     /* 0x047B24..0x047B28 tst.w -$7efa(a5) ; bmi.b $47b2e */
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x047B2A swap d0 */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x047B2C swap d1 */
    }

    d2w = 0x010Fu;                                                 /* 0x047B2E move.w #$10f,d2 */
    for (;;) {
        wr16(m, a0, (uint16_t)d0);                                 /* 0x047B32 move.w d0,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)d1);                                 /* 0x047B34 move.w d1,(a1)+ */
        a1 += 2u;
        d2w = (uint16_t)(d2w - 1u);                                /* 0x047B36 dbra d2,$47b32 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                                 /* 0x047B3A rts */
    return 0;
}

int Kk_047D60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a6, a0, a1;
    uint32_t d0, d1;
    uint16_t d0w, d2w;

    push_long(m, r, 0x00047D64u);                                  /* 0x047D60 jsr $47afe(pc) */
    sKk_047AFE(m, r);

    push_long(m, r, 0x00047D68u);                                  /* 0x047D64 jsr $47b08(pc) */
    if (Kk_047B08(m, r) < 0) {
        return -1;
    }

    a6 = rd32(m, a2 - 8u);                                         /* 0x047D68 movea.l -$8(a2),a6 */
    r->a[6] = a6;
    d0w = rd16(m, a6);                                             /* 0x047D6C move.w (a6),d0 */
    wr16(m, a5 + 0x5794u, d0w);                                    /* 0x047D6E move.w d0,$5794(a5) */
    d0w = (uint16_t)(-(int16_t)d0w + 0x0080);                      /* 0x047D72..0x047D74 neg.w d0 ; addi.w #$80,d0 */
    d0 = (uint32_t)(int32_t)(int16_t)d0w;                          /* 0x047D78 ext.l d0 */
    d1 = 0x10000000u;                                              /* 0x047D7A..0x047D80 move.w #$1000,d1 ; swap d1 ; clr.w d1 */
    if (d0 != 0u) {
        d1 /= d0;                                                  /* 0x047D82 divu.l d0,d1 */
    }
    d0 = d1;                                                       /* 0x047D86 move.l d1,d0 */
    d2w = 0x007Fu;                                                 /* 0x047D88 moveq #$7f,d2 */
    a0 = a5 + 0x5794u;                                             /* 0x047D8A lea.l $5794(a5),a0 */
    for (;;) {
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x047D8E swap d0 */
        a0 -= 2u;                                                  /* 0x047D90 move.w d0,-(a0) */
        wr16(m, a0, (uint16_t)d0);
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x047D92 swap d0 */
        d0 += d1;                                                  /* 0x047D94 add.l d1,d0 */
        d2w = (uint16_t)(d2w - 1u);                                /* 0x047D96 dbra d2,$47d8e */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (uint32_t)d2w;

    a0 = a6 + 8u;                                                  /* 0x047D9A lea.l $8(a6),a0 */
    a1 = rd32(m, a6 + 4u);                                         /* 0x047D9E movea.l $4(a6),a1 */
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x00047DA8u);                                  /* 0x047DA2 jsr $4d3c0.l */
    if (Kk_04D3C0(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x047DA8 rts */
    return 0;
}
