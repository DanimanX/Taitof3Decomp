/* ROM 0x01BAF0: fighter attack-state trigger (check bit7/bit5, range <= 0x3E check via 0x007A58, play SFX 0x6A/0xAD, face target via 0x0076F0, select action 0x21 or 0x17, exit to 0x005B72/0x01B8B8/0x01BDDA). */
#include "kk_auto.h"

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int s_007a58(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_01BAF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x01BAFAu) goto L_01BAFA;
    if ((rd8(m, a2 + 0x00u) & 0x80u) != 0u) {                      /* 0x01BAF0..0x01BAF6 btst.b #$7, $0(a2) ; bne.w $1bdda */
        r->pc = 0x0001BDDAu;
        return 0;
    }

L_01BAFA:
    push_long(m, r, 0x0001BAFEu);                                  /* 0x01BAFA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;

    if ((rd8(m, a2 + 0x01u) & 0x20u) != 0u) {                      /* 0x01BAFE..0x01BB04 btst.b #$5, $1(a2) ; beq.b $1bb10 */
        wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & ~0x20u)); /* 0x01BB06 bclr.b #$5, $1(a2) */
        r->pc = 0x0001B8B8u;                                       /* 0x01BB0C bra.w $1b8b8 */
        return 0;
    }

    push_long(m, r, 0x0001BB14u);                                  /* 0x01BB10 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;

    if ((int16_t)(uint16_t)r->d[0] <= 0x003E) {                    /* 0x01BB14..0x01BB18 cmpi.w #$3e, d0 ; bgt.b $1bb28 */
        r->d[0] = 0x00000020u;                                     /* 0x01BB1A moveq #$20, d0 */
        r->d[1] = 0x00000000u;                                     /* 0x01BB1C moveq #$0, d1 */
        push_long(m, r, 0x0001BB22u);                              /* 0x01BB1E jsr $7a58.w */
        if (s_007a58(m, r) < 0) return -1;
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x01BB22..0x01BB24 tst.w d0 ; bpl.w $1c460 */
            r->pc = 0x0001C460u;
            return 0;
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x01BB28 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x006Au);                          /* 0x01BB2C move.w #$6a, d0 */
    push_long(m, r, 0x0001BB36u);                                  /* 0x01BB30 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01BB36 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01BB3A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x01BB3E move.w #$ad, d0 */
    push_long(m, r, 0x0001BB48u);                                  /* 0x01BB42 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01BB48 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0001BB50u);                                  /* 0x01BB4C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;

    push_long(m, r, 0x0001BB54u);                                  /* 0x01BB50 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;

    if ((int16_t)(uint16_t)r->d[0] > 0x002A) {                     /* 0x01BB54..0x01BB58 cmpi.w #$2a, d0 ; ble.b $1bb64 */
        wr16(m, a2 + 0x5Au, 0x0021u);                              /* 0x01BB5A move.w #$21, $5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0017u);                              /* 0x01BB64 move.w #$17, $5a(a2) */
    }
    r->pc = 0x00005B72u;                                           /* 0x01BB60 / 0x01BB6A jmp $5b72.w */
    return 0;
}
