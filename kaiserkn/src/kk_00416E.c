/* ROM 0x00416E: set transition flag A5+0x13C8, set fade counters D7=0xB3/D6=0x3B, and call 0x004F78 to display counter hex byte in text VRAM via 0x002362 and yield 1 frame via jsr $A86. */
#include "kk_auto.h"

/* ROM 0x002362: write 2 ASCII hex digits of D0.b (with high byte of D6.w) backwards to -(A0). */
static void sKk_002362(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5w = 1u;                                             /* 0x002366 move.w #$1, d5 */
    uint32_t d4 = r->d[0];                                         /* 0x00236A move.l d0, d4 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];

    r->a[7] -= 8u;                                                 /* 0x002362 movem.l d4-d5, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);

    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(((d4 & 0xFFFFu) << 8) | ((d4 & 0xFFFFu) >> 8)); /* 0x00236C..0x00236E rol.w #$8, d4 ; bra.b $237a */
    for (;;) {
        uint16_t d4w = (uint16_t)d4;
        uint8_t ch;
        d4w = (uint16_t)((d4w << 4) | (d4w >> 12));                /* 0x00237A rol.w #$4, d4 */
        d4 = (d4 & 0xFFFF0000u) | d4w;
        ch = (uint8_t)((d4w & 0x0Fu) + 0x30u);                     /* 0x00237C..0x002382 */
        if (ch >= 0x3Au) {                                         /* 0x002386..0x00238C cmpi.b #$3a, d6 ; bcs.b $238e ; addq.b #$7, d6 */
            ch = (uint8_t)(ch + 7u);
        }
        d6 = (d6 & 0xFFFFFF00u) | ch;
        a0 -= 2u;                                                  /* 0x00238E move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
        d5w = (uint16_t)(d5w - 1u);                                /* 0x002390 dbra d5, $237a */
        if (d5w == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = d6;
    r->a[0] = a0;
    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002394 movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x002398 rts */
}

/* ROM 0x004F78: first iteration of fade wait loop (optionally calling Kk_00A878), writes (D7+D6+2).b as 2 hex digits at 0x61C39A, then yields 1 frame via jsr $A86. */
static int sKk_004F78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if (rd16(m, a5 - 0x1E8Cu) != 0u) {                             /* 0x004F78..0x004F7C tst.w -$1e8c(a5) ; beq.b $4f84 */
        /* 0x004F7E (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00004F84u);
        if (Kk_00A878(m, r) < 0) {
            return -1;
        }
    }

    d0w = (uint16_t)((uint16_t)r->d[7] + (uint16_t)r->d[6] + 2u);  /* 0x004F84..0x004F88 */
    r->d[0] = set_word(r->d[0], d0w);

    r->a[7] -= 8u;                                                 /* 0x004F8A movem.l d6/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    r->d[6] = set_word(r->d[6], 0x8F00u);                          /* 0x004F8E move.w #$8f00, d6 */
    r->a[0] = 0x0061C39Au;                                         /* 0x004F92 lea.l $61c39a.l, a0 */
    push_long(m, r, 0x00004F9Cu);                                  /* 0x004F98 jsr $2362.w */
    sKk_002362(m, r);

    r->d[6] = rd32(m, r->a[7] + 0u);                               /* 0x004F9C movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    push_word(m, r, 0x0001u);                                      /* 0x004FA0 move.w #$1, -(a7) */
    push_long(m, r, 0x00004FA8u);                                  /* 0x004FA4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_00416E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x13C8u, 0xFFu);                                   /* 0x00416E st.b $13c8(a5) */
    r->d[7] = set_word(r->d[7], 0x00B3u);                          /* 0x004172 move.w #$b3, d7 */
    r->d[6] = set_word(r->d[6], 0x003Bu);                          /* 0x004176 move.w #$3b, d6 */
    push_long(m, r, 0x0000417Eu);                                  /* 0x00417A jsr $4f78(pc) */
    return sKk_004F78(m, r);
}
