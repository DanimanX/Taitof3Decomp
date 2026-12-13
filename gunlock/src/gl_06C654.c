/* ROM 0x06C654: initialize, grow, sweep and retract the segmented boss beam. */
#include "gl_auto.h"

static uint32_t divs_w_op(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return (((uint32_t)(uint16_t)(int16_t)rem) << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t copy_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    unsigned length = rd8(m, fifo);
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->a[7] += 4u;
    return ring;
}

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void send_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int16_t)index;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    const uint16_t headers[] = {0x058Fu, 0x068Du, 0x068Eu};
    const uint32_t returns[] = {0x0B577Eu, 0x0B5798u, 0x0B57B2u};
    const uint8_t fields[][4] = {
        {rd8(m, a0), rd8(m, a0 + 2u), old, 0u},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 3u), rd8(m, a0 + 4u)},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 5u), rd8(m, a0 + 1u)},
    };
    for (unsigned packet = old == 0u ? 1u : 0u; packet < 3u; ++packet) {
        unsigned len = headers[packet] >> 8;
        wr16(m, fifo, headers[packet]);
        for (unsigned i = 0; i < len - 2u; ++i)
            wr8(m, fifo + 2u + i, fields[packet][i]);
        push_long(m, r, returns[packet]);
        ring = copy_sound_packet(m, r, fifo, ring);
    }
    r->d[1] = set_word(r->d[1], ring);
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch an enabled sound request through the sound table. */
static int dispatch_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x0B5EB4u)) {
        r->a[1] = 0xC00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint32_t target = 0x0B568Eu + (uint32_t)(int16_t)rd16(m, 0x0B568Eu + 2u * rd8(m, a0));
        r->a[0] = a0 + 1u;
        push_long(m, r, 0x0B5682u);
        if (target != 0x0B574Eu)
            return -1;
        send_sound(m, r);
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));
    }
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return dispatch_sound(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x06CEA8: queue palette fade 0x4684 (14 steps) from table 0x06CF50. */
static void sub_06CEA8(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0006CF50u;
    r->d[0] = set_word(r->d[0], 0x4684u);
    r->d[1] = set_word(r->d[1], 0x000Eu);
    push_long(m, r, 0x0006CEBCu);
    Gl_002C50(m, r);
    r->a[7] += 4u;                                  /* 0x06CEBC rts */
}

int Gl_06C654(const f3mem_t *m, f3regs_t *r)
{
    /* The object runner calls the frame routine saved at A4+4.
     * Dispatch by entry PC so a fresh call still runs the initializer. */
    switch (r->pc) {
    case 0x06C6E4u: goto L06C6E4;
    case 0x06C76Eu: goto L06C76E;
    case 0x06C8DEu: goto L06C8DE;
    case 0x06CA28u: goto L06CA28;
    /* The second parent check also has a direct MAME probe. */
    case 0x06CA7Au: goto L06CA7A;
    case 0x06CA9Au: goto L06CA9A;
    case 0x06CB06u: goto L06CB06;
    case 0x06CB6Au: goto L06CB6A;
    case 0x06CBE8u: goto L06CBE8;
    case 0x06CC3Au: goto L06CC3A;
    default: break;
    }

    /* 0x06C654 move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06C658 andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06C65C bne.b   $6c662                     */ if ((uint8_t)r->d[0] != 0) goto L06C662;
    /* 0x06C65E clr.w   (a4)                       */ wr16(m, r->a[4], 0u);
    /* 0x06C660 rts                                */ r->a[7] += 4u;
    return 0;
L06C662:
    /* 0x06C662 clr.l   $10(a4)                    */ wr32(m, r->a[4] + 0x10u, 0u);
    /* 0x06C666 move.w  #$1a, $46(a4)              */ wr16(m, r->a[4] + 0x46u, 0x1Au);
    /* 0x06C66C move.l  #$800, d0                  */ r->d[0] = 0x800u;
    /* 0x06C672 move.l  d0, $28(a4)                */ wr32(m, r->a[4] + 0x28u, r->d[0]);
    /* 0x06C676 move.l  d0, $2c(a4)                */ wr32(m, r->a[4] + 0x2Cu, r->d[0]);
    /* 0x06C67A clr.w   $82(a4)                    */ wr16(m, r->a[4] + 0x82u, 0u);
    /* 0x06C67E clr.w   $84(a4)                    */ wr16(m, r->a[4] + 0x84u, 0u);
    /* 0x06C682 clr.w   $86(a4)                    */ wr16(m, r->a[4] + 0x86u, 0u);
    /* 0x06C686 tst.b   $40(a4)                    */
    /* 0x06C68A bne.b   $6c6ac                     */ if (rd8(m, r->a[4] + 0x40u) != 0) goto L06C6AC;
    /* 0x06C68C move.l  $8(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x06C690 move.l  $c(a4), d1                 */ r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x06C694 move.l  #$0, $64(a4)               */ wr32(m, r->a[4] + 0x64u, 0u);
    /* 0x06C69C move.l  #$0, $68(a4)               */ wr32(m, r->a[4] + 0x68u, 0u);
    /* 0x06C6A4 move.l  #$0, $60(a4)               */ wr32(m, r->a[4] + 0x60u, 0u);
L06C6AC:
    /* 0x06C6AC move.w  #$c000, $38(a4)            */ wr16(m, r->a[4] + 0x38u, 0xC000u);
    /* 0x06C6B2 clr.l   $18(a4)                    */ wr32(m, r->a[4] + 0x18u, 0u);
    /* 0x06C6B6 move.l  #$2000, $1c(a4)            */ wr32(m, r->a[4] + 0x1Cu, 0x2000u);
    /* 0x06C6BE clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x06C6C2 jsr     $6cea8(pc)                 */ push_long(m, r, 0x06C6C6u);
    sub_06CEA8(m, r);
    /* 0x06C6C6 move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x06C6CA jsr     $b562a.l                   */ push_long(m, r, 0x06C6D0u);
    if (request_sound(m, r) < 0) return -1;
    /* 0x06C6D0 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x06C6D2 clr.w   $6c(a4)                    */ wr16(m, r->a[4] + 0x6Cu, 0u);
    /* 0x06C6D6 move.w  #$33, $6e(a4)              */ wr16(m, r->a[4] + 0x6Eu, 0x33u);
    /* 0x06C6DC move.l  #$6c6e4, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6C6E4u);

    /* Charge until the animation high byte reaches 0x87. */
L06C6E4:
    /* 0x06C6E4 tst.b   $41(a4)                    */
    /* 0x06C6E8 bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06C6EC tst.b   $42(a4)                    */
    /* 0x06C6F0 bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x42u) != 0) goto L06CC26;
    /* 0x06C6F4 tst.w   ([$60, a4])                */
    /* 0x06C6FA beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06C6FE move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06C702 andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06C706 beq.w   $6cc26                     */ if ((uint8_t)r->d[0] == 0) goto L06CC26;
    /* 0x06C70A cmpi.b  #$87, $6c(a4)              */
    /* 0x06C710 beq.b   $6c74a                     */ if (rd8(m, r->a[4] + 0x6Cu) == 0x87u) goto L06C74A;
    /* 0x06C712 jsr     $6ce06(pc)                 */ push_long(m, r, 0x06C716u);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06C716 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x06C71C move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06C720 move.b  $6c(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x6Cu));
    /* 0x06C724 andi.w  #$3, d5                    */ r->d[5] = set_word(r->d[5], r->d[5] & 3u);
    /* 0x06C728 lea.l   $c36b0.l, a0               */ r->a[0] = 0xC36B0u;
    /* 0x06C72E jsr     $2dd84.l                   */ push_long(m, r, 0x06C734u);
    if (Gl_02DD84(m, r) < 0) return -1;
    /* 0x06C734 cmpi.w  #$100, $6e(a4)             */
    /* 0x06C73A bge.b   $6c740                     */ if ((int16_t)rd16(m, r->a[4] + 0x6Eu) >= (int16_t)0x100u) goto L06C740;
    /* 0x06C73C addq.w  #$2, $6e(a4)               */ wr16(m, r->a[4] + 0x6Eu, rd16(m, r->a[4] + 0x6Eu) + 2u);
L06C740:
    /* 0x06C740 move.w  $6e(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Eu));
    /* 0x06C744 add.w   d0, $6c(a4)                */ wr16(m, r->a[4] + 0x6Cu, rd16(m, r->a[4] + 0x6Cu) + r->d[0]);
    /* 0x06C748 rts                                */ r->a[7] += 4u;
    return 0;
L06C74A:
    /* 0x06C74A move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x06C74E jsr     $b57d2.l                   */ push_long(m, r, 0x06C754u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x06C754 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x06C756 move.w  #$4e, -(a7)                */ push_word(m, r, 0x4Eu);
    /* 0x06C75A jsr     $b562a.l                   */ push_long(m, r, 0x06C760u);
    if (request_sound(m, r) < 0) return -1;
    /* 0x06C760 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x06C762 clr.l   $70(a4)                    */ wr32(m, r->a[4] + 0x70u, 0u);
    /* 0x06C766 move.l  #$6c76e, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6C76Eu);

    /* Grow the beam. Split length into whole tiles and an end cap. */
L06C76E:
    /* 0x06C76E tst.b   $41(a4)                    */
    /* 0x06C772 bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06C776 tst.b   $42(a4)                    */
    /* 0x06C77A bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x42u) != 0) goto L06CC26;
    /* 0x06C77E move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06C782 andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06C786 beq.w   $6cc26                     */ if ((uint8_t)r->d[0] == 0) goto L06CC26;
    /* 0x06C78A move.l  $70(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x70u);
    /* 0x06C78E divs.w  #$4000, d0                 */ r->d[0] = divs_w_op(r->d[0], (int16_t)0x4000u);
    /* 0x06C792 move.w  d0, $7c(a4)                */ wr16(m, r->a[4] + 0x7Cu, r->d[0]);
    /* 0x06C796 swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x06C798 asr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);
    /* 0x06C79A move.w  d0, $7a(a4)                */ wr16(m, r->a[4] + 0x7Au, r->d[0]);
    /* 0x06C79E tst.w   $7c(a4)                    */
    /* 0x06C7A2 bne.w   $6c8d6                     */ if (rd16(m, r->a[4] + 0x7Cu) != 0) goto L06C8D6;
    /* 0x06C7A6 jsr     $6ce06(pc)                 */ push_long(m, r, 0x06C7AAu);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06C7AA tst.w   ([$60, a4])                */
    /* 0x06C7B0 beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06C7B4 move.l  $8(a4), d2                 */ r->d[2] = rd32(m, r->a[4] + 8u);
    /* 0x06C7B8 move.l  $c(a4), d4                 */ r->d[4] = rd32(m, r->a[4] + 0xCu);
    /* 0x06C7BC move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x06C7BE move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x06C7C0 subi.l  #$300, d2                  */ r->d[2] = r->d[2] - 0x300u;
    /* 0x06C7C6 addi.l  #$200, d3                  */ r->d[3] = r->d[3] + 0x200u;
    /* 0x06C7CC move.l  $70(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x70u);
    /* 0x06C7D0 sub.l   d0, d4                     */ r->d[4] = r->d[4] - r->d[0];
    /* 0x06C7D2 jsr     $25930.l                   */ push_long(m, r, 0x06C7D8u);
    if (Gl_025930(m, r) < 0) return -1;
    /* 0x06C7D8 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x06C7DE move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06C7E2 move.w  $7a(a4), d5                */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x7Au));
    /* 0x06C7E6 andi.l  #$3f, d5                   */ r->d[5] = r->d[5] & 0x3Fu;
    /* 0x06C7EC moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x06C7EE move.b  $6c814(pc, d5.w), d4       */ r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x6C814u + (uint32_t)(int32_t)(int16_t)r->d[5] * 1u));
    /* 0x06C7F2 move.w  $6c856(pc, d5.w * 2), d5       */ r->d[5] = set_word(r->d[5], rd16(m, 0x6C856u + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u));
    /* 0x06C7F6 nop                                */
    /* 0x06C7F8 ext.l   d5                         */ r->d[5] = (int32_t)(int16_t)r->d[5];
    /* 0x06C7FA sub.l   d5, d1                     */ r->d[1] = r->d[1] - r->d[5];
    /* 0x06C7FC moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06C7FE lea.l   $c361a.l, a0               */ r->a[0] = 0xC361Au;
    /* 0x06C804 jsr     $2dc84.l                   */ push_long(m, r, 0x06C80Au);
    if (Gl_02DC84(m, r) < 0) return -1;
    /* 0x06C80A move.l  $1c(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x06C80E add.l   d0, $70(a4)                */ wr32(m, r->a[4] + 0x70u, rd32(m, r->a[4] + 0x70u) + r->d[0]);
    /* 0x06C812 rts                                */ r->a[7] += 4u;
    return 0;

    /* DATA 0x06C814-0x06C8D5: frame bytes and vertical offsets indexed at 0x06C7EE and 0x06C7F2. */
