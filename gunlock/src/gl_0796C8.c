/* ROM 0x0796C8: multi-phase walker/turret enemy ($40=0 main body, $40=1 drone, $40=2 pod launcher) */
#include "gl_auto.h"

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

/* ROM 0x0307F4: accumulate active locks on this object. */
static int sub_0307F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_0307F8(m, r);
}

/* ROM 0x030880: detach the two banks of locks, preserving both BSR frames. */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_030884(m, r);

}

/* ROM 0x03A3B8: allocate a slot, alternating forward and backward scans. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);
    uint32_t toggle = r->a[5] + 0x6209u;
    uint8_t flip = (uint8_t)~rd8(m, toggle);
    wr8(m, toggle, flip);
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = flip & 0x80u ? 0x418A08u - (i + 1u) * 0x180u : 0x414208u + i * 0x180u;
        if (rd16(m, slot)) continue;
        r->a[1] = slot;
        wr16(m, slot, r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x3904Cu + (int16_t)r->d[3] * 4u));
        for (unsigned j = 0; j < 3; ++j) wr32(m, slot + 8u + j * 4u, r->d[j]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr32(m, slot + 0x24u, 0x07FF07FFu);
        r->a[7] += 8u;
        return 0;
    }
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x03A606: allocate a slot, alternating forward and backward scans. */
static int sub_03A606(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);
    uint32_t toggle = r->a[5] + 0x620Du;
    uint8_t flip = (uint8_t)~rd8(m, toggle);
    wr8(m, toggle, flip);
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = flip & 0x80u ? 0x41DE08u - (i + 1u) * 0x80u : 0x41C608u + i * 0x80u;
        if (rd16(m, slot)) continue;
        r->a[1] = slot;
        wr16(m, slot, r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x394B4u + (int16_t)r->d[3] * 4u));
        for (unsigned j = 0; j < 3; ++j) wr32(m, slot + 8u + j * 4u, r->d[j]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr32(m, slot + 0x24u, 0x07FF07FFu);
        r->a[7] += 8u;
        return 0;
    }
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x03A8EA: select nearest active player slot into A1 */
static void sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint8_t d4b;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    d4b = rd8(m, a5 - 0x34EEu);                    /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {           /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                    /* 0x03A92A */
        r->a[7] += 4u;
        return;
    }
    if ((d4b & 1u) == 0u) {                        /* 0x03A8FC..0x03A900 */
        r->a[1] = a5 - 0x33ECu;                    /* 0x03A930 */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, r->d[1]);                      /* 0x03A902 */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
}

/* ROM 0x009E4E: sine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009EF6) */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009EF6u;                         /* 0x009E4E lea.l $9ef6(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E52 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E56 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E5C rts */
}

/* ROM 0x009E5E: cosine table lookup (angle byte D0 -> signed 32-bit in D0, A0 = 0x009F76) */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx;
    int16_t val;

    r->a[0] = 0x00009F76u;                         /* 0x009E5E lea.l $9f76(pc),a0 */
    idx = (uint16_t)(r->d[0] & 0x00FFu);           /* 0x009E62 andi.w #$ff,d0 */
    val = (int16_t)rd16(m, r->a[0] + ((uint32_t)idx << 1)); /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)val;              /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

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

/* ROM 0x02A0D4: project (D0, D1) through layer-1 camera at A5-0x4100 -> screen (D0.w, D1.w) */
static void sub_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d2w = (int16_t)rd16(m, a5 - 0x40FCu);  /* 0x02A0D4 move.w -$40fc(a5),d2 */

    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    r->d[0] = divs_w_op(r->d[0], d2w);             /* 0x02A0D8 divs.w d2,d0 */
    r->d[1] -= rd32(m, a5 - 0x4100u);              /* 0x02A0DA sub.l -$4100(a5),d1 */
    r->d[1] = divs_w_op(r->d[1], d2w);             /* 0x02A0DE divs.w d2,d1 */
    r->a[7] += 4u;                                 /* 0x02A0E0 rts */
}

/* ROM 0x047DEA: initialize animation descriptor at A3 from tables 0x047ECC (D1) / 0x047EEC (D0) */
static void sub_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                          /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)((int32_t)(int16_t)r->d[1] * 4))); /* 0x047DEE */
    a0 = rd32(m, 0x00047EECu + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x047DF6 */
    wr32(m, a3 + 0x08u, rd32(m, a0));              /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));              /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 0x04u, a0);                       /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x047E08 rts */
}

/* The last TST in each tile probe is on D2 unless the first three
 * tiles are occupied. In that case D0 addresses the fourth tile. */
static int solid_tile(const f3mem_t *m, const f3regs_t *r)
{
    return rd16(m, r->a[2] + (int16_t)r->d[2] + 2u) != 0u &&
           rd16(m, r->a[2] + (int16_t)r->d[0] + 2u) != 0u;
}

/* ROM 0x03CDCE: clear the eight particle records. */
static int sub_03CDCE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x80u;
    r->d[0] = 0;
    for (unsigned i = 0; i < 8; ++i) {
        wr32(m, r->a[0], 0u);
        r->a[0] += 0x20u;
    }
    r->d[1] = 0xFFFFu;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047E0A: place an animated part at a polar offset. The three
 * records initialized here use the 32- and 16-direction variants. */
static int sub_047E0A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x047E10u);
    if (Gl_04B65C(m, r) < 0) return -1;
    uint32_t obj = r->a[4], part = r->a[3];
    r->d[0] += rd32(m, obj + 8u);
    r->d[1] += rd32(m, obj + 12u);
    r->d[2] = rd32(m, obj + 16u) + 0x100u;
    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u));
    /* 0x047E32..0x047E50 */
    uint16_t frame = rd16(m, part) + 1u;
    wr16(m, part, frame);
    uint16_t row = rd16(m, rd32(m, part + 4u) + 2u * (int16_t)frame);
    if ((int16_t)row < 0) {
        row = 0;
        wr16(m, part, 0u);
        r->d[6] = 0;
    }
    /* 0x047E6A..0x047E80 */
    unsigned shift = rd16(m, part + 2u) ? 4u : 3u;
    r->d[5] = set_word(r->d[5], (uint8_t)(r->d[5] + (1u << (shift-1))) >> shift);
    uint16_t offset = (row << (8u - shift)) * 6u;
    /* 0x047EAE..0x047ECA */
    r->d[6] = set_word(r->d[6], offset);
    r->d[3] = ((uint32_t)(uint16_t)(offset / 3u) << 16) | ((r->d[3] & 0xC0u) + 0x12u);
    r->a[0] = rd32(m, part + 8u) + (int16_t)offset;
    r->a[3] = rd32(m, part + 12u);
    return Gl_02A04E(m, r);
}

/* 0x03C830: Allocate a drone effect and resolve its velocity. */
static int sub_03C830(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03C830 jsr     $3c61c(pc)                 */ push_long(m, r, 0x03C834u);
    if (Gl_03C61C(m, r) < 0) return -1;
    if (!r->a[1]) { r->a[7] += 4u; return 0; }
    /* 0x03C834 andi.w  #$3, d4                    */ r->d[4] = set_word(r->d[4], r->d[4] & 3u);
    /* 0x03C838 lsl.w   #$4, d4                    */ r->d[4] = set_word(r->d[4], r->d[4] << 4u);
    /* 0x03C83A add.w   -$5cf0(a5), d4             */ r->d[4] = set_word(r->d[4], r->d[4] + rd16(m, r->a[5] - 0x5CF0u));
    /* 0x03C83E move.w  $3c59c(pc, d4.w * 2), d4   */ r->d[4] = set_word(r->d[4], rd16(m, 0x3C59Cu + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u));
    /* 0x03C844 tst.b   -$34ef(a5)                 */
    /* 0x03C848 beq.w   $3c87a                     */ if (rd8(m, r->a[5] - 0x34EFu) == 0) goto L03C87A;
    /* 0x03C84C move.b  d5, d0                     */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[5]);
    /* 0x03C84E move.b  d0, d1                     */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    /* 0x03C850 jsr     $9e5e.l                    */ push_long(m, r, 0x03C856u);
    sub_009E5E(m, r);
    /* 0x03C856 muls.w  d4, d0                     */ r->d[0] = (int32_t)(int16_t)r->d[4] * (int16_t)r->d[0];
    /* 0x03C858 asl.l   #$6, d0                    */ r->d[0] = r->d[0] << 6u;
    /* 0x03C85A swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x03C85C ext.l   d0                         */ r->d[0] = (int32_t)(int16_t)r->d[0];
    /* 0x03C85E move.l  d0, $14(a1)                */ wr32(m, r->a[1] + 0x14u, r->d[0]);
    /* 0x03C862 move.b  d1, d0                     */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[1]);
    /* 0x03C864 jsr     $9e4e.l                    */ push_long(m, r, 0x03C86Au);
    sub_009E4E(m, r);
    /* 0x03C86A muls.w  d4, d0                     */ r->d[0] = (int32_t)(int16_t)r->d[4] * (int16_t)r->d[0];
    /* 0x03C86C asl.l   #$6, d0                    */ r->d[0] = r->d[0] << 6u;
    /* 0x03C86E swap    d0                         */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x03C870 ext.l   d0                         */ r->d[0] = (int32_t)(int16_t)r->d[0];
    /* 0x03C872 move.l  d0, $18(a1)                */ wr32(m, r->a[1] + 0x18u, r->d[0]);
    /* 0x03C876 tst.l   a1                         */
    /* 0x03C878 rts                                */ r->a[7] += 4u;
    return 0;
L03C87A:
    /* 0x03C87A move.l  #$ffffffff, (a1)           */ wr32(m, r->a[1], 0xFFFFFFFFu);
    /* 0x03C880 suba.l  a1, a1                     */ r->a[1] = r->a[1] - r->a[1];
    /* 0x03C882 tst.l   a1                         */
    /* 0x03C884 rts                                */ r->a[7] += 4u;
    return 0;
}

/* 0x042DFC: Spawn an attached effect. */
static int sub_042DFC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x042DFC movem.l d0-d4/a1, -(a7)            */ push_long(m, r, r->a[1]);
    for (int k = 4; k >= 0; --k) push_long(m, r, r->d[k]);
    /* 0x042E00 tst.w   -$5ce4(a5)                 */
    /* 0x042E04 bne.b   $42e44                     */ if (rd16(m, r->a[5] - 0x5CE4u) != 0) goto L042E44;
    /* 0x042E06 move.b  -$34ef(a5), d2             */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x34EFu));
    /* 0x042E0A andi.b  #$3, d2                    */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] & 3u);
    /* 0x042E0E beq.b   $42e44                     */ if ((uint8_t)r->d[2] == 0) goto L042E44;
    /* 0x042E10 clr.l   d2                         */ r->d[2] = 0u;
    /* 0x042E12 move.w  #$3c, d3                   */ r->d[3] = set_word(r->d[3], 0x3Cu);
    /* 0x042E16 andi.l  #$ffffff, d4               */ r->d[4] = r->d[4] & 0xFFFFFFu;
    /* 0x042E1C addi.l  #$2000000, d4              */ r->d[4] = r->d[4] + 0x2000000u;
    /* 0x042E22 jsr     $3a3b8.l                   */ push_long(m, r, 0x042E28u);
    if (sub_03A3B8(m, r) < 0) return -1;
    /* 0x042E28 beq.b   $42e44                     */ if (r->a[1] == 0) goto L042E44;
    /* 0x042E2A move.l  a4, $60(a1)                */ wr32(m, r->a[1] + 0x60u, r->a[4]);
    /* 0x042E2E sub.l   $8(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 8u);
    /* 0x042E32 sub.l   $c(a4), d1                 */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0xCu);
    /* 0x042E36 asr.l   #$8, d0                    */ r->d[0] = (int32_t)r->d[0] >> 8u;
    /* 0x042E38 asr.l   #$8, d1                    */ r->d[1] = (int32_t)r->d[1] >> 8u;
    /* 0x042E3A move.w  d0, $64(a1)                */ wr16(m, r->a[1] + 0x64u, r->d[0]);
    /* 0x042E3E move.w  d1, $66(a1)                */ wr16(m, r->a[1] + 0x66u, r->d[1]);
    /* 0x042E42 moveq   #$1, d0                    */ r->d[0] = 1u;
L042E44:
    /* 0x042E44 movem.l (a7)+, d0-d4/a1            */ for (int k = 0; k < 5; ++k) r->d[k] = rd32(m, r->a[7] + k * 4u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    /* 0x042E48 rts                                */ r->a[7] += 4u;
    return 0;
}

