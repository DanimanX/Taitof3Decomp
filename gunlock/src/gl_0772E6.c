/* ROM 0x0772E6: dispatch on the behaviour byte $A0(A4) through the 8-entry
 * table at 0x772F4 (0 = idle, 1/2/3 = throttle stages $64(A4), 4 = re-target,
 * 5/6 = steer toward the nearest object, 7 = the two-hit flash animation).
 * A0 is left pointing at the selected handler (the ROM jumps through it). */
#include "gl_auto.h"

int Gl_0772E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d2;
    uint32_t a0;
    uint8_t state;

    /* 0x0772E6 moveq #$0,d0 ; 0x0772E8 move.b $a0(a4),d0 ;
     * 0x0772EC movea.l $6(PC,D0.w*4),a0 ; 0x0772F2 jmp (a0) */
    state = rd8(m, a4 + 0xA0u);
    r->d[0] = state;
    a0 = rd32(m, 0x0772F4u + (uint32_t)state * 4u);
    r->a[0] = a0;

    switch (state) {
    case 0:
        /* 0x0775B8 rts */
        break;

    case 1:
        /* 0x0774A6 cmpi.w #$2,$64(a4) ; 0x0774AC bcc.w $775b8 */
        if ((uint16_t)rd16(m, a4 + 0x64u) >= 2u)
            break;
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x00001800u); /* 0x0774B0 addi.l */
        if ((uint16_t)rd16(m, a4 + 0x64u) < 2u)                  /* 0x0774B8/0x0774BE bcs */
            break;
        wr32(m, a4 + 0x28u, 0x00002800u);                        /* 0x0774C2 move.l #$2800,$28(a4) */
        wr8(m, a4 + 0xA0u, 0u);                                  /* 0x0774CA bra.w $775b2 */
        break;

    case 2:
        /* 0x0774CE cmpi.w #$4,$64(a4) ; 0x0774D4 bcc.w $775b8 ;
         * 0x0774D8 addi.l #$1800,$64(a4) ; 0x0774E0 bra.w $775b8 */
        if ((uint16_t)rd16(m, a4 + 0x64u) >= 4u)
            break;
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x00001800u);
        break;

    case 3:
        /* 0x0774E4 move.w $64(a4),d0 ; 0x0774E8 beq.w $775b8 ;
         * 0x0774EC subi.l #$2000,$64(a4) ; 0x0774F4 bpl.w $775b8 ;
         * 0x0774F8 move.l #$0,$64(a4) ; 0x077500 move.l #$1800,$28(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x64u);
        if ((uint16_t)rd16(m, a4 + 0x64u) == 0u)
            break;
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) - 0x00002000u);
        if ((rd32(m, a4 + 0x64u) & 0x80000000u) == 0u)
            break;
        wr32(m, a4 + 0x64u, 0u);
        wr32(m, a4 + 0x28u, 0x00001800u);
        wr8(m, a4 + 0xA0u, 0u);                                  /* 0x077508 bra.w $775b2 */
        break;

    case 4:
        /* 0x07759C move.b -$34ef(a5),d0 ; 0x0775A0 beq.b $775b2 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x34EFu);
        if (rd8(m, a5 - 0x34EFu) == 0u) {
            wr8(m, a4 + 0xA0u, 0u);
            break;
        }
        /* 0x0775A2 jsr $3a8ea.l ; 0x0775A8 move.l $8(a1),$7c(a4) ; 0x0775AE jsr $77732(pc) */
        return -1;   /* 0x03A8EA not in gl_auto.h (no capture reaches it yet, not counted) */

    case 5:
        /* 0x077544 move.l $10(a4),d0 ; 0x077548 bpl.b $775b8 ; 0x07754A jsr $3a8ea.l ... */
        r->d[0] = rd32(m, a4 + 0x10u);
        if ((rd32(m, a4 + 0x10u) & 0x80000000u) == 0u)
            break;
        return -1;   /* 0x03A8EA not in gl_auto.h (no capture reaches it yet, not counted) */

    case 6:
        /* 0x07750C move.l $10(a4),d0 ; 0x077510 bpl.w $775b8 ; 0x077514 jsr $3a8ea.l ... */
        r->d[0] = rd32(m, a4 + 0x10u);
        if ((rd32(m, a4 + 0x10u) & 0x80000000u) == 0u)
            break;
        return -1;   /* 0x03A8EA not in gl_auto.h (no capture reaches it yet, not counted) */

    default: /* state 7 : 0x077314 */
        /* 0x077314 subq.b #$1,$63(a4) ; 0x077318 bpl.w $775b8 */
        d0 = (uint32_t)(rd8(m, a4 + 0x63u) - 1u) & 0xFFu;
        wr8(m, a4 + 0x63u, (uint8_t)d0);
        if ((d0 & 0x80u) == 0u)
            break;
        /* 0x07731C subq.b #$1,$62(a4) ; 0x077320 beq.b $7739a */
        d0 = (uint32_t)(rd8(m, a4 + 0x62u) - 1u) & 0xFFu;
        wr8(m, a4 + 0x62u, (uint8_t)d0);
        if (d0 == 0u) {
            /* 0x07739A jsr $3a8ea.l : not in gl_auto.h (no capture reaches it yet, not counted) */
            return -1;
        }

        /* 0x077322 move.l $8(a4),d0 ; 0x077326 addi.l #$2000,d0 ; 0x07732C move.l $c(a4),d1 ;
         * 0x077330 move.l #$70000,d4 ; 0x077336 move.w $a8(a4),d4 ;
         * 0x07733A move.b $60(a4),d5 ; 0x07733E lea.l $8(a4),a0 ; 0x077342 jsr $3c886.l */
        r->d[0] = rd32(m, a4 + 0x08u) + 0x00002000u;
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[4] = 0x00070000u | (uint32_t)rd16(m, a4 + 0xA8u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);
        r->a[0] = a4 + 0x08u;
        push_long(m, r, 0x00077348u);
        Gl_03C886(m, r);

        /* 0x077348 move.l $8(a4),d0 ; 0x07734C subi.l #$2000,d0 ; 0x077352 move.l $c(a4),d1 ;
         * 0x077356..0x077360 ; 0x077364 lea.l $8(a4),a0 ; 0x077368 jsr $3c886.l */
        r->d[0] = rd32(m, a4 + 0x08u) - 0x00002000u;
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[4] = 0x00070000u | (uint32_t)rd16(m, a4 + 0xA8u);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);
        r->a[0] = a4 + 0x08u;
        push_long(m, r, 0x0007736Eu);
        Gl_03C886(m, r);

        /* 0x07736E move.b $aa(a4),$63(a4) ; 0x077374 move.b $61(a4),d0 ; 0x077378 ext.w d0 ;
         * 0x07737A move.b $62(a4),d2 ; 0x07737E ext.w d2 ; 0x077380 muls.w d2,d0 ;
         * 0x077382 btst.b #$0,$62(a4) ; 0x077388 beq.b $77392 */
        wr8(m, a4 + 0x63u, rd8(m, a4 + 0xAAu));
        d0 = (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a4 + 0x61u);
        d2 = (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a4 + 0x62u);
        r->d[2] = d2;
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d2);
        r->d[0] = d0;
        if ((rd8(m, a4 + 0x62u) & 1u) != 0u) {
            /* 0x07738A sub.b d0,$60(a4) ; 0x07738E bra.w $775b8 */
            wr8(m, a4 + 0x60u, (uint8_t)(rd8(m, a4 + 0x60u) - (uint8_t)d0));
            break;
        }
        /* 0x077392 add.b d0,$60(a4) ; 0x077396 bra.w $775b8 */
        wr8(m, a4 + 0x60u, (uint8_t)(rd8(m, a4 + 0x60u) + (uint8_t)d0));
        break;

    }

    /* 0x0775B8 rts */
    r->a[7] = sp + 4u;
    return 0;
}