L06C8D6:
    /* 0x06C8D6 move.l  #$6c8de, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6C8DEu);
L06C8DE:
    /* 0x06C8DE tst.b   $41(a4)                    */
    /* 0x06C8E2 bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06C8E6 tst.b   $42(a4)                    */
    /* 0x06C8EA bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x42u) != 0) goto L06CC26;
    /* 0x06C8EE move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06C8F2 andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06C8F6 beq.w   $6cc26                     */ if ((uint8_t)r->d[0] == 0) goto L06CC26;
    /* 0x06C8FA move.l  $70(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x70u);
    /* 0x06C8FE divs.w  #$4000, d0                 */ r->d[0] = divs_w_op(r->d[0], (int16_t)0x4000u);
    /* 0x06C902 move.w  d0, $7c(a4)                */ wr16(m, r->a[4] + 0x7Cu, r->d[0]);
    /* 0x06C906 swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x06C908 asr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);
    /* 0x06C90A move.w  d0, $7a(a4)                */ wr16(m, r->a[4] + 0x7Au, r->d[0]);
    /* 0x06C90E jsr     $6ce06(pc)                 */ push_long(m, r, 0x06C912u);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06C912 tst.w   ([$60, a4])                */
    /* 0x06C918 beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06C91C move.l  $c(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x06C920 sub.l   $70(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x70u);
    /* 0x06C924 addi.l  #$2000, d0                 */ r->d[0] = r->d[0] + 0x2000u;
    /* 0x06C92A cmpi.l  #$ffff2000, d0             */
    /* 0x06C930 ble.w   $6ca12                     */ if ((int32_t)r->d[0] <= (int32_t)0xFFFF2000u) goto L06CA12;
    /* 0x06C934 move.w  $7c(a4), d7                */ r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x7Cu));
    /* 0x06C938 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x06C93E subi.l  #$1f00, d1                 */ r->d[1] = r->d[1] - 0x1F00u;
    /* 0x06C944 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06C948 movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
L06C94C:
    /* 0x06C94C movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06C950 move.l  d0, d2                     */ r->d[2] = r->d[0];
    /* 0x06C952 move.l  d1, d4                     */ r->d[4] = r->d[1];
    /* 0x06C954 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x06C956 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x06C958 subi.l  #$300, d2                  */ r->d[2] = r->d[2] - 0x300u;
    /* 0x06C95E addi.l  #$200, d3                  */ r->d[3] = r->d[3] + 0x200u;
    /* 0x06C964 subi.l  #$2000, d4                 */ r->d[4] = r->d[4] - 0x2000u;
    /* 0x06C96A addi.l  #$1f00, d5                 */ r->d[5] = r->d[5] + 0x1F00u;
    /* 0x06C970 jsr     $25930.l                   */ push_long(m, r, 0x06C976u);
    if (Gl_025930(m, r) < 0) return -1;
    /* 0x06C976 movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06C97A moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06C97C lea.l   $c361a.l, a0               */ r->a[0] = 0xC361Au;
    /* 0x06C982 jsr     $2dc04.l                   */ push_long(m, r, 0x06C988u);
    if (Gl_02DC04(m, r) < 0) return -1;
    /* 0x06C988 movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06C98C subi.l  #$4000, d1                 */ r->d[1] = r->d[1] - 0x4000u;
    /* 0x06C992 movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06C996 subq.w  #$1, d7                    */ r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    /* 0x06C998 bne.b   $6c94c                     */ if ((uint16_t)r->d[7] != 0) goto L06C94C;
    /* 0x06C99A movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06C99E tst.w   $7a(a4)                    */
    /* 0x06C9A2 beq.b   $6ca08                     */ if (rd16(m, r->a[4] + 0x7Au) == 0) goto L06CA08;
    /* 0x06C9A4 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x06C9AA moveq   #$0, d3                    */ r->d[3] = 0u;
    /* 0x06C9AC move.w  $7c(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x7Cu));
    /* 0x06C9B0 subq.w  #$1, d3                    */ r->d[3] = set_word(r->d[3], r->d[3] - 1u);
    /* 0x06C9B2 swap    d3                         */ r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x06C9B4 lsr.l   #$2, d3                    */ r->d[3] = r->d[3] >> 2u;
    /* 0x06C9B6 sub.l   d3, d1                     */ r->d[1] = r->d[1] - r->d[3];
    /* 0x06C9B8 moveq   #$0, d3                    */ r->d[3] = 0u;
    /* 0x06C9BA move.w  $7a(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x7Au));
    /* 0x06C9BE lsl.l   #$8, d3                    */ r->d[3] = r->d[3] << 8u;
    /* 0x06C9C0 sub.l   d3, d1                     */ r->d[1] = r->d[1] - r->d[3];
    /* 0x06C9C2 subi.l  #$1f00, d1                 */ r->d[1] = r->d[1] - 0x1F00u;
    /* 0x06C9C8 movem.l d0-d2, -(a7)               */ push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06C9CC move.l  d0, d2                     */ r->d[2] = r->d[0];
    /* 0x06C9CE move.l  d1, d4                     */ r->d[4] = r->d[1];
    /* 0x06C9D0 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x06C9D2 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x06C9D4 subi.l  #$300, d2                  */ r->d[2] = r->d[2] - 0x300u;
    /* 0x06C9DA addi.l  #$200, d3                  */ r->d[3] = r->d[3] + 0x200u;
    /* 0x06C9E0 subi.l  #$2000, d4                 */ r->d[4] = r->d[4] - 0x2000u;
    /* 0x06C9E6 addi.l  #$1f00, d5                 */ r->d[5] = r->d[5] + 0x1F00u;
    /* 0x06C9EC jsr     $25930.l                   */ push_long(m, r, 0x06C9F2u);
    if (Gl_025930(m, r) < 0) return -1;
    /* 0x06C9F2 movem.l (a7)+, d0-d2               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x06C9F6 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06C9FA moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06C9FC lea.l   $c361a.l, a0               */ r->a[0] = 0xC361Au;
    /* 0x06CA02 jsr     $2dc04.l                   */ push_long(m, r, 0x06CA08u);
    if (Gl_02DC04(m, r) < 0) return -1;
