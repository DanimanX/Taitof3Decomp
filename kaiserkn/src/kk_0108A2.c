/* ROM 0x0108A2: airborne fighter attack state (bit 7 of A2+0): check AI via Kk_0074EE, cancel to 0x0103D4 if bit 5 of A2+1 is set, else play sound 0xAF via Kk_007C16, pick animation 0x33 (A2+0x34 == 0) or 0x3D (!= 0), and tail-jump to 0x005C9A. */
#include "kk_auto.h"

/* ROM 0x005CD6: initialize airborne attack state A2 via Kk_0066D0 and wait in Kk_0066DE. */
static int sKk_005CD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00005CDAu);                                  /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005CDA bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005CE4 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005CEA clr.w $54(a2) */
    push_long(m, r, 0x005D0Au);                                    /* 0x005CEE bra.b $5d06 ; 0x005D06 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x005D0A */
    return Kk_01558E(m, r);                                        /* the script is finished: the loop goes on at 0x005D0A, in 01558E */
}

int Kk_0108A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x005C9Au) goto L_005C9A;
    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x0108A2..0x0108A4 tst.b (a2) ; bpl.w $105c0 */
        return Kk_0105C0(m, r);                                    /* grounded version (own file, own captures) */
    }

    push_long(m, r, 0x000108ACu);                                  /* 0x0108A8 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x0108AC..0x0108B2 btst.b #$5, $1(a2) ; beq.b $108be */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x0108B4 bclr.b #$5, $1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x0108BA bra.w $103d4 (F3_EXIT=0103D4, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x0108BE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x0108C2 move.w #$af, d0 */
    push_long(m, r, 0x000108CCu);                                  /* 0x0108C6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0108CC movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x0108D0..0x0108D4 tst.l $34(a2) ; bne.b $108e0 */
        wr16(m, a2 + 0x5Au, 0x0033u);                                  /* 0x0108D6..0x0108DC move.w #$33, $5a(a2) ; jmp $5c9a.w */
    } else {
        wr16(m, a2 + 0x5Au, 0x003Du);                                  /* 0x0108E0..0x0108E6 move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    }

L_005C9A:
    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x005C9A..0x005CA0 btst.b #$7, $0(a2) ; beq.w $5b6a */
        return sKk_005CD6(m, r);                                   /* 0x005CA4 bra.w $5cd6 */
    }
    /* 0x005B6A (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
    return -1;
}