/* 0x07A0D8: Initialize the drone relative to its parent. */
static int sub_07A0D8(const f3mem_t *m, f3regs_t *r)
{
    /* 0x07A0D8 move.w  #$26, $46(a4)              */ wr16(m, r->a[4] + 0x46u, 0x26u);
    /* 0x07A0DE sf.b    $62(a4)                    */ wr8(m, r->a[4] + 0x62u, 0u);
    /* 0x07A0E2 moveq   #$0, d0                    */ r->d[0] = 0u;
    /* 0x07A0E4 move.w  d0, $60(a4)                */ wr16(m, r->a[4] + 0x60u, r->d[0]);
    /* 0x07A0E8 move.l  d0, $64(a4)                */ wr32(m, r->a[4] + 0x64u, r->d[0]);
    /* 0x07A0EC move.l  d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, r->d[0]);
    /* 0x07A0F0 move.l  d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x07A0F4 move.l  d0, $20(a4)                */ wr32(m, r->a[4] + 0x20u, r->d[0]);
    /* 0x07A0F8 move.w  #$3c, $36(a4)              */ wr16(m, r->a[4] + 0x36u, 0x3Cu);
    /* 0x07A0FE move.l  #$800, $28(a4)             */ wr32(m, r->a[4] + 0x28u, 0x800u);
    /* 0x07A106 move.l  #$c00, $2c(a4)             */ wr32(m, r->a[4] + 0x2Cu, 0xC00u);
    /* 0x07A10E movea.l $30(a4), a0                */ r->a[0] = rd32(m, r->a[4] + 0x30u);
    /* 0x07A112 movem.l $8(a0), d0-d1              */ r->d[0] = rd32(m, r->a[0] + 8u);
    r->d[1] = rd32(m, r->a[0] + 8u + 4u);
    /* 0x07A118 movem.l d0-d1, $80(a4)             */ wr32(m, r->a[4] + 0x80u, r->d[0]);
    wr32(m, r->a[4] + 0x80u + 4u, r->d[1]);
    /* 0x07A11E move.l  #$fffff000, $70(a4)        */ wr32(m, r->a[4] + 0x70u, 0xFFFFF000u);
    /* 0x07A126 move.l  #$fffffc00, $1c(a4)        */ wr32(m, r->a[4] + 0x1Cu, 0xFFFFFC00u);
    /* 0x07A12E move.l  #$3c00, $6c(a4)            */ wr32(m, r->a[4] + 0x6Cu, 0x3C00u);
    /* 0x07A136 move.l  #$400, $18(a4)             */ wr32(m, r->a[4] + 0x18u, 0x400u);
    /* 0x07A13E move.l  #$ffffc000, $68(a4)        */ wr32(m, r->a[4] + 0x68u, 0xFFFFC000u);
    /* 0x07A146 tst.b   $43(a4)                    */
    /* 0x07A14A bne.b   $7a158                     */ if (rd8(m, r->a[4] + 0x43u) != 0) goto L07A158;
    /* 0x07A14C neg.l   $6c(a4)                    */ wr32(m, r->a[4] + 0x6Cu, 0u - rd32(m, r->a[4] + 0x6Cu));
    /* 0x07A150 neg.l   $68(a4)                    */ wr32(m, r->a[4] + 0x68u, 0u - rd32(m, r->a[4] + 0x68u));
    /* 0x07A154 neg.l   $18(a4)                    */ wr32(m, r->a[4] + 0x18u, 0u - rd32(m, r->a[4] + 0x18u));
L07A158:
    /* 0x07A158 move.l  #$300, $20(a4)             */ wr32(m, r->a[4] + 0x20u, 0x300u);
    /* 0x07A160 sf.b    $a0(a4)                    */ wr8(m, r->a[4] + 0xA0u, 0u);
    /* 0x07A164 move.l  #$7a16c, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7A16Cu);
    /* 0x07A16C jsr     $7a354(pc)                 */ push_long(m, r, 0x07A170u);
    if (Gl_07A354(m, r) < 0) return -1;
    /* 0x07A170 cmpi.l  #$100, $10(a4)             */
    /* 0x07A178 beq.w   $7a224                     */ if (rd32(m, r->a[4] + 0x10u) == 0x100u) goto L07A224;
    /* 0x07A17C tst.l   $20(a4)                    */
    /* 0x07A180 bpl.b   $7a1a6                     */ if ((int32_t)rd32(m, r->a[4] + 0x20u) >= 0) goto L07A1A6;
    /* 0x07A182 tst.b   $a0(a4)                    */
    /* 0x07A186 bmi.b   $7a1a6                     */ if ((int8_t)rd8(m, r->a[4] + 0xA0u) < 0) goto L07A1A6;
    /* 0x07A188 move.l  $6c(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x6Cu);
    /* 0x07A18C move.l  d0, d1                     */ r->d[1] = r->d[0];
    /* 0x07A18E asr.l   #$2, d1                    */ r->d[1] = (int32_t)r->d[1] >> 2u;
    /* 0x07A190 sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A192 move.l  d0, $6c(a4)                */ wr32(m, r->a[4] + 0x6Cu, r->d[0]);
    /* 0x07A196 move.l  $70(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x70u);
    /* 0x07A19A neg.l   d0                         */ r->d[0] = 0u - r->d[0];
    /* 0x07A19C add.l   d0, d0                     */ r->d[0] = r->d[0] + r->d[0];
    /* 0x07A19E move.l  d0, $70(a4)                */ wr32(m, r->a[4] + 0x70u, r->d[0]);
    /* 0x07A1A2 st.b    $a0(a4)                    */ wr8(m, r->a[4] + 0xA0u, 0xFFu);
L07A1A6:
    /* 0x07A1A6 move.l  $80(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x80u);
    /* 0x07A1AA add.l   $6c(a4), d0                */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x6Cu);
    /* 0x07A1AE sub.l   $8(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 8u);
    /* 0x07A1B2 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A1B4 move.l  $18(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x18u);
    /* 0x07A1B8 sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A1BA asr.l   #$4, d0                    */ r->d[0] = (int32_t)r->d[0] >> 4u;
    /* 0x07A1BC add.l   d0, d1                     */ r->d[1] = r->d[1] + r->d[0];
    /* 0x07A1BE move.l  d1, $18(a4)                */ wr32(m, r->a[4] + 0x18u, r->d[1]);
    /* 0x07A1C2 add.l   d1, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[1]);
    /* 0x07A1C6 move.l  $84(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x84u);
    /* 0x07A1CA add.l   $70(a4), d0                */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x70u);
    /* 0x07A1CE sub.l   $c(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0xCu);
    /* 0x07A1D2 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A1D4 move.l  $1c(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x07A1D8 sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A1DA asr.l   #$4, d0                    */ r->d[0] = (int32_t)r->d[0] >> 4u;
    /* 0x07A1DC add.l   d0, d1                     */ r->d[1] = r->d[1] + r->d[0];
    /* 0x07A1DE move.l  d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[1]);
    /* 0x07A1E2 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x07A1E6 move.l  #$fffff800, d0             */ r->d[0] = 0xFFFFF800u;
    /* 0x07A1EC sub.l   $10(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x10u);
    /* 0x07A1F0 asr.l   #$4, d0                    */ r->d[0] = (int32_t)r->d[0] >> 4u;
    /* 0x07A1F2 cmp.l   $20(a4), d0                */
    /* 0x07A1F6 ble.b   $7a1fe                     */ if ((int32_t)r->d[0] <= (int32_t)rd32(m, r->a[4] + 0x20u)) goto L07A1FE;
    /* 0x07A1F8 move.l  d0, $20(a4)                */ wr32(m, r->a[4] + 0x20u, r->d[0]);
    /* 0x07A1FC bra.b   $7a206                     */ goto L07A206;
L07A1FE:
    /* 0x07A1FE subi.l  #$20, $20(a4)              */ wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) - 0x20u);
L07A206:
    /* 0x07A206 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x07A20A add.l   $20(a4), d2                */ r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x20u);
    /* 0x07A20E cmpi.l  #$100, d2                  */
    /* 0x07A214 bge.b   $7a21c                     */ if ((int32_t)r->d[2] >= (int32_t)0x100u) goto L07A21C;
    /* 0x07A216 move.l  #$100, d2                  */ r->d[2] = 0x100u;
L07A21C:
    /* 0x07A21C move.l  d2, $10(a4)                */ wr32(m, r->a[4] + 0x10u, r->d[2]);
    /* 0x07A220 bra.w   $7a378                     */ return Gl_07A378(m, r);
L07A224:
    /* 0x07A224 move.w  #$28, $46(a4)              */ wr16(m, r->a[4] + 0x46u, 0x28u);
    /* 0x07A22A moveq   #$0, d0                    */ r->d[0] = 0u;
    /* 0x07A22C move.l  d0, $20(a4)                */ wr32(m, r->a[4] + 0x20u, r->d[0]);
    /* 0x07A230 move.l  d0, $10(a4)                */ wr32(m, r->a[4] + 0x10u, r->d[0]);
    /* 0x07A234 move.w  #$1400, $a0(a4)            */ wr16(m, r->a[4] + 0xA0u, 0x1400u);
    /* 0x07A23A move.l  $68(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x68u);
    /* 0x07A23E add.l   d0, d0                     */ r->d[0] = r->d[0] + r->d[0];
    /* 0x07A240 move.l  d0, $a4(a4)                */ wr32(m, r->a[4] + 0xA4u, r->d[0]);
    /* 0x07A244 move.w  #$d2, $a8(a4)              */ wr16(m, r->a[4] + 0xA8u, 0xD2u);
    /* 0x07A24A move.l  #$7a252, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7A252u);
    /* 0x07A252 subq.w  #$1, $a8(a4)               */ wr16(m, r->a[4] + 0xA8u, rd16(m, r->a[4] + 0xA8u) - 1u);
    /* 0x07A256 bmi.w   $7a312                     */ if ((int16_t)rd16(m, r->a[4] + 0xA8u) < 0) goto L07A312;
    /* 0x07A25A tst.b   -$34ef(a5)                 */
    /* 0x07A25E beq.w   $7a312                     */ if (rd8(m, r->a[5] - 0x34EFu) == 0) goto L07A312;
    /* 0x07A262 jsr     $7a354(pc)                 */ push_long(m, r, 0x07A266u);
    if (Gl_07A354(m, r) < 0) return -1;
    /* 0x07A266 move.l  $a4(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0xA4u);
    /* 0x07A26A move.l  $68(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x68u);
    /* 0x07A26E sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A270 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A272 add.l   d0, d1                     */ r->d[1] = r->d[1] + r->d[0];
    /* 0x07A274 move.l  d1, $68(a4)                */ wr32(m, r->a[4] + 0x68u, r->d[1]);
    /* 0x07A278 move.l  $80(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x80u);
    /* 0x07A27C add.l   $6c(a4), d0                */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x6Cu);
    /* 0x07A280 sub.l   $8(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 8u);
    /* 0x07A284 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A286 move.l  $18(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x18u);
    /* 0x07A28A sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A28C asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A28E add.l   d0, d1                     */ r->d[1] = r->d[1] + r->d[0];
    /* 0x07A290 move.l  d1, $18(a4)                */ wr32(m, r->a[4] + 0x18u, r->d[1]);
    /* 0x07A294 add.l   d1, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[1]);
    /* 0x07A298 move.l  $84(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x84u);
    /* 0x07A29C add.l   $70(a4), d0                */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x70u);
    /* 0x07A2A0 sub.l   $c(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0xCu);
    /* 0x07A2A4 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A2A6 move.l  $1c(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x07A2AA sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A2AC asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A2AE add.l   d0, d1                     */ r->d[1] = r->d[1] + r->d[0];
    /* 0x07A2B0 move.l  d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[1]);
    /* 0x07A2B4 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x07A2B8 move.w  -$5cf0(a5), d0             */ r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x07A2BC lsl.w   #$4, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 4u);
    /* 0x07A2BE addi.w  #$100, d0                  */ r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);
    /* 0x07A2C2 move.w  $a0(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA0u));
    /* 0x07A2C6 sub.w   d0, d3                     */ r->d[3] = set_word(r->d[3], r->d[3] - r->d[0]);
    /* 0x07A2C8 move.w  d3, $a0(a4)                */ wr16(m, r->a[4] + 0xA0u, r->d[3]);
    /* 0x07A2CC bpl.b   $7a30e                     */ if ((int16_t)rd16(m, r->a[4] + 0xA0u) >= 0) goto L07A30E;
    /* 0x07A2CE move.w  #$e00, $a0(a4)             */ wr16(m, r->a[4] + 0xA0u, 0xE00u);
    /* 0x07A2D4 move.l  -$7f0a(a5), d5             */ r->d[5] = rd32(m, r->a[5] - 0x7F0Au);
    /* 0x07A2D8 move.w  $2(a4), d0                 */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 2u));
    /* 0x07A2DC andi.w  #$1f, d0                   */ r->d[0] = set_word(r->d[0], r->d[0] & 0x1Fu);
    /* 0x07A2E0 rol.l   d0, d5                     */ r->d[5] = (r->d[5] << (r->d[0] & 31u)) | (r->d[5] >> ((0u - r->d[0]) & 31u));
    /* 0x07A2E2 andi.b  #$3f, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] & 0x3Fu);
    /* 0x07A2E6 move.b  d5, d0                     */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[5]);
    /* 0x07A2E8 lsr.b   #$2, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] >> 2u);
    /* 0x07A2EA sub.b   d0, d5                     */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] - r->d[0]);
    /* 0x07A2EC addi.b  #$b0, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0xB0u);
    /* 0x07A2F0 move.l  $8(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x07A2F4 move.l  $c(a4), d1                 */ r->d[1] = rd32(m, r->a[4] + 0xCu);
    /* 0x07A2F8 subi.l  #$800, d1                  */ r->d[1] = r->d[1] - 0x800u;
    /* 0x07A2FE move.l  #$70000, d4                */ r->d[4] = 0x70000u;
    /* 0x07A304 lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x07A308 jsr     $3c830.l                   */ push_long(m, r, 0x07A30Eu);
    if (sub_03C830(m, r) < 0) return -1;
