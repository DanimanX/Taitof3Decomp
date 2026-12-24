/* ROM 0x0540CA: task body (stage transition): set bit 5 of A5+0x631A, clear
 * the 8 work structs (0x00276A), call 0x00290A with D0=0x84FF0020, wait for
 * A5-0x48E to clear (0x0028A2), kill the tasks with ids 0x3D,0x3B,0x3C,3,
 * 0x56,0x64 (0x000B56), clear the text/scroll layers (0x0024FE, 0x002526),
 * call 0x002578, then yield 8 frames (jsr $A86). After the yield (resume
 * 0x05413E) it clears bit 5 again and ends the task (jsr $CFE).
 * ROM 0x054122: Ghidra's separate entry for the resume block after the last jsr $b56 (0x054122 addq.l #2,a7 onward) inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x0025CA: AND D1/2 words at A0 with 0xFE00 */
static void k_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t n;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFE00u;                 /* 0x0025CA move.w #$fe00,d0 */
    r->d[1] >>= 1;                                                /* 0x0025CE lsr.l #1,d1 */
    n = (uint16_t)(r->d[1] - 1u);                                 /* 0x0025D0 subq.w #1,d1 */
    for (;;) {
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0xFE00u)); /* 0x0025D2 and.w d0,(a0)+ */
        r->a[0] += 2u;
        if (n == 0u) break;                                       /* 0x0025D4 dbra d1,$25d2 */
        n--;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                                /* 0x0025D8 rts */
}

int Kk_0540CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    static const uint16_t ids[6] = { 0x3D, 0x3B, 0x3C, 0x03, 0x56, 0x64 };
    static const uint32_t rets[6] = { 0x0540F0u, 0x0540FAu, 0x054104u,
                                      0x05410Eu, 0x054118u, 0x054122u };
    int i;

    switch (r->pc) {
    case 0x0028A2u: goto L_0028A2;
    case 0x0540CAu: goto L_0540CA;
    case 0x0028A0u: goto L_0028A0; /* wait loop of 0x0028A2, after its yield */
    case 0x0540E8u: goto L_0540E8;
    case 0x054122u: goto L_054122; /* return point of the last jsr $b56 (functions.tsv 0x054122 is this fragment) */
    case 0x05413Eu: goto L_05413E;
    default: return -1;
    }

L_0540CA:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x20u)); /* 0x0540CA bset.b #5,$631a(a5) */
    push_long(m, r, 0x0540D6u);                                   /* 0x0540D0 jsr $276a.l */
    if (Kk_00276A(m, r) != 0) return -1;
    r->d[0] = 0x84FF0020u;                                        /* 0x0540D6 move.l #$84ff0020,d0 */
    push_long(m, r, 0x0540E2u);                                   /* 0x0540DC jsr $290a.l */
    if (Kk_00290A(m, r) != 0) return -1;
    push_long(m, r, 0x0540E8u);                                   /* 0x0540E2 jsr $28a2.l */
    /* ROM 0x0028A2: wait while A5-0x48E is non-zero */
L_0028A2:
    if (rd16(m, a5 - 0x48Eu) != 0u) {                             /* 0x0028A2 tst.w -$48e(a5) ; bne $2898 */
        push_word(m, r, 1u);                                      /* 0x002898 move.w #1,-(a7) */
        push_long(m, r, 0x0028A0u);                               /* 0x00289C jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    {
        const uint32_t ra = rd32(m, r->a[7]);                         /* 0x0028A8 rts */
        r->a[7] += 4u;
        if (ra != 0x0540E8u) { r->pc = ra; return 0; }                 /* called from another place */
    }
    goto L_0540E8;

L_0028A0:
    r->a[7] += 2u;                                                /* 0x0028A0 addq.l #2,a7 */
    goto L_0028A2;

