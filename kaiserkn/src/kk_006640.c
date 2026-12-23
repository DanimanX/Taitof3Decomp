/* ROM 0x006640: move in the air: rise at speed 7 while drifting backwards, from height 0x40 animation 0x3C with the voice of the character; lands at 0x005A74. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_006640(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x0066CEu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0066CEu: goto L_0066CE;
    default: break;
    }
    wr16(m, r->a[2] + 0x5Au, 5u);                                    /* 0x006640 move.w #$5, $5a(a2) */
    CALL(Kk_0066D0, 0x0066D0u, 0x00664Au);                           /* 0x006646 jsr $66d0(pc) */
    wr32(m, r->a[2] + 0x34u, 0x5000u);                               /* 0x00664A move.l #$5000, $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x006652 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x70000u);                              /* 0x006656 move.l #$70000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFB000u);                           /* 0x00665E move.l #$ffffb000, $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x006666 clr.w $62(a2) */
    r->d[7] = 0u;                                                    /* 0x00666A moveq #$0, d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_006682;          /* 0x00666C btst.b #$0, $c(a2) ; 0x006672 beq.b $6682 */
    wr32(m, r->a[2] + 0x34u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x34u)); /* 0x006674 neg.l $34(a2) */
    goto L_006682;                                                   /* 0x006678 bra.b $6682 */
L_00667A:
    if (rd32(m, r->a[2] + 8u) == 0u) { r->pc = 0x005A74u; return 0; } /* 0x00667A tst.l $8(a2) ; 0x00667E beq.w $5a74 */
L_006682:
    if ((uint16_t)r->d[7] != 0u) goto L_0066CA;                      /* 0x006682 tst.w d7 ; 0x006684 bne.b $66ca */
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x40) goto L_0066CA;        /* 0x006686 cmpi.w #$40, $8(a2) ; 0x00668C blt.b $66ca */
    wr16(m, r->a[2] + 0x5Au, 0x3Cu);                                 /* 0x00668E move.w #$3c, $5a(a2) */
    CALL(Kk_0066D0, 0x0066D0u, 0x006698u);                           /* 0x006694 jsr $66d0(pc) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x006698 clr.w $62(a2) */
    push_long(m, r, r->d[0]);                                        /* 0x00669C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                              /* 0x0066A0 move.w #$ae, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x0066AAu);                           /* 0x0066A4 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x0066AA movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));           /* 0x0066AE move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x006628u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x0066B2 move.w $6628(tab, d0.w * 2), d0 */
    push_long(m, r, r->d[0]);                                        /* 0x0066B8 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);                  /* 0x0066BC move.w d0, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x0066C4u);                           /* 0x0066BE jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x0066C4 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[7] = 0xFFFFFFFFu;                                           /* 0x0066C8 moveq #$ff, d7 */
L_0066CA:
    CALL(Kk_0066DE, 0x0066DEu, 0x0066CEu);                           /* 0x0066CA jsr $66de.w */
L_0066CE:
    goto L_00667A;                                                   /* 0x0066CE bra.b $667a */
}