L07A30E:
    /* 0x07A30E bra.w   $7a3f2                     */ return Gl_07A3F2(m, r);
L07A312:
    /* 0x07A312 st.b    $62(a4)                    */ wr8(m, r->a[4] + 0x62u, 0xFFu);
    /* 0x07A316 move.l  #$7a31e, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7A31Eu);
    /* 0x07A31E move.l  $a4(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0xA4u);
    /* 0x07A322 move.l  $68(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x68u);
    /* 0x07A326 sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A328 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x07A32A add.l   d0, d1                     */ r->d[1] = r->d[1] + r->d[0];
    /* 0x07A32C move.l  d1, $68(a4)                */ wr32(m, r->a[4] + 0x68u, r->d[1]);
    /* 0x07A330 move.l  $18(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    /* 0x07A334 move.l  d0, d1                     */ r->d[1] = r->d[0];
    /* 0x07A336 asr.l   #$4, d1                    */ r->d[1] = (int32_t)r->d[1] >> 4u;
    /* 0x07A338 sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A33A move.l  d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, r->d[0]);
    /* 0x07A33E add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x07A342 move.l  $1c(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x07A346 subq.l  #$4, d0                    */ r->d[0] = r->d[0] - 4u;
    /* 0x07A348 move.l  d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x07A34C add.l   d0, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[0]);
    /* 0x07A350 bra.w   $7a3f2                     */ return Gl_07A3F2(m, r);
}

/* 0x07A654: Draw or release one pod. */
static int sub_07A654(const f3mem_t *m, f3regs_t *r)
{
    /* 0x07A654 move.b  d5, d0                     */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[5]);
    /* 0x07A656 jsr     $9e4e.l                    */ push_long(m, r, 0x07A65Cu);
    sub_009E4E(m, r);
    /* 0x07A65C muls.w  d7, d0                     */ r->d[0] = (int32_t)(int16_t)r->d[7] * (int16_t)r->d[0];
    /* 0x07A65E asr.l   #$6, d0                    */ r->d[0] = (int32_t)r->d[0] >> 6u;
    /* 0x07A660 move.l  d0, d1                     */ r->d[1] = r->d[0];
    /* 0x07A662 move.b  d5, d0                     */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[5]);
    /* 0x07A664 jsr     $9e5e.l                    */ push_long(m, r, 0x07A66Au);
    sub_009E5E(m, r);
    /* 0x07A66A muls.w  d7, d0                     */ r->d[0] = (int32_t)(int16_t)r->d[7] * (int16_t)r->d[0];
    /* 0x07A66C asr.l   #$6, d0                    */ r->d[0] = (int32_t)r->d[0] >> 6u;
    /* 0x07A66E add.l   $8(a4), d0                 */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 8u);
    /* 0x07A672 add.l   $c(a4), d1                 */ r->d[1] = r->d[1] + rd32(m, r->a[4] + 0xCu);
    /* 0x07A676 tst.b   (a3)                       */
    /* 0x07A678 beq.b   $7a694                     */ if (rd8(m, r->a[3]) == 0) goto L07A694;
    /* 0x07A67A bpl.b   $7a696                     */ if ((int8_t)rd8(m, r->a[3]) >= 0) goto L07A696;
    /* 0x07A67C move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x07A680 lea.l   $c0bca.l, a0               */ r->a[0] = 0xC0BCAu;
    /* 0x07A686 move.w  $6c(a4), d5                */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x6Cu));
    /* 0x07A68A move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x07A68E jmp     $29b76.l                   */ return Gl_029B76(m, r);
L07A694:
    /* 0x07A694 rts                                */ r->a[7] += 4u;
    return 0;
L07A696:
    /* 0x07A696 clr.b   (a3)                       */ wr8(m, r->a[3], 0u);
    /* 0x07A698 move.l  d0, d2                     */ r->d[2] = r->d[0];
    /* 0x07A69A sub.l   -$2968(a5), d2             */ r->d[2] = r->d[2] - rd32(m, r->a[5] - 0x2968u);
    /* 0x07A69E addi.l  #$7800, d2                 */ r->d[2] = r->d[2] + 0x7800u;
    /* 0x07A6A4 cmpi.l  #$f000, d2                 */
    /* 0x07A6AA bhi.b   $7a700                     */ if (r->d[2] > 0xF000u) goto L07A700;
    /* 0x07A6AC movem.l d0-d1, -(a7)               */ push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x07A6B0 jsr     $3a8ea.l                   */ push_long(m, r, 0x07A6B6u);
    sub_03A8EA(m, r);
    /* 0x07A6B6 movem.l (a7), d0-d1                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    /* 0x07A6BA movem.l $8(a1), d2-d3              */ r->d[2] = rd32(m, r->a[1] + 8u);
    r->d[3] = rd32(m, r->a[1] + 8u + 4u);
    /* 0x07A6C0 jsr     $afa4.l                    */ push_long(m, r, 0x07A6C6u);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x07A6C6 move.b  d0, d4                     */ r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    /* 0x07A6C8 addq.b  #$4, d4                    */ r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(r->d[4] + 4u);
    /* 0x07A6CA movem.l (a7), d0-d1                */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    /* 0x07A6CE swap    d4                         */ r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);
    /* 0x07A6D0 andi.l  #$f80000, d4               */ r->d[4] = r->d[4] & 0xF80000u;
    /* 0x07A6D6 ori.l   #$1001c00, d4              */ r->d[4] = r->d[4] | 0x1001C00u;
    /* 0x07A6DC move.w  -$5cf0(a5), d5             */ r->d[5] = set_word(r->d[5], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x07A6E0 lsl.w   #$7, d5                    */ r->d[5] = set_word(r->d[5], r->d[5] << 7u);
    /* 0x07A6E2 clr.b   d5                         */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0u);
    /* 0x07A6E4 or.w    d5, d4                     */ r->d[4] = set_word(r->d[4], r->d[4] | r->d[5]);
    /* 0x07A6E6 jsr     $42dfc.l                   */ push_long(m, r, 0x07A6ECu);
    if (sub_042DFC(m, r) < 0) return -1;
    /* 0x07A6EC movem.l (a7)+, d0-d1               */ r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x07A6F0 moveq   #$a, d3                    */ r->d[3] = 0xAu;
    /* 0x07A6F2 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x07A6F4 lea.l   $c4e94.l, a0               */ r->a[0] = 0xC4E94u;
    /* 0x07A6FA jsr     $2d844.l                   */ push_long(m, r, 0x07A700u);
    if (Gl_02D844(m, r) < 0) return -1;
L07A700:
    /* 0x07A700 rts                                */ r->a[7] += 4u;
    return 0;
}

static int sub_07A4FA(const f3mem_t *m, f3regs_t *r)
{

    /* The initializer installs 07A544. On reaching ground level it
     * switches to 07A5BE, which releases the pods eight ticks apart. */
    if (r->pc == 0x07A544u) goto L07A544;
    if (r->pc == 0x07A5BEu) goto L07A5BE;
    /* 0x07A4FA tst.b   -$34ef(a5)                 */
    /* 0x07A4FE bne.b   $7a504                     */ if (rd8(m, r->a[5] - 0x34EFu) != 0) goto L07A504;
    /* 0x07A500 clr.w   (a4)                       */ wr16(m, r->a[4], 0u);
    /* 0x07A502 rts                                */ r->a[7] += 4u;
    return 0;
L07A504:
    /* 0x07A504 move.w  #$24, -(a7)                */ push_word(m, r, 0x24u);
    /* 0x07A508 jsr     $b562a.l                   */ push_long(m, r, 0x07A50Eu);
    if (request_sound(m, r) < 0) return -1;
    /* 0x07A50E addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x07A510 move.l  #$ffffffff, $80(a4)        */ wr32(m, r->a[4] + 0x80u, 0xFFFFFFFFu);
    /* 0x07A518 clr.w   $6c(a4)                    */ wr16(m, r->a[4] + 0x6Cu, 0u);
    /* 0x07A51C move.w  #$c, $46(a4)               */ wr16(m, r->a[4] + 0x46u, 0xCu);
    /* 0x07A522 move.b  $43(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x43u));
    /* 0x07A526 lsl.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 8u);
    /* 0x07A528 move.w  d0, $38(a4)                */ wr16(m, r->a[4] + 0x38u, r->d[0]);
    /* 0x07A52C clr.l   $64(a4)                    */ wr32(m, r->a[4] + 0x64u, 0u);
    /* 0x07A530 move.l  #$1c000, $68(a4)           */ wr32(m, r->a[4] + 0x68u, 0x1C000u);
    /* 0x07A538 clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x07A53C move.l  #$7a544, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7A544u);
L07A544:
    /* 0x07A544 cmpi.l  #$100, $10(a4)             */
    /* 0x07A54C beq.w   $7a5ac                     */ if (rd32(m, r->a[4] + 0x10u) == 0x100u) goto L07A5AC;
    /* 0x07A550 move.l  $68(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x68u);
    /* 0x07A554 subi.l  #$600, d0                  */ r->d[0] = r->d[0] - 0x600u;
    /* 0x07A55A move.l  d0, $68(a4)                */ wr32(m, r->a[4] + 0x68u, r->d[0]);
    /* 0x07A55E add.l   d0, $64(a4)                */ wr32(m, r->a[4] + 0x64u, rd32(m, r->a[4] + 0x64u) + r->d[0]);
    /* 0x07A562 move.l  $20(a4), d6                */ r->d[6] = rd32(m, r->a[4] + 0x20u);
    /* 0x07A566 cmpi.l  #$1800, $10(a4)            */
    /* 0x07A56E ble.b   $7a582                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) <= (int32_t)0x1800u) goto L07A582;
    /* 0x07A570 subq.l  #$8, d6                    */ r->d[6] = r->d[6] - 8u;
    /* 0x07A572 cmpi.l  #$fffffe80, d6             */
    /* 0x07A578 bge.b   $7a58e                     */ if ((int32_t)r->d[6] >= (int32_t)0xFFFFFE80u) goto L07A58E;
    /* 0x07A57A move.l  #$fffffe80, d6             */ r->d[6] = 0xFFFFFE80u;
    /* 0x07A580 bra.b   $7a58e                     */ goto L07A58E;
L07A582:
    /* 0x07A582 addq.l  #$8, d6                    */ r->d[6] = r->d[6] + 8u;
    /* 0x07A584 cmpi.l  #$ffffffe0, d6             */
    /* 0x07A58A ble.b   $7a58e                     */ if ((int32_t)r->d[6] <= (int32_t)0xFFFFFFE0u) goto L07A58E;
    /* 0x07A58C moveq   #$e0, d6                   */ r->d[6] = 0xFFFFFFE0u;
L07A58E:
    /* 0x07A58E move.l  d6, $20(a4)                */ wr32(m, r->a[4] + 0x20u, r->d[6]);
    /* 0x07A592 add.l   d6, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[6]);
    /* 0x07A596 cmpi.l  #$100, $10(a4)             */
    /* 0x07A59E bge.b   $7a5a8                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= (int32_t)0x100u) goto L07A5A8;
    /* 0x07A5A0 move.l  #$100, $10(a4)             */ wr32(m, r->a[4] + 0x10u, 0x100u);
L07A5A8:
    /* 0x07A5A8 bra.w   $7a600                     */ goto L07A600;
L07A5AC:
    /* 0x07A5AC clr.w   $a2(a4)                    */ wr16(m, r->a[4] + 0xA2u, 0u);
    /* 0x07A5B0 move.w  #$20, $a0(a4)              */ wr16(m, r->a[4] + 0xA0u, 0x20u);
    /* 0x07A5B6 move.l  #$7a5be, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7A5BEu);
L07A5BE:
    /* 0x07A5BE move.l  $68(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x68u);
    /* 0x07A5C2 move.l  d0, d1                     */ r->d[1] = r->d[0];
    /* 0x07A5C4 asr.l   #$6, d1                    */ r->d[1] = (int32_t)r->d[1] >> 6u;
    /* 0x07A5C6 sub.l   d1, d0                     */ r->d[0] = r->d[0] - r->d[1];
    /* 0x07A5C8 move.l  d0, $68(a4)                */ wr32(m, r->a[4] + 0x68u, r->d[0]);
    /* 0x07A5CC add.l   d0, $64(a4)                */ wr32(m, r->a[4] + 0x64u, rd32(m, r->a[4] + 0x64u) + r->d[0]);
    /* 0x07A5D0 move.w  $a0(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xA0u));
    /* 0x07A5D4 subq.w  #$1, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] - 1u);
    /* 0x07A5D6 move.w  d0, $a0(a4)                */ wr16(m, r->a[4] + 0xA0u, r->d[0]);
    /* 0x07A5DA cmpi.w  #$fff8, d0                 */
    /* 0x07A5DE blt.w   $7a702                     */ if ((int16_t)r->d[0] < (int16_t)0xFFF8u) goto L07A702;
    /* 0x07A5E2 andi.w  #$7, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] & 7u);
    /* 0x07A5E6 bne.b   $7a600                     */ if ((uint16_t)r->d[0] != 0) goto L07A600;
    /* 0x07A5E8 move.w  $a2(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xA2u));
    /* 0x07A5EC cmpi.w  #$4, d0                    */
    /* 0x07A5F0 bcc.b   $7a600                     */ if ((uint16_t)r->d[0] >= 4u) goto L07A600;
    /* 0x07A5F2 move.b  #$1, $80(a4, d0.w)         */ wr8(m, r->a[4] + 0x80u + (int16_t)r->d[0], 1u);
    /* 0x07A5FA addq.w  #$1, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] + 1u);
    /* 0x07A5FC move.w  d0, $a2(a4)                */ wr16(m, r->a[4] + 0xA2u, r->d[0]);
L07A600:
    /* 0x07A600 move.w  $6c(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x6Cu));
    /* 0x07A604 addq.w  #$1, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] + 1u);
    /* 0x07A606 andi.w  #$3, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] & 3u);
    /* 0x07A60A move.w  d0, $6c(a4)                */ wr16(m, r->a[4] + 0x6Cu, r->d[0]);
    /* 0x07A60E move.w  $64(a4), d7                */ r->d[7] = set_word(r->d[7], rd16(m, r->a[4] + 0x64u));
    /* 0x07A612 lea.l   $80(a4), a3                */ r->a[3] = r->a[4] + 0x80u;
    /* 0x07A616 move.b  $38(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x07A61A addi.b  #$a, d5                    */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0xAu);
    /* 0x07A61E jsr     $7a654(pc)                 */ push_long(m, r, 0x07A622u);
    if (sub_07A654(m, r) < 0) return -1;
    /* 0x07A622 lea.l   $81(a4), a3                */ r->a[3] = r->a[4] + 0x81u;
    /* 0x07A626 move.b  $38(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x07A62A subi.b  #$1e, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] - 0x1Eu);
    /* 0x07A62E jsr     $7a654(pc)                 */ push_long(m, r, 0x07A632u);
    if (sub_07A654(m, r) < 0) return -1;
    /* 0x07A632 lea.l   $82(a4), a3                */ r->a[3] = r->a[4] + 0x82u;
    /* 0x07A636 move.b  $38(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x07A63A subi.b  #$a, d5                    */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] - 0xAu);
    /* 0x07A63E jsr     $7a654(pc)                 */ push_long(m, r, 0x07A642u);
    if (sub_07A654(m, r) < 0) return -1;
    /* 0x07A642 lea.l   $83(a4), a3                */ r->a[3] = r->a[4] + 0x83u;
    /* 0x07A646 move.b  $38(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x07A64A addi.b  #$1e, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0x1Eu);
    /* 0x07A64E jsr     $7a654(pc)                 */ push_long(m, r, 0x07A652u);
    if (sub_07A654(m, r) < 0) return -1;
    /* 0x07A652 rts                                */ r->a[7] += 4u;
    return 0;