L06CA08:
    /* 0x06CA08 move.l  $1c(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x06CA0C add.l   d0, $70(a4)                */ wr32(m, r->a[4] + 0x70u, rd32(m, r->a[4] + 0x70u) + r->d[0]);
    /* 0x06CA10 rts                                */ r->a[7] += 4u;
    return 0;

    /* Change the beam sprite and set the dwell time for each phase. */
L06CA12:
    /* 0x06CA12 move.l  #$c361a, $74(a4)           */ wr32(m, r->a[4] + 0x74u, 0xC361Au);
    /* 0x06CA1A move.w  #$1, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, 1u);
    /* 0x06CA20 move.l  #$6ca28, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6CA28u);
L06CA28:
    /* 0x06CA28 tst.b   $41(a4)                    */
    /* 0x06CA2C bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06CA30 tst.b   $42(a4)                    */
    /* 0x06CA34 bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x42u) != 0) goto L06CC26;
    /* 0x06CA38 tst.w   ([$60, a4])                */
    /* 0x06CA3E beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06CA42 move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06CA46 andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06CA4A beq.w   $6cc26                     */ if ((uint8_t)r->d[0] == 0) goto L06CC26;
    /* 0x06CA4E tst.w   $7e(a4)                    */
    /* 0x06CA52 beq.b   $6ca7a                     */ if (rd16(m, r->a[4] + 0x7Eu) == 0) goto L06CA7A;
    /* 0x06CA54 jsr     $6ce06(pc)                 */ push_long(m, r, 0x06CA58u);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06CA58 move.l  $c(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x06CA5C subi.l  #$ffff0000, d0             */ r->d[0] = r->d[0] - 0xFFFF0000u;
    /* 0x06CA62 divs.w  #$4000, d0                 */ r->d[0] = divs_w_op(r->d[0], (int16_t)0x4000u);
    /* 0x06CA66 move.w  d0, $7c(a4)                */ wr16(m, r->a[4] + 0x7Cu, r->d[0]);
    /* 0x06CA6A swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x06CA6C asr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);
    /* 0x06CA6E move.w  d0, $7a(a4)                */ wr16(m, r->a[4] + 0x7Au, r->d[0]);
    /* 0x06CA72 subq.w  #$1, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, rd16(m, r->a[4] + 0x7Eu) - 1u);
    /* 0x06CA76 bra.w   $6cc42                     */ goto L06CC42;
L06CA7A:
    /* 0x06CA7A tst.w   ([$60, a4])                */
    /* 0x06CA80 beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06CA84 move.l  #$c3620, $74(a4)           */ wr32(m, r->a[4] + 0x74u, 0xC3620u);
    /* 0x06CA8C move.w  #$3, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, 3u);
    /* 0x06CA92 move.l  #$6ca9a, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6CA9Au);
L06CA9A:
    /* 0x06CA9A tst.b   $41(a4)                    */
    /* 0x06CA9E bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06CAA2 tst.b   $42(a4)                    */
    /* 0x06CAA6 bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x42u) != 0) goto L06CC26;
    /* 0x06CAAA tst.w   ([$60, a4])                */
    /* 0x06CAB0 beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06CAB4 move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06CAB8 andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06CABC beq.w   $6cb54                     */ if ((uint8_t)r->d[0] == 0) goto L06CB54;
    /* 0x06CAC0 tst.w   $7e(a4)                    */
    /* 0x06CAC4 beq.b   $6caec                     */ if (rd16(m, r->a[4] + 0x7Eu) == 0) goto L06CAEC;
    /* 0x06CAC6 jsr     $6ce06(pc)                 */ push_long(m, r, 0x06CACAu);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06CACA move.l  $c(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x06CACE subi.l  #$ffff0000, d0             */ r->d[0] = r->d[0] - 0xFFFF0000u;
    /* 0x06CAD4 divs.w  #$4000, d0                 */ r->d[0] = divs_w_op(r->d[0], (int16_t)0x4000u);
    /* 0x06CAD8 move.w  d0, $7c(a4)                */ wr16(m, r->a[4] + 0x7Cu, r->d[0]);
    /* 0x06CADC swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x06CADE asr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);
    /* 0x06CAE0 move.w  d0, $7a(a4)                */ wr16(m, r->a[4] + 0x7Au, r->d[0]);
    /* 0x06CAE4 subq.w  #$1, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, rd16(m, r->a[4] + 0x7Eu) - 1u);
    /* 0x06CAE8 bra.w   $6cc42                     */ goto L06CC42;
L06CAEC:
    /* 0x06CAEC move.l  #$c3626, $74(a4)           */ wr32(m, r->a[4] + 0x74u, 0xC3626u);
    /* 0x06CAF4 move.w  #$4b0, $7e(a4)             */ wr16(m, r->a[4] + 0x7Eu, 0x4B0u);
    /* 0x06CAFA clr.w   $80(a4)                    */ wr16(m, r->a[4] + 0x80u, 0u);
    /* 0x06CAFE move.l  #$6cb06, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6CB06u);
L06CB06:
    /* 0x06CB06 tst.b   $41(a4)                    */
    /* 0x06CB0A bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06CB0E tst.w   ([$60, a4])                */
    /* 0x06CB14 beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06CB18 tst.b   $42(a4)                    */
    /* 0x06CB1C bne.b   $6cb54                     */ if (rd8(m, r->a[4] + 0x42u) != 0) goto L06CB54;
    /* 0x06CB1E move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06CB22 andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06CB26 beq.b   $6cb54                     */ if ((uint8_t)r->d[0] == 0) goto L06CB54;
    /* 0x06CB28 tst.w   $7e(a4)                    */
    /* 0x06CB2C beq.b   $6cb54                     */ if (rd16(m, r->a[4] + 0x7Eu) == 0) goto L06CB54;
    /* 0x06CB2E jsr     $6ce06(pc)                 */ push_long(m, r, 0x06CB32u);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06CB32 move.l  $c(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x06CB36 subi.l  #$ffff0000, d0             */ r->d[0] = r->d[0] - 0xFFFF0000u;
    /* 0x06CB3C divs.w  #$4000, d0                 */ r->d[0] = divs_w_op(r->d[0], (int16_t)0x4000u);
    /* 0x06CB40 move.w  d0, $7c(a4)                */ wr16(m, r->a[4] + 0x7Cu, r->d[0]);
    /* 0x06CB44 swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x06CB46 asr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);
    /* 0x06CB48 move.w  d0, $7a(a4)                */ wr16(m, r->a[4] + 0x7Au, r->d[0]);
    /* 0x06CB4C subq.w  #$1, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, rd16(m, r->a[4] + 0x7Eu) - 1u);
    /* 0x06CB50 bra.w   $6cd5a                     */ goto L06CD5A;
L06CB54:
    /* 0x06CB54 move.l  #$c3668, $74(a4)           */ wr32(m, r->a[4] + 0x74u, 0xC3668u);
    /* 0x06CB5C move.w  #$78, $7e(a4)              */ wr16(m, r->a[4] + 0x7Eu, 0x78u);
    /* 0x06CB62 move.l  #$6cb6a, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6CB6Au);
L06CB6A:
    /* 0x06CB6A tst.b   $41(a4)                    */
    /* 0x06CB6E bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06CB72 tst.w   ([$60, a4])                */
    /* 0x06CB78 beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06CB7C tst.w   $7e(a4)                    */
    /* 0x06CB80 beq.b   $6cba8                     */ if (rd16(m, r->a[4] + 0x7Eu) == 0) goto L06CBA8;
    /* 0x06CB82 jsr     $6ce06(pc)                 */ push_long(m, r, 0x06CB86u);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06CB86 move.l  $c(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x06CB8A subi.l  #$ffff0000, d0             */ r->d[0] = r->d[0] - 0xFFFF0000u;
    /* 0x06CB90 divs.w  #$4000, d0                 */ r->d[0] = divs_w_op(r->d[0], (int16_t)0x4000u);
    /* 0x06CB94 move.w  d0, $7c(a4)                */ wr16(m, r->a[4] + 0x7Cu, r->d[0]);
    /* 0x06CB98 swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x06CB9A asr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);
    /* 0x06CB9C move.w  d0, $7a(a4)                */ wr16(m, r->a[4] + 0x7Au, r->d[0]);
    /* 0x06CBA0 subq.w  #$1, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, rd16(m, r->a[4] + 0x7Eu) - 1u);
    /* 0x06CBA4 bra.w   $6cd5a                     */ goto L06CD5A;
L06CBA8:
    /* 0x06CBA8 move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x06CBAC jsr     $b57d2.l                   */ push_long(m, r, 0x06CBB2u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x06CBB2 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x06CBB4 move.w  #$4e, -(a7)                */ push_word(m, r, 0x4Eu);
    /* 0x06CBB8 jsr     $b57d2.l                   */ push_long(m, r, 0x06CBBEu);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x06CBBE addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x06CBC0 move.w  #$c, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, 0xCu);
    /* 0x06CBC6 move.b  -$34ef(a5), d0             */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x06CBCA andi.b  #$3, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);
    /* 0x06CBCE bne.w   $6cbd8                     */ if ((uint8_t)r->d[0] != 0) goto L06CBD8;
    /* 0x06CBD2 move.w  #$4, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, 4u);
L06CBD8:
    /* 0x06CBD8 move.l  #$c36aa, $74(a4)           */ wr32(m, r->a[4] + 0x74u, 0xC36AAu);
    /* 0x06CBE0 move.l  #$6cbe8, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6CBE8u);
L06CBE8:
    /* 0x06CBE8 tst.b   $41(a4)                    */
    /* 0x06CBEC bne.w   $6cc26                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L06CC26;
    /* 0x06CBF0 tst.w   ([$60, a4])                */
    /* 0x06CBF6 beq.w   $6cc26                     */ if (rd16(m, rd32(m, r->a[4] + 0x60u)) == 0) goto L06CC26;
    /* 0x06CBFA tst.w   $7e(a4)                    */
    /* 0x06CBFE beq.b   $6cc26                     */ if (rd16(m, r->a[4] + 0x7Eu) == 0) goto L06CC26;
    /* 0x06CC00 jsr     $6ce06(pc)                 */ push_long(m, r, 0x06CC04u);
    if (Gl_06CE06(m, r) < 0) return -1;
    /* 0x06CC04 move.l  $c(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 0xCu);
    /* 0x06CC08 subi.l  #$ffff0000, d0             */ r->d[0] = r->d[0] - 0xFFFF0000u;
    /* 0x06CC0E divs.w  #$4000, d0                 */ r->d[0] = divs_w_op(r->d[0], (int16_t)0x4000u);
    /* 0x06CC12 move.w  d0, $7c(a4)                */ wr16(m, r->a[4] + 0x7Cu, r->d[0]);
    /* 0x06CC16 swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x06CC18 asr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (int16_t)r->d[0] >> 8u);
    /* 0x06CC1A move.w  d0, $7a(a4)                */ wr16(m, r->a[4] + 0x7Au, r->d[0]);
    /* 0x06CC1E subq.w  #$1, $7e(a4)               */ wr16(m, r->a[4] + 0x7Eu, rd16(m, r->a[4] + 0x7Eu) - 1u);
    /* 0x06CC22 bra.w   $6cc42                     */ goto L06CC42;

    /* Stop the sound, restore the palette and release the slot. */
L06CC26:
    /* 0x06CC26 move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x06CC2A jsr     $b57d2.l                   */ push_long(m, r, 0x06CC30u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x06CC30 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x06CC32 move.l  #$6cc3a, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6CC3Au);
L06CC3A:
    /* 0x06CC3A jsr     $6cea8(pc)                 */ push_long(m, r, 0x06CC3Eu);
    sub_06CEA8(m, r);
    /* 0x06CC3E clr.w   (a4)                       */ wr16(m, r->a[4], 0u);
    /* 0x06CC40 rts                                */ r->a[7] += 4u;
    return 0;

    /* Draw the fixed beam and its fractional end cap. Only depth zero can collide. */
L06CC42:
    /* 0x06CC42 move.w  $7c(a4), d7                */ r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x7Cu));
    /* 0x06CC46 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x06CC4C subi.l  #$1f00, d1                 */ r->d[1] = r->d[1] - 0x1F00u;
    /* 0x06CC52 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06CC56 movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06CC5A tst.l   d2                         */
    /* 0x06CC5C bne.b   $6ccac                     */ if (r->d[2] != 0) goto L06CCAC;
L06CC5E:
    /* 0x06CC5E movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06CC62 move.l  d0, d2                     */ r->d[2] = r->d[0];
    /* 0x06CC64 move.l  d1, d4                     */ r->d[4] = r->d[1];
    /* 0x06CC66 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x06CC68 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x06CC6A subi.l  #$700, d2                  */ r->d[2] = r->d[2] - 0x700u;
    /* 0x06CC70 addi.l  #$600, d3                  */ r->d[3] = r->d[3] + 0x600u;
    /* 0x06CC76 subi.l  #$2000, d4                 */ r->d[4] = r->d[4] - 0x2000u;
    /* 0x06CC7C addi.l  #$1f00, d5                 */ r->d[5] = r->d[5] + 0x1F00u;
    /* 0x06CC82 jsr     $25930.l                   */ push_long(m, r, 0x06CC88u);
    if (Gl_025930(m, r) < 0) return -1;
    /* 0x06CC88 movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06CC8C moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06CC8E movea.l $74(a4), a0                */ r->a[0] = rd32(m, r->a[4] + 0x74u);
    /* 0x06CC92 jsr     $2dc04.l                   */ push_long(m, r, 0x06CC98u);
    if (Gl_02DC04(m, r) < 0) return -1;
    /* 0x06CC98 movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06CC9C subi.l  #$4000, d1                 */ r->d[1] = r->d[1] - 0x4000u;
    /* 0x06CCA2 movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06CCA6 subq.w  #$1, d7                    */ r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    /* 0x06CCA8 bne.b   $6cc5e                     */ if ((uint16_t)r->d[7] != 0) goto L06CC5E;
    /* 0x06CCAA bra.b   $6ccce                     */ goto L06CCCE;
L06CCAC:
    /* 0x06CCAC movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06CCB0 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06CCB2 movea.l $74(a4), a0                */ r->a[0] = rd32(m, r->a[4] + 0x74u);
    /* 0x06CCB6 jsr     $29b76.l                   */ push_long(m, r, 0x06CCBCu);
    if (Gl_029B76(m, r) < 0) return -1;
    /* 0x06CCBC movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06CCC0 subi.l  #$4000, d1                 */ r->d[1] = r->d[1] - 0x4000u;
    /* 0x06CCC6 movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06CCCA subq.w  #$1, d7                    */ r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    /* 0x06CCCC bne.b   $6ccac                     */ if ((uint16_t)r->d[7] != 0) goto L06CCAC;
L06CCCE:
    /* 0x06CCCE movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06CCD2 tst.w   $7a(a4)                    */
    /* 0x06CCD6 beq.b   $6cd54                     */ if (rd16(m, r->a[4] + 0x7Au) == 0) goto L06CD54;
    /* 0x06CCD8 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x06CCDE moveq   #$0, d3                    */ r->d[3] = 0u;
    /* 0x06CCE0 move.w  $7c(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x7Cu));
    /* 0x06CCE4 subq.w  #$1, d3                    */ r->d[3] = set_word(r->d[3], r->d[3] - 1u);
    /* 0x06CCE6 swap    d3                         */ r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x06CCE8 lsr.l   #$2, d3                    */ r->d[3] = r->d[3] >> 2u;
    /* 0x06CCEA sub.l   d3, d1                     */ r->d[1] = r->d[1] - r->d[3];
    /* 0x06CCEC moveq   #$0, d3                    */ r->d[3] = 0u;
    /* 0x06CCEE move.w  $7a(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x7Au));
    /* 0x06CCF2 lsl.l   #$8, d3                    */ r->d[3] = r->d[3] << 8u;
    /* 0x06CCF4 sub.l   d3, d1                     */ r->d[1] = r->d[1] - r->d[3];
    /* 0x06CCF6 subi.l  #$1f00, d1                 */ r->d[1] = r->d[1] - 0x1F00u;
    /* 0x06CCFC movem.l d0-d2, -(a7)               */ push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06CD00 tst.l   d2                         */
    /* 0x06CD02 bne.b   $6cd40                     */ if (r->d[2] != 0) goto L06CD40;
    /* 0x06CD04 move.l  d0, d2                     */ r->d[2] = r->d[0];
    /* 0x06CD06 move.l  d1, d4                     */ r->d[4] = r->d[1];
    /* 0x06CD08 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x06CD0A move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x06CD0C subi.l  #$700, d2                  */ r->d[2] = r->d[2] - 0x700u;
    /* 0x06CD12 addi.l  #$600, d3                  */ r->d[3] = r->d[3] + 0x600u;
    /* 0x06CD18 subi.l  #$2000, d4                 */ r->d[4] = r->d[4] - 0x2000u;
    /* 0x06CD1E addi.l  #$1f00, d5                 */ r->d[5] = r->d[5] + 0x1F00u;
    /* 0x06CD24 jsr     $25930.l                   */ push_long(m, r, 0x06CD2Au);
    if (Gl_025930(m, r) < 0) return -1;
    /* 0x06CD2A movem.l (a7)+, d0-d2               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x06CD2E move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06CD32 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06CD34 movea.l $74(a4), a0                */ r->a[0] = rd32(m, r->a[4] + 0x74u);
    /* 0x06CD38 jsr     $2dc04.l                   */ push_long(m, r, 0x06CD3Eu);
    if (Gl_02DC04(m, r) < 0) return -1;
    /* 0x06CD3E bra.b   $6cd54                     */ goto L06CD54;
L06CD40:
    /* 0x06CD40 movem.l (a7)+, d0-d2               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x06CD44 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06CD48 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06CD4A movea.l $74(a4), a0                */ r->a[0] = rd32(m, r->a[4] + 0x74u);
    /* 0x06CD4E jsr     $29b76.l                   */ push_long(m, r, 0x06CD54u);
    if (Gl_029B76(m, r) < 0) return -1;
L06CD54:
    /* 0x06CD54 jsr     $6ce44(pc)                 */ push_long(m, r, 0x06CD58u);
    if (Gl_06CE44(m, r) < 0) return -1;
    /* 0x06CD58 rts                                */ r->a[7] += 4u;
    return 0;

    /* The wide beam uses an animated frame and larger collision bounds. */
L06CD5A:
    /* 0x06CD5A move.w  $7c(a4), d7                */ r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x7Cu));
    /* 0x06CD5E movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x06CD64 subi.l  #$1f00, d1                 */ r->d[1] = r->d[1] - 0x1F00u;
    /* 0x06CD6A move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x06CD6E movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06CD72 tst.l   d2                         */
    /* 0x06CD74 bne.b   $6cdcc                     */ if (r->d[2] != 0) goto L06CDCC;
L06CD76:
    /* 0x06CD76 movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06CD7A move.l  d0, d2                     */ r->d[2] = r->d[0];
    /* 0x06CD7C move.l  d1, d4                     */ r->d[4] = r->d[1];
    /* 0x06CD7E move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x06CD80 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x06CD82 subi.l  #$d00, d2                  */ r->d[2] = r->d[2] - 0xD00u;
    /* 0x06CD88 addi.l  #$c00, d3                  */ r->d[3] = r->d[3] + 0xC00u;
    /* 0x06CD8E subi.l  #$2000, d4                 */ r->d[4] = r->d[4] - 0x2000u;
    /* 0x06CD94 addi.l  #$1f00, d5                 */ r->d[5] = r->d[5] + 0x1F00u;
    /* 0x06CD9A jsr     $25930.l                   */ push_long(m, r, 0x06CDA0u);
    if (Gl_025930(m, r) < 0) return -1;
    /* 0x06CDA0 movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06CDA4 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06CDA6 move.b  $80(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u));
    /* 0x06CDAA andi.w  #$f, d5                    */ r->d[5] = set_word(r->d[5], r->d[5] & 0xFu);
    /* 0x06CDAE movea.l $74(a4), a0                */ r->a[0] = rd32(m, r->a[4] + 0x74u);
    /* 0x06CDB2 jsr     $2dd84.l                   */ push_long(m, r, 0x06CDB8u);
    if (Gl_02DD84(m, r) < 0) return -1;
    /* 0x06CDB8 movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06CDBC subi.l  #$4000, d1                 */ r->d[1] = r->d[1] - 0x4000u;
    /* 0x06CDC2 movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06CDC6 subq.w  #$1, d7                    */ r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    /* 0x06CDC8 bne.b   $6cd76                     */ if ((uint16_t)r->d[7] != 0) goto L06CD76;
    /* 0x06CDCA bra.b   $6cdf6                     */ goto L06CDF6;
L06CDCC:
    /* 0x06CDCC movem.l (a7), d0-d3                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    /* 0x06CDD0 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x06CDD2 move.b  $80(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u));
    /* 0x06CDD6 andi.w  #$f, d5                    */ r->d[5] = set_word(r->d[5], r->d[5] & 0xFu);
    /* 0x06CDDA movea.l $74(a4), a0                */ r->a[0] = rd32(m, r->a[4] + 0x74u);
    /* 0x06CDDE jsr     $29b76.l                   */ push_long(m, r, 0x06CDE4u);
    if (Gl_029B76(m, r) < 0) return -1;
    /* 0x06CDE4 movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06CDE8 subi.l  #$4000, d1                 */ r->d[1] = r->d[1] - 0x4000u;
    /* 0x06CDEE movem.l d0-d3, -(a7)               */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x06CDF2 subq.w  #$1, d7                    */ r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    /* 0x06CDF4 bne.b   $6cdcc                     */ if ((uint16_t)r->d[7] != 0) goto L06CDCC;
L06CDF6:
    /* 0x06CDF6 movem.l (a7)+, d0-d3               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x06CDFA addi.w  #$100, $80(a4)             */ wr16(m, r->a[4] + 0x80u, rd16(m, r->a[4] + 0x80u) + 0x100u);
    /* 0x06CE00 jsr     $6ce44(pc)                 */ push_long(m, r, 0x06CE04u);
    if (Gl_06CE44(m, r) < 0) return -1;
    /* 0x06CE04 rts                                */ r->a[7] += 4u;
    return 0;
}

