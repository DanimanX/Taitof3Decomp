/* ROM 0x0140CA: fighter move code reached through the jump table at 0x013AA6: one entry per handler: 0x0140CA
 * (animation 0x24/0x1A, sound 0xAB), 0x014114 (animation 0x25/0x1B, sound 0xAC). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x007A58: check whether the grounded opponent can be thrown. */
static int check_ground_throw(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_0140CA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x014114u: goto L_014114;
    default: goto L_0140CA;
    }
L_0140CA:
    push_long(m, r, 0x0140CEu);                                        /* 0x0140CA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0140E0;             /* 0x0140CE..0x0140D4 btst.b #$5, $1(a2) ; beq.b $140e0 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0140D6..0x0140DC bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_0140E0:
    if (play_sound(m, r, 0xABu, 0x0140EEu) < 0) return -1;             /* 0x0140E0..0x0140EE jsr $7c16.l, sound 0xAB */
    push_long(m, r, 0x0140F6u);                                        /* 0x0140F2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x0140FAu);                                        /* 0x0140F6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4E) goto L_01410A;             /* 0x0140FA..0x0140FE cmpi.w #$4e, d0 ; ble.b $1410a */
    wr16(m, a2 + 0x5Au, 0x0024u);                                      /* 0x014100..0x014106 move.w #$24, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01410A:
    wr16(m, a2 + 0x5Au, 0x001Au);                                      /* 0x01410A..0x014110 move.w #$1a, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_014114:
    push_long(m, r, 0x014118u);                                        /* 0x014114 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01412A;             /* 0x014118..0x01411E btst.b #$5, $1(a2) ; beq.b $1412a */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x014120..0x014126 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_01412A:
    push_long(m, r, 0x01412Eu);                                        /* 0x01412A jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x3E) goto L_014142;              /* 0x01412E..0x014132 cmpi.w #$3e, d0 ; bgt.b $14142 */
    r->d[0] = 0xDu;                                                    /* 0x014134 moveq #$d, d0 */
    r->d[1] = 0x1u;                                                    /* 0x014136 moveq #$1, d1 */
    push_long(m, r, 0x01413Cu);                                        /* 0x014138 jsr $7a58.w */
    if (check_ground_throw(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x0149E8u; return 0; } /* 0x01413C..0x01413E tst.w d0 ; bpl.w $149e8 */
L_014142:
    if (play_sound(m, r, 0xACu, 0x014150u) < 0) return -1;             /* 0x014142..0x014150 jsr $7c16.l, sound 0xAC */
    push_long(m, r, 0x014158u);                                        /* 0x014154 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01415Cu);                                        /* 0x014158 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x4E) goto L_01416C;             /* 0x01415C..0x014160 cmpi.w #$4e, d0 ; ble.b $1416c */
    wr16(m, a2 + 0x5Au, 0x0025u);                                      /* 0x014162..0x014168 move.w #$25, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01416C:
    wr16(m, a2 + 0x5Au, 0x001Bu);                                      /* 0x01416C..0x014172 move.w #$1b, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
}