L07A702:
    /* 0x07A702 clr.w   (a4)                       */ wr16(m, r->a[4], 0u);
    /* 0x07A704 rts                                */ r->a[7] += 4u;
    return 0;
}

/* 0x079CCC: Compute projection scale for the selected layer. */
static int sub_079CCC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x079CCC move.l  #$14000, d4                */ r->d[4] = 0x14000u;
    /* 0x079CD2 move.w  $11(a1), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x11u));
    /* 0x079CD6 addi.w  #$100, d1                  */ r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x079CDA divs.w  d1, d4                     */ r->d[4] = divs_w_op(r->d[4], (int16_t)r->d[1]);
    /* 0x079CDC neg.w   d4                         */ r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x079CDE addi.w  #$100, d4                  */ r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x079CE2 bpl.b   $79ce6                     */ if ((int16_t)r->d[4] >= 0) goto L079CE6;
    /* 0x079CE4 moveq   #$0, d4                    */ r->d[4] = 0u;
L079CE6:
    /* 0x079CE6 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079CEC moveq   #$0, d3                    */ r->d[3] = 0u;
    /* 0x079CEE lea.l   $c2762.l, a0               */ r->a[0] = 0xC2762u;
    /* 0x079CF4 rts                                */ r->a[7] += 4u;
    return 0;
}

/* 0x079C8E: Draw on each enabled layer. */
static int sub_079C8E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x079C8E lea.l   -$4724(a5), a1             */ r->a[1] = r->a[5] - 0x4724u;
    /* 0x079C92 tst.b   $30(a1)                    */
    /* 0x079C96 beq.b   $79ca2                     */ if (rd8(m, r->a[1] + 0x30u) == 0) goto L079CA2;
    /* 0x079C98 jsr     $79ccc(pc)                 */ push_long(m, r, 0x079C9Cu);
    if (sub_079CCC(m, r) < 0) return -1;
    /* 0x079C9C jsr     $2b394.l                   */ push_long(m, r, 0x079CA2u);
    if (Gl_02B394(m, r) < 0) return -1;
L079CA2:
    /* 0x079CA2 lea.l   -$4524(a5), a1             */ r->a[1] = r->a[5] - 0x4524u;
    /* 0x079CA6 tst.b   $30(a1)                    */
    /* 0x079CAA beq.b   $79cb6                     */ if (rd8(m, r->a[1] + 0x30u) == 0) goto L079CB6;
    /* 0x079CAC jsr     $79ccc(pc)                 */ push_long(m, r, 0x079CB0u);
    if (sub_079CCC(m, r) < 0) return -1;
    /* 0x079CB0 jsr     $2b58c.l                   */ push_long(m, r, 0x079CB6u);
    if (Gl_02B58C(m, r) < 0) return -1;
L079CB6:
    /* 0x079CB6 lea.l   -$4124(a5), a1             */ r->a[1] = r->a[5] - 0x4124u;
    /* 0x079CBA tst.b   $30(a1)                    */
    /* 0x079CBE beq.b   $79cca                     */ if (rd8(m, r->a[1] + 0x30u) == 0) goto L079CCA;
    /* 0x079CC0 jsr     $79ccc(pc)                 */ push_long(m, r, 0x079CC4u);
    if (sub_079CCC(m, r) < 0) return -1;
    /* 0x079CC4 jmp     $2b97c.l                   */ return Gl_02B97C(m, r);
L079CCA:
    /* 0x079CCA rts                                */ r->a[7] += 4u;
    return 0;
}

static int walker_frame(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    if (entry == 0x079DB0u) goto L079DB0;

    /* Apply lock damage and check projected bounds. */
    /* 0x079BD0 addq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + 1u);
    /* 0x079BD4 tst.b   $75(a4)                    */
    /* 0x079BD8 bpl.b   $79c02                     */ if ((int8_t)rd8(m, r->a[4] + 0x75u) >= 0) goto L079C02;
    /* 0x079BDA jsr     $307f4.l                   */ push_long(m, r, 0x079BE0u);
    if (sub_0307F4(m, r) < 0) return -1;
    /* 0x079BE0 beq.b   $79c02                     */ if ((uint16_t)r->d[1] == 0) goto L079C02;
    /* 0x079BE2 move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x079BE4 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x079BE8 sub.w   d0, $36(a4)                */ wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x079BEC bmi.w   $79cf6                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L079CF6;
    /* 0x079BF0 tst.w   -$7f62(a5)                 */
    /* 0x079BF4 beq.b   $79c02                     */ if (rd16(m, r->a[5] - 0x7F62u) == 0) goto L079C02;
    /* 0x079BF6 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x079BFA andi.w  #$c0, d3                   */ r->d[3] = set_word(r->d[3], r->d[3] & 0xC0u);
    /* 0x079BFE addq.w  #$2, d3                    */ r->d[3] = set_word(r->d[3], r->d[3] + 2u);
    /* 0x079C00 bra.b   $79c06                     */ goto L079C06;
L079C02:
    /* 0x079C02 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
L079C06:
    /* 0x079C06 move.l  #$14000, d4                */ r->d[4] = 0x14000u;
    /* 0x079C0C move.w  $11(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x079C10 addi.w  #$100, d1                  */ r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x079C14 divs.w  d1, d4                     */ r->d[4] = divs_w_op(r->d[4], (int16_t)r->d[1]);
    /* 0x079C16 neg.w   d4                         */ r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x079C18 addi.w  #$100, d4                  */ r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x079C1C bpl.b   $79c20                     */ if ((int16_t)r->d[4] >= 0) goto L079C20;
    /* 0x079C1E moveq   #$0, d4                    */ r->d[4] = 0u;
L079C20:
    /* 0x079C20 move.w  d4, $44(a4)                */ wr16(m, r->a[4] + 0x44u, r->d[4]);
    /* 0x079C24 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079C2A lea.l   $c2762.l, a0               */ r->a[0] = 0xC2762u;
    /* 0x079C30 jsr     $29f3a.l                   */ push_long(m, r, 0x079C36u);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x079C36 movem.w d0-d1, $24(a4)             */ wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x079C3C tst.b   $40(a4)                    */
    /* 0x079C40 bpl.b   $79c48                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) >= 0) goto L079C48;
    /* 0x079C42 jsr     $79c8e(pc)                 */ push_long(m, r, 0x079C46u);
    if (sub_079C8E(m, r) < 0) return -1;
    /* 0x079C46 bra.b   $79c58                     */ goto L079C58;
L079C48:
    /* 0x079C48 move.w  #$60, d4                   */ r->d[4] = set_word(r->d[4], 0x60u);
    /* 0x079C4C movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079C52 jsr     $2b97c.l                   */ push_long(m, r, 0x079C58u);
    if (Gl_02B97C(m, r) < 0) return -1;
L079C58:
    /* 0x079C58 move.w  $24(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));
    /* 0x079C5C addi.w  #$f0, d0                   */ r->d[0] = set_word(r->d[0], r->d[0] + 0xF0u);
    /* 0x079C60 cmpi.w  #$1e0, d0                  */
    /* 0x079C64 bhi.w   $79fdc                     */ if ((uint16_t)r->d[0] > 0x1E0u) goto L079FDC;
    /* 0x079C68 move.w  $26(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x26u));
    /* 0x079C6C addi.w  #$120, d0                  */ r->d[0] = set_word(r->d[0], r->d[0] + 0x120u);
    /* 0x079C70 cmpi.w  #$240, d0                  */
    /* 0x079C74 bhi.w   $79fdc                     */ if ((uint16_t)r->d[0] > 0x240u) goto L079FDC;
    /* 0x079C78 tst.b   $75(a4)                    */
    /* 0x079C7C bmi.b   $79c80                     */ if ((int8_t)rd8(m, r->a[4] + 0x75u) < 0) goto L079C80;
    /* 0x079C7E rts                                */ r->a[7] += 4u;
    return 0;
L079C80:
    /* 0x079C80 move.w  $44(a4), d4                */ r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x079C84 move.w  #$5, d2                    */ r->d[2] = set_word(r->d[2], 5u);
    /* 0x079C88 jmp     $3058a.l                   */ return Gl_03058A(m, r);

    /* On destruction release remaining pods and start the fall. */
L079CF6:
    /* 0x079CF6 move.l  #$1500, d0                 */ r->d[0] = 0x1500u;
    /* 0x079CFC jsr     $1f24.l                    */ push_long(m, r, 0x079D02u);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x079D02 jsr     $30880.l                   */ push_long(m, r, 0x079D08u);
    if (sub_030880(m, r) < 0) return -1;
    /* 0x079D08 st.b    $62(a4)                    */ wr8(m, r->a[4] + 0x62u, 0xFFu);
    /* 0x079D0C addq.w  #$5, -$4732(a5)            */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 5u);
    /* 0x079D10 move.w  #$57, -(a7)                */ push_word(m, r, 0x57u);
    /* 0x079D14 jsr     $b562a.l                   */ push_long(m, r, 0x079D1Au);
    if (request_sound(m, r) < 0) return -1;
    /* 0x079D1A addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x079D1C cmpi.l  #$79904, $4(a4)            */
    /* 0x079D24 bne.b   $79d74                     */ if (rd32(m, r->a[4] + 4u) != 0x79904u) goto L079D74;
    /* 0x079D26 cmpi.l  #$5000, $10(a4)            */
    /* 0x079D2E bgt.b   $79d74                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) > (int32_t)0x5000u) goto L079D74;
    /* 0x079D30 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079D36 subi.l  #$1600, d0                 */ r->d[0] = r->d[0] - 0x1600u;
    /* 0x079D3C subi.l  #$1200, d1                 */ r->d[1] = r->d[1] - 0x1200u;
    /* 0x079D42 move.w  #$44, d3                   */ r->d[3] = set_word(r->d[3], 0x44u);
    /* 0x079D46 move.l  #$2000098, d4              */ r->d[4] = 0x2000098u;
    /* 0x079D4C btst.b  #$0, $7a(a4)               */
    /* 0x079D52 bne.b   $79d5a                     */ if ((rd8(m, r->a[4] + 0x7Au) & (1u << 0u)) != 0u) goto L079D5A;
    /* 0x079D54 jsr     $3a3b8.l                   */ push_long(m, r, 0x079D5Au);
    if (sub_03A3B8(m, r) < 0) return -1;
