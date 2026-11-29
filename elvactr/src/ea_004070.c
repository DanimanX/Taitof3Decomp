/* ROM 0x004070: one step of an object's script interpreter.  The next word of
 * the script stream at (A3)+ is an opcode and, taken as a signed word, a byte
 * offset into the word table at 0x407E; the table word it selects is again a
 * byte offset from 0x407E to one of the 23 handlers at 0x40B2..0x41E8.  They
 * move the operands that follow the opcode into the actor state block at A4
 * (0x402190 for the captured object), then fall into the shared tail at 0x41FE
 * which latches the advanced cursor into A4+0x1C and returns to the caller of
 * this step.
 *
 *   004070  move.w (a3)+,d0             ; opcode = next script word
 *   004072  move.w $407e(pc,d0.w*2),d0  ; word offset of the handler
 *   004076  nop
 *   004078  nop
 *   00407A  jmp $407e(pc,d0.w)          ; -> 0x407E + offset
 *
 * The handlers that are already translated elsewhere are called through their
 * Ea_ prototypes: each ends in the same 0x41FE tail and pops the return
 * address itself, so a plain call leaves A7 = entry SP + 4 exactly as the
 * ROM's jmp + rts does.  The rest are inlined below on the same contract
 * (A7 = entry SP + 4, tail included).
 *
 * The 26 word slots at 0x407E..0x40B1 name 23 distinct handlers (slots 17 and
 * 18 both hold 0x144); slots 22 and 23 hold 0xFFFF, which would jump to
 * 0x407D, outside the handler group: reported as not translated. */

#include "ea_auto.h"

