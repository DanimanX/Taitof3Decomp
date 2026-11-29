/* ROM 0x0A41B8: reset the stage scroll/tile-plane state block in Work RAM and
 * re-issue the three screen-rebuild calls (0x6D96, 0x6EAE, 0x0B58):
 *
 *   0A41B8  andi.b #$1,-$7854(a5)      keep only bit 0 of the mode byte
 *   0A41BE  clr.w -$6104(a5) ; clr.w -$6102(a5) ; clr.w -$60fc(a5)
 *   0A41CA  clr.l -$6108(a5)
 *   0A41CE  move.w #$708,-$60f4(a5) ; move.w #$3c,-$6100(a5) ; clr.w -$60fe(a5)
 *   0A41DE  clr.l -$610e(a5)
 *   0A41E2  moveq #0,D0 ; move.b -$7f30(a5),D0 ; lsl.w #2,D0
 *   0A41EA  move.w D0,-$610e(a5) ; bne 0A41F6 ; move.w #$1,-$610e(a5)
 *   0A41F6  clr.w $1bc4(a5) ; clr.w $1bc6(a5) ; clr.w -$60fa(a5) ; clr.w -$7850(a5)
 *   0A4206  jsr $6d96.l ; jsr $6eae.l ; jsr $b58.l
 *   0A4218  rts
 *
 * Nothing is saved: D0-D7/A0-A6 after the return are whatever the callees
 * leave there. Each callee pops the return address pushed here, so a[7] ends
 * at entry SP + 4; the rts pops the caller's return address into r->pc.
 *
 * The routine has no yield of its own and its whole callee tree (0x6D96 ->
 * 0x6C0E/0x6C66/0x6CA2/0x6CDE/0x6D3A/0x6EAE, 0x0B58) contains no TRAP
 * instruction, so it is ONE segment: entry -> rts. The plane clears take
 * longer than a frame, though, so the capture must mask VBlank
 * (F3_NOIRQ=1) to keep the pair inside one frame:
 *   env F3_GAME=elvactr F3_FRAMEVAR=400142 F3_GFX=1 F3_SPR=1 F3_DPRAM=1 \
 *       F3_PAL=1 F3_INJECT=0A41B8 F3_INJECT_AT=0105B8 F3_EXITPC=1 F3_NOIRQ=1 \
 *       F3_MAXFRAMES=60 \
 *       scripts/capture_fn.sh 0A41B8 ret 8 elvactr/work/ram/fn_0A41B8 P_play3500
 *
 * Decoded from elvactr/work/maincpu.bin bytes 0x0A41B8..0x0A4219:
 *   022D 0001 87AC = andi.b #$1,-$7854(a5)   (0x87AC = -$7854)
 *   426D 9EFC      = clr.w -$6104(a5)        (0x9EFC = -$6104)
 *   42AD 9EF8      = clr.l -$6108(a5)
 *   3B7C 0708 9F0C = move.w #$708,-$60f4(a5)
 *   3B7C 003C 9F00 = move.w #$3c,-$6100(a5)
 *   42AD 9EF2      = clr.l -$610e(a5)
 *   102D 80D0      = move.b -$7f30(a5),d0    (0x80D0 = -$7f30)
 *   E548           = lsl.w #2,d0
 *   3B40 9EF2      = move.w d0,-$610e(a5)
 *   6606           = bne.b 0A41F6
 *   426D 1BC4      = clr.w $1bc4(a5)
 *   426D 87B0      = clr.w -$7850(a5)        (0x87B0 = -$7850)
 *   4EB9 00006D96 / 00006EAE / 00000B58 = jsr absolute-long callees
 *   4E75           = rts */
#include "ea_auto.h"

int Ea_0A41B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v;

    /* 0x0A41B8 andi.b #$1,-$7854(a5) */
    wr8(m, a5 - 0x7854u, (uint8_t)(rd8(m, a5 - 0x7854u) & 0x01u));

    /* 0x0A41BE clr.w -$6104(a5) */
    wr16(m, a5 - 0x6104u, 0u);
    /* 0x0A41C2 clr.w -$6102(a5) */
    wr16(m, a5 - 0x6102u, 0u);
    /* 0x0A41C6 clr.w -$60fc(a5) */
    wr16(m, a5 - 0x60FCu, 0u);
    /* 0x0A41CA clr.l -$6108(a5) */
    wr32(m, a5 - 0x6108u, 0u);

    /* 0x0A41CE move.w #$708,-$60f4(a5) */
    wr16(m, a5 - 0x60F4u, 0x0708u);
    /* 0x0A41D4 move.w #$3c,-$6100(a5) */
    wr16(m, a5 - 0x6100u, 0x003Cu);
    /* 0x0A41DA clr.w -$60fe(a5) */
    wr16(m, a5 - 0x60FEu, 0u);

    /* 0x0A41DE clr.l -$610e(a5) */
    wr32(m, a5 - 0x610Eu, 0u);

    /* 0x0A41E2 moveq #0,d0 ; 0x0A41E4 move.b -$7f30(a5),d0
     * (move.b replaces only the low byte; moveq already zeroed the rest) */
    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F30u);
    /* 0x0A41E8 lsl.w #2,d0 (word shift; the high word is left alone) */
    v = (uint16_t)((uint16_t)r->d[0] << 2);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;

    /* 0x0A41EA move.w d0,-$610e(a5) (Z from the word moved) */
    wr16(m, a5 - 0x610Eu, v);
    /* 0x0A41EE bne.b 0A41F6 */
    if (v == 0u) {
        /* 0x0A41F0 move.w #$1,-$610e(a5) */
        wr16(m, a5 - 0x610Eu, 0x0001u);
    }

    /* 0x0A41F6 clr.w $1bc4(a5) */
    wr16(m, a5 + 0x1BC4u, 0u);
    /* 0x0A41FA clr.w $1bc6(a5) */
    wr16(m, a5 + 0x1BC6u, 0u);
    /* 0x0A41FE clr.w -$60fa(a5) */
    wr16(m, a5 - 0x60FAu, 0u);
    /* 0x0A4202 clr.w -$7850(a5) */
    wr16(m, a5 - 0x7850u, 0u);

    /* 0x0A4206 jsr $6d96.l */
    push_long(m, r, 0x000A420Cu);
    Ea_006D96(m, r);

    /* 0x0A420C jsr $6eae.l */
    push_long(m, r, 0x000A4212u);
    Ea_006EAE(m, r);

    /* 0x0A4212 jsr $b58.l */
    push_long(m, r, 0x000A4218u);
    Ea_000B58(m, r);

    /* 0x0A4218 rts: pop the caller's return address into PC */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}