L079D5A:
    /* 0x079D5A move.l  #$20000e8, d4              */ r->d[4] = 0x20000E8u;
    /* 0x079D60 addi.l  #$2c00, d0                 */ r->d[0] = r->d[0] + 0x2C00u;
    /* 0x079D66 btst.b  #$1, $7a(a4)               */
    /* 0x079D6C bne.b   $79d74                     */ if ((rd8(m, r->a[4] + 0x7Au) & (1u << 1u)) != 0u) goto L079D74;
    /* 0x079D6E jsr     $3a3b8.l                   */ push_long(m, r, 0x079D74u);
    if (sub_03A3B8(m, r) < 0) return -1;
L079D74:
    /* 0x079D74 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079D7A subi.l  #$200, d2                  */ r->d[2] = r->d[2] - 0x200u;
    /* 0x079D80 move.w  #$23, d3                   */ r->d[3] = set_word(r->d[3], 0x23u);
    /* 0x079D84 moveq   #$30, d4                   */ r->d[4] = 0x30u;
    /* 0x079D86 jsr     $3a606.l                   */ push_long(m, r, 0x079D8Cu);
    if (sub_03A606(m, r) < 0) return -1;
    /* 0x079D8C beq.b   $79d9a                     */ if (r->a[1] == 0) goto L079D9A;
    /* 0x079D8E clr.l   $18(a1)                    */ wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x079D92 clr.l   $1c(a1)                    */ wr32(m, r->a[1] + 0x1Cu, 0u);
    /* 0x079D96 clr.l   $20(a1)                    */ wr32(m, r->a[1] + 0x20u, 0u);
L079D9A:
    /* 0x079D9A jsr     $3cdce.l                   */ push_long(m, r, 0x079DA0u);
    if (sub_03CDCE(m, r) < 0) return -1;
    /* 0x079DA0 clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x079DA4 clr.w   $60(a4)                    */ wr16(m, r->a[4] + 0x60u, 0u);
    /* 0x079DA8 move.l  #$79db0, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x79DB0u);

    /* Integrate the fall and test for contact with the three layers. */
L079DB0:
    /* 0x079DB0 move.l  $18(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    /* 0x079DB4 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x079DB8 move.l  $1c(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x079DBC move.l  -$294c(a5), d1             */ r->d[1] = rd32(m, r->a[5] - 0x294Cu);
    /* 0x079DC0 sub.l   d0, d1                     */ r->d[1] = r->d[1] - r->d[0];
    /* 0x079DC2 asr.l   #$5, d1                    */ r->d[1] = (int32_t)r->d[1] >> 5u;
    /* 0x079DC4 add.l   d1, d0                     */ r->d[0] = r->d[0] + r->d[1];
    /* 0x079DC6 move.l  d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x079DCA add.l   d0, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[0]);
    /* 0x079DCE move.l  $20(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x20u);
    /* 0x079DD2 addq.l  #$8, d0                    */ r->d[0] = r->d[0] + 8u;
    /* 0x079DD4 move.l  d0, $20(a4)                */ wr32(m, r->a[4] + 0x20u, r->d[0]);
    /* 0x079DD8 move.l  $10(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x10u);
    /* 0x079DDC add.l   d0, d1                     */ r->d[1] = r->d[1] + r->d[0];
    /* 0x079DDE move.l  d1, $10(a4)                */ wr32(m, r->a[4] + 0x10u, r->d[1]);
    /* 0x079DE2 cmpi.l  #$30000, d1                */
    /* 0x079DE8 bge.w   $79f28                     */ if ((int32_t)r->d[1] >= (int32_t)0x30000u) goto L079F28;
    /* 0x079DEC tst.b   $40(a4)                    */
    /* 0x079DF0 bpl.b   $79e54                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) >= 0) goto L079E54;
    /* 0x079DF2 tst.b   -$46f4(a5)                 */
    /* 0x079DF6 beq.b   $79e12                     */ if (rd8(m, r->a[5] - 0x46F4u) == 0) goto L079E12;
    /* 0x079DF8 move.l  -$4714(a5), d0             */ r->d[0] = rd32(m, r->a[5] - 0x4714u);
    /* 0x079DFC cmp.l   $10(a4), d0                */
    /* 0x079E00 bgt.b   $79e12                     */ if ((int32_t)r->d[0] > (int32_t)rd32(m, r->a[4] + 0x10u)) goto L079E12;
    /* 0x079E02 movem.w $24(a4), d0-d1             */ r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u + 2u);
    /* 0x079E08 jsr     $25a0e.l                   */ push_long(m, r, 0x079E0Eu);
    if (Gl_025A0E(m, r) < 0) return -1;
    /* 0x079E0E bne.w   $79f28                     */ if (solid_tile(m, r)) goto L079F28;
L079E12:
    /* 0x079E12 tst.b   -$44f4(a5)                 */
    /* 0x079E16 beq.b   $79e32                     */ if (rd8(m, r->a[5] - 0x44F4u) == 0) goto L079E32;
    /* 0x079E18 move.l  -$4514(a5), d0             */ r->d[0] = rd32(m, r->a[5] - 0x4514u);
    /* 0x079E1C cmp.l   $10(a4), d0                */
    /* 0x079E20 bgt.b   $79e32                     */ if ((int32_t)r->d[0] > (int32_t)rd32(m, r->a[4] + 0x10u)) goto L079E32;
    /* 0x079E22 movem.w $24(a4), d0-d1             */ r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u + 2u);
    /* 0x079E28 jsr     $25a82.l                   */ push_long(m, r, 0x079E2Eu);
    if (Gl_025A82(m, r) < 0) return -1;
    /* 0x079E2E bne.w   $79f28                     */ if (solid_tile(m, r)) goto L079F28;
L079E32:
    /* 0x079E32 tst.b   -$40f4(a5)                 */
    /* 0x079E36 beq.b   $79e5c                     */ if (rd8(m, r->a[5] - 0x40F4u) == 0) goto L079E5C;
    /* 0x079E38 move.l  -$4114(a5), d0             */ r->d[0] = rd32(m, r->a[5] - 0x4114u);
    /* 0x079E3C cmp.l   $10(a4), d0                */
    /* 0x079E40 bgt.b   $79e5c                     */ if ((int32_t)r->d[0] > (int32_t)rd32(m, r->a[4] + 0x10u)) goto L079E5C;
    /* 0x079E42 movem.w $24(a4), d0-d1             */ r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u + 2u);
    /* 0x079E48 jsr     $25b6a.l                   */ push_long(m, r, 0x079E4Eu);
    if (Gl_025B6A(m, r) < 0) return -1;
    /* 0x079E4E bne.w   $79f28                     */ if (solid_tile(m, r)) goto L079F28;
    /* 0x079E52 bra.b   $79e5c                     */ goto L079E5C;
L079E54:
    /* 0x079E54 cmp.l   -$4114(a5), d1             */
    /* 0x079E58 bge.w   $79f28                     */ if ((int32_t)r->d[1] >= (int32_t)rd32(m, r->a[5] - 0x4114u)) goto L079F28;
L079E5C:
    /* 0x079E5C addq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) + 1u);
    /* 0x079E60 move.l  #$14000, d4                */ r->d[4] = 0x14000u;
    /* 0x079E66 move.w  $11(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x11u));
    /* 0x079E6A addi.w  #$100, d1                  */ r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);
    /* 0x079E6E divs.w  d1, d4                     */ r->d[4] = divs_w_op(r->d[4], (int16_t)r->d[1]);
    /* 0x079E70 neg.w   d4                         */ r->d[4] = set_word(r->d[4], 0u - r->d[4]);
    /* 0x079E72 addi.w  #$100, d4                  */ r->d[4] = set_word(r->d[4], r->d[4] + 0x100u);
    /* 0x079E76 bpl.b   $79e7a                     */ if ((int16_t)r->d[4] >= 0) goto L079E7A;
    /* 0x079E78 moveq   #$0, d4                    */ r->d[4] = 0u;
L079E7A:
    /* 0x079E7A move.w  d4, $44(a4)                */ wr16(m, r->a[4] + 0x44u, r->d[4]);
    /* 0x079E7E move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x079E82 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079E88 lea.l   $c2762.l, a0               */ r->a[0] = 0xC2762u;
    /* 0x079E8E jsr     $29f3a.l                   */ push_long(m, r, 0x079E94u);
    if (Gl_029F3A(m, r) < 0) return -1;
    /* 0x079E94 movem.w d0-d1, $24(a4)             */ wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x079E9A tst.b   $40(a4)                    */
    /* 0x079E9E bpl.b   $79ea6                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) >= 0) goto L079EA6;
    /* 0x079EA0 jsr     $79c8e(pc)                 */ push_long(m, r, 0x079EA4u);
    if (sub_079C8E(m, r) < 0) return -1;
    /* 0x079EA4 bra.b   $79eb6                     */ goto L079EB6;
L079EA6:
    /* 0x079EA6 move.w  #$60, d4                   */ r->d[4] = set_word(r->d[4], 0x60u);
    /* 0x079EAA movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079EB0 jsr     $2b97c.l                   */ push_long(m, r, 0x079EB6u);
    if (Gl_02B97C(m, r) < 0) return -1;
L079EB6:
    /* 0x079EB6 btst.b  #$0, $61(a4)               */
    /* 0x079EBC beq.w   $79f10                     */ if ((rd8(m, r->a[4] + 0x61u) & (1u << 0u)) == 0u) goto L079F10;
    /* 0x079EC0 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079EC6 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x079EC8 move.w  $2(a4), d5                 */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 2u));
    /* 0x079ECC lsl.l   #$8, d5                    */ r->d[5] = r->d[5] << 8u;
    /* 0x079ECE move.w  -$7f08(a5), d3             */ r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x7F08u));
    /* 0x079ED2 add.l   d5, d3                     */ r->d[3] = r->d[3] + r->d[5];
    /* 0x079ED4 andi.l  #$1fff, d3                 */ r->d[3] = r->d[3] & 0x1FFFu;
    /* 0x079EDA subi.l  #$fff, d3                  */ r->d[3] = r->d[3] - 0xFFFu;
    /* 0x079EE0 add.l   d3, d1                     */ r->d[1] = r->d[1] + r->d[3];
    /* 0x079EE2 move.w  -$7f0a(a5), d3             */ r->d[3] = set_word(r->d[3], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x079EE6 add.l   d5, d3                     */ r->d[3] = r->d[3] + r->d[5];
    /* 0x079EE8 andi.l  #$1fff, d3                 */ r->d[3] = r->d[3] & 0x1FFFu;
    /* 0x079EEE subi.l  #$fff, d3                  */ r->d[3] = r->d[3] - 0xFFFu;
    /* 0x079EF4 move.l  d3, d4                     */ r->d[4] = r->d[3];
    /* 0x079EF6 asr.l   #$1, d4                    */ r->d[4] = (int32_t)r->d[4] >> 1u;
    /* 0x079EF8 add.l   d4, d3                     */ r->d[3] = r->d[3] + r->d[4];
    /* 0x079EFA add.l   d3, d0                     */ r->d[0] = r->d[0] + r->d[3];
    /* 0x079EFC movem.l $18(a4), d3-d5             */ r->d[3] = rd32(m, r->a[4] + 0x18u);
    r->d[4] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[5] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x079F02 neg.l   d3                         */ r->d[3] = 0u - r->d[3];
    /* 0x079F04 neg.l   d4                         */ r->d[4] = 0u - r->d[4];
    /* 0x079F06 neg.l   d5                         */ r->d[5] = 0u - r->d[5];
    /* 0x079F08 moveq   #$4, d6                    */ r->d[6] = 4u;
    /* 0x079F0A jsr     $3cdfc.l                   */ push_long(m, r, 0x079F10u);
    if (Gl_03CDFC(m, r) < 0) return -1;
L079F10:
    /* 0x079F10 move.l  $10(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x079F14 subi.l  #$100, d0                  */ r->d[0] = r->d[0] - 0x100u;
    /* 0x079F1A move.w  $46(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x46u));
    /* 0x079F1E jsr     $3d044.l                   */ push_long(m, r, 0x079F24u);
    if (Gl_03D044(m, r) < 0) return -1;
    /* 0x079F24 bra.w   $7a008                     */ return Gl_07A008(m, r);

    /* Create impact effects, then wait for the particles to finish. */
L079F28:
    /* 0x079F28 move.w  #$32, -(a7)                */ push_word(m, r, 0x32u);
    /* 0x079F2C jsr     $b562a.l                   */ push_long(m, r, 0x079F32u);
    if (request_sound(m, r) < 0) return -1;
    /* 0x079F32 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x079F34 move.w  #$33, -(a7)                */ push_word(m, r, 0x33u);
    /* 0x079F38 jsr     $b562a.l                   */ push_long(m, r, 0x079F3Eu);
    if (request_sound(m, r) < 0) return -1;
    /* 0x079F3E addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x079F40 move.l  $20(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x20u);
    /* 0x079F44 sub.l   d0, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) - r->d[0]);
    /* 0x079F48 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079F4E move.l  $46(a4), d4                */ r->d[4] = rd32(m, r->a[4] + 0x46u);
    /* 0x079F52 move.b  -$7f09(a5), d4             */ r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x7F09u));
    /* 0x079F56 andi.l  #$ff0003, d4               */ r->d[4] = r->d[4] & 0xFF0003u;
    /* 0x079F5C moveq   #$f, d3                    */ r->d[3] = 0xFu;
    /* 0x079F5E jsr     $3a3b8.l                   */ push_long(m, r, 0x079F64u);
    if (sub_03A3B8(m, r) < 0) return -1;
    /* 0x079F64 beq.b   $79f7c                     */ if (r->a[1] == 0) goto L079F7C;
    /* 0x079F66 clr.l   $18(a1)                    */ wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x079F6A move.l  -$294c(a5), $1c(a1)        */ wr32(m, r->a[1] + 0x1Cu, rd32(m, r->a[5] - 0x294Cu));
    /* 0x079F70 clr.l   $20(a1)                    */ wr32(m, r->a[1] + 0x20u, 0u);
    /* 0x079F74 move.l  #$79fcc, $28(a1)           */ wr32(m, r->a[1] + 0x28u, 0x79FCCu);
