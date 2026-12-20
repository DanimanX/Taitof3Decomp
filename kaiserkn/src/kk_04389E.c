/* ROM 0x04389E: task segment; animated zoom/flash sequence calling 0x043940 and palette fades 0x0028AA/0x0027FA. */
#include "kk_auto.h"

int Kk_04389E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d4w;

    switch (r->pc) {
    case 0x04389Eu:
        goto L_04389E;
    case 0x0438ACu:
        goto L_0438AC;
    case 0x0438BCu:
        goto L_0438BC;
    case 0x0438ECu:
        goto L_0438EC;
    case 0x0438FCu:
        goto L_0438FC;
    case 0x04390Eu:
        goto L_04390E;
    case 0x04392Eu:
        goto L_04392E;
    default:
        return -1;
    }

L_04389E:
    r->d[4] = 0x00004060u;                                         /* 0x04389E move.l #$4060,d4 */

L_0438A4:
    push_word(m, r, 1u);                                           /* 0x0438A4 move.w #$1,-(a7) */
    push_long(m, r, 0x000438ACu);                                  /* 0x0438A8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0438AC:
    r->a[7] += 2u;                                                 /* 0x0438AC addq.l #$2,a7 */
    wr16(m, a5 - 0x7EECu, 0x0100u);                                /* 0x0438AE move.w #$100,-$7eec(a5) */
    push_word(m, r, 1u);                                           /* 0x0438B4 move.w #$1,-(a7) */
    push_long(m, r, 0x000438BCu);                                  /* 0x0438B8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0438BC:
    r->a[7] += 2u;                                                 /* 0x0438BC addq.l #$2,a7 */
    d4w = (uint16_t)(r->d[4] + 0xFC02u);                           /* 0x0438BE addi.w #$fc02,d4 */
    r->d[4] = set_word(r->d[4], d4w);
    push_long(m, r, 0x000438C6u);                                  /* 0x0438C2 jsr $43940(pc) */
    if (Kk_043940(m, r) != 0) return -1;
    if ((uint16_t)r->d[4] != 0x0080u) {                            /* 0x0438C6 cmpi.w #$80,d4 ; bne.b $438a4 */
        goto L_0438A4;
    }

    /* 0x0438CC..0x0438E8 (no capture reaches it yet, not counted) */
    r->d[1] = 0xFF060020u;                                         /* 0x0438CC move.l #$ff060020,d1 */
    r->d[0] = 0x0C60001Fu;                                         /* 0x0438D2 move.l #$0c60001f,d0 */
    r->a[0] = 0x000A2F80u;                                         /* 0x0438D8 lea.l $a2f80.l,a0 */
    push_long(m, r, 0x000438E2u);                                  /* 0x0438DE jsr $28aa.w */
    if (Kk_0028AA(m, r) != 0) return -1;
    r->d[4] = 0x00000007u;                                         /* 0x0438E2 moveq #$7,d4 */

L_0438E4:
    /* 0x0438E4..0x0438E8 (no capture reaches it yet, not counted) */
    push_word(m, r, 1u);                                           /* 0x0438E4 move.w #$1,-(a7) */
    push_long(m, r, 0x000438ECu);                                  /* 0x0438E8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0438EC:
    /* 0x0438EC..0x0438F8 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x0438EC addq.l #$2,a7 */
    wr16(m, a5 - 0x7EECu, 0x0100u);                                /* 0x0438EE move.w #$100,-$7eec(a5) */
    push_word(m, r, 1u);                                           /* 0x0438F4 move.w #$1,-(a7) */
    push_long(m, r, 0x000438FCu);                                  /* 0x0438F8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0438FC:
    /* 0x0438FC..0x04390A (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x0438FC addq.l #$2,a7 */
    wr16(m, a5 - 0x7EECu, 0u);                                     /* 0x0438FE clr.w -$7eec(a5) */
    d4w = (uint16_t)(r->d[4] - 1u);                                /* 0x043902 dbra d4,$438e4 */
    r->d[4] = set_word(r->d[4], d4w);
    if (d4w != 0xFFFFu) {
        goto L_0438E4;
    }

L_043906:
    /* 0x043906..0x04390A (no capture reaches it yet, not counted) */
    push_word(m, r, 0x000Fu);                                      /* 0x043906 move.w #$f,-(a7) */
    push_long(m, r, 0x0004390Eu);                                  /* 0x04390A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04390E:
    /* 0x04390E..0x04392A (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x04390E addq.l #$2,a7 */
    r->d[1] = 0xFF040010u;                                         /* 0x043910 move.l #$ff040010,d1 */
    r->d[0] = 0x0C60001Fu;                                         /* 0x043916 move.l #$0c60001f,d0 */
    r->a[0] = 0x000A2F80u;                                         /* 0x04391C lea.l $a2f80.l,a0 */
    push_long(m, r, 0x00043926u);                                  /* 0x043922 jsr $28aa.w */
    if (Kk_0028AA(m, r) != 0) return -1;
    push_word(m, r, 0x0019u);                                      /* 0x043926 move.w #$19,-(a7) */
    push_long(m, r, 0x0004392Eu);                                  /* 0x04392A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04392E:
    /* 0x04392E..0x04393E (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x04392E addq.l #$2,a7 */
    r->d[0] = 0x0C60001Fu;                                         /* 0x043930 move.l #$0c60001f,d0 */
    r->a[0] = 0x0003EF6Cu;                                         /* 0x043936 lea.l $3ef6c(pc),a0 */
    push_long(m, r, 0x0004393Eu);                                  /* 0x04393A jsr $27fa.w */
    if (Kk_0027FA(m, r) != 0) return -1;
    goto L_043906;                                                 /* 0x04393E bra.b $43906 */
}
