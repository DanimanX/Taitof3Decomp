/* ROM 0x0682C2: yield 0x38 frames; on resume draw two layers from 0x06524E via Kk_065640, clear A5-0x7EE4, start palette fade via Kk_0028AA, wait on A5-0x48E via 0x0028A2 (yielding 1 frame if non-zero), then clear bit 6 of A5+0x67C2 and exit task via 0x000CFE (0x000A92). */
#include "kk_auto.h"

int Kk_0682C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06830Eu: goto L_06830E;
    case 0x000682C2u:
        goto L_0682C2;
    case 0x000028A0u:                                              /* back from the yield inside $28a2 */
        r->a[7] += 2u;                                             /* 0x0028A0 addq.l #$2,a7 ; bra $28a2 */
        goto L_0028A2;
    case 0x000682CAu:
        goto L_0682CA;
    default:
        return -1;
    }

L_0682C2:
    push_word(m, r, 0x0038u);                                      /* 0x0682C2 move.w #$38,-(a7) */
    push_long(m, r, 0x000682CAu);                                  /* 0x0682C6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0682CA:
    r->a[7] += 2u;                                                 /* 0x0682CA addq.l #$2,a7 */
    r->a[0] = 0x0006524Eu;                                         /* 0x0682CC lea.l $6524e.l,a0 */
    r->d[0] = set_word(r->d[0], 2u);                               /* 0x0682D2 move.w #$2,d0 */
    push_long(m, r, 0x000682DCu);                                  /* 0x0682D6 jsr $65640.l */
    if (Kk_065640(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], 0x8003u);                          /* 0x0682DC move.w #$8003,d0 */
    push_long(m, r, 0x000682E6u);                                  /* 0x0682E0 jsr $65640.l */
    if (Kk_065640(m, r) < 0) {
        return -1;
    }
    wr16(m, a5 - 0x7EE4u, 0u);                                     /* 0x0682E6 move.w #$0,-$7ee4(a5) */
    r->d[0] = 0x0620001Fu;                                         /* 0x0682EC move.l #$620001f,d0 */
    r->d[1] = 0x60080020u;                                         /* 0x0682F2 move.l #$60080020,d1 */
    r->a[0] = 0x000A2000u;                                         /* 0x0682F8 lea.l $a2000.l,a0 */
    r->a[0] += 0x0C40u;                                            /* 0x0682FE adda.w #$c40,a0 */
    push_long(m, r, 0x00068308u);                                  /* 0x068302 jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0006830Eu);                                  /* 0x068308 jsr $28a2.l */
L_0028A2:
    if (rd16(m, a5 - 0x048Eu) != 0u) {                             /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898 */
        push_word(m, r, 1u);                                       /* 0x002898 move.w #$1,-(a7) */
        push_long(m, r, 0x000028A0u);                              /* 0x00289C jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    {
        const uint32_t ra = rd32(m, r->a[7]);                         /* 0x0028A8 rts */
        r->a[7] += 4u;
        if (ra != 0x0006830Eu) { r->pc = ra; return 0; }                 /* called from another place */
    }
L_06830E:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u));/* 0x06830E bclr.b #$6,$67c2(a5) */
    push_long(m, r, 0x00068318u);                                  /* 0x068314 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}