L079F7C:
    /* 0x079F7C movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079F82 move.w  #$51, d3                   */ r->d[3] = set_word(r->d[3], 0x51u);
    /* 0x079F86 moveq   #$40, d4                   */ r->d[4] = 0x40u;
    /* 0x079F88 jsr     $3a606.l                   */ push_long(m, r, 0x079F8Eu);
    if (sub_03A606(m, r) < 0) return -1;
    /* 0x079F8E beq.b   $79fa4                     */ if (r->a[1] == 0) goto L079FA4;
    /* 0x079F90 clr.l   $18(a1)                    */ wr32(m, r->a[1] + 0x18u, 0u);
    /* 0x079F94 move.l  -$294c(a5), $1c(a1)        */ wr32(m, r->a[1] + 0x1Cu, rd32(m, r->a[5] - 0x294Cu));
    /* 0x079F9A move.l  -$2950(a5), d0             */ r->d[0] = rd32(m, r->a[5] - 0x2950u);
    /* 0x079F9E neg.l   d0                         */ r->d[0] = 0u - r->d[0];
    /* 0x079FA0 move.l  d0, $20(a1)                */ wr32(m, r->a[1] + 0x20u, r->d[0]);
L079FA4:
    /* 0x079FA4 move.l  #$79fac, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x79FACu);
    /* 0x079FAC jsr     $3cde2.l                   */ push_long(m, r, 0x079FB2u);
    if (Gl_03CDE2(m, r) < 0) return -1;
    /* 0x079FB2 beq.b   $79fe2                     */ if (r->d[0] == 0) goto L079FE2;
    /* 0x079FB4 move.l  $10(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x079FB8 subi.l  #$100, d0                  */ r->d[0] = r->d[0] - 0x100u;
    /* 0x079FBE move.w  $46(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x46u));
    /* 0x079FC2 jsr     $3d044.l                   */ push_long(m, r, 0x079FC8u);
    if (Gl_03D044(m, r) < 0) return -1;
    /* 0x079FC8 bra.w   $7a008                     */ return Gl_07A008(m, r);
L079FDC:
    /* 0x079FDC jsr     $30880.l                   */ push_long(m, r, 0x079FE2u);
    if (sub_030880(m, r) < 0) return -1;
L079FE2:
    /* 0x079FE2 st.b    $62(a4)                    */ wr8(m, r->a[4] + 0x62u, 0xFFu);
    /* 0x079FE6 move.w  #$1e, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x1Eu);
    /* 0x079FEC move.l  #$79ff4, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x79FF4u);
    /* 0x079FF4 tst.b   $74(a4)                    */
    /* 0x079FF8 bpl.b   $7a000                     */ if ((int8_t)rd8(m, r->a[4] + 0x74u) >= 0) goto L07A000;
    /* 0x079FFA subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x079FFE bmi.b   $7a004                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L07A004;
L07A000:
    /* 0x07A000 bra.w   $7a008                     */ return Gl_07A008(m, r);
L07A004:
    /* 0x07A004 clr.w   (a4)                       */ wr16(m, r->a[4], 0u);
    /* 0x07A006 rts                                */ r->a[7] += 4u;
    return 0;
}

static int sub_079BD0(const f3mem_t *m, f3regs_t *r)
{
    return walker_frame(m, r, 0x079BD0u);
}

int Gl_0796C8(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x07A544u || r->pc == 0x07A5BEu) return sub_07A4FA(m, r);
    if (r->pc == 0x079BD0u || r->pc == 0x079DB0u) return walker_frame(m, r, r->pc);
    /* The object runner calls the frame routine saved at A4+4.
     * Dispatch by entry PC so a fresh call still runs the initializer. */
    switch (r->pc) {
    case 0x079796u: goto L079796;
    case 0x0797DEu: goto L0797DE;
    case 0x079904u: goto L079904;
    case 0x079B80u: goto L079B80;
    default: break;
    }

    /* 0x0796C8 move.b  $40(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x40u));
    /* 0x0796CC cmpi.b  #$1, d0                    */
    /* 0x0796D0 beq.w   $7a0d8                     */ if ((uint8_t)r->d[0] == 1u) return sub_07A0D8(m, r);
    /* 0x0796D4 cmpi.b  #$2, d0                    */
    /* 0x0796D8 beq.w   $7a4fa                     */ if ((uint8_t)r->d[0] == 2u) return sub_07A4FA(m, r);
    /* 0x0796DC tst.b   $40(a4)                    */
    /* 0x0796E0 bmi.b   $796f6                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) < 0) goto L0796F6;
    /* 0x0796E2 move.l  $8(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x0796E6 move.l  $14(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x14u);
    /* 0x0796EA jsr     $2a0d4.l                   */ push_long(m, r, 0x0796F0u);
    sub_02A0D4(m, r);
    /* 0x0796F0 movem.w d0-d1, $48(a4)             */ wr16(m, r->a[4] + 0x48u, r->d[0]);
    wr16(m, r->a[4] + 0x48u + 2u, r->d[1]);
L0796F6:
    /* 0x0796F6 clr.l   $70(a4)                    */ wr32(m, r->a[4] + 0x70u, 0u);
    /* 0x0796FA sf.b    $74(a4)                    */ wr8(m, r->a[4] + 0x74u, 0u);
    /* 0x0796FE sf.b    $75(a4)                    */ wr8(m, r->a[4] + 0x75u, 0u);
    /* 0x079702 sf.b    $78(a4)                    */ wr8(m, r->a[4] + 0x78u, 0u);
    /* 0x079706 move.w  #$100, $76(a4)             */ wr16(m, r->a[4] + 0x76u, 0x100u);
    /* 0x07970C sf.b    $62(a4)                    */ wr8(m, r->a[4] + 0x62u, 0u);
    /* 0x079710 sf.b    $68(a4)                    */ wr8(m, r->a[4] + 0x68u, 0u);
    /* 0x079714 sf.b    $69(a4)                    */ wr8(m, r->a[4] + 0x69u, 0u);
    /* 0x079718 moveq   #$0, d0                    */ r->d[0] = 0u;
    /* 0x07971A move.w  d0, $60(a4)                */ wr16(m, r->a[4] + 0x60u, r->d[0]);
    /* 0x07971E move.l  d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, r->d[0]);
    /* 0x079722 move.l  d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x079726 move.l  d0, $20(a4)                */ wr32(m, r->a[4] + 0x20u, r->d[0]);
    /* 0x07972A move.w  #$66, $46(a4)              */ wr16(m, r->a[4] + 0x46u, 0x66u);
    /* 0x079730 move.w  #$61f, $36(a4)             */ wr16(m, r->a[4] + 0x36u, 0x61Fu);
    /* 0x079736 move.l  #$1400, $28(a4)            */ wr32(m, r->a[4] + 0x28u, 0x1400u);
    /* 0x07973E move.l  #$1000, $2c(a4)            */ wr32(m, r->a[4] + 0x2Cu, 0x1000u);
    /* 0x079746 moveq   #$2, d0                    */ r->d[0] = 2u;
    /* 0x079748 moveq   #$7, d1                    */ r->d[1] = 7u;
    /* 0x07974A lea.l   $150(a4), a3               */ r->a[3] = r->a[4] + 0x150u;
    /* 0x07974E jsr     $47dea.l                   */ push_long(m, r, 0x079754u);
    sub_047DEA(m, r);
    /* 0x079754 moveq   #$1, d0                    */ r->d[0] = 1u;
    /* 0x079756 moveq   #$7, d1                    */ r->d[1] = 7u;
    /* 0x079758 lea.l   $160(a4), a3               */ r->a[3] = r->a[4] + 0x160u;
    /* 0x07975C jsr     $47dea.l                   */ push_long(m, r, 0x079762u);
    sub_047DEA(m, r);
    /* 0x079762 moveq   #$1, d0                    */ r->d[0] = 1u;
    /* 0x079764 moveq   #$7, d1                    */ r->d[1] = 7u;
    /* 0x079766 lea.l   $170(a4), a3               */ r->a[3] = r->a[4] + 0x170u;
    /* 0x07976A jsr     $47dea.l                   */ push_long(m, r, 0x079770u);
    sub_047DEA(m, r);
    /* 0x079770 sf.b    $7a(a4)                    */ wr8(m, r->a[4] + 0x7Au, 0u);
    /* 0x079774 tst.b   $40(a4)                    */
    /* 0x079778 bpl.b   $7978e                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) >= 0) goto L07978E;
    /* 0x07977A st.b    $74(a4)                    */ wr8(m, r->a[4] + 0x74u, 0xFFu);
    /* 0x07977E move.l  $c(a4), $14(a4)            */ wr32(m, r->a[4] + 0x14u, rd32(m, r->a[4] + 0xCu));
    /* 0x079784 move.w  #$a6, $46(a4)              */ wr16(m, r->a[4] + 0x46u, 0xA6u);
    /* 0x07978A bra.w   $797a2                     */ goto L0797A2;
L07978E:
    /* 0x07978E move.l  #$79796, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x79796u);

    /* Wait for the projected shutter, then choose an approach direction. */
L079796:
    /* 0x079796 move.w  $76(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x76u));
    /* 0x07979A cmp.w   $42(a4), d0                */
    /* 0x07979E bgt.w   $7a008                     */ if ((int16_t)r->d[0] > (int16_t)rd16(m, r->a[4] + 0x42u)) return Gl_07A008(m, r);
L0797A2:
    /* 0x0797A2 tst.b   $41(a4)                    */
    /* 0x0797A6 bne.b   $797b0                     */ if (rd8(m, r->a[4] + 0x41u) != 0) goto L0797B0;
    /* 0x0797A8 move.l  #$17600, d0                */ r->d[0] = 0x17600u;
    /* 0x0797AE bra.b   $797b6                     */ goto L0797B6;
L0797B0:
    /* 0x0797B0 move.l  #$fffe8a00, d0             */ r->d[0] = 0xFFFE8A00u;
L0797B6:
    /* 0x0797B6 move.l  d0, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, r->d[0]);
    /* 0x0797BA addi.l  #$2000, $10(a4)            */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + 0x2000u);
    /* 0x0797C2 cmpi.w  #$100, $11(a4)             */
    /* 0x0797C8 bge.b   $797d0                     */ if ((int16_t)rd16(m, r->a[4] + 0x11u) >= (int16_t)0x100u) goto L0797D0;
    /* 0x0797CA move.w  #$26, $46(a4)              */ wr16(m, r->a[4] + 0x46u, 0x26u);
L0797D0:
    /* 0x0797D0 move.w  #$1d, $a0(a4)              */ wr16(m, r->a[4] + 0xA0u, 0x1Du);
    /* 0x0797D6 move.l  #$797de, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x797DEu);

    /* Clamp approach speed. Hold near the target before entering the attack. */
L0797DE:
    /* 0x0797DE tst.b   $40(a4)                    */
    /* 0x0797E2 bpl.b   $797ee                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) >= 0) goto L0797EE;
    /* 0x0797E4 move.l  $14(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x14u);
    /* 0x0797E8 sub.l   $c(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0xCu);
    /* 0x0797EC bra.b   $797fa                     */ goto L0797FA;
