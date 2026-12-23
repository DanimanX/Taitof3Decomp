/* ROM 0x00D38C: fighter state handler (A2 = fighter, A4 = its animation script): slide / walk action: reads commands while the script allows it, picks the animation from the direction, dust every 8 frames.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00D38C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D3CCu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D3CCu: goto L_00D3CC;
    default: break;
    }
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00D38C bclr.b #$7, $3(a2) */
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x00D392 clr.l $8(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00D396 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00D39A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00D39E clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00D3A2 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00D3A6 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x9Eu, 0u);                                    /* 0x00D3AA clr.w $9e(a2) */
    wr16(m, r->a[2] + 0xB6u, 0u);                                    /* 0x00D3AE clr.w $b6(a2) */
L_00D3B2:
    if (rd16(m, r->a[2] + 0x5Eu) == 0u) goto L_00D3C8;               /* 0x00D3B2 tst.w $5e(a2) ; 0x00D3B6 beq.b $d3c8 */
L_00D3B8:
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00D3B8 clr.w $5e(a2) */
    wr16(m, r->a[2] + 0xA6u, 0x14u);                                 /* 0x00D3BC move.w #$14, $a6(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00D3C2 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00D3C6 jmp (a0) */
    return 0;
L_00D3C8:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D3CCu);                           /* 0x00D3C8 jsr $66de.w */
L_00D3CC:
    if (rd8(m, r->a[4] + 6u) == 0u) goto L_00D3FE;                   /* 0x00D3CC tst.b $6(a4) ; 0x00D3D0 beq.b $d3fe */
    if ((rd8(m, r->a[2] + 2u) & 0x80u) == 0u) goto L_00D3E2;         /* 0x00D3D2 btst.b #$7, $2(a2) ; 0x00D3D8 beq.b $d3e2 */
    CALL(Kk_02AE04, 0x02AE04u, 0x00D3E0u);                           /* 0x00D3DA jsr $2ae04.l */
    if ((uint16_t)r->d[0] != 0u) goto L_00D3B8;                      /* 0x00D3E0 bne.b $d3b8 */
L_00D3E2:
    CALL(Kk_006A32, 0x006A32u, 0x00D3E6u);                           /* 0x00D3E2 jsr $6a32.w */
    if ((rd8(m, r->a[2] + 1u) & 0x20u) == 0u) goto L_00D3FE;         /* 0x00D3E6 btst.b #$5, $1(a2) ; 0x00D3EC beq.b $d3fe */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xDFu);              /* 0x00D3EE bclr.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0xA6u, 0u);                                    /* 0x00D3F4 clr.w $a6(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x00D3F8 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x00D3FC jmp (a0) */
    return 0;
L_00D3FE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x1Au));           /* 0x00D3FE move.w $1a(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00D402 subq.w #$1, d0 */
    if ((rd8(m, r->a[2] + 0x67u) & 2u) != 0u) goto L_00D40E;         /* 0x00D404 btst.b #$1, $67(a2) ; 0x00D40A bne.b $d40e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));           /* 0x00D40C addq.w #$4, d0 */
L_00D40E:
    r->a[4] = rd32(m, r->a[2] + 0x28u);                              /* 0x00D40E movea.l $28(a2), a4 */
    r->a[4] = rd32(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x00D412 movea.l (a4, d0.w * 4), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));           /* 0x00D416 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x00D41A andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_00D3B2;                      /* 0x00D41E bne.b $d3b2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));              /* 0x00D420 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                        /* 0x00D424 move.l d0, -(a7) */
    push_word(m, r, 0x26u);                                          /* 0x00D426 move.w #$26, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D42Eu);                           /* 0x00D42A jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D42E addq.l #$6, a7 */
    goto L_00D3B2;                                                   /* 0x00D430 bra.b $d3b2 */
}