int Ea_004070(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t op, h, w;

    /* 0x004070: fetch the opcode word and advance the script cursor. */
    op = rd16(m, a3);
    a3 += 2u;
    r->a[3] = a3;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | op;

    /* 0x004072: brief indexed mode, extension word at 0x4074, D0.w scaled by
     * 2 and sign-extended: table entry = word at 0x4074 + 0x0A + (int16)op*2. */
    h = rd16(m, 0x407Eu + (uint32_t)((int32_t)(int16_t)op * 2));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | h;

    /* 0x00407A: jmp 0x407E + (int16)h. */
    switch ((int32_t)(int16_t)h) {

    case 0x0034:                                       /* -> 0x40B2 */
        /* 0x40B2: script callback: A0 = *(A3)++, cursor to A4+0x1C, jsr (A0),
         * reload the cursor from A4+0x1C, shared tail. */
        r->a[3] = a3;
        return Ea_0040B2(m, r);

    case 0x0044:                                       /* -> 0x40C2 */
        /* 0x40C2 move.l (a3)+,d0 ; 0x40C4 bsr.w 0x4216 ;
         * 0x40C8 move.l d0,$c(a4) */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        push_long(m, r, 0x0040C8u);
        Ea_004216(m, r);                               /* pops the return address */
        wr32(m, a4 + 0x0Cu, r->d[0]);
        goto epilogue;

    case 0x0052:                                       /* -> 0x40D0 */
        /* 0x40D0 move.l (a3)+,d0 ; 0x40D2 bsr.w 0x4216 ;
         * 0x40D6 move.l d0,$10(a4) */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        push_long(m, r, 0x0040D6u);
        Ea_004216(m, r);
        wr32(m, a4 + 0x10u, r->d[0]);
        goto epilogue;

    case 0x0060:                                       /* -> 0x40DE */
        /* 0x40DE move.l (a3)+,d0 ; 0x40E0 bsr.w 0x4216 ;
         * 0x40E4 move.l d0,$14(a4) */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        push_long(m, r, 0x0040E4u);
        Ea_004216(m, r);
        wr32(m, a4 + 0x14u, r->d[0]);
        goto epilogue;

    case 0x006E:                                       /* -> 0x40EC */
        /* 0x40EC: same sentinel-hooked long load, latched at A4+0x18. */
        r->a[3] = a3;
        return Ea_0040EC(m, r);

    case 0x007C:                                       /* -> 0x40FA */
        /* 0x40FA movea.l (a3),a3: follow the pointer without advancing. */
        a3 = rd32(m, a3);
        goto epilogue;

    case 0x0082:                                       /* -> 0x4100 */
        /* 0x4100: three words into A4+0x70..0x74. */
        r->a[3] = a3;
        return Ea_004100(m, r);

    case 0x0092:                                       /* -> 0x4110 */
        /* 0x4110 move.w (a3)+,$96(a4) ; 0x4114 tst.w (a3)+ */
        r->a[3] = a3;
        return Ea_004110(m, r);

    case 0x009C:                                       /* -> 0x411A */
        /* 0x411A: two words into A4+0x76 / A4+0x78. */
        r->a[3] = a3;
        return Ea_00411A(m, r);

    case 0x00A8:                                       /* -> 0x4126 */
        /* 0x4126: push the cursor on the list at A4+0x20, follow the long. */
        r->a[3] = a3;
        return Ea_004126(m, r);

    case 0x00BA: {                                     /* -> 0x4138 */
        /* 0x4138 movea.l $20(a4),a0 ; 0x413C movea.l (a0)+,a3 ;
         * 0x413E clr.l -$4(a0) ; 0x4142 move.l a0,$20(a4) */
        uint32_t a0 = rd32(m, a4 + 0x20u);
        a3 = rd32(m, a0);
        a0 += 4u;
        r->a[0] = a0;
        wr32(m, a0 - 4u, 0u);                          /* pop the list entry */
        wr32(m, a4 + 0x20u, a0);
        goto epilogue;
    }

    case 0x00CC:                                       /* -> 0x414A */
        /* 0x414A move.w (a3)+,$44(a4) ; 0x414E bra 0x4164 ;
         * 0x4164 lea 2(a3),a3 ; 0x4168 move.l (a3)+,$8(a4) */
        wr16(m, a4 + 0x44u, rd16(m, a3));
        a3 += 2u;
        a3 += 2u;                                      /* 0x4164 lea */
        wr32(m, a4 + 0x08u, rd32(m, a3));
        a3 += 4u;
        goto epilogue;

    case 0x00D2:                                       /* -> 0x4150 */
        /* 0x4150 move.w (a3)+,$44(a4) ; 0x4154 move.w $b2(a4),d0 ;
         * 0x4158 sub.w d0,$44(a4) ; 0x415C bgt 0x4164 ;
         * 0x415E move.w #1,$44(a4) ; then the 0x4164 tail of the case above */
        wr16(m, a4 + 0x44u, rd16(m, a3));
        a3 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0xB2u);
        w = (uint16_t)(rd16(m, a4 + 0x44u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x44u, w);
        if ((int16_t)w <= 0)                           /* bgt skips the clamp */
            wr16(m, a4 + 0x44u, 1u);
        a3 += 2u;                                      /* 0x4164 lea */
        wr32(m, a4 + 0x08u, rd32(m, a3));
        a3 += 4u;
        goto epilogue;

    case 0x00F2:                                       /* -> 0x4170 bra 0x41FE */
    case 0x00F6:                                       /* -> 0x4174 bra 0x41FE */
        goto epilogue;

    case 0x00FA:                                       /* -> 0x4178 */
        /* 0x4178: three words into A4+0x86..0x8A. */
        r->a[3] = a3;
        return Ea_004178(m, r);

    case 0x010A:                                       /* -> 0x4188 */
        /* 0x4188: two position deltas into A4+0x46 / A4+0x4A. */
        r->a[3] = a3;
        return Ea_004188(m, r);

    case 0x0124:                                       /* -> 0x41A2 */
        /* 0x41A2: three words into A4+0x7A..0x7E. */
        wr16(m, a4 + 0x7Au, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x7Cu, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x7Eu, rd16(m, a3));
        a3 += 2u;
        goto epilogue;

    case 0x0134:                                       /* -> 0x41B2 */
        /* 0x41B2: two words into A4+0x80 / A4+0x82. */
        wr16(m, a4 + 0x80u, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x82u, rd16(m, a3));
        a3 += 2u;
        goto epilogue;

    case 0x0140:                                       /* -> 0x41BE bra 0x41FE */
        goto epilogue;

    case 0x0144:                                       /* -> 0x41C2 (slots 17/18) */
        /* 0x41C2: play the sound id at (A3), advance one word, tail. */
        r->a[3] = a3;
        return Ea_0041C2(m, r);

    case 0x0154:                                       /* -> 0x41D2 */
        /* 0x41D2 move.w (a3)+,$52(a4) ; 0x41D6 tst.w $ac(a4) ; 0x41DA beq ;
         * 0x41DC move.w (a3),$52(a4) ; 0x41E0 addq.w #2,a3 ;
         * 0x41E2 move.w (a3)+,$54(a4) */
        wr16(m, a4 + 0x52u, rd16(m, a3));
        a3 += 2u;
        if (rd16(m, a4 + 0xACu) != 0u)
            wr16(m, a4 + 0x52u, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x54u, rd16(m, a3));
        a3 += 2u;
        goto epilogue;

    case 0x016A:                                       /* -> 0x41E8 */
        /* 0x41E8 move.w (a3)+,d0 ; 0x41EA tst.w $ac(a4) ; 0x41EE beq ;
         * 0x41F0 neg.w d0 ; 0x41F2 move.w d0,$e6(a4) ;
         * 0x41F6 move.w (a3)+,$e8(a4) ; 0x41FA move.w (a3)+,$e4(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a3);
        a3 += 2u;
        if (rd16(m, a4 + 0xACu) != 0u) {
            w = (uint16_t)(0u - (uint16_t)r->d[0]);    /* neg.w d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        }
        wr16(m, a4 + 0xE6u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0xE8u, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0xE4u, rd16(m, a3));
        a3 += 2u;
        goto epilogue;

    default:
        /* Slots 22/23 hold 0xFFFF -> jmp 0x407D, outside this handler group. */
        return -1;
    }

epilogue:
    /* 0x0041FE: latch the advanced script cursor into the object. */
    r->a[3] = a3;
    wr32(m, a4 + 0x1Cu, a3);

    /* 0x004202 bftst $5e(a4){13:1}: memory bit fields count from the MSB of
     * the word, so bit 13 is word mask 0x0004.  0x004208 beq -> rts;
     * 0x00420A move.w $44(a4),d0 ; 0x00420E ble -> rts (signed);
     * 0x004210 add.w d0,$b6(a4). */
    if ((rd16(m, a4 + 0x5Eu) & 0x0004u) != 0u) {
        w = rd16(m, a4 + 0x44u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if ((int16_t)w > 0)
            wr16(m, a4 + 0xB6u, (uint16_t)(rd16(m, a4 + 0xB6u) + w));
    }

    r->a[7] = sp + 4u;                                 /* 0x004214 rts pops the caller's PC */
    return 0;
}