L0797EE:
    /* 0x0797EE move.l  $14(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x14u);
    /* 0x0797F2 sub.l   -$2964(a5), d0             */ r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2964u);
    /* 0x0797F6 sub.l   $c(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0xCu);
L0797FA:
    /* 0x0797FA move.l  d0, d1                     */ r->d[1] = r->d[0];
    /* 0x0797FC addi.l  #$1800, d1                 */ r->d[1] = r->d[1] + 0x1800u;
    /* 0x079802 cmpi.l  #$3000, d1                 */
    /* 0x079808 bhi.b   $79816                     */ if (r->d[1] > 0x3000u) goto L079816;
    /* 0x07980A st.b    $75(a4)                    */ wr8(m, r->a[4] + 0x75u, 0xFFu);
    /* 0x07980E subq.w  #$1, $a0(a4)               */ wr16(m, r->a[4] + 0xA0u, rd16(m, r->a[4] + 0xA0u) - 1u);
    /* 0x079812 bmi.w   $798d0                     */ if ((int16_t)rd16(m, r->a[4] + 0xA0u) < 0) goto L0798D0;
L079816:
    /* 0x079816 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x079818 cmpi.l  #$300, d0                  */
    /* 0x07981E ble.b   $79826                     */ if ((int32_t)r->d[0] <= (int32_t)0x300u) goto L079826;
    /* 0x079820 move.l  #$300, d0                  */ r->d[0] = 0x300u;
L079826:
    /* 0x079826 cmpi.l  #$fffffd00, d0             */
    /* 0x07982C bge.b   $79834                     */ if ((int32_t)r->d[0] >= (int32_t)0xFFFFFD00u) goto L079834;
    /* 0x07982E move.l  #$fffffd00, d0             */ r->d[0] = 0xFFFFFD00u;
L079834:
    /* 0x079834 move.l  d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x079838 tst.b   $40(a4)                    */
    /* 0x07983C bmi.b   $79842                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) < 0) goto L079842;
    /* 0x07983E add.l   -$294c(a5), d0             */ r->d[0] = r->d[0] + rd32(m, r->a[5] - 0x294Cu);
L079842:
    /* 0x079842 add.l   d0, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[0]);
    /* 0x079846 cmpi.w  #$18, $a0(a4)              */
    /* 0x07984C blt.b   $798ae                     */ if ((int16_t)rd16(m, r->a[4] + 0xA0u) < (int16_t)0x18u) goto L0798AE;
    /* 0x07984E tst.l   $1c(a4)                    */
    /* 0x079852 bmi.b   $79882                     */ if ((int32_t)rd32(m, r->a[4] + 0x1Cu) < 0) goto L079882;
    /* 0x079854 move.w  #$a8, d0                   */ r->d[0] = set_word(r->d[0], 0xA8u);
    /* 0x079858 moveq   #$1c, d1                   */ r->d[1] = 0x1Cu;
    /* 0x07985A move.w  #$40, d5                   */ r->d[5] = set_word(r->d[5], 0x40u);
    /* 0x07985E moveq   #$60, d4                   */ r->d[4] = 0x60u;
    /* 0x079860 lea.l   $160(a4), a3               */ r->a[3] = r->a[4] + 0x160u;
    /* 0x079864 jsr     $47e0a.l                   */ push_long(m, r, 0x07986Au);
    if (sub_047E0A(m, r) < 0) return -1;
    /* 0x07986A move.w  #$d8, d0                   */ r->d[0] = set_word(r->d[0], 0xD8u);
    /* 0x07986E moveq   #$1c, d1                   */ r->d[1] = 0x1Cu;
    /* 0x079870 move.w  #$40, d5                   */ r->d[5] = set_word(r->d[5], 0x40u);
    /* 0x079874 moveq   #$60, d4                   */ r->d[4] = 0x60u;
    /* 0x079876 lea.l   $170(a4), a3               */ r->a[3] = r->a[4] + 0x170u;
    /* 0x07987A jsr     $47e0a.l                   */ push_long(m, r, 0x079880u);
    if (sub_047E0A(m, r) < 0) return -1;
    /* 0x079880 bra.b   $798ae                     */ goto L0798AE;
L079882:
    /* 0x079882 move.w  #$2c, d0                   */ r->d[0] = set_word(r->d[0], 0x2Cu);
    /* 0x079886 moveq   #$20, d1                   */ r->d[1] = 0x20u;
    /* 0x079888 move.w  #$c0, d5                   */ r->d[5] = set_word(r->d[5], 0xC0u);
    /* 0x07988C moveq   #$60, d4                   */ r->d[4] = 0x60u;
    /* 0x07988E lea.l   $160(a4), a3               */ r->a[3] = r->a[4] + 0x160u;
    /* 0x079892 jsr     $47e0a.l                   */ push_long(m, r, 0x079898u);
    if (sub_047E0A(m, r) < 0) return -1;
    /* 0x079898 move.w  #$54, d0                   */ r->d[0] = set_word(r->d[0], 0x54u);
    /* 0x07989C moveq   #$20, d1                   */ r->d[1] = 0x20u;
    /* 0x07989E move.w  #$c0, d5                   */ r->d[5] = set_word(r->d[5], 0xC0u);
    /* 0x0798A2 moveq   #$60, d4                   */ r->d[4] = 0x60u;
    /* 0x0798A4 lea.l   $170(a4), a3               */ r->a[3] = r->a[4] + 0x170u;
    /* 0x0798A8 jsr     $47e0a.l                   */ push_long(m, r, 0x0798AEu);
    if (sub_047E0A(m, r) < 0) return -1;
L0798AE:
    /* 0x0798AE jsr     $7a008(pc)                 */ push_long(m, r, 0x0798B2u);
    if (Gl_07A008(m, r) < 0) return -1;
    /* 0x0798B2 jsr     $79bd0(pc)                 */ push_long(m, r, 0x0798B6u);
    if (sub_079BD0(m, r) < 0) return -1;
    /* 0x0798B6 tst.b   $40(a4)                    */
    /* 0x0798BA bpl.b   $798ce                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) >= 0) goto L0798CE;
    /* 0x0798BC movem.w $24(a4), d0-d1             */ r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u + 2u);
    /* 0x0798C2 jsr     $25a0e.l                   */ push_long(m, r, 0x0798C8u);
    if (Gl_025A0E(m, r) < 0) return -1;
    /* 0x0798C8 bne.b   $798ce                     */ if (solid_tile(m, r)) goto L0798CE;
    /* 0x0798CA st.b    $75(a4)                    */ wr8(m, r->a[4] + 0x75u, 0xFFu);
L0798CE:
    /* 0x0798CE rts                                */ r->a[7] += 4u;
    return 0;
L0798D0:
    /* 0x0798D0 sf.b    $a0(a4)                    */ wr8(m, r->a[4] + 0xA0u, 0u);
    /* 0x0798D4 move.w  #$3c00, $a2(a4)            */ wr16(m, r->a[4] + 0xA2u, 0x3C00u);
    /* 0x0798DA move.b  $2(a4), d0                 */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 2u));
    /* 0x0798DE andi.b  #$1, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 1u);
    /* 0x0798E2 move.b  d0, $a4(a4)                */ wr8(m, r->a[4] + 0xA4u, r->d[0]);
    /* 0x0798E6 clr.l   $1c(a4)                    */ wr32(m, r->a[4] + 0x1Cu, 0u);
    /* 0x0798EA tst.b   $40(a4)                    */
    /* 0x0798EE bmi.b   $798f6                     */ if ((int8_t)rd8(m, r->a[4] + 0x40u) < 0) goto L0798F6;
    /* 0x0798F0 move.l  -$294c(a5), $1c(a4)        */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[5] - 0x294Cu));
L0798F6:
    /* 0x0798F6 move.w  #$168, $a6(a4)             */ wr16(m, r->a[4] + 0xA6u, 0x168u);
    /* 0x0798FC move.l  #$79904, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x79904u);

    /* Ease toward the attack depth and launch alternating pods. */
L079904:
    /* 0x079904 subq.w  #$1, $a6(a4)               */ wr16(m, r->a[4] + 0xA6u, rd16(m, r->a[4] + 0xA6u) - 1u);
    /* 0x079908 bmi.w   $79b2c                     */ if ((int16_t)rd16(m, r->a[4] + 0xA6u) < 0) goto L079B2C;
    /* 0x07990C tst.b   -$34ef(a5)                 */
    /* 0x079910 bne.b   $7991e                     */ if (rd8(m, r->a[5] - 0x34EFu) != 0) goto L07991E;
    /* 0x079912 cmpi.l  #$4000, $10(a4)            */
    /* 0x07991A beq.w   $79b2c                     */ if (rd32(m, r->a[4] + 0x10u) == 0x4000u) goto L079B2C;
L07991E:
    /* 0x07991E move.l  $20(a4), d6                */ r->d[6] = rd32(m, r->a[4] + 0x20u);
    /* 0x079922 cmpi.l  #$6aaa, $10(a4)            */
    /* 0x07992A ble.b   $79942                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) <= (int32_t)0x6AAAu) goto L079942;
    /* 0x07992C subi.l  #$10, d6                   */ r->d[6] = r->d[6] - 0x10u;
    /* 0x079932 cmpi.l  #$fffffe00, d6             */
    /* 0x079938 bge.b   $79952                     */ if ((int32_t)r->d[6] >= (int32_t)0xFFFFFE00u) goto L079952;
    /* 0x07993A move.l  #$fffffe00, d6             */ r->d[6] = 0xFFFFFE00u;
    /* 0x079940 bra.b   $79952                     */ goto L079952;
L079942:
    /* 0x079942 addi.l  #$c, d6                    */ r->d[6] = r->d[6] + 0xCu;
    /* 0x079948 cmpi.l  #$ffffffe0, d6             */
    /* 0x07994E ble.b   $79952                     */ if ((int32_t)r->d[6] <= (int32_t)0xFFFFFFE0u) goto L079952;
    /* 0x079950 moveq   #$e0, d6                   */ r->d[6] = 0xFFFFFFE0u;
L079952:
    /* 0x079952 move.l  d6, $20(a4)                */ wr32(m, r->a[4] + 0x20u, r->d[6]);
    /* 0x079956 add.l   d6, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[6]);
    /* 0x07995A cmpi.l  #$4000, $10(a4)            */
    /* 0x079962 bge.b   $7996c                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= (int32_t)0x4000u) goto L07996C;
    /* 0x079964 move.l  #$4000, $10(a4)            */ wr32(m, r->a[4] + 0x10u, 0x4000u);
L07996C:
    /* 0x07996C cmpi.w  #$100, $11(a4)             */
    /* 0x079972 bge.b   $7997a                     */ if ((int16_t)rd16(m, r->a[4] + 0x11u) >= (int16_t)0x100u) goto L07997A;
    /* 0x079974 move.w  #$26, $46(a4)              */ wr16(m, r->a[4] + 0x46u, 0x26u);
L07997A:
    /* 0x07997A move.l  $1c(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x07997E cmpi.l  #$c000, $10(a4)            */
    /* 0x079986 bge.b   $79994                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= (int32_t)0xC000u) goto L079994;
    /* 0x079988 addq.l  #$2, d1                    */ r->d[1] = r->d[1] + 2u;
    /* 0x07998A cmpi.l  #$10, d1                   */
    /* 0x079990 ble.b   $79994                     */ if ((int32_t)r->d[1] <= (int32_t)0x10u) goto L079994;
    /* 0x079992 moveq   #$10, d1                   */ r->d[1] = 0x10u;
L079994:
    /* 0x079994 move.l  d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[1]);
    /* 0x079998 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x07999C cmpi.l  #$4000, $10(a4)            */
    /* 0x0799A4 beq.b   $799ba                     */ if (rd32(m, r->a[4] + 0x10u) == 0x4000u) goto L0799BA;
    /* 0x0799A6 moveq   #$40, d0                   */ r->d[0] = 0x40u;
    /* 0x0799A8 moveq   #$c, d1                    */ r->d[1] = 0xCu;
    /* 0x0799AA move.w  d0, d5                     */ r->d[5] = set_word(r->d[5], r->d[0]);
    /* 0x0799AC move.w  $44(a4), d4                */ r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x0799B0 lea.l   $150(a4), a3               */ r->a[3] = r->a[4] + 0x150u;
    /* 0x0799B4 jsr     $47e0a.l                   */ push_long(m, r, 0x0799BAu);
    if (sub_047E0A(m, r) < 0) return -1;
L0799BA:
    /* 0x0799BA cmpi.l  #$c000, $10(a4)            */
    /* 0x0799C2 bge.b   $79a04                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= (int32_t)0xC000u) goto L079A04;
    /* 0x0799C4 btst.b  #$0, $61(a4)               */
    /* 0x0799CA beq.b   $79a04                     */ if ((rd8(m, r->a[4] + 0x61u) & (1u << 0u)) == 0u) goto L079A04;
    /* 0x0799CC move.w  #$a0, d0                   */ r->d[0] = set_word(r->d[0], 0xA0u);
    /* 0x0799D0 moveq   #$20, d1                   */ r->d[1] = 0x20u;
    /* 0x0799D2 move.w  #$20, d5                   */ r->d[5] = set_word(r->d[5], 0x20u);
    /* 0x0799D6 move.w  $44(a4), d4                */ r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x0799DA addi.w  #$40, d4                   */ r->d[4] = set_word(r->d[4], r->d[4] + 0x40u);
    /* 0x0799DE lea.l   $160(a4), a3               */ r->a[3] = r->a[4] + 0x160u;
    /* 0x0799E2 jsr     $47e0a.l                   */ push_long(m, r, 0x0799E8u);
    if (sub_047E0A(m, r) < 0) return -1;
    /* 0x0799E8 move.w  #$e0, d0                   */ r->d[0] = set_word(r->d[0], 0xE0u);
    /* 0x0799EC moveq   #$20, d1                   */ r->d[1] = 0x20u;
    /* 0x0799EE move.w  #$60, d5                   */ r->d[5] = set_word(r->d[5], 0x60u);
    /* 0x0799F2 move.w  $44(a4), d4                */ r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u));
    /* 0x0799F6 addi.w  #$40, d4                   */ r->d[4] = set_word(r->d[4], r->d[4] + 0x40u);
    /* 0x0799FA lea.l   $170(a4), a3               */ r->a[3] = r->a[4] + 0x170u;
    /* 0x0799FE jsr     $47e0a.l                   */ push_long(m, r, 0x079A04u);
    if (sub_047E0A(m, r) < 0) return -1;