L_0540E8:

    for (i = 0; i < 6; i++) {
        push_word(m, r, ids[i]);                                  /* 0x0540E8.. move.w #id,-(a7) */
        push_long(m, r, rets[i]);                                 /* 0x0540EC jsr $b56.w, the first of the six */
        r->pc = 0x000B56u;
        if (Kk_000B56(m, r) != 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
        if (i == 5) break;
        r->a[7] += 2u;                                            /* addq.l #2,a7 */
    }

L_054122:
    r->a[7] += 2u;                                                /* 0x054122 addq.l #2,a7 */

    push_long(m, r, 0x05412Au);                                   /* 0x054124 jsr $24fe.l */
    /* ROM 0x0024FE: clear 0x611000 (0x1000 bytes), fill 0x62A200 (0x200 bytes) with 0x3F */
    r->a[0] = 0x611000u;                                          /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x1000u;                                            /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x002510u);                                   /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) != 0) return -1;
    r->a[0] = 0x62A200u;                                          /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x200u;                                             /* 0x002516 move.l #$200,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3Fu;                    /* 0x00251C move.w #$3f,d0 */
    if (Kk_001FC6(m, r) != 0) return -1;                          /* 0x002520 jmp $1fc6.l */

    push_long(m, r, 0x054130u);                                   /* 0x05412A jsr $2526.l */
    /* ROM 0x002526: clear 0x612000, fill 0x62A400 with 0x3F, mask 0x624400,
     * fill 0x628400+(A5-0x7EF8) with 0x80 */
    r->a[0] = 0x612000u;                                          /* 0x002526 lea.l $612000.l,a0 */
    r->d[1] = 0x1000u;                                            /* 0x00252C move.l #$1000,d1 */
    push_long(m, r, 0x002538u);                                   /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) != 0) return -1;
    r->a[0] = 0x62A400u;                                          /* 0x002538 lea.l $62a400.l,a0 */
    r->d[1] = 0x200u;                                             /* 0x00253E move.l #$200,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3Fu;                    /* 0x002544 move.w #$3f,d0 */
    push_long(m, r, 0x00254Eu);                                   /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) != 0) return -1;
    r->a[0] = 0x624400u;                                          /* 0x00254E lea.l $624400.l,a0 */
    r->d[1] = 0x200u;                                             /* 0x002554 move.l #$200,d1 */
    push_long(m, r, 0x00255Eu);                                   /* 0x00255A jsr $25ca(pc) */
    k_0025CA(m, r);
    r->a[0] = 0x628400u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x00255E lea ; 0x002564 adda.w -$7ef8(a5),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x80u;                    /* 0x002568 move.w #$80,d0 */
    r->d[1] = 0x1C0u;                                             /* 0x00256C move.l #$1c0,d1 */
    if (Kk_001FC6(m, r) != 0) return -1;                          /* 0x002572 jmp $1fc6.l */

    push_long(m, r, 0x054136u);                                   /* 0x054130 jsr $2578.l */
    /* ROM 0x002578: same as 0x002526 for the third layer (kaiserkn/src's
     * Kk_002578 models 0x0025CA as a fill with D0=0, so it is not used here) */
    r->a[0] = 0x613000u;                                          /* 0x002578 lea.l $613000.l,a0 */
    r->d[1] = 0x1000u;                                            /* 0x00257E move.l #$1000,d1 */
    push_long(m, r, 0x00258Au);                                   /* 0x002584 jsr $1fc4.l */
    if (Kk_001FC4(m, r) != 0) return -1;
    r->a[0] = 0x62A600u;                                          /* 0x00258A lea.l $62a600.l,a0 */
    r->d[1] = 0x200u;                                             /* 0x002590 move.l #$200,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3Fu;                    /* 0x002596 move.w #$3f,d0 */
    push_long(m, r, 0x0025A0u);                                   /* 0x00259A jsr $1fc6.l */
    if (Kk_001FC6(m, r) != 0) return -1;
    r->a[0] = 0x624600u;                                          /* 0x0025A0 lea.l $624600.l,a0 */
    r->d[1] = 0x200u;                                             /* 0x0025A6 move.l #$200,d1 */
    push_long(m, r, 0x0025B0u);                                   /* 0x0025AC jsr $25ca(pc) */
    k_0025CA(m, r);
    r->a[0] = 0x628600u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x0025B0 lea ; 0x0025B6 adda.w -$7ef8(a5),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x80u;                    /* 0x0025BA move.w #$80,d0 */
    r->d[1] = 0x1C0u;                                             /* 0x0025BE move.l #$1c0,d1 */
    if (Kk_001FC6(m, r) != 0) return -1;                          /* 0x0025C4 jmp $1fc6.l */
    push_word(m, r, 8u);                                          /* 0x054136 move.w #8,-(a7) */
    push_long(m, r, 0x05413Eu);                                   /* 0x05413A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_05413E:
    r->a[7] += 2u;                                                /* 0x05413E addq.l #2,a7 */
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) & ~0x20u)); /* 0x054140 bclr.b #5,$631a(a5) */
    push_long(m, r, 0x05414Au);                                   /* 0x054146 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