L079A04:
    /* 0x079A04 tst.b   $a0(a4)                    */
    /* 0x079A08 bmi.b   $79a50                     */ if ((int8_t)rd8(m, r->a[4] + 0xA0u) < 0) goto L079A50;
    /* 0x079A0A cmpi.l  #$a000, $10(a4)            */
    /* 0x079A12 bge.b   $79a50                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= (int32_t)0xA000u) goto L079A50;
    /* 0x079A14 st.b    $a0(a4)                    */ wr8(m, r->a[4] + 0xA0u, 0xFFu);
    /* 0x079A18 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079A1E move.w  #$44, d3                   */ r->d[3] = set_word(r->d[3], 0x44u);
    /* 0x079A22 move.l  #$1000000, d4              */ r->d[4] = 0x1000000u;
    /* 0x079A28 jsr     $3a3b8.l                   */ push_long(m, r, 0x079A2Eu);
    if (sub_03A3B8(m, r) < 0) return -1;
    /* 0x079A2E beq.b   $79a50                     */ if (r->a[1] == 0) goto L079A50;
    /* 0x079A30 move.l  a4, $30(a1)                */ wr32(m, r->a[1] + 0x30u, r->a[4]);
    /* 0x079A34 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079A3A move.w  #$44, d3                   */ r->d[3] = set_word(r->d[3], 0x44u);
    /* 0x079A3E move.l  #$1000001, d4              */ r->d[4] = 0x1000001u;
    /* 0x079A44 jsr     $3a3b8.l                   */ push_long(m, r, 0x079A4Au);
    if (sub_03A3B8(m, r) < 0) return -1;
    /* 0x079A4A beq.b   $79a50                     */ if (r->a[1] == 0) goto L079A50;
    /* 0x079A4C move.l  a4, $30(a1)                */ wr32(m, r->a[1] + 0x30u, r->a[4]);
L079A50:
    /* 0x079A50 cmpi.l  #$4000, $10(a4)            */
    /* 0x079A58 bne.w   $79b24                     */ if (rd32(m, r->a[4] + 0x10u) != 0x4000u) goto L079B24;
    /* 0x079A5C move.w  -$5cf0(a5), d0             */ r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x079A60 lsl.w   #$4, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 4u);
    /* 0x079A62 addi.w  #$c0, d0                   */ r->d[0] = set_word(r->d[0], r->d[0] + 0xC0u);
    /* 0x079A66 move.w  $a2(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0xA2u));
    /* 0x079A6A sub.w   d0, d3                     */ r->d[3] = set_word(r->d[3], r->d[3] - r->d[0]);
    /* 0x079A6C move.w  d3, $a2(a4)                */ wr16(m, r->a[4] + 0xA2u, r->d[3]);
    /* 0x079A70 bpl.w   $79b24                     */ if ((int16_t)rd16(m, r->a[4] + 0xA2u) >= 0) goto L079B24;
    /* 0x079A74 move.w  #$3c00, $a2(a4)            */ wr16(m, r->a[4] + 0xA2u, 0x3C00u);
    /* 0x079A7A moveq   #$0, d7                    */ r->d[7] = 0u;
    /* 0x079A7C btst.b  #$0, -$34ef(a5)            */
    /* 0x079A82 beq.b   $79aa2                     */ if ((rd8(m, r->a[5] - 0x34EFu) & (1u << 0u)) == 0u) goto L079AA2;
    /* 0x079A84 movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x079A8A movem.l -$34e4(a5), d2-d3          */ r->d[2] = rd32(m, r->a[5] - 0x34E4u);
    r->d[3] = rd32(m, r->a[5] - 0x34E4u + 4u);
    /* 0x079A90 jsr     $afa4.l                    */ push_long(m, r, 0x079A96u);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x079A96 subi.b  #$a0, d0                   */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] - 0xA0u);
    /* 0x079A9A cmpi.b  #$40, d0                   */
    /* 0x079A9E bls.b   $79aa2                     */ if ((uint8_t)r->d[0] <= 0x40u) goto L079AA2;
    /* 0x079AA0 moveq   #$ff, d7                   */ r->d[7] = 0xFFFFFFFFu;
L079AA2:
    /* 0x079AA2 btst.b  #$1, -$34ef(a5)            */
    /* 0x079AA8 beq.b   $79ac8                     */ if ((rd8(m, r->a[5] - 0x34EFu) & (1u << 1u)) == 0u) goto L079AC8;
    /* 0x079AAA movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x079AB0 movem.l -$33e4(a5), d2-d3          */ r->d[2] = rd32(m, r->a[5] - 0x33E4u);
    r->d[3] = rd32(m, r->a[5] - 0x33E4u + 4u);
    /* 0x079AB6 jsr     $afa4.l                    */ push_long(m, r, 0x079ABCu);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x079ABC subi.b  #$a0, d0                   */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] - 0xA0u);
    /* 0x079AC0 cmpi.b  #$40, d0                   */
    /* 0x079AC4 bls.b   $79ac8                     */ if ((uint8_t)r->d[0] <= 0x40u) goto L079AC8;
    /* 0x079AC6 moveq   #$ff, d7                   */ r->d[7] = 0xFFFFFFFFu;
L079AC8:
    /* 0x079AC8 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079ACE subi.l  #$1600, d0                 */ r->d[0] = r->d[0] - 0x1600u;
    /* 0x079AD4 subi.l  #$1200, d1                 */ r->d[1] = r->d[1] - 0x1200u;
    /* 0x079ADA move.w  #$44, d3                   */ r->d[3] = set_word(r->d[3], 0x44u);
    /* 0x079ADE addq.b  #$1, $a4(a4)               */ wr8(m, r->a[4] + 0xA4u, rd8(m, r->a[4] + 0xA4u) + 1u);
    /* 0x079AE2 andi.b  #$1, $a4(a4)               */ wr8(m, r->a[4] + 0xA4u, rd8(m, r->a[4] + 0xA4u) & 1u);
    /* 0x079AE8 beq.b   $79b02                     */ if (rd8(m, r->a[4] + 0xA4u) == 0) goto L079B02;
    /* 0x079AEA tst.b   d7                         */
    /* 0x079AEC bmi.b   $79af4                     */ if ((int8_t)r->d[7] < 0) goto L079AF4;
    /* 0x079AEE tst.b   $68(a4)                    */
    /* 0x079AF2 bpl.b   $79b24                     */ if ((int8_t)rd8(m, r->a[4] + 0x68u) >= 0) goto L079B24;
L079AF4:
    /* 0x079AF4 move.l  #$2000098, d4              */ r->d[4] = 0x2000098u;
    /* 0x079AFA bset.b  #$0, $7a(a4)               */ wr8(m, r->a[4] + 0x7Au, rd8(m, r->a[4] + 0x7Au) | (1u << 0u));
    /* 0x079B00 bra.b   $79b1e                     */ goto L079B1E;
L079B02:
    /* 0x079B02 tst.b   d7                         */
    /* 0x079B04 bmi.b   $79b0c                     */ if ((int8_t)r->d[7] < 0) goto L079B0C;
    /* 0x079B06 tst.b   $69(a4)                    */
    /* 0x079B0A bpl.b   $79b24                     */ if ((int8_t)rd8(m, r->a[4] + 0x69u) >= 0) goto L079B24;
L079B0C:
    /* 0x079B0C move.l  #$20000e8, d4              */ r->d[4] = 0x20000E8u;
    /* 0x079B12 bset.b  #$1, $7a(a4)               */ wr8(m, r->a[4] + 0x7Au, rd8(m, r->a[4] + 0x7Au) | (1u << 1u));
    /* 0x079B18 addi.l  #$2c00, d0                 */ r->d[0] = r->d[0] + 0x2C00u;
L079B1E:
    /* 0x079B1E jsr     $3a3b8.l                   */ push_long(m, r, 0x079B24u);
    if (sub_03A3B8(m, r) < 0) return -1;
L079B24:
    /* 0x079B24 jsr     $7a008(pc)                 */ push_long(m, r, 0x079B28u);
    if (Gl_07A008(m, r) < 0) return -1;
    /* 0x079B28 bra.w   $79bd0                     */ return sub_079BD0(m, r);

    /* Release unused pods and accelerate away. */
L079B2C:
    /* 0x079B2C st.b    $62(a4)                    */ wr8(m, r->a[4] + 0x62u, 0xFFu);
    /* 0x079B30 clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x079B34 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x079B3A subi.l  #$1600, d0                 */ r->d[0] = r->d[0] - 0x1600u;
    /* 0x079B40 subi.l  #$1200, d1                 */ r->d[1] = r->d[1] - 0x1200u;
    /* 0x079B46 move.w  #$44, d3                   */ r->d[3] = set_word(r->d[3], 0x44u);
    /* 0x079B4A move.l  #$2000098, d4              */ r->d[4] = 0x2000098u;
    /* 0x079B50 btst.b  #$0, $7a(a4)               */
    /* 0x079B56 bne.b   $79b5e                     */ if ((rd8(m, r->a[4] + 0x7Au) & (1u << 0u)) != 0u) goto L079B5E;
    /* 0x079B58 jsr     $3a3b8.l                   */ push_long(m, r, 0x079B5Eu);
    if (sub_03A3B8(m, r) < 0) return -1;
L079B5E:
    /* 0x079B5E move.l  #$20000e8, d4              */ r->d[4] = 0x20000E8u;
    /* 0x079B64 addi.l  #$2c00, d0                 */ r->d[0] = r->d[0] + 0x2C00u;
    /* 0x079B6A btst.b  #$1, $7a(a4)               */
    /* 0x079B70 bne.b   $79b78                     */ if ((rd8(m, r->a[4] + 0x7Au) & (1u << 1u)) != 0u) goto L079B78;
    /* 0x079B72 jsr     $3a3b8.l                   */ push_long(m, r, 0x079B78u);
    if (sub_03A3B8(m, r) < 0) return -1;
L079B78:
    /* 0x079B78 move.l  #$79b80, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x79B80u);
L079B80:
    /* 0x079B80 move.l  $1c(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x079B84 subq.l  #$3, d0                    */ r->d[0] = r->d[0] - 3u;
    /* 0x079B86 cmpi.l  #$fffffe00, d0             */
    /* 0x079B8C bge.b   $79b94                     */ if ((int32_t)r->d[0] >= (int32_t)0xFFFFFE00u) goto L079B94;
    /* 0x079B8E move.l  #$fffffe00, d0             */ r->d[0] = 0xFFFFFE00u;
L079B94:
    /* 0x079B94 move.l  d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, r->d[0]);
    /* 0x079B98 add.l   d0, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[0]);
    /* 0x079B9C move.w  #$2c, d0                   */ r->d[0] = set_word(r->d[0], 0x2Cu);
    /* 0x079BA0 moveq   #$20, d1                   */ r->d[1] = 0x20u;
    /* 0x079BA2 move.w  #$c0, d5                   */ r->d[5] = set_word(r->d[5], 0xC0u);
    /* 0x079BA6 moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x079BA8 lea.l   $160(a4), a3               */ r->a[3] = r->a[4] + 0x160u;
    /* 0x079BAC jsr     $47e0a.l                   */ push_long(m, r, 0x079BB2u);
    if (sub_047E0A(m, r) < 0) return -1;
    /* 0x079BB2 move.w  #$54, d0                   */ r->d[0] = set_word(r->d[0], 0x54u);
    /* 0x079BB6 moveq   #$20, d1                   */ r->d[1] = 0x20u;
    /* 0x079BB8 move.w  #$c0, d5                   */ r->d[5] = set_word(r->d[5], 0xC0u);
    /* 0x079BBC moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x079BBE lea.l   $170(a4), a3               */ r->a[3] = r->a[4] + 0x170u;
    /* 0x079BC2 jsr     $47e0a.l                   */ push_long(m, r, 0x079BC8u);
    if (sub_047E0A(m, r) < 0) return -1;
    /* 0x079BC8 jsr     $7a008(pc)                 */ push_long(m, r, 0x079BCCu);
    if (Gl_07A008(m, r) < 0) return -1;
    /* 0x079BCC bra.w   $79bd0                     */ return sub_079BD0(m, r);
}

