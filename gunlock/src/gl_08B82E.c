/* ROM 0x08B82E: Stage boss initialization, phase changes and movement. */
#include "gl_auto.h"

/* DATA 0x08C3EE-0x08C3F5: countdown words read at 0x08C332 */
/* DATA 0x08D1FC-0x08D21B: difficulty delays read at 0x08D258 */
/* DATA 0x08D482-0x08D4A1: difficulty delays indexed by the following phase at 0x08D4D6 */

static uint32_t rotate_right(uint32_t x, unsigned n, unsigned bits)
{
    n &= bits - 1u;
    if (bits == 16u) x &= 0xffffu;
    return n ? (x >> n) | (x << (bits - n)) : x;
}

static uint32_t shift_right(uint32_t x, unsigned n)
{
    n &= 63u;
    return (uint32_t)((int32_t)x >> (n > 31u ? 31u : n));
}

/* Each saved object PC starts a new frame. Local JSRs also enter here,
 * with the return address already on the emulated stack. cc holds the
 * signed result or widened comparison needed by the following branch. */
static int run_state(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    uint32_t *a = r->a, *d = r->d;
    int64_t cc = 0;
    switch (entry) {
    case 0x009E4Eu: goto L009E4E;
    case 0x009E5Eu: goto L009E5E;
    case 0x03A3B8u: goto L03A3B8;
    case 0x03A8EAu: goto L03A8EA;
    case 0x03BBC8u: goto L03BBC8;
    case 0x049E5Cu: goto L049E5C;
    case 0x08B82Eu: goto L08B82E;
    case 0x08B9ACu: goto L08B9AC;
    case 0x08BA68u: goto L08BA68;
    case 0x08BB3Au: goto L08BB3A;
    case 0x08BB8Cu: goto L08BB8C;
    case 0x08BC4Cu: goto L08BC4C;
    case 0x08BCBEu: goto L08BCBE;
    case 0x08BD08u: goto L08BD08;
    case 0x08BD5Au: goto L08BD5A;
    case 0x08BDD8u: goto L08BDD8;
    case 0x08BE9Au: goto L08BE9A;
    case 0x08BFDEu: goto L08BFDE;
    case 0x08C02Eu: goto L08C02E;
    case 0x08C06Eu: goto L08C06E;
    case 0x08C0A6u: goto L08C0A6;
    case 0x08C164u: goto L08C164;
    case 0x08C1D2u: goto L08C1D2;
    case 0x08C25Au: goto L08C25A;
    case 0x08C27Au: goto L08C27A;
    case 0x08C28Eu: goto L08C28E;
    case 0x08C2ECu: goto L08C2EC;
    case 0x08C416u: goto L08C416;
    case 0x08C518u: goto L08C518;
    case 0x08C58Au: goto L08C58A;
    case 0x08C65Au: goto L08C65A;
    case 0x08C708u: goto L08C708;
    case 0x08C878u: goto L08C878;
    case 0x08C8AAu: goto L08C8AA;
    case 0x08C948u: goto L08C948;
    case 0x08CA6Au: goto L08CA6A;
    case 0x08CB4Eu: goto L08CB4E;
    case 0x08CC24u: goto L08CC24;
    case 0x08CD8Cu: goto L08CD8C;
    case 0x08CEC6u: goto L08CEC6;
    case 0x08D016u: goto L08D016;
    case 0x08D058u: goto L08D058;
    case 0x08D10Eu: goto L08D10E;
    case 0x08D236u: goto L08D236;
    case 0x08D28Eu: goto L08D28E;
    case 0x08D37Au: goto L08D37A;
    case 0x08D432u: goto L08D432;
    case 0x08D4B4u: goto L08D4B4;
    case 0x090234u: goto L090234;
    case 0x0B55EAu: goto L0B55EA;
    case 0x0B562Au: goto L0B562A;
    case 0x0B570Au: goto L0B570A;
    case 0x0B574Eu: goto L0B574E;
    case 0x0B57BAu: goto L0B57BA;
    case 0x0B57D0u: goto L0B57D0;
    default: return -1;
    }

/* ROM 0x009E4E: Sign-extend the first angle lookup from the byte index in D0. */
L009E4E:
    /* 0x009E4E lea.l $9ef6(pc), a0 */            a[0] = 0x9EF6u;
    /* 0x009E52 andi.w #$ff, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0xFFu));
    /* 0x009E56 move.w (a0, d0.w * 2), d0 */      d[0] = set_word(d[0], (uint16_t)(rd16(m, a[0] + (uint32_t)(int16_t)d[0] * 2u)));
    /* 0x009E5A ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x009E5C rts */                            a[7] += 4u;
    return 0;

/* ROM 0x009E5E: Look up the same angle with a quarter-turn offset. */
L009E5E:
    /* 0x009E5E lea.l $9f76(pc), a0 */            a[0] = 0x9F76u;
    /* 0x009E62 andi.w #$ff, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0xFFu));
    /* 0x009E66 move.w (a0, d0.w * 2), d0 */      d[0] = set_word(d[0], (uint16_t)(rd16(m, a[0] + (uint32_t)(int16_t)d[0] * 2u)));
    /* 0x009E6A ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x009E6C rts */                            a[7] += 4u;
    return 0;

/* ROM 0x03A3B8: Find an object slot, alternating the start of the scan. */
L03A3B8:
    /* 0x03A3B8 move.l d7, -(a7) */               push_long(m, r, d[7]);
    /* 0x03A3BA not.b $6209(a5) */                cc = (int8_t)(~rd8(m, a[5] + 0x6209u));
    wr8(m, a[5] + 0x6209u, (uint32_t)cc);
    /* 0x03A3BE bmi.b $3a3de */                   if (cc < 0) goto L03A3DE;
    /* 0x03A3C0 lea.l $414208.l, a1 */            a[1] = 0x414208u;
    /* 0x03A3C6 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A3CA:
    /* 0x03A3CA tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A3CC beq.b $3a3fc */                   if (cc == 0) goto L03A3FC;
    /* 0x03A3CE lea.l $180(a1), a1 */             a[1] = a[1] + 0x180u;
    /* 0x03A3D2 dbra d7, $3a3ca */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A3CA;
    /* 0x03A3D6 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A3D8 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A3DA tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A3DC rts */                            a[7] += 4u;
    return 0;

L03A3DE:
    /* 0x03A3DE lea.l $418a08.l, a1 */            a[1] = 0x418A08u;
    /* 0x03A3E4 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A3E8:
    /* 0x03A3E8 lea.l -$180(a1), a1 */            a[1] = a[1] - 0x180u;
    /* 0x03A3EC tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A3EE beq.b $3a3fc */                   if (cc == 0) goto L03A3FC;
    /* 0x03A3F0 dbra d7, $3a3e8 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A3E8;
    /* 0x03A3F4 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A3F6 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A3F8 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A3FA rts */                            a[7] += 4u;
    return 0;

L03A3FC:
    /* 0x03A3FC move.w d3, (a1) */                wr16(m, a[1], d[3]);
    /* 0x03A3FE move.l $ec4c(a16, d3.w * 4), $4(a1) */ wr32(m, a[1] + 0x4u, rd32(m, 0x3904Cu + (uint32_t)(int16_t)d[3] * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */          wr32(m, a[1] + 0x8u, d[0]);
    wr32(m, a[1] + 0x8u + 4u, d[1]);
    wr32(m, a[1] + 0x8u + 8u, d[2]);
    /* 0x03A40C move.l d4, $40(a1) */             wr32(m, a[1] + 0x40u, d[4]);
    /* 0x03A410 clr.l $3c(a1) */                  wr32(m, a[1] + 0x3Cu, 0u);
    /* 0x03A414 clr.w $34(a1) */                  wr16(m, a[1] + 0x34u, 0u);
    /* 0x03A418 clr.w $3a(a1) */                  wr16(m, a[1] + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff, $24(a1) */          wr16(m, a[1] + 0x24u, 0x7FFu);
    /* 0x03A422 move.w #$7ff, $26(a1) */          wr16(m, a[1] + 0x26u, 0x7FFu);
    /* 0x03A428 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A42A tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A42C rts */                            a[7] += 4u;
    return 0;

/* ROM 0x03A8EA: Read world coordinates and the current projection mode. */
L03A8EA:
    /* 0x03A8EA movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x03A8F0 move.b -$34ee(a5), d4 */          cc = (int8_t)(rd8(m, a[5] - 0x34EEu));
    d[4] = (d[4] & 0xffffff00u) | (uint8_t)((uint32_t)cc);
    /* 0x03A8F4 beq.b $3a92a */                   if (cc == 0) goto L03A92A;
    /* 0x03A8F6 btst.b #$1, d4 */                 cc = d[4] & (1u << (0x1u & 31u));
    /* 0x03A8FA beq.b $3a92a */                   if (cc == 0) goto L03A92A;
    /* 0x03A8FC btst.b #$0, d4 */                 cc = d[4] & (1u << (0x0u & 31u));
    /* 0x03A900 beq.b $3a930 */                   if (cc == 0) goto L03A930;
    /* 0x03A902 movem.l d0-d1, -(a7) */           push_long(m, r, d[1]);
    push_long(m, r, d[0]);
    /* 0x03A906 movem.l -$34e4(a5), d2-d3 */      wr32(m, a[5] - 0x34E4u, d[3]);
    wr32(m, a[5] - 0x34E4u, d[2]);
    /* 0x03A90C jsr $b7b6.l */                    push_long(m, r, 0x03A912u);
    if (Gl_00B7B6(m, r) < 0) return -1;
    /* 0x03A912 move.w d1, d4 */                  d[4] = set_word(d[4], (uint16_t)(d[1]));
    /* 0x03A914 movem.l (a7)+, d0-d1 */           d[0] = rd32(m, a[7]);
    d[1] = rd32(m, a[7] + 4u);
    a[7] += 8u;
    /* 0x03A918 movem.l -$33e4(a5), d2-d3 */      wr32(m, a[5] - 0x33E4u, d[3]);
    wr32(m, a[5] - 0x33E4u, d[2]);
    /* 0x03A91E jsr $b7b6.l */                    push_long(m, r, 0x03A924u);
    if (Gl_00B7B6(m, r) < 0) return -1;
    /* 0x03A924 cmp.w d4, d1 */                   cc = (int64_t)(uint16_t)d[1] - (uint16_t)d[4];
    /* 0x03A926 bls.b $3a930 */                   if (cc <= 0) goto L03A930;
    /* 0x03A928 move.w d4, d1 */                  d[1] = set_word(d[1], (uint16_t)(d[4]));

L03A92A:
    /* 0x03A92A lea.l -$34ec(a5), a1 */           a[1] = a[5] - 0x34ECu;
    /* 0x03A92E rts */                            a[7] += 4u;
    return 0;

L03A930:
    /* 0x03A930 lea.l -$33ec(a5), a1 */           a[1] = a[5] - 0x33ECu;
    /* 0x03A934 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x03BBC8: Allocate an effect object from the parent and its selector. */
L03BBC8:
    /* 0x03BBC8 move.l $46(a4), d4 */             d[4] = rd32(m, a[4] + 0x46u);
    /* 0x03BBCC move.w d0, d4 */                  d[4] = set_word(d[4], (uint16_t)(d[0]));
    /* 0x03BBCE moveq #$b, d3 */                  d[3] = 0xBu;
    /* 0x03BBD0 jsr $3a3b8.l */                   push_long(m, r, 0x03BBD6u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    cc = a[1];
    /* 0x03BBD6 beq.b $3bbe0 */                   if (cc == 0) goto L03BBE0;
    /* 0x03BBD8 move.l a0, $64(a1) */             wr32(m, a[1] + 0x64u, a[0]);
    /* 0x03BBDC move.l a2, $60(a1) */             wr32(m, a[1] + 0x60u, a[2]);

L03BBE0:
    /* 0x03BBE0 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x049E5C: Reset the counters in A3 and save the selector byte. */
L049E5C:
    /* 0x049E5C sf.b (a3) */                      wr8(m, a[3], 0u);
    /* 0x049E5E move.b d0, $1(a3) */              wr8(m, a[3] + 0x1u, d[0]);
    /* 0x049E62 clr.w $2(a3) */                   wr16(m, a[3] + 0x2u, 0u);
    /* 0x049E66 rts */                            a[7] += 4u;
    return 0;

/* Initialization at 0x08B82E. */
L08B82E:
    /* 0x08B82E move.w #$88, $46(a4) */           wr16(m, a[4] + 0x46u, 0x88u);
    /* 0x08B834 move.l #$3000, d0 */              d[0] = 0x3000u;
    /* 0x08B83A move.l d0, $28(a4) */             wr32(m, a[4] + 0x28u, d[0]);
    /* 0x08B83E move.l d0, $2c(a4) */             wr32(m, a[4] + 0x2Cu, d[0]);
    /* 0x08B842 move.w #$c000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xC000u);
    /* 0x08B848 move.w #$2f3f, $36(a4) */         wr16(m, a[4] + 0x36u, 0x2F3Fu);
    /* 0x08B84E clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x08B852 clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x08B856 clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);
    /* 0x08B85A move.l #$0, $8(a4) */             wr32(m, a[4] + 0x8u, 0x0u);
    /* 0x08B862 move.l #$5a00, $c(a4) */          wr32(m, a[4] + 0xCu, 0x5A00u);
    /* 0x08B86A move.l #$4000, $10(a4) */         wr32(m, a[4] + 0x10u, 0x4000u);
    /* 0x08B872 jsr $90f24(pc) */                 push_long(m, r, 0x08B876u);
    if (Gl_090F24(m, r) < 0) return -1;
    /* 0x08B876 move.w #$179f, $1b8(a4) */        wr16(m, a[4] + 0x1B8u, 0x179Fu);
    /* 0x08B87C move.w #$179f, d0 */              d[0] = set_word(d[0], (uint16_t)(0x179Fu));
    /* 0x08B880 move.w d0, $1ba(a4) */            wr16(m, a[4] + 0x1BAu, d[0]);
    /* 0x08B884 move.w d0, $1bc(a4) */            wr16(m, a[4] + 0x1BCu, d[0]);
    /* 0x08B888 move.w #$179f, $1be(a4) */        wr16(m, a[4] + 0x1BEu, 0x179Fu);
    /* 0x08B88E move.w #$179f, $1c0(a4) */        wr16(m, a[4] + 0x1C0u, 0x179Fu);
    /* 0x08B894 move.w #$179f, $1c2(a4) */        wr16(m, a[4] + 0x1C2u, 0x179Fu);
    /* 0x08B89A move.l $10(a4), $74(a4) */        wr32(m, a[4] + 0x74u, rd32(m, a[4] + 0x10u));
    /* 0x08B8A0 move.l $10(a4), $80(a4) */        wr32(m, a[4] + 0x80u, rd32(m, a[4] + 0x10u));
    /* 0x08B8A6 move.l $8(a4), $60(a4) */         wr32(m, a[4] + 0x60u, rd32(m, a[4] + 0x8u));
    /* 0x08B8AC move.l $c(a4), $64(a4) */         wr32(m, a[4] + 0x64u, rd32(m, a[4] + 0xCu));
    /* 0x08B8B2 move.l $10(a4), $68(a4) */        wr32(m, a[4] + 0x68u, rd32(m, a[4] + 0x10u));
    /* 0x08B8B8 move.w #$c000, $200(a4) */        wr16(m, a[4] + 0x200u, 0xC000u);
    /* 0x08B8BE move.w #$c000, $202(a4) */        wr16(m, a[4] + 0x202u, 0xC000u);
    /* 0x08B8C4 move.w #$0, $204(a4) */           wr16(m, a[4] + 0x204u, 0x0u);
    /* 0x08B8CA move.w #$0, $206(a4) */           wr16(m, a[4] + 0x206u, 0x0u);
    /* 0x08B8D0 move.l #$100000, $18c(a4) */      wr32(m, a[4] + 0x18Cu, 0x100000u);
    /* 0x08B8D8 move.l #$180000, $190(a4) */      wr32(m, a[4] + 0x190u, 0x180000u);
    /* 0x08B8E0 move.w #$551, $1c4(a4) */         wr16(m, a[4] + 0x1C4u, 0x551u);
    /* 0x08B8E6 move.w #$551, $1c6(a4) */         wr16(m, a[4] + 0x1C6u, 0x551u);
    /* 0x08B8EC move.w #$179f, $1c8(a4) */        wr16(m, a[4] + 0x1C8u, 0x179Fu);
    /* 0x08B8F2 move.w #$179f, $1ca(a4) */        wr16(m, a[4] + 0x1CAu, 0x179Fu);
    /* 0x08B8F8 moveq #$ff, d0 */                 d[0] = 0xFFFFFFFFu;
    /* 0x08B8FA move.l d0, $13c(a4) */            wr32(m, a[4] + 0x13Cu, d[0]);
    /* 0x08B8FE move.l d0, $140(a4) */            wr32(m, a[4] + 0x140u, d[0]);
    /* 0x08B902 move.l d0, $144(a4) */            wr32(m, a[4] + 0x144u, d[0]);
    /* 0x08B906 move.l d0, $148(a4) */            wr32(m, a[4] + 0x148u, d[0]);
    /* 0x08B90A move.l d0, $14c(a4) */            wr32(m, a[4] + 0x14Cu, d[0]);
    /* 0x08B90E move.l d0, $154(a4) */            wr32(m, a[4] + 0x154u, d[0]);
    /* 0x08B912 move.l d0, $158(a4) */            wr32(m, a[4] + 0x158u, d[0]);
    /* 0x08B916 move.l d0, $15c(a4) */            wr32(m, a[4] + 0x15Cu, d[0]);
    /* 0x08B91A move.w d0, $216(a4) */            wr16(m, a[4] + 0x216u, d[0]);
    /* 0x08B91E move.w d0, $218(a4) */            wr16(m, a[4] + 0x218u, d[0]);
    /* 0x08B922 move.w d0, $21a(a4) */            wr16(m, a[4] + 0x21Au, d[0]);
    /* 0x08B926 move.w d0, $21c(a4) */            wr16(m, a[4] + 0x21Cu, d[0]);
    /* 0x08B92A move.l d0, $168(a4) */            wr32(m, a[4] + 0x168u, d[0]);
    /* 0x08B92E move.l d0, $170(a4) */            wr32(m, a[4] + 0x170u, d[0]);
    /* 0x08B932 move.l d0, $16c(a4) */            wr32(m, a[4] + 0x16Cu, d[0]);
    /* 0x08B936 move.l d0, $174(a4) */            wr32(m, a[4] + 0x174u, d[0]);
    /* 0x08B93A move.w #$14, $20e(a4) */          wr16(m, a[4] + 0x20Eu, 0x14u);
    /* 0x08B940 move.w #$14, $210(a4) */          wr16(m, a[4] + 0x210u, 0x14u);
    /* 0x08B946 move.w #$14, $212(a4) */          wr16(m, a[4] + 0x212u, 0x14u);
    /* 0x08B94C move.w #$14, $214(a4) */          wr16(m, a[4] + 0x214u, 0x14u);
    /* 0x08B952 move.w #$28, $230(a4) */          wr16(m, a[4] + 0x230u, 0x28u);
    /* 0x08B958 move.w #$4650, $246(a4) */        wr16(m, a[4] + 0x246u, 0x4650u);
    /* 0x08B95E move.w #$3f, $23e(a4) */          wr16(m, a[4] + 0x23Eu, 0x3Fu);
    /* 0x08B964 move.w #$30, $240(a4) */          wr16(m, a[4] + 0x240u, 0x30u);
    /* 0x08B96A jsr $90a94(pc) */                 push_long(m, r, 0x08B96Eu);
    if (Gl_090A94(m, r) < 0) return -1;
    /* 0x08B96E move.l #$4cc7c, -(a7) */          push_long(m, r, 0x4CC7Cu);
    /* 0x08B974 move.w #$1, -(a7) */              push_word(m, r, 0x1u);
    /* 0x08B978 jsr $1638.l */                    push_long(m, r, 0x08B97Eu);
    if (Gl_001638(m, r) < 0) return -1;
    /* 0x08B97E addq.l #$6, a7 */                 a[7] = a[7] + 0x6u;
    /* 0x08B980 move.w #$1, $22e(a4) */           wr16(m, a[4] + 0x22Eu, 0x1u);
    /* 0x08B986 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x08B98A clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x08B98E clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);
    /* 0x08B992 clr.w $232(a4) */                 wr16(m, a[4] + 0x232u, 0u);
    /* 0x08B996 clr.w $242(a4) */                 wr16(m, a[4] + 0x242u, 0u);
    /* 0x08B99A move.w #$28, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x28u);
    /* 0x08B9A0 jsr $9073c(pc) */                 push_long(m, r, 0x08B9A4u);
    if (Gl_09073C(m, r) < 0) return -1;
    /* 0x08B9A4 move.l #$8b9ac, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8B9ACu);

/* Frame or task entry at 0x08B9AC. */
L08B9AC:
    /* 0x08B9AC cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08B9B2 beq.b $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08B9B4 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08B9B8 beq.w $8bcaa */                   if (cc == 0) goto L08BCAA;
    /* 0x08B9BC jsr $8d6ba(pc) */                 push_long(m, r, 0x08B9C0u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08B9C0 jsr $8d6e2(pc) */                 push_long(m, r, 0x08B9C4u);
    if (Gl_08D6E2(m, r) < 0) return -1;
    /* 0x08B9C4 jsr $8da0e(pc) */                 push_long(m, r, 0x08B9C8u);
    if (Gl_08DA0E(m, r) < 0) return -1;
    /* 0x08B9C8 jsr $8daac(pc) */                 push_long(m, r, 0x08B9CCu);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08B9CC jsr $8d86e(pc) */                 push_long(m, r, 0x08B9D0u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08B9D0 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08B9D4 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08B9D8:
    /* 0x08B9D8 move.w #$4f, -(a7) */             push_word(m, r, 0x4Fu);
    /* 0x08B9DC jsr $b57d2.l */                   push_long(m, r, 0x08B9E2u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x08B9E2 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x08B9E4 cmpi.w #$3, $242(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x242u) - (int16_t)0x3u;
    /* 0x08B9EA beq.b $8b9fc */                   if (cc == 0) goto L08B9FC;
    /* 0x08B9EC moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x08B9EE lea.l $91742(pc), a0 */           a[0] = 0x91742u;
    /* 0x08B9F2 lea.l $60(a4), a2 */              a[2] = a[4] + 0x60u;
    /* 0x08B9F6 jsr $3bbc8.l */                   push_long(m, r, 0x08B9FCu);
    if (run_state(m, r, 0x03BBC8u) < 0) return -1;

L08B9FC:
    /* 0x08B9FC move.w #$1, -$5ce2(a5) */         wr16(m, a[5] - 0x5CE2u, 0x1u);
    /* 0x08BA02 clr.l $2f0(a4) */                 wr32(m, a[4] + 0x2F0u, 0u);
    /* 0x08BA06 move.w #$8c, $2f4(a4) */          wr16(m, a[4] + 0x2F4u, 0x8Cu);
    /* 0x08BA0C clr.w $242(a4) */                 wr16(m, a[4] + 0x242u, 0u);
    /* 0x08BA10 move.w #$2, $22e(a4) */           wr16(m, a[4] + 0x22Eu, 0x2u);
    /* 0x08BA16 lea.l $120(a4), a0 */             a[0] = a[4] + 0x120u;
    /* 0x08BA1A jsr $30884.l */                   push_long(m, r, 0x08BA20u);
    if (Gl_030884(m, r) < 0) return -1;
    /* 0x08BA20 move.w #$ffff, $1b8(a4) */        wr16(m, a[4] + 0x1B8u, 0xFFFFu);
    /* 0x08BA26 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x08BA2A clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x08BA2E clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);
    /* 0x08BA32 clr.l $194(a4) */                 wr32(m, a[4] + 0x194u, 0u);
    /* 0x08BA36 clr.l $198(a4) */                 wr32(m, a[4] + 0x198u, 0u);
    /* 0x08BA3A clr.w $232(a4) */                 wr16(m, a[4] + 0x232u, 0u);
    /* 0x08BA3E clr.w $242(a4) */                 wr16(m, a[4] + 0x242u, 0u);
    /* 0x08BA42 move.w #$0, $1f0(a4) */           wr16(m, a[4] + 0x1F0u, 0x0u);
    /* 0x08BA48 move.w #$0, $1e8(a4) */           wr16(m, a[4] + 0x1E8u, 0x0u);
    /* 0x08BA4E move.w #$0, $1fe(a4) */           wr16(m, a[4] + 0x1FEu, 0x0u);
    /* 0x08BA54 move.w #$ff00, $1f6(a4) */        wr16(m, a[4] + 0x1F6u, 0xFF00u);
    /* 0x08BA5A move.w #$ff00, $1f8(a4) */        wr16(m, a[4] + 0x1F8u, 0xFF00u);
    /* 0x08BA60 move.l #$8ba68, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BA68u);

/* Frame or task entry at 0x08BA68. */
L08BA68:
    /* 0x08BA68 cmpi.l #$ffff2000, $64(a4) */     cc = (int64_t)(int32_t)rd32(m, a[4] + 0x64u) - (int32_t)0xFFFF2000u;
    /* 0x08BA70 ble.w $8bb20 */                   if (cc <= 0) goto L08BB20;
    /* 0x08BA74 jsr $8d6ba(pc) */                 push_long(m, r, 0x08BA78u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BA78 tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08BA7C bne.b $8ba8e */                   if (cc != 0) goto L08BA8E;
    /* 0x08BA7E move.l #$200, d0 */               d[0] = 0x200u;
    /* 0x08BA84 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08BA88 asr.l #$7, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x7u);
    /* 0x08BA8A add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);

L08BA8E:
    /* 0x08BA8E move.l #$ffffff00, d0 */          d[0] = 0xFFFFFF00u;
    /* 0x08BA94 sub.l $2f0(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x2F0u);
    /* 0x08BA98 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08BA9A add.l d0, $2f0(a4) */             wr32(m, a[4] + 0x2F0u, rd32(m, a[4] + 0x2F0u) + d[0]);
    /* 0x08BA9E move.l #$10000, d0 */             d[0] = 0x10000u;
    /* 0x08BAA4 sub.l $198(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x198u);
    /* 0x08BAA8 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08BAAA add.l d0, $198(a4) */             wr32(m, a[4] + 0x198u, rd32(m, a[4] + 0x198u) + d[0]);
    /* 0x08BAAE move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08BAB2 add.l d0, -$7f3c(a5) */           wr32(m, a[5] - 0x7F3Cu, rd32(m, a[5] - 0x7F3Cu) + d[0]);
    /* 0x08BAB6 move.l $2f0(a4), d0 */            d[0] = rd32(m, a[4] + 0x2F0u);
    /* 0x08BABA add.l d0, $64(a4) */              wr32(m, a[4] + 0x64u, rd32(m, a[4] + 0x64u) + d[0]);
    /* 0x08BABE add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x08BAC2 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x08BAC6 add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x08BACA jsr $8da52(pc) */                 push_long(m, r, 0x08BACEu);
    if (Gl_08DA52(m, r) < 0) return -1;
    /* 0x08BACE jsr $8d6e2(pc) */                 push_long(m, r, 0x08BAD2u);
    if (Gl_08D6E2(m, r) < 0) return -1;
    /* 0x08BAD2 jsr $8daac(pc) */                 push_long(m, r, 0x08BAD6u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08BAD6 jsr $8d78a(pc) */                 push_long(m, r, 0x08BADAu);
    if (Gl_08D78A(m, r) < 0) return -1;
    /* 0x08BADA jsr $8d86e(pc) */                 push_long(m, r, 0x08BADEu);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BADE tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08BAE2 beq.w $8e366 */                   if (cc == 0) return Gl_08E366(m, r);
    /* 0x08BAE6 subq.w #$1, $2f4(a4) */           cc = (int16_t)(rd16(m, a[4] + 0x2F4u) - 0x1u);
    wr16(m, a[4] + 0x2F4u, (uint32_t)cc);
    /* 0x08BAEA bne.w $8e366 */                   if (cc != 0) return Gl_08E366(m, r);
    /* 0x08BAEE move.l $60(a4), d0 */             d[0] = rd32(m, a[4] + 0x60u);
    /* 0x08BAF2 move.l $64(a4), d1 */             d[1] = rd32(m, a[4] + 0x64u);
    /* 0x08BAF6 move.l $10(a4), d2 */             d[2] = rd32(m, a[4] + 0x10u);
    /* 0x08BAFA addi.l #$300, d2 */               d[2] = d[2] + 0x300u;
    /* 0x08BB00 move.w #$6b, d3 */                d[3] = set_word(d[3], (uint16_t)(0x6Bu));
    /* 0x08BB04 move.l #$40000, d4 */             d[4] = 0x40000u;
    /* 0x08BB0A jsr $3a3b8.l */                   push_long(m, r, 0x08BB10u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    cc = a[1];
    /* 0x08BB10 beq.w $8e366 */                   if (cc == 0) return Gl_08E366(m, r);
    /* 0x08BB14 lea.l $60(a4), a0 */              a[0] = a[4] + 0x60u;
    /* 0x08BB18 move.l a0, $60(a1) */             wr32(m, a[1] + 0x60u, a[0]);
    /* 0x08BB1C bra.w $8e366 */                   return Gl_08E366(m, r);

L08BB20:
    /* 0x08BB20 move.l $2f0(a4), d0 */            d[0] = rd32(m, a[4] + 0x2F0u);
    /* 0x08BB24 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08BB28 bra.w $8c156 */                   goto L08C156;

L08BB2C:
    /* 0x08BB2C move.w #$1, $1ec(a4) */           wr16(m, a[4] + 0x1ECu, 0x1u);
    /* 0x08BB32 move.l #$8bb3a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BB3Au);

/* Frame or task entry at 0x08BB3A. */
L08BB3A:
    /* 0x08BB3A cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BB40 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BB44 cmpi.w #$2, $1ec(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x1ECu) - (int16_t)0x2u;
    /* 0x08BB4A beq.w $8bb66 */                   if (cc == 0) goto L08BB66;
    /* 0x08BB4E jsr $8d6ba(pc) */                 push_long(m, r, 0x08BB52u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BB52 jsr $8d6e2(pc) */                 push_long(m, r, 0x08BB56u);
    if (Gl_08D6E2(m, r) < 0) return -1;
    /* 0x08BB56 jsr $8d78a(pc) */                 push_long(m, r, 0x08BB5Au);
    if (Gl_08D78A(m, r) < 0) return -1;
    /* 0x08BB5A jsr $8da0e(pc) */                 push_long(m, r, 0x08BB5Eu);
    if (Gl_08DA0E(m, r) < 0) return -1;
    /* 0x08BB5E jsr $8d86e(pc) */                 push_long(m, r, 0x08BB62u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BB62 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BB66:
    /* 0x08BB66 move.w #$140, $2f0(a4) */         wr16(m, a[4] + 0x2F0u, 0x140u);
    /* 0x08BB6C clr.w $2f4(a4) */                 wr16(m, a[4] + 0x2F4u, 0u);
    /* 0x08BB70 move.w #$c0, $2f6(a4) */          wr16(m, a[4] + 0x2F6u, 0xC0u);
    /* 0x08BB76 move.w #$5a, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0x5Au);
    /* 0x08BB7C move.l #$ffffffff, $2f8(a4) */    wr32(m, a[4] + 0x2F8u, 0xFFFFFFFFu);
    /* 0x08BB84 move.l #$8bb8c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BB8Cu);

/* Frame or task entry at 0x08BB8C. */
L08BB8C:
    /* 0x08BB8C cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BB92 beq.w $8bc18 */                   if (cc == 0) goto L08BC18;
    /* 0x08BB96 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BB9A beq.w $8bc2e */                   if (cc == 0) goto L08BC2E;
    /* 0x08BB9E jsr $8d6ba(pc) */                 push_long(m, r, 0x08BBA2u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BBA2 jsr $8d6e2(pc) */                 push_long(m, r, 0x08BBA6u);
    if (Gl_08D6E2(m, r) < 0) return -1;
    /* 0x08BBA6 jsr $8da0e(pc) */                 push_long(m, r, 0x08BBAAu);
    if (Gl_08DA0E(m, r) < 0) return -1;
    /* 0x08BBAA tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08BBAE bmi.b $8bbd6 */                   if (cc < 0) goto L08BBD6;
    /* 0x08BBB0 bne.b $8bbd2 */                   if (cc != 0) goto L08BBD2;
    /* 0x08BBB2 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x08BBB8 subi.l #$3200, d1 */              d[1] = d[1] - 0x3200u;
    /* 0x08BBBE move.w #$67, d3 */                d[3] = set_word(d[3], (uint16_t)(0x67u));
    /* 0x08BBC2 move.l #$a0000, d4 */             d[4] = 0xA0000u;
    /* 0x08BBC8 jsr $3a4a4.l */                   push_long(m, r, 0x08BBCEu);
    if (Gl_03A4A4(m, r) < 0) return -1;
    /* 0x08BBCE move.l a1, $2f8(a4) */            wr32(m, a[4] + 0x2F8u, a[1]);

L08BBD2:
    /* 0x08BBD2 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);

L08BBD6:
    /* 0x08BBD6 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08BBDA tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08BBDE seq.b d0 */                       d[0] = (d[0] & 0xffffff00u) | (uint8_t)((cc == 0 ? 0xffu : 0u));
    /* 0x08BBE0 andi.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0x1u));
    /* 0x08BBE4 move.w d0, $232(a4) */            wr16(m, a[4] + 0x232u, d[0]);
    /* 0x08BBE8 tst.w d0 */                       cc = (int16_t)d[0];
    /* 0x08BBEA beq.b $8bc0c */                   if (cc == 0) goto L08BC0C;
    /* 0x08BBEC cmpi.w #$20, $2f6(a4) */          cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F6u) - (int16_t)0x20u;
    /* 0x08BBF2 bgt.b $8bbfc */                   if (cc > 0) goto L08BBFC;
    /* 0x08BBF4 move.w #$20, $2f6(a4) */          wr16(m, a[4] + 0x2F6u, 0x20u);
    /* 0x08BBFA bra.b $8bc02 */                   goto L08BC02;

L08BBFC:
    /* 0x08BBFC subi.w #$c, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, rd16(m, a[4] + 0x2F6u) - 0xCu);

L08BC02:
    /* 0x08BC02 move.w $2f6(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x2F6u)));
    /* 0x08BC06 asr.w #$4, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint32_t)((int16_t)d[0] >> 0x4u)));
    /* 0x08BC08 move.w d0, $2f4(a4) */            wr16(m, a[4] + 0x2F4u, d[0]);

L08BC0C:
    /* 0x08BC0C subq.w #$1, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) - 0x1u);
    /* 0x08BC10 jsr $8d86e(pc) */                 push_long(m, r, 0x08BC14u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BC14 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BC18:
    /* 0x08BC18 tst.l $2f8(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x2F8u);
    /* 0x08BC1C bmi.w $8b9d8 */                   if (cc < 0) goto L08B9D8;
    /* 0x08BC20 move.b #$1, ([$2f8, a4], $43) */  wr8(m, rd32(m, a[4] + 0x2F8u) + 0x43u, 0x1u);
    /* 0x08BC2A bra.w $8b9d8 */                   goto L08B9D8;

L08BC2E:
    /* 0x08BC2E move.w #$3, $1ec(a4) */           wr16(m, a[4] + 0x1ECu, 0x3u);
    /* 0x08BC34 move.w #$1, $1e8(a4) */           wr16(m, a[4] + 0x1E8u, 0x1u);
    /* 0x08BC3A clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08BC3E move.w #$20, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0x20u);
    /* 0x08BC44 move.l #$8bc4c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BC4Cu);

/* Frame or task entry at 0x08BC4C. */
L08BC4C:
    /* 0x08BC4C cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BC52 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BC56 cmpi.w #$0, $1ec(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x1ECu) - (int16_t)0x0u;
    /* 0x08BC5C beq.w $8c060 */                   if (cc == 0) goto L08C060;
    /* 0x08BC60 jsr $8d6ba(pc) */                 push_long(m, r, 0x08BC64u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BC64 jsr $8d6e2(pc) */                 push_long(m, r, 0x08BC68u);
    if (Gl_08D6E2(m, r) < 0) return -1;
    /* 0x08BC68 jsr $8da0e(pc) */                 push_long(m, r, 0x08BC6Cu);
    if (Gl_08DA0E(m, r) < 0) return -1;
    /* 0x08BC6C tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BC70 seq.b d0 */                       d[0] = (d[0] & 0xffffff00u) | (uint8_t)((cc == 0 ? 0xffu : 0u));
    /* 0x08BC72 andi.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0x1u));
    /* 0x08BC76 move.w d0, $232(a4) */            wr16(m, a[4] + 0x232u, d[0]);
    /* 0x08BC7A tst.w d0 */                       cc = (int16_t)d[0];
    /* 0x08BC7C beq.b $8bc9e */                   if (cc == 0) goto L08BC9E;
    /* 0x08BC7E cmpi.w #$c0, $2f2(a4) */          cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F2u) - (int16_t)0xC0u;
    /* 0x08BC84 blt.b $8bc8e */                   if (cc < 0) goto L08BC8E;
    /* 0x08BC86 move.w #$c0, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0xC0u);
    /* 0x08BC8C bra.b $8bc94 */                   goto L08BC94;

L08BC8E:
    /* 0x08BC8E addi.w #$c, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) + 0xCu);

L08BC94:
    /* 0x08BC94 move.w $2f2(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x2F2u)));
    /* 0x08BC98 asr.w #$4, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint32_t)((int16_t)d[0] >> 0x4u)));
    /* 0x08BC9A move.w d0, $2f0(a4) */            wr16(m, a[4] + 0x2F0u, d[0]);

L08BC9E:
    /* 0x08BC9E subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08BCA2 jsr $8d86e(pc) */                 push_long(m, r, 0x08BCA6u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BCA6 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BCAA:
    /* 0x08BCAA move.w #$1, $1fe(a4) */           wr16(m, a[4] + 0x1FEu, 0x1u);
    /* 0x08BCB0 move.w #$34, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x34u);
    /* 0x08BCB6 move.l #$8bcbe, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BCBEu);

/* Frame or task entry at 0x08BCBE. */
L08BCBE:
    /* 0x08BCBE cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BCC4 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BCC8 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BCCC beq.b $8bce6 */                   if (cc == 0) goto L08BCE6;
    /* 0x08BCCE jsr $8d6ba(pc) */                 push_long(m, r, 0x08BCD2u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BCD2 jsr $8d78a(pc) */                 push_long(m, r, 0x08BCD6u);
    if (Gl_08D78A(m, r) < 0) return -1;
    /* 0x08BCD6 jsr $8daac(pc) */                 push_long(m, r, 0x08BCDAu);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08BCDA jsr $8d86e(pc) */                 push_long(m, r, 0x08BCDEu);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BCDE subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08BCE2 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BCE6:
    /* 0x08BCE6 move.w #$78, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x78u);
    /* 0x08BCEC clr.w $2f2(a4) */                 wr16(m, a[4] + 0x2F2u, 0u);
    /* 0x08BCF0 move.b #$40, $21e(a4) */          wr8(m, a[4] + 0x21Eu, 0x40u);
    /* 0x08BCF6 move.b #$40, $220(a4) */          wr8(m, a[4] + 0x220u, 0x40u);
    /* 0x08BCFC jsr $904e0(pc) */                 push_long(m, r, 0x08BD00u);
    if (Gl_0904E0(m, r) < 0) return -1;
    /* 0x08BD00 move.l #$8bd08, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BD08u);

/* Frame or task entry at 0x08BD08. */
L08BD08:
    /* 0x08BD08 cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BD0E beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BD12 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BD16 beq.b $8bd3c */                   if (cc == 0) goto L08BD3C;
    /* 0x08BD18 tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08BD1C bne.b $8bd28 */                   if (cc != 0) goto L08BD28;
    /* 0x08BD1E move.w #$8, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, 0x8u);
    /* 0x08BD24 jsr $9051e(pc) */                 push_long(m, r, 0x08BD28u);
    if (Gl_09051E(m, r) < 0) return -1;

L08BD28:
    /* 0x08BD28 jsr $8d6ba(pc) */                 push_long(m, r, 0x08BD2Cu);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BD2C jsr $8d86e(pc) */                 push_long(m, r, 0x08BD30u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BD30 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08BD34 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08BD38 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BD3C:
    /* 0x08BD3C clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08BD40 move.w #$22, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0x22u);
    /* 0x08BD46 move.w #$3, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, 0x3u);
    /* 0x08BD4C move.w -$7f0a(a5), $2f6(a4) */    wr16(m, a[4] + 0x2F6u, rd16(m, a[5] - 0x7F0Au));
    /* 0x08BD52 move.l #$8bd5a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BD5Au);

/* Frame or task entry at 0x08BD5A. */
L08BD5A:
    /* 0x08BD5A cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BD60 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BD64 cmpi.w #$b, $2f0(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F0u) - (int16_t)0xBu;
    /* 0x08BD6A bne.b $8bd88 */                   if (cc != 0) goto L08BD88;
    /* 0x08BD6C subq.w #$1, $2f4(a4) */           cc = (int16_t)(rd16(m, a[4] + 0x2F4u) - 0x1u);
    wr16(m, a[4] + 0x2F4u, (uint32_t)cc);
    /* 0x08BD70 beq.w $8c016 */                   if (cc == 0) goto L08C016;
    /* 0x08BD74 clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08BD78 move.w #$28, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0x28u);
    /* 0x08BD7E move.w $2f6(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x2F6u)));
    /* 0x08BD82 ror.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)(rotate_right(d[0], 0x3u, 16u)));
    /* 0x08BD84 move.w d0, $2f6(a4) */            wr16(m, a[4] + 0x2F6u, d[0]);

L08BD88:
    /* 0x08BD88 tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08BD8C bne.b $8bda4 */                   if (cc != 0) goto L08BDA4;
    /* 0x08BD8E move.w #$4, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, 0x4u);
    /* 0x08BD94 move.w $2f0(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x2F0u)));
    /* 0x08BD98 move.w $2f6(a4), d1 */            d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x2F6u)));
    /* 0x08BD9C jsr $90694(pc) */                 push_long(m, r, 0x08BDA0u);
    if (Gl_090694(m, r) < 0) return -1;
    /* 0x08BDA0 addq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) + 0x1u);

L08BDA4:
    /* 0x08BDA4 jsr $8d6ba(pc) */                 push_long(m, r, 0x08BDA8u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BDA8 jsr $8d86e(pc) */                 push_long(m, r, 0x08BDACu);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BDAC subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08BDB0 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BDB4:
    /* 0x08BDB4 move.w $1f2(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x1F2u)));
    /* 0x08BDB8 move.b $1f4(a4), d0 */            d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x1F4u));
    /* 0x08BDBC cmpi.w #$505, d0 */               cc = (int64_t)(int16_t)d[0] - (int16_t)0x505u;
    /* 0x08BDC0 beq.w $8bcaa */                   if (cc == 0) goto L08BCAA;
    /* 0x08BDC4 move.w #$101, $1f0(a4) */         wr16(m, a[4] + 0x1F0u, 0x101u);
    /* 0x08BDCA move.w #$34, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x34u);
    /* 0x08BDD0 move.l #$8bdd8, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BDD8u);

/* Frame or task entry at 0x08BDD8. */
L08BDD8:
    /* 0x08BDD8 cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BDDE beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BDE2 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BDE6 beq.b $8be06 */                   if (cc == 0) goto L08BE06;
    /* 0x08BDE8 jsr $8d6ba(pc) */                 push_long(m, r, 0x08BDECu);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BDEC jsr $8daac(pc) */                 push_long(m, r, 0x08BDF0u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08BDF0 jsr $8d86e(pc) */                 push_long(m, r, 0x08BDF4u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BDF4 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08BDF8 cmpi.w #$3, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x3u;
    /* 0x08BDFE beq.w $8e414 */                   if (cc == 0) return Gl_08E414(m, r);
    /* 0x08BE02 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BE06:
    /* 0x08BE06 move.l #$ffffffff, $168(a4) */    wr32(m, a[4] + 0x168u, 0xFFFFFFFFu);
    /* 0x08BE0E move.l #$ffffffff, $170(a4) */    wr32(m, a[4] + 0x170u, 0xFFFFFFFFu);
    /* 0x08BE16 move.l #$ffffffff, $16c(a4) */    wr32(m, a[4] + 0x16Cu, 0xFFFFFFFFu);
    /* 0x08BE1E move.l #$ffffffff, $174(a4) */    wr32(m, a[4] + 0x174u, 0xFFFFFFFFu);
    /* 0x08BE26 move.b -$34ee(a5), d0 */          d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x34EEu));
    /* 0x08BE2A andi.b #$3, d0 */                 cc = (int8_t)(d[0] & 0x3u);
    d[0] = (d[0] & 0xffffff00u) | (uint8_t)((uint32_t)cc);
    /* 0x08BE2E beq.w $8bfc0 */                   if (cc == 0) goto L08BFC0;
    /* 0x08BE32 move.w $1f2(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x1F2u)));
    /* 0x08BE36 move.b $1f4(a4), d0 */            d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x1F4u));
    /* 0x08BE3A cmpi.w #$505, d0 */               cc = (int64_t)(int16_t)d[0] - (int16_t)0x505u;
    /* 0x08BE3E beq.w $8c098 */                   if (cc == 0) goto L08C098;
    /* 0x08BE42 move.w #$4f, -(a7) */             push_word(m, r, 0x4Fu);
    /* 0x08BE46 jsr $b562a.l */                   push_long(m, r, 0x08BE4Cu);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x08BE4C addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x08BE4E move.w #$3c, d0 */                d[0] = set_word(d[0], (uint16_t)(0x3Cu));
    /* 0x08BE52 lea.l $168(a4), a3 */             a[3] = a[4] + 0x168u;
    /* 0x08BE56 jsr $49e5c.l */                   push_long(m, r, 0x08BE5Cu);
    if (run_state(m, r, 0x049E5Cu) < 0) return -1;
    /* 0x08BE5C move.w #$78, d0 */                d[0] = set_word(d[0], (uint16_t)(0x78u));
    /* 0x08BE60 lea.l $16c(a4), a3 */             a[3] = a[4] + 0x16Cu;
    /* 0x08BE64 jsr $49e5c.l */                   push_long(m, r, 0x08BE6Au);
    if (run_state(m, r, 0x049E5Cu) < 0) return -1;
    /* 0x08BE6A move.w #$3c, d0 */                d[0] = set_word(d[0], (uint16_t)(0x3Cu));
    /* 0x08BE6E lea.l $170(a4), a3 */             a[3] = a[4] + 0x170u;
    /* 0x08BE72 jsr $49e5c.l */                   push_long(m, r, 0x08BE78u);
    if (run_state(m, r, 0x049E5Cu) < 0) return -1;
    /* 0x08BE78 move.w #$78, d0 */                d[0] = set_word(d[0], (uint16_t)(0x78u));
    /* 0x08BE7C lea.l $174(a4), a3 */             a[3] = a[4] + 0x174u;
    /* 0x08BE80 jsr $49e5c.l */                   push_long(m, r, 0x08BE86u);
    if (run_state(m, r, 0x049E5Cu) < 0) return -1;
    /* 0x08BE86 move.w #$3c, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x3Cu);
    /* 0x08BE8C move.w #$78, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0x78u);
    /* 0x08BE92 move.l #$8be9a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BE9Au);

/* Frame or task entry at 0x08BE9A. */
L08BE9A:
    /* 0x08BE9A cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BEA0 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BEA4 move.b -$34ee(a5), d0 */          d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x34EEu));
    /* 0x08BEA8 andi.b #$3, d0 */                 cc = (int8_t)(d[0] & 0x3u);
    d[0] = (d[0] & 0xffffff00u) | (uint8_t)((uint32_t)cc);
    /* 0x08BEAC beq.w $8bf8e */                   if (cc == 0) goto L08BF8E;
    /* 0x08BEB0 tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08BEB4 beq.w $8bf7c */                   if (cc == 0) goto L08BF7C;
    /* 0x08BEB8 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BEBC beq.w $8bf74 */                   if (cc == 0) goto L08BF74;

L08BEC0:
    /* 0x08BEC0 jsr $8d6ba(pc) */                 push_long(m, r, 0x08BEC4u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BEC4 move.w $24(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x08BEC8 move.w $26(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x26u)));
    /* 0x08BECC ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x08BECE ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x08BED0 lsl.l #$8, d0 */                  d[0] = d[0] << 0x8u;
    /* 0x08BED2 lsl.l #$8, d1 */                  d[1] = d[1] << 0x8u;
    /* 0x08BED4 add.l -$2968(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x2968u);
    /* 0x08BED8 movem.l d0-d1, -(a7) */           push_long(m, r, d[1]);
    push_long(m, r, d[0]);
    /* 0x08BEDC cmpi.b #$5, $1f2(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x1F2u) - (int8_t)0x5u;
    /* 0x08BEE2 beq.b $8bf1a */                   if (cc == 0) goto L08BF1A;
    /* 0x08BEE4 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BEE8 ble.b $8bf00 */                   if (cc <= 0) goto L08BF00;
    /* 0x08BEEA subi.l #$2000, d0 */              d[0] = d[0] - 0x2000u;
    /* 0x08BEF0 subi.l #$2000, d1 */              d[1] = d[1] - 0x2000u;
    /* 0x08BEF6 lea.l $168(a4), a3 */             a[3] = a[4] + 0x168u;
    /* 0x08BEFA jsr $49e7c.l */                   push_long(m, r, 0x08BF00u);
    if (Gl_049E7C(m, r) < 0) return -1;

L08BF00:
    /* 0x08BF00 movem.l (a7), d0-d1 */            d[0] = rd32(m, a[7]);
    d[1] = rd32(m, a[7] + 4u);
    /* 0x08BF04 subi.l #$2a00, d0 */              d[0] = d[0] - 0x2A00u;
    /* 0x08BF0A subi.l #$2a00, d1 */              d[1] = d[1] - 0x2A00u;
    /* 0x08BF10 lea.l $16c(a4), a3 */             a[3] = a[4] + 0x16Cu;
    /* 0x08BF14 jsr $49e7c.l */                   push_long(m, r, 0x08BF1Au);
    if (Gl_049E7C(m, r) < 0) return -1;

L08BF1A:
    /* 0x08BF1A cmpi.b #$5, $1f4(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x1F4u) - (int8_t)0x5u;
    /* 0x08BF20 beq.b $8bf5c */                   if (cc == 0) goto L08BF5C;
    /* 0x08BF22 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BF26 ble.b $8bf42 */                   if (cc <= 0) goto L08BF42;
    /* 0x08BF28 movem.l (a7), d0-d1 */            d[0] = rd32(m, a[7]);
    d[1] = rd32(m, a[7] + 4u);
    /* 0x08BF2C addi.l #$2000, d0 */              d[0] = d[0] + 0x2000u;
    /* 0x08BF32 subi.l #$2000, d1 */              d[1] = d[1] - 0x2000u;
    /* 0x08BF38 lea.l $170(a4), a3 */             a[3] = a[4] + 0x170u;
    /* 0x08BF3C jsr $49e7c.l */                   push_long(m, r, 0x08BF42u);
    if (Gl_049E7C(m, r) < 0) return -1;

L08BF42:
    /* 0x08BF42 movem.l (a7), d0-d1 */            d[0] = rd32(m, a[7]);
    d[1] = rd32(m, a[7] + 4u);
    /* 0x08BF46 addi.l #$2a00, d0 */              d[0] = d[0] + 0x2A00u;
    /* 0x08BF4C subi.l #$2a00, d1 */              d[1] = d[1] - 0x2A00u;
    /* 0x08BF52 lea.l $174(a4), a3 */             a[3] = a[4] + 0x174u;
    /* 0x08BF56 jsr $49e7c.l */                   push_long(m, r, 0x08BF5Cu);
    if (Gl_049E7C(m, r) < 0) return -1;

L08BF5C:
    /* 0x08BF5C movem.l (a7)+, d0-d1 */           d[0] = rd32(m, a[7]);
    d[1] = rd32(m, a[7] + 4u);
    a[7] += 8u;
    /* 0x08BF60 jsr $8daac(pc) */                 push_long(m, r, 0x08BF64u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08BF64 jsr $8d86e(pc) */                 push_long(m, r, 0x08BF68u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BF68 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08BF6C subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08BF70 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08BF74:
    /* 0x08BF74 jsr $903f8(pc) */                 push_long(m, r, 0x08BF78u);
    if (Gl_0903F8(m, r) < 0) return -1;
    /* 0x08BF78 bra.w $8bec0 */                   goto L08BEC0;

L08BF7C:
    /* 0x08BF7C jsr $9046c(pc) */                 push_long(m, r, 0x08BF80u);
    if (Gl_09046C(m, r) < 0) return -1;
    /* 0x08BF80 move.w #$4f, -(a7) */             push_word(m, r, 0x4Fu);
    /* 0x08BF84 jsr $b57d2.l */                   push_long(m, r, 0x08BF8Au);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x08BF8A addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x08BF8C bra.b $8bfc0 */                   goto L08BFC0;

L08BF8E:
    /* 0x08BF8E tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BF92 blt.b $8bfa4 */                   if (cc < 0) goto L08BFA4;
    /* 0x08BF94 move.l #$ffffffff, $168(a4) */    wr32(m, a[4] + 0x168u, 0xFFFFFFFFu);
    /* 0x08BF9C move.l #$ffffffff, $170(a4) */    wr32(m, a[4] + 0x170u, 0xFFFFFFFFu);

L08BFA4:
    /* 0x08BFA4 move.l #$ffffffff, $16c(a4) */    wr32(m, a[4] + 0x16Cu, 0xFFFFFFFFu);
    /* 0x08BFAC move.l #$ffffffff, $174(a4) */    wr32(m, a[4] + 0x174u, 0xFFFFFFFFu);
    /* 0x08BFB4 move.w #$4f, -(a7) */             push_word(m, r, 0x4Fu);
    /* 0x08BFB8 jsr $b57d2.l */                   push_long(m, r, 0x08BFBEu);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x08BFBE addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;

L08BFC0:
    /* 0x08BFC0 move.w $1f2(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x1F2u)));
    /* 0x08BFC4 move.b $1f4(a4), d0 */            d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x1F4u));
    /* 0x08BFC8 cmpi.w #$505, d0 */               cc = (int64_t)(int16_t)d[0] - (int16_t)0x505u;
    /* 0x08BFCC beq.w $8c098 */                   if (cc == 0) goto L08C098;
    /* 0x08BFD0 move.w #$5a, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x5Au);
    /* 0x08BFD6 move.l #$8bfde, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8BFDEu);

/* Frame or task entry at 0x08BFDE. */
L08BFDE:
    /* 0x08BFDE cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08BFE4 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08BFE8 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08BFEC beq.b $8c00c */                   if (cc == 0) goto L08C00C;
    /* 0x08BFEE jsr $8d6ba(pc) */                 push_long(m, r, 0x08BFF2u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08BFF2 jsr $8daac(pc) */                 push_long(m, r, 0x08BFF6u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08BFF6 jsr $8d86e(pc) */                 push_long(m, r, 0x08BFFAu);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08BFFA subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08BFFE cmpi.w #$3, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x3u;
    /* 0x08C004 beq.w $8e414 */                   if (cc == 0) return Gl_08E414(m, r);
    /* 0x08C008 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08C00C:
    /* 0x08C00C move.w #$0, $1f0(a4) */           wr16(m, a[4] + 0x1F0u, 0x0u);
    /* 0x08C012 bra.w $8c098 */                   goto L08C098;

L08C016:
    /* 0x08C016 addq.w #$1, $242(a4) */           wr16(m, a[4] + 0x242u, rd16(m, a[4] + 0x242u) + 0x1u);
    /* 0x08C01A move.w #$0, $1fe(a4) */           wr16(m, a[4] + 0x1FEu, 0x0u);
    /* 0x08C020 move.w #$34, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x34u);
    /* 0x08C026 move.l #$8c02e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C02Eu);

/* Frame or task entry at 0x08C02E. */
L08C02E:
    /* 0x08C02E cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08C034 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08C038 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08C03C beq.b $8c052 */                   if (cc == 0) goto L08C052;
    /* 0x08C03E jsr $8d6ba(pc) */                 push_long(m, r, 0x08C042u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C042 jsr $8d78a(pc) */                 push_long(m, r, 0x08C046u);
    if (Gl_08D78A(m, r) < 0) return -1;
    /* 0x08C046 jsr $8d86e(pc) */                 push_long(m, r, 0x08C04Au);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C04A subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08C04E bra.w $8e00e */                   return Gl_08E00E(m, r);

L08C052:
    /* 0x08C052 cmpi.w #$3, $242(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x242u) - (int16_t)0x3u;
    /* 0x08C058 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08C05C bra.w $8bb2c */                   goto L08BB2C;

L08C060:
    /* 0x08C060 move.w #$1e, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x1Eu);
    /* 0x08C066 move.l #$8c06e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C06Eu);

/* Frame or task entry at 0x08C06E. */
L08C06E:
    /* 0x08C06E cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08C074 beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08C078 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08C07C beq.w $8bdb4 */                   if (cc == 0) goto L08BDB4;
    /* 0x08C080 jsr $8d6ba(pc) */                 push_long(m, r, 0x08C084u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C084 jsr $8daac(pc) */                 push_long(m, r, 0x08C088u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08C088 jsr $8d6e2(pc) */                 push_long(m, r, 0x08C08Cu);
    if (Gl_08D6E2(m, r) < 0) return -1;
    /* 0x08C08C jsr $8d86e(pc) */                 push_long(m, r, 0x08C090u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C090 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08C094 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08C098:
    /* 0x08C098 move.w #$1e0, $2f0(a4) */         wr16(m, a[4] + 0x2F0u, 0x1E0u);
    /* 0x08C09E move.l #$8c0a6, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C0A6u);

/* Frame or task entry at 0x08C0A6. */
L08C0A6:
    /* 0x08C0A6 cmpi.w #$2, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x2u;
    /* 0x08C0AC beq.w $8b9d8 */                   if (cc == 0) goto L08B9D8;
    /* 0x08C0B0 move.w $1f2(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x1F2u)));
    /* 0x08C0B4 move.b $1f4(a4), d0 */            d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x1F4u));
    /* 0x08C0B8 cmpi.w #$505, d0 */               cc = (int64_t)(int16_t)d[0] - (int16_t)0x505u;
    /* 0x08C0BC beq.w $8bcaa */                   if (cc == 0) goto L08BCAA;
    /* 0x08C0C0 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08C0C4 beq.w $8bcaa */                   if (cc == 0) goto L08BCAA;
    /* 0x08C0C8 tst.l $168(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x168u);
    /* 0x08C0CC bpl.b $8c0e2 */                   if (cc >= 0) goto L08C0E2;
    /* 0x08C0CE tst.l $16c(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x16Cu);
    /* 0x08C0D2 bpl.b $8c0e2 */                   if (cc >= 0) goto L08C0E2;
    /* 0x08C0D4 tst.l $170(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x170u);
    /* 0x08C0D8 bpl.b $8c0e2 */                   if (cc >= 0) goto L08C0E2;
    /* 0x08C0DA tst.l $174(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x174u);
    /* 0x08C0DE bmi.w $8bcaa */                   if (cc < 0) goto L08BCAA;

L08C0E2:
    /* 0x08C0E2 jsr $8d6ba(pc) */                 push_long(m, r, 0x08C0E6u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C0E6 jsr $8daac(pc) */                 push_long(m, r, 0x08C0EAu);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08C0EA jsr $8d86e(pc) */                 push_long(m, r, 0x08C0EEu);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C0EE tst.l $168(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x168u);
    /* 0x08C0F2 bmi.b $8c106 */                   if (cc < 0) goto L08C106;
    /* 0x08C0F4 cmpi.w #$69, ([$168, a4]) */      cc = (int64_t)(int16_t)rd16(m, rd32(m, a[4] + 0x168u)) - (int16_t)0x69u;
    /* 0x08C0FC beq.b $8c106 */                   if (cc == 0) goto L08C106;
    /* 0x08C0FE move.l #$ffffffff, $168(a4) */    wr32(m, a[4] + 0x168u, 0xFFFFFFFFu);

L08C106:
    /* 0x08C106 tst.l $170(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x170u);
    /* 0x08C10A bmi.b $8c11e */                   if (cc < 0) goto L08C11E;
    /* 0x08C10C cmpi.w #$69, ([$170, a4]) */      cc = (int64_t)(int16_t)rd16(m, rd32(m, a[4] + 0x170u)) - (int16_t)0x69u;
    /* 0x08C114 beq.b $8c11e */                   if (cc == 0) goto L08C11E;
    /* 0x08C116 move.l #$ffffffff, $170(a4) */    wr32(m, a[4] + 0x170u, 0xFFFFFFFFu);

L08C11E:
    /* 0x08C11E tst.l $16c(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x16Cu);
    /* 0x08C122 bmi.b $8c136 */                   if (cc < 0) goto L08C136;
    /* 0x08C124 cmpi.w #$69, ([$16c, a4]) */      cc = (int64_t)(int16_t)rd16(m, rd32(m, a[4] + 0x16Cu)) - (int16_t)0x69u;
    /* 0x08C12C beq.b $8c136 */                   if (cc == 0) goto L08C136;
    /* 0x08C12E move.l #$ffffffff, $16c(a4) */    wr32(m, a[4] + 0x16Cu, 0xFFFFFFFFu);

L08C136:
    /* 0x08C136 tst.l $174(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x174u);
    /* 0x08C13A bmi.b $8c14e */                   if (cc < 0) goto L08C14E;
    /* 0x08C13C cmpi.w #$69, ([$174, a4]) */      cc = (int64_t)(int16_t)rd16(m, rd32(m, a[4] + 0x174u)) - (int16_t)0x69u;
    /* 0x08C144 beq.b $8c14e */                   if (cc == 0) goto L08C14E;
    /* 0x08C146 move.l #$ffffffff, $174(a4) */    wr32(m, a[4] + 0x174u, 0xFFFFFFFFu);

L08C14E:
    /* 0x08C14E subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08C152 bra.w $8e00e */                   return Gl_08E00E(m, r);

L08C156:
    /* 0x08C156 move.w #$5a, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x5Au);
    /* 0x08C15C move.l #$8c164, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C164u);

/* Frame or task entry at 0x08C164. */
L08C164:
    /* 0x08C164 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08C168 beq.w $8c1a6 */                   if (cc == 0) goto L08C1A6;
    /* 0x08C16C jsr $8d6ba(pc) */                 push_long(m, r, 0x08C170u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C170 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C174 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x08C176 sub.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[0]);
    /* 0x08C17A move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08C17E add.l d0, -$7f3c(a5) */           wr32(m, a[5] - 0x7F3Cu, rd32(m, a[5] - 0x7F3Cu) + d[0]);
    /* 0x08C182 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C186 add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x08C18A jsr $8da52(pc) */                 push_long(m, r, 0x08C18Eu);
    if (Gl_08DA52(m, r) < 0) return -1;
    /* 0x08C18E jsr $8d6e2(pc) */                 push_long(m, r, 0x08C192u);
    if (Gl_08D6E2(m, r) < 0) return -1;
    /* 0x08C192 jsr $8daac(pc) */                 push_long(m, r, 0x08C196u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08C196 jsr $8d78a(pc) */                 push_long(m, r, 0x08C19Au);
    if (Gl_08D78A(m, r) < 0) return -1;
    /* 0x08C19A jsr $8d86e(pc) */                 push_long(m, r, 0x08C19Eu);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C19E subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08C1A2 bra.w $8e366 */                   return Gl_08E366(m, r);

L08C1A6:
    /* 0x08C1A6 move.w #$3, $22e(a4) */           wr16(m, a[4] + 0x22Eu, 0x3u);
    /* 0x08C1AC clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x08C1B0 clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x08C1B4 clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);
    /* 0x08C1B8 clr.w $232(a4) */                 wr16(m, a[4] + 0x232u, 0u);
    /* 0x08C1BC move.l #$ffff0000, $180(a4) */    wr32(m, a[4] + 0x180u, 0xFFFF0000u);
    /* 0x08C1C4 move.w #$1, $23c(a4) */           wr16(m, a[4] + 0x23Cu, 0x1u);
    /* 0x08C1CA move.l #$8c1d2, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C1D2u);

/* Frame or task entry at 0x08C1D2. */
L08C1D2:
    /* 0x08C1D2 bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C1D8 cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C1DC bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C1E0 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C1E6 cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C1EA beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C1EE cmpi.w #$3f, $240(a4) */          cc = (int64_t)(int16_t)rd16(m, a[4] + 0x240u) - (int16_t)0x3Fu;
    /* 0x08C1F4 beq.b $8c22a */                   if (cc == 0) goto L08C22A;
    /* 0x08C1F6 jsr $8d6ba(pc) */                 push_long(m, r, 0x08C1FAu);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C1FA jsr $8d7c6(pc) */                 push_long(m, r, 0x08C1FEu);
    if (Gl_08D7C6(m, r) < 0) return -1;
    /* 0x08C1FE jsr $8daac(pc) */                 push_long(m, r, 0x08C202u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08C202 jsr $8d86e(pc) */                 push_long(m, r, 0x08C206u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C206 move.l #$fffffe00, d0 */          d[0] = 0xFFFFFE00u;
    /* 0x08C20C sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C210 asr.l #$7, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x7u);
    /* 0x08C212 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08C216 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C21A add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x08C21E move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08C222 add.l d0, -$7f3c(a5) */           wr32(m, a[5] - 0x7F3Cu, rd32(m, a[5] - 0x7F3Cu) + d[0]);
    /* 0x08C226 bra.w $8e414 */                   return Gl_08E414(m, r);

L08C22A:
    /* 0x08C22A move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08C22E move.l $198(a4), d1 */            d[1] = rd32(m, a[4] + 0x198u);
    /* 0x08C232 move.l d0, $118(a4) */            wr32(m, a[4] + 0x118u, d[0]);
    /* 0x08C236 move.l d1, $11c(a4) */            wr32(m, a[4] + 0x11Cu, d[1]);
    /* 0x08C23A move.w #$4000, $222(a4) */        wr16(m, a[4] + 0x222u, 0x4000u);
    /* 0x08C240 move.w #$4000, $224(a4) */        wr16(m, a[4] + 0x224u, 0x4000u);
    /* 0x08C246 move.w #$100, $226(a4) */         wr16(m, a[4] + 0x226u, 0x100u);
    /* 0x08C24C move.w #$4, $228(a4) */           wr16(m, a[4] + 0x228u, 0x4u);
    /* 0x08C252 move.l #$8c25a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C25Au);

/* Frame or task entry at 0x08C25A. */
L08C25A:
    /* 0x08C25A bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C260 cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C264 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C268 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C26E cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C272 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C276 bra.w $8c4ea */                   goto L08C4EA;

/* Isolated update after the unconditional branch at 08C276. */
L08C27A:
    /* 0x08C27A jsr $8d6ba(pc) */                 push_long(m, r, 0x08C27Eu);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C27E jsr $8daac(pc) */                 push_long(m, r, 0x08C282u);
    if (Gl_08DAAC(m, r) < 0) return -1;
    /* 0x08C282 jsr $8d86e(pc) */                 push_long(m, r, 0x08C286u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C286 jsr $90234(pc) */                 push_long(m, r, 0x08C28Au);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08C28A bra.w $8e414 */                   return Gl_08E414(m, r);

/* Reset the turn and classify the low nibble of the phase word. */
L08C28E:
    /* 0x08C28E clr.w $2f2(a4) */                 wr16(m, a[4] + 0x2F2u, 0u);
    /* 0x08C292 clr.w $2f4(a4) */                 wr16(m, a[4] + 0x2F4u, 0u);
    /* 0x08C296 addi.w #$8000, $222(a4) */        wr16(m, a[4] + 0x222u, rd16(m, a[4] + 0x222u) + 0x8000u);
    /* 0x08C29C addi.w #$8000, $224(a4) */        wr16(m, a[4] + 0x224u, rd16(m, a[4] + 0x224u) + 0x8000u);
    /* 0x08C2A2 move.w #$800, $226(a4) */         wr16(m, a[4] + 0x226u, 0x800u);
    /* 0x08C2A8 move.w #$6, $228(a4) */           wr16(m, a[4] + 0x228u, 0x6u);
    /* 0x08C2AE move.w $23e(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x23Eu)));
    /* 0x08C2B2 andi.w #$f, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0xFu));
    /* 0x08C2B6 cmpi.b #$8, d0 */                 cc = (int64_t)(int8_t)d[0] - (int8_t)0x8u;
    /* 0x08C2BA beq.w $8c4ea */                   if (cc == 0) goto L08C4EA;
    /* 0x08C2BE cmpi.b #$4, d0 */                 cc = (int64_t)(int8_t)d[0] - (int8_t)0x4u;
    /* 0x08C2C2 beq.w $8c4ea */                   if (cc == 0) goto L08C4EA;
    /* 0x08C2C6 cmpi.b #$2, d0 */                 cc = (int64_t)(int8_t)d[0] - (int8_t)0x2u;
    /* 0x08C2CA beq.w $8c4ea */                   if (cc == 0) goto L08C4EA;
    /* 0x08C2CE cmpi.b #$1, d0 */                 cc = (int64_t)(int8_t)d[0] - (int8_t)0x1u;
    /* 0x08C2D2 beq.w $8c4ea */                   if (cc == 0) goto L08C4EA;
    /* 0x08C2D6 not.w d0 */                       d[0] = set_word(d[0], (uint16_t)(~d[0]));
    /* 0x08C2D8 andi.w #$f, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0xFu));
    /* 0x08C2DC move.w d0, $2f0(a4) */            wr16(m, a[4] + 0x2F0u, d[0]);
    /* 0x08C2E0 jsr $90766(pc) */                 push_long(m, r, 0x08C2E4u);
    if (Gl_090766(m, r) < 0) return -1;
    /* 0x08C2E4 move.l #$8c2ec, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C2ECu);

/* Frame or task entry at 0x08C2EC. */
L08C2EC:
    /* 0x08C2EC bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C2F2 cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C2F6 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C2FA bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C300 cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C304 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C308 bfextu $23e(a4){12:4}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0xFu;
    /* 0x08C30E cmpi.w #$1, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x1u;
    /* 0x08C312 beq.w $8c3f6 */                   if (cc == 0) goto L08C3F6;
    /* 0x08C316 cmpi.w #$2, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x2u;
    /* 0x08C31A beq.w $8c3f6 */                   if (cc == 0) goto L08C3F6;
    /* 0x08C31E cmpi.w #$f, $2f0(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F0u) - (int16_t)0xFu;
    /* 0x08C324 beq.w $8c3f6 */                   if (cc == 0) goto L08C3F6;
    /* 0x08C328 tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08C32C bne.b $8c370 */                   if (cc != 0) goto L08C370;
    /* 0x08C32E move.w $2f4(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x2F4u)));
    /* 0x08C332 move.w $ba(a16, d0.w * 2), $2f2(a4) */ wr16(m, a[4] + 0x2F2u, rd16(m, 0x8C3EEu + (uint32_t)(int16_t)d[0] * 2u));
    /* 0x08C33A addq.w #$1, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) + 0x1u);
    /* 0x08C33E move.l -$7f0a(a5), d0 */          d[0] = rd32(m, a[5] - 0x7F0Au);
    /* 0x08C342 moveq #$0, d2 */                  d[2] = 0x0u;

L08C344:
    /* 0x08C344 ror.l #$3, d0 */                  d[0] = rotate_right(d[0], 0x3u, 32u);
    /* 0x08C346 move.l d0, d1 */                  d[1] = d[0];
    /* 0x08C348 andi.l #$3, d1 */                 d[1] = d[1] & 0x3u;
    /* 0x08C34E btst.l d1, $2f1(a4) */            cc = rd8(m, a[4] + 0x2F1u) & (1u << (d[1] & 7u));
    /* 0x08C352 beq.b $8c368 */                   if (cc == 0) goto L08C368;
    /* 0x08C354 addq.w #$1, d2 */                 d[2] = set_word(d[2], (uint16_t)(d[2] + 0x1u));
    /* 0x08C356 cmpi.w #$3, d2 */                 cc = (int64_t)(int16_t)d[2] - (int16_t)0x3u;
    /* 0x08C35A blt.b $8c344 */                   if (cc < 0) goto L08C344;

L08C35C:
    /* 0x08C35C addq.w #$1, d1 */                 d[1] = set_word(d[1], (uint16_t)(d[1] + 0x1u));
    /* 0x08C35E andi.w #$3, d1 */                 d[1] = set_word(d[1], (uint16_t)(d[1] & 0x3u));
    /* 0x08C362 btst.l d1, $2f1(a4) */            cc = rd8(m, a[4] + 0x2F1u) & (1u << (d[1] & 7u));
    /* 0x08C366 bne.b $8c35c */                   if (cc != 0) goto L08C35C;

L08C368:
    /* 0x08C368 bset.b d1, $2f1(a4) */            wr8(m, a[4] + 0x2F1u, rd8(m, a[4] + 0x2F1u) | (1u << (d[1] & 7u)));
    /* 0x08C36C jsr $90964(pc) */                 push_long(m, r, 0x08C370u);
    if (Gl_090964(m, r) < 0) return -1;

L08C370:
    /* 0x08C370 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08C374 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08C378 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08C37C moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x08C37E move.l #$5000, d3 */              d[3] = 0x5000u;
    /* 0x08C384 jsr $a6c2.l */                    push_long(m, r, 0x08C38Au);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08C38A cmpi.w #$a, d1 */                 cc = (int64_t)(int16_t)d[1] - (int16_t)0xAu;
    /* 0x08C38E ble.b $8c3ba */                   if (cc <= 0) goto L08C3BA;
    /* 0x08C390 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C392 jsr $9e5e.l */                    push_long(m, r, 0x08C398u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C398 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C39A sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C39E asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C3A0 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C3A4 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C3A6 jsr $9e4e.l */                    push_long(m, r, 0x08C3ACu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C3AC asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C3AE sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C3B2 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C3B4 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08C3B8 bra.b $8c3ce */                   goto L08C3CE;

L08C3BA:
    /* 0x08C3BA move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C3BE asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C3C0 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x08C3C4 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C3C8 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C3CA sub.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[0]);

L08C3CE:
    /* 0x08C3CE move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C3D2 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C3D6 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08C3DA add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08C3DE jsr $8d6ba(pc) */                 push_long(m, r, 0x08C3E2u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C3E2 jsr $8d86e(pc) */                 push_long(m, r, 0x08C3E6u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C3E6 jsr $90234(pc) */                 push_long(m, r, 0x08C3EAu);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08C3EA bra.w $8e414 */                   return Gl_08E414(m, r);

L08C3F6:
    /* 0x08C3F6 move.w #$c000, $2f0(a4) */        wr16(m, a[4] + 0x2F0u, 0xC000u);
    /* 0x08C3FC move.w #$3c0, $2f2(a4) */         wr16(m, a[4] + 0x2F2u, 0x3C0u);
    /* 0x08C402 move.w #$f0, $2f4(a4) */          wr16(m, a[4] + 0x2F4u, 0xF0u);
    /* 0x08C408 move.w #$3, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, 0x3u);
    /* 0x08C40E move.l #$8c416, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C416u);

/* Frame or task entry at 0x08C416. */
L08C416:
    /* 0x08C416 bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C41C cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C420 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C424 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C42A cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C42E beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C432 tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08C436 beq.w $8c4ea */                   if (cc == 0) goto L08C4EA;
    /* 0x08C43A move.b $2f0(a4), d0 */            d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x2F0u));
    /* 0x08C43E move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C440 jsr $9e5e.l */                    push_long(m, r, 0x08C446u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C446 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08C448 sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C44C asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x08C44E add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C452 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C454 add.b d0, d0 */                   d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + d[0]);
    /* 0x08C456 jsr $9e4e.l */                    push_long(m, r, 0x08C45Cu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C45C asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08C45E sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C462 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x08C464 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08C468 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C46C move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C470 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08C474 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08C478 addi.w #$60, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) + 0x60u);
    /* 0x08C47E jsr $8d6ba(pc) */                 push_long(m, r, 0x08C482u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C482 jsr $8d86e(pc) */                 push_long(m, r, 0x08C486u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C486 jsr $90234(pc) */                 push_long(m, r, 0x08C48Au);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08C48A tst.w $2f6(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F6u);
    /* 0x08C48E beq.b $8c4a8 */                   if (cc == 0) goto L08C4A8;
    /* 0x08C490 tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08C494 bne.b $8c4a4 */                   if (cc != 0) goto L08C4A4;
    /* 0x08C496 move.w #$f0, $2f4(a4) */          wr16(m, a[4] + 0x2F4u, 0xF0u);
    /* 0x08C49C subq.w #$1, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, rd16(m, a[4] + 0x2F6u) - 0x1u);
    /* 0x08C4A0 jsr $9071c(pc) */                 push_long(m, r, 0x08C4A4u);
    if (Gl_09071C(m, r) < 0) return -1;

L08C4A4:
    /* 0x08C4A4 subq.w #$1, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) - 0x1u);

L08C4A8:
    /* 0x08C4A8 cmpi.w #$2d0, $2f2(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F2u) - (int16_t)0x2D0u;
    /* 0x08C4AE bne.b $8c4c6 */                   if (cc != 0) goto L08C4C6;
    /* 0x08C4B0 move.w #$0, $222(a4) */           wr16(m, a[4] + 0x222u, 0x0u);
    /* 0x08C4B6 move.l $118(a4), d0 */            d[0] = rd32(m, a[4] + 0x118u);
    /* 0x08C4BA asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08C4BC move.w d0, $226(a4) */            wr16(m, a[4] + 0x226u, d[0]);
    /* 0x08C4C0 move.w #$6, $228(a4) */           wr16(m, a[4] + 0x228u, 0x6u);

L08C4C6:
    /* 0x08C4C6 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08C4CA tst.w $14c(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x14Cu);
    /* 0x08C4CE bmi.w $8e414 */                   if (cc < 0) return Gl_08E414(m, r);
    /* 0x08C4D2 cmpi.w #$6d, ([$14c, a4]) */      cc = (int64_t)(int16_t)rd16(m, rd32(m, a[4] + 0x14Cu)) - (int16_t)0x6Du;
    /* 0x08C4DA beq.w $8e414 */                   if (cc == 0) return Gl_08E414(m, r);
    /* 0x08C4DE move.l #$ffffffff, $14c(a4) */    wr32(m, a[4] + 0x14Cu, 0xFFFFFFFFu);
    /* 0x08C4E6 bra.w $8e414 */                   return Gl_08E414(m, r);

L08C4EA:
    /* 0x08C4EA addq.w #$1, $242(a4) */           wr16(m, a[4] + 0x242u, rd16(m, a[4] + 0x242u) + 0x1u);
    /* 0x08C4EE cmpi.w #$4, $242(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x242u) - (int16_t)0x4u;
    /* 0x08C4F4 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C4F8 clr.w $38(a4) */                  wr16(m, a[4] + 0x38u, 0u);
    /* 0x08C4FC jsr $9071c(pc) */                 push_long(m, r, 0x08C500u);
    if (Gl_09071C(m, r) < 0) return -1;
    /* 0x08C500 clr.w $2f6(a4) */                 wr16(m, a[4] + 0x2F6u, 0u);
    /* 0x08C504 move.w #$50, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0x50u);
    /* 0x08C50A move.w #$3c, $2f4(a4) */          wr16(m, a[4] + 0x2F4u, 0x3Cu);
    /* 0x08C510 move.l #$8c518, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C518u);

/* Frame or task entry at 0x08C518. */
L08C518:
    /* 0x08C518 bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C51E cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C522 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C526 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C52C cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C530 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C534 tst.w $2f6(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F6u);
    /* 0x08C538 bne.w $8c640 */                   if (cc != 0) goto L08C640;
    /* 0x08C53C tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08C540 bne.b $8c548 */                   if (cc != 0) goto L08C548;
    /* 0x08C542 move.w #$ffff, $2f4(a4) */        wr16(m, a[4] + 0x2F4u, 0xFFFFu);

L08C548:
    /* 0x08C548 tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08C54C beq.b $8c58a */                   if (cc == 0) goto L08C58A;
    /* 0x08C54E move.b $2f0(a4), d0 */            d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x2F0u));
    /* 0x08C552 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C554 jsr $9e5e.l */                    push_long(m, r, 0x08C55Au);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C55A asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08C55C sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C560 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x08C562 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C566 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C568 add.b d0, d0 */                   d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + d[0]);
    /* 0x08C56A jsr $9e4e.l */                    push_long(m, r, 0x08C570u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C570 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08C572 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C576 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x08C578 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08C57C subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08C580 addi.w #$60, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) + 0x60u);
    /* 0x08C586 bra.w $8c614 */                   goto L08C614;

/* Retest +0x2F2. Entry via 08C54C already implies zero. */
L08C58A:
    /* 0x08C58A tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08C58E bne.b $8c5ba */                   if (cc != 0) goto L08C5BA;
    /* 0x08C590 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08C594 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08C598 move.l #$6000, d2 */              d[2] = 0x6000u;
    /* 0x08C59E move.l #$6000, d3 */              d[3] = 0x6000u;
    /* 0x08C5A4 jsr $a6c2.l */                    push_long(m, r, 0x08C5AAu);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08C5AA cmpi.w #$a, d1 */                 cc = (int64_t)(int16_t)d[1] - (int16_t)0xAu;
    /* 0x08C5AE ble.b $8c5fa */                   if (cc <= 0) goto L08C5FA;
    /* 0x08C5B0 move.b d0, $2f0(a4) */            wr8(m, a[4] + 0x2F0u, d[0]);
    /* 0x08C5B4 move.w #$3, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, 0x3u);

L08C5BA:
    /* 0x08C5BA move.b $2f0(a4), d2 */            d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x2F0u));
    /* 0x08C5BE move.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(0x100u));
    /* 0x08C5C2 jsr $3a9ae.l */                   push_long(m, r, 0x08C5C8u);
    if (Gl_03A9AE(m, r) < 0) return -1;
    /* 0x08C5C8 move.b $38(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x08C5CC move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C5CE jsr $9e5e.l */                    push_long(m, r, 0x08C5D4u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C5D4 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C5D6 sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C5DA asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C5DC add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C5E0 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C5E2 jsr $9e4e.l */                    push_long(m, r, 0x08C5E8u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C5E8 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C5EA sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C5EE asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C5F0 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08C5F4 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08C5F8 bra.b $8c614 */                   goto L08C614;

L08C5FA:
    /* 0x08C5FA move.w #$1, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, 0x1u);
    /* 0x08C600 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C604 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C608 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x08C60A asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x08C60C sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x08C610 sub.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[1]);

L08C614:
    /* 0x08C614 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C618 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C61C add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08C620 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08C624 jsr $8d6ba(pc) */                 push_long(m, r, 0x08C628u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C628 jsr $8d86e(pc) */                 push_long(m, r, 0x08C62Cu);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C62C jsr $90234(pc) */                 push_long(m, r, 0x08C630u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08C630 tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08C634 ble.w $8e414 */                   if (cc <= 0) return Gl_08E414(m, r);
    /* 0x08C638 subq.w #$1, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) - 0x1u);
    /* 0x08C63C bra.w $8e414 */                   return Gl_08E414(m, r);

L08C640:
    /* 0x08C640 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x08C644 clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x08C648 move.w #$c000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xC000u);
    /* 0x08C64E clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08C652 move.l #$8c65a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C65Au);

/* Frame or task entry at 0x08C65A. */
L08C65A:
    /* 0x08C65A bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C660 cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C664 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C668 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C66E cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C672 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C676 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08C67A move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08C67E move.l #$6000, d2 */              d[2] = 0x6000u;
    /* 0x08C684 move.l #$5000, d3 */              d[3] = 0x5000u;
    /* 0x08C68A jsr $b7b6.l */                    push_long(m, r, 0x08C690u);
    if (Gl_00B7B6(m, r) < 0) return -1;
    /* 0x08C690 cmpi.w #$a, d1 */                 cc = (int64_t)(int16_t)d[1] - (int16_t)0xAu;
    /* 0x08C694 ble.b $8c6ee */                   if (cc <= 0) goto L08C6EE;
    /* 0x08C696 move.b $38(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x08C69A move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C69C jsr $9e5e.l */                    push_long(m, r, 0x08C6A2u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C6A2 asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C6A4 move.l d0, d2 */                  d[2] = d[0];
    /* 0x08C6A6 asr.l #$2, d2 */                  d[2] = (uint32_t)((int32_t)d[2] >> 0x2u);
    /* 0x08C6A8 sub.l d2, d0 */                   d[0] = d[0] - d[2];
    /* 0x08C6AA sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C6AE asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C6B0 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C6B4 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C6B6 jsr $9e4e.l */                    push_long(m, r, 0x08C6BCu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C6BC asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C6BE move.l d0, d2 */                  d[2] = d[0];
    /* 0x08C6C0 asr.l #$2, d2 */                  d[2] = (uint32_t)((int32_t)d[2] >> 0x2u);
    /* 0x08C6C2 sub.l d2, d0 */                   d[0] = d[0] - d[2];
    /* 0x08C6C4 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C6C8 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C6CA add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08C6CE move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C6D2 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C6D6 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08C6DA add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08C6DE jsr $8d6ba(pc) */                 push_long(m, r, 0x08C6E2u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C6E2 jsr $8d86e(pc) */                 push_long(m, r, 0x08C6E6u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C6E6 jsr $90234(pc) */                 push_long(m, r, 0x08C6EAu);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08C6EA bra.w $8e414 */                   return Gl_08E414(m, r);

L08C6EE:
    /* 0x08C6EE clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08C6F2 clr.w $2f2(a4) */                 wr16(m, a[4] + 0x2F2u, 0u);
    /* 0x08C6F6 clr.w $2f4(a4) */                 wr16(m, a[4] + 0x2F4u, 0u);
    /* 0x08C6FA move.w #$3, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, 0x3u);
    /* 0x08C700 move.l #$8c708, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C708u);

/* Frame or task entry at 0x08C708. */
L08C708:
    /* 0x08C708 bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C70E cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C712 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C716 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C71C cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C720 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C724 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08C728 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08C72C cmpi.l #$ffff4000, d0 */          cc = (int64_t)(int32_t)d[0] - (int32_t)0xFFFF4000u;
    /* 0x08C732 bgt.b $8c73e */                   if (cc > 0) goto L08C73E;
    /* 0x08C734 cmpi.l #$12000, d1 */             cc = (int64_t)(int32_t)d[1] - (int32_t)0x12000u;
    /* 0x08C73A bgt.w $8c810 */                   if (cc > 0) goto L08C810;

L08C73E:
    /* 0x08C73E tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08C742 bne.b $8c79a */                   if (cc != 0) goto L08C79A;
    /* 0x08C744 move.l #$ffff6000, d2 */          d[2] = 0xFFFF6000u;
    /* 0x08C74A move.l #$c000, d3 */              d[3] = 0xC000u;
    /* 0x08C750 jsr $a6c2.l */                    push_long(m, r, 0x08C756u);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08C756 cmpi.w #$1e, d1 */                cc = (int64_t)(int16_t)d[1] - (int16_t)0x1Eu;
    /* 0x08C75A bgt.b $8c762 */                   if (cc > 0) goto L08C762;
    /* 0x08C75C move.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, 0x1u);

L08C762:
    /* 0x08C762 move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C764 move.w #$400, d1 */               d[1] = set_word(d[1], (uint16_t)(0x400u));
    /* 0x08C768 jsr $3a9ae.l */                   push_long(m, r, 0x08C76Eu);
    if (Gl_03A9AE(m, r) < 0) return -1;
    /* 0x08C76E move.b $38(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x08C772 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C774 jsr $9e5e.l */                    push_long(m, r, 0x08C77Au);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C77A asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C77C sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C780 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C782 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C786 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C788 jsr $9e4e.l */                    push_long(m, r, 0x08C78Eu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C78E asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C790 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C794 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C796 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);

L08C79A:
    /* 0x08C79A move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C79E move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C7A2 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08C7A6 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08C7AA tst.w $2f6(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F6u);
    /* 0x08C7AE beq.b $8c800 */                   if (cc == 0) goto L08C800;
    /* 0x08C7B0 cmpi.l #$2400, $8(a4) */          cc = (int64_t)(int32_t)rd32(m, a[4] + 0x8u) - (int32_t)0x2400u;
    /* 0x08C7B8 bgt.b $8c800 */                   if (cc > 0) goto L08C800;
    /* 0x08C7BA tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08C7BE bne.b $8c7fc */                   if (cc != 0) goto L08C7FC;
    /* 0x08C7C0 moveq #$1, d0 */                  d[0] = 0x1u;
    /* 0x08C7C2 jsr $9035e(pc) */                 push_long(m, r, 0x08C7C6u);
    if (Gl_09035E(m, r) < 0) return -1;
    /* 0x08C7C6 addq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) + 0x1u);
    /* 0x08C7CA subq.w #$1, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, rd16(m, a[4] + 0x2F6u) - 0x1u);
    /* 0x08C7CE move.w #$9, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, 0x9u);
    /* 0x08C7D4 move.l -$7f0a(a5), d0 */          d[0] = rd32(m, a[5] - 0x7F0Au);
    /* 0x08C7D8 andi.w #$3, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3u));
    /* 0x08C7DC subq.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] - 0x1u));
    /* 0x08C7DE add.w d0, $2f4(a4) */             wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) + d[0]);
    /* 0x08C7E2 cmpi.w #$1, $2f0(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F0u) - (int16_t)0x1u;
    /* 0x08C7E8 bne.b $8c7fc */                   if (cc != 0) goto L08C7FC;
    /* 0x08C7EA move.w #$5000, $222(a4) */        wr16(m, a[4] + 0x222u, 0x5000u);
    /* 0x08C7F0 move.w #$c00, $226(a4) */         wr16(m, a[4] + 0x226u, 0xC00u);
    /* 0x08C7F6 move.w #$6, $228(a4) */           wr16(m, a[4] + 0x228u, 0x6u);

L08C7FC:
    /* 0x08C7FC subq.w #$1, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) - 0x1u);

L08C800:
    /* 0x08C800 jsr $8d6ba(pc) */                 push_long(m, r, 0x08C804u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C804 jsr $8d86e(pc) */                 push_long(m, r, 0x08C808u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C808 jsr $90234(pc) */                 push_long(m, r, 0x08C80Cu);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08C80C bra.w $8e414 */                   return Gl_08E414(m, r);

L08C810:
    /* 0x08C810 move.l #$ffff8000, $8(a4) */      wr32(m, a[4] + 0x8u, 0xFFFF8000u);
    /* 0x08C818 move.l #$14000, $c(a4) */         wr32(m, a[4] + 0xCu, 0x14000u);
    /* 0x08C820 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08C824 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08C828 move.l #$ffffa000, d2 */          d[2] = 0xFFFFA000u;
    /* 0x08C82E move.l #$4000, d3 */              d[3] = 0x4000u;
    /* 0x08C834 jsr $afa4.l */                    push_long(m, r, 0x08C83Au);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x08C83A move.b d0, $38(a4) */             wr8(m, a[4] + 0x38u, d[0]);
    /* 0x08C83E clr.b $39(a4) */                  wr8(m, a[4] + 0x39u, 0u);
    /* 0x08C842 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C844 jsr $9e5e.l */                    push_long(m, r, 0x08C84Au);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C84A asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C84C move.l d0, d2 */                  d[2] = d[0];
    /* 0x08C84E asr.l #$1, d2 */                  d[2] = (uint32_t)((int32_t)d[2] >> 0x1u);
    /* 0x08C850 add.l d2, d0 */                   d[0] = d[0] + d[2];
    /* 0x08C852 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x08C856 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C858 jsr $9e4e.l */                    push_long(m, r, 0x08C85Eu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C85E asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C860 move.l d0, d2 */                  d[2] = d[0];
    /* 0x08C862 asr.l #$1, d2 */                  d[2] = (uint32_t)((int32_t)d[2] >> 0x1u);
    /* 0x08C864 add.l d2, d0 */                   d[0] = d[0] + d[2];
    /* 0x08C866 move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x08C86A move.w #$3c, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x3Cu);
    /* 0x08C870 move.l #$8c878, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C878u);

/* Frame or task entry at 0x08C878. */
L08C878:
    /* 0x08C878 bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C87E cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C882 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C886 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C88C cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C890 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C894 cmpi.l #$7000, $c(a4) */          cc = (int64_t)(int32_t)rd32(m, a[4] + 0xCu) - (int32_t)0x7000u;
    /* 0x08C89C ble.w $8c92e */                   if (cc <= 0) goto L08C92E;
    /* 0x08C8A0 cmpi.l #$9000, $c(a4) */          cc = (int64_t)(int32_t)rd32(m, a[4] + 0xCu) - (int32_t)0x9000u;
    /* 0x08C8A8 bgt.b $8c90e */                   if (cc > 0) goto L08C90E;

/* Compare distance to (-0x6000, 0x4000) after the Y gate. */
L08C8AA:
    /* 0x08C8AA move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08C8AE move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08C8B2 move.l #$ffffa000, d2 */          d[2] = 0xFFFFA000u;
    /* 0x08C8B8 move.l #$4000, d3 */              d[3] = 0x4000u;
    /* 0x08C8BE jsr $a6c2.l */                    push_long(m, r, 0x08C8C4u);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08C8C4 cmpi.w #$a, d1 */                 cc = (int64_t)(int16_t)d[1] - (int16_t)0xAu;
    /* 0x08C8C8 ble.b $8c92e */                   if (cc <= 0) goto L08C92E;
    /* 0x08C8CA move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C8CC move.w #$200, d1 */               d[1] = set_word(d[1], (uint16_t)(0x200u));
    /* 0x08C8D0 jsr $3a9ae.l */                   push_long(m, r, 0x08C8D6u);
    if (Gl_03A9AE(m, r) < 0) return -1;
    /* 0x08C8D6 move.b $38(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x08C8DA move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C8DC jsr $9e5e.l */                    push_long(m, r, 0x08C8E2u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C8E2 asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C8E4 move.l d0, d2 */                  d[2] = d[0];
    /* 0x08C8E6 asr.l #$2, d2 */                  d[2] = (uint32_t)((int32_t)d[2] >> 0x2u);
    /* 0x08C8E8 sub.l d2, d0 */                   d[0] = d[0] - d[2];
    /* 0x08C8EA sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C8EE asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C8F0 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C8F4 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C8F6 jsr $9e4e.l */                    push_long(m, r, 0x08C8FCu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C8FC asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C8FE move.l d0, d2 */                  d[2] = d[0];
    /* 0x08C900 asr.l #$2, d2 */                  d[2] = (uint32_t)((int32_t)d[2] >> 0x2u);
    /* 0x08C902 sub.l d2, d0 */                   d[0] = d[0] - d[2];
    /* 0x08C904 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C908 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08C90A add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);

L08C90E:
    /* 0x08C90E move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C912 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C916 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08C91A add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08C91E jsr $8d6ba(pc) */                 push_long(m, r, 0x08C922u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08C922 jsr $8d86e(pc) */                 push_long(m, r, 0x08C926u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08C926 jsr $90234(pc) */                 push_long(m, r, 0x08C92Au);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08C92A bra.w $8e414 */                   return Gl_08E414(m, r);

L08C92E:
    /* 0x08C92E clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08C932 clr.w $2f2(a4) */                 wr16(m, a[4] + 0x2F2u, 0u);
    /* 0x08C936 clr.w $2f4(a4) */                 wr16(m, a[4] + 0x2F4u, 0u);
    /* 0x08C93A move.w #$3, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, 0x3u);
    /* 0x08C940 move.l #$8c948, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8C948u);

/* Frame or task entry at 0x08C948. */
L08C948:
    /* 0x08C948 bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08C94E cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08C952 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08C956 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08C95C cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08C960 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08C964 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08C968 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08C96C cmpi.l #$c000, d0 */              cc = (int64_t)(int32_t)d[0] - (int32_t)0xC000u;
    /* 0x08C972 blt.b $8c97e */                   if (cc < 0) goto L08C97E;
    /* 0x08C974 cmpi.l #$12000, d1 */             cc = (int64_t)(int32_t)d[1] - (int32_t)0x12000u;
    /* 0x08C97A bgt.w $8ca50 */                   if (cc > 0) goto L08CA50;

L08C97E:
    /* 0x08C97E tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08C982 bne.b $8c9da */                   if (cc != 0) goto L08C9DA;
    /* 0x08C984 move.l #$a000, d2 */              d[2] = 0xA000u;
    /* 0x08C98A move.l #$c000, d3 */              d[3] = 0xC000u;
    /* 0x08C990 jsr $a6c2.l */                    push_long(m, r, 0x08C996u);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08C996 cmpi.w #$1e, d1 */                cc = (int64_t)(int16_t)d[1] - (int16_t)0x1Eu;
    /* 0x08C99A bgt.b $8c9a2 */                   if (cc > 0) goto L08C9A2;
    /* 0x08C99C move.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, 0x1u);

L08C9A2:
    /* 0x08C9A2 move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C9A4 move.w #$400, d1 */               d[1] = set_word(d[1], (uint16_t)(0x400u));
    /* 0x08C9A8 jsr $3a9ae.l */                   push_long(m, r, 0x08C9AEu);
    if (Gl_03A9AE(m, r) < 0) return -1;
    /* 0x08C9AE move.b $38(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x08C9B2 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08C9B4 jsr $9e5e.l */                    push_long(m, r, 0x08C9BAu);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08C9BA asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C9BC sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08C9C0 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C9C2 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08C9C6 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08C9C8 jsr $9e4e.l */                    push_long(m, r, 0x08C9CEu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08C9CE asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x08C9D0 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08C9D4 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08C9D6 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);

L08C9DA:
    /* 0x08C9DA move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08C9DE move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08C9E2 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08C9E6 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08C9EA tst.w $2f6(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F6u);
    /* 0x08C9EE beq.b $8ca40 */                   if (cc == 0) goto L08CA40;
    /* 0x08C9F0 cmpi.l #$ffffdc00, $8(a4) */      cc = (int64_t)(int32_t)rd32(m, a[4] + 0x8u) - (int32_t)0xFFFFDC00u;
    /* 0x08C9F8 blt.b $8ca40 */                   if (cc < 0) goto L08CA40;
    /* 0x08C9FA tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08C9FE bne.b $8ca3c */                   if (cc != 0) goto L08CA3C;
    /* 0x08CA00 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x08CA02 jsr $9035e(pc) */                 push_long(m, r, 0x08CA06u);
    if (Gl_09035E(m, r) < 0) return -1;
    /* 0x08CA06 addq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) + 0x1u);
    /* 0x08CA0A subq.w #$1, $2f6(a4) */           wr16(m, a[4] + 0x2F6u, rd16(m, a[4] + 0x2F6u) - 0x1u);
    /* 0x08CA0E move.w #$9, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, 0x9u);
    /* 0x08CA14 move.l -$7f0a(a5), d0 */          d[0] = rd32(m, a[5] - 0x7F0Au);
    /* 0x08CA18 andi.w #$3, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3u));
    /* 0x08CA1C subq.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] - 0x1u));
    /* 0x08CA1E add.w d0, $2f4(a4) */             wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) + d[0]);
    /* 0x08CA22 cmpi.w #$1, $2f0(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F0u) - (int16_t)0x1u;
    /* 0x08CA28 bne.b $8ca3c */                   if (cc != 0) goto L08CA3C;
    /* 0x08CA2A move.w #$3000, $222(a4) */        wr16(m, a[4] + 0x222u, 0x3000u);
    /* 0x08CA30 move.w #$c00, $226(a4) */         wr16(m, a[4] + 0x226u, 0xC00u);
    /* 0x08CA36 move.w #$6, $228(a4) */           wr16(m, a[4] + 0x228u, 0x6u);

L08CA3C:
    /* 0x08CA3C subq.w #$1, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) - 0x1u);

L08CA40:
    /* 0x08CA40 jsr $8d6ba(pc) */                 push_long(m, r, 0x08CA44u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08CA44 jsr $8d86e(pc) */                 push_long(m, r, 0x08CA48u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08CA48 jsr $90234(pc) */                 push_long(m, r, 0x08CA4Cu);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08CA4C bra.w $8e414 */                   return Gl_08E414(m, r);

L08CA50:
    /* 0x08CA50 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x08CA54 clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x08CA58 move.w #$c000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xC000u);
    /* 0x08CA5E clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08CA62 move.l #$8ca6a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8CA6Au);

/* Frame or task entry at 0x08CA6A. */
L08CA6A:
    /* 0x08CA6A bfextu $23e(a4){10:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 4) & 0x3u;
    /* 0x08CA70 cmpi.w #$3, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x3u;
    /* 0x08CA74 bne.w $8d276 */                   if (cc != 0) goto L08D276;
    /* 0x08CA78 bfextu $23e(a4){14:2}, d0 */      d[0] = (rd16(m, a[4] + 0x23Eu) >> 0) & 0x3u;
    /* 0x08CA7E cmpi.w #$0, d0 */                 cc = (int64_t)(int16_t)d[0] - (int16_t)0x0u;
    /* 0x08CA82 beq.w $8d276 */                   if (cc == 0) goto L08D276;
    /* 0x08CA86 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08CA8A move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08CA8E moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x08CA90 move.l #$4800, d3 */              d[3] = 0x4800u;
    /* 0x08CA96 jsr $a6c2.l */                    push_long(m, r, 0x08CA9Cu);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08CA9C cmpi.w #$1e, d1 */                cc = (int64_t)(int16_t)d[1] - (int16_t)0x1Eu;
    /* 0x08CAA0 ble.w $8c28e */                   if (cc <= 0) goto L08C28E;
    /* 0x08CAA4 move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08CAA6 move.w #$200, d1 */               d[1] = set_word(d[1], (uint16_t)(0x200u));
    /* 0x08CAAA jsr $3a9ae.l */                   push_long(m, r, 0x08CAB0u);
    if (Gl_03A9AE(m, r) < 0) return -1;
    /* 0x08CAB0 move.b $38(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x08CAB4 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08CAB6 jsr $9e5e.l */                    push_long(m, r, 0x08CABCu);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08CABC asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08CABE sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08CAC2 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CAC4 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08CAC8 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08CACA jsr $9e4e.l */                    push_long(m, r, 0x08CAD0u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08CAD0 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08CAD2 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08CAD6 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CAD8 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08CADC move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08CAE0 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08CAE4 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08CAE8 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08CAEC jsr $8d6ba(pc) */                 push_long(m, r, 0x08CAF0u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08CAF0 jsr $8d86e(pc) */                 push_long(m, r, 0x08CAF4u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08CAF4 jsr $90234(pc) */                 push_long(m, r, 0x08CAF8u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08CAF8 bra.w $8e414 */                   return Gl_08E414(m, r);

L08CAFC:
    /* 0x08CAFC jsr $90bc2(pc) */                 push_long(m, r, 0x08CB00u);
    if (Gl_090BC2(m, r) < 0) return -1;
    /* 0x08CB00 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x08CB06 movem.l d0-d2, $9c(a4) */         wr32(m, a[4] + 0x9Cu, d[0]);
    wr32(m, a[4] + 0x9Cu + 4u, d[1]);
    wr32(m, a[4] + 0x9Cu + 8u, d[2]);
    /* 0x08CB0C movem.l d0-d2, $a8(a4) */         wr32(m, a[4] + 0xA8u, d[0]);
    wr32(m, a[4] + 0xA8u + 4u, d[1]);
    wr32(m, a[4] + 0xA8u + 8u, d[2]);
    /* 0x08CB12 movem.l $18(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    d[2] = rd32(m, a[4] + 0x18u + 8u);
    /* 0x08CB18 movem.l d0-d2, $f0(a4) */         wr32(m, a[4] + 0xF0u, d[0]);
    wr32(m, a[4] + 0xF0u + 4u, d[1]);
    wr32(m, a[4] + 0xF0u + 8u, d[2]);
    /* 0x08CB1E movem.l d0-d2, $f8(a4) */         wr32(m, a[4] + 0xF8u, d[0]);
    wr32(m, a[4] + 0xF8u + 4u, d[1]);
    wr32(m, a[4] + 0xF8u + 8u, d[2]);
    /* 0x08CB24 subi.l #$200, $f0(a4) */          wr32(m, a[4] + 0xF0u, rd32(m, a[4] + 0xF0u) - 0x200u);
    /* 0x08CB2C addi.l #$200, $f8(a4) */          wr32(m, a[4] + 0xF8u, rd32(m, a[4] + 0xF8u) + 0x200u);
    /* 0x08CB34 move.w #$46, $216(a4) */          wr16(m, a[4] + 0x216u, 0x46u);
    /* 0x08CB3A move.w #$180, $226(a4) */         wr16(m, a[4] + 0x226u, 0x180u);
    /* 0x08CB40 move.w #$7, $228(a4) */           wr16(m, a[4] + 0x228u, 0x7u);
    /* 0x08CB46 move.l #$8cb4e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8CB4Eu);

/* Frame or task entry at 0x08CB4E. */
L08CB4E:
    /* 0x08CB4E tst.w $216(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x216u);
    /* 0x08CB52 beq.w $8cbd2 */                   if (cc == 0) goto L08CBD2;
    /* 0x08CB56 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CB5A neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CB5C asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CB5E sub.l $f0(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xF0u);
    /* 0x08CB62 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CB64 add.l d0, $f0(a4) */              wr32(m, a[4] + 0xF0u, rd32(m, a[4] + 0xF0u) + d[0]);
    /* 0x08CB68 move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CB6C neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CB6E asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CB70 sub.l $f4(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xF4u);
    /* 0x08CB74 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CB76 add.l d0, $f4(a4) */              wr32(m, a[4] + 0xF4u, rd32(m, a[4] + 0xF4u) + d[0]);
    /* 0x08CB7A move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CB7E neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CB80 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CB82 sub.l $f8(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xF8u);
    /* 0x08CB86 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CB88 add.l d0, $f8(a4) */              wr32(m, a[4] + 0xF8u, rd32(m, a[4] + 0xF8u) + d[0]);
    /* 0x08CB8C move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CB90 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CB92 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CB94 sub.l $fc(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xFCu);
    /* 0x08CB98 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CB9A add.l d0, $fc(a4) */              wr32(m, a[4] + 0xFCu, rd32(m, a[4] + 0xFCu) + d[0]);
    /* 0x08CB9E move.l $f0(a4), d0 */             d[0] = rd32(m, a[4] + 0xF0u);
    /* 0x08CBA2 move.l $f4(a4), d1 */             d[1] = rd32(m, a[4] + 0xF4u);
    /* 0x08CBA6 add.l d0, $9c(a4) */              wr32(m, a[4] + 0x9Cu, rd32(m, a[4] + 0x9Cu) + d[0]);
    /* 0x08CBAA add.l d1, $a0(a4) */              wr32(m, a[4] + 0xA0u, rd32(m, a[4] + 0xA0u) + d[1]);
    /* 0x08CBAE move.l $f8(a4), d0 */             d[0] = rd32(m, a[4] + 0xF8u);
    /* 0x08CBB2 move.l $fc(a4), d1 */             d[1] = rd32(m, a[4] + 0xFCu);
    /* 0x08CBB6 add.l d0, $a8(a4) */              wr32(m, a[4] + 0xA8u, rd32(m, a[4] + 0xA8u) + d[0]);
    /* 0x08CBBA add.l d1, $ac(a4) */              wr32(m, a[4] + 0xACu, rd32(m, a[4] + 0xACu) + d[1]);
    /* 0x08CBBE jsr $8d6ba(pc) */                 push_long(m, r, 0x08CBC2u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08CBC2 jsr $8d86e(pc) */                 push_long(m, r, 0x08CBC6u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08CBC6 jsr $90234(pc) */                 push_long(m, r, 0x08CBCAu);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08CBCA subq.w #$1, $216(a4) */           wr16(m, a[4] + 0x216u, rd16(m, a[4] + 0x216u) - 0x1u);
    /* 0x08CBCE bra.w $8e4d4 */                   return Gl_08E4D4(m, r);

L08CBD2:
    /* 0x08CBD2 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x08CBD8 movem.l d0-d2, $b4(a4) */         wr32(m, a[4] + 0xB4u, d[0]);
    wr32(m, a[4] + 0xB4u + 4u, d[1]);
    wr32(m, a[4] + 0xB4u + 8u, d[2]);
    /* 0x08CBDE movem.l d0-d2, $c0(a4) */         wr32(m, a[4] + 0xC0u, d[0]);
    wr32(m, a[4] + 0xC0u + 4u, d[1]);
    wr32(m, a[4] + 0xC0u + 8u, d[2]);
    /* 0x08CBE4 movem.l $18(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    d[2] = rd32(m, a[4] + 0x18u + 8u);
    /* 0x08CBEA movem.l d0-d2, $100(a4) */        wr32(m, a[4] + 0x100u, d[0]);
    wr32(m, a[4] + 0x100u + 4u, d[1]);
    wr32(m, a[4] + 0x100u + 8u, d[2]);
    /* 0x08CBF0 movem.l d0-d2, $108(a4) */        wr32(m, a[4] + 0x108u, d[0]);
    wr32(m, a[4] + 0x108u + 4u, d[1]);
    wr32(m, a[4] + 0x108u + 8u, d[2]);
    /* 0x08CBF6 subi.l #$1d8, $100(a4) */         wr32(m, a[4] + 0x100u, rd32(m, a[4] + 0x100u) - 0x1D8u);
    /* 0x08CBFE addi.l #$c2, $104(a4) */          wr32(m, a[4] + 0x104u, rd32(m, a[4] + 0x104u) + 0xC2u);
    /* 0x08CC06 addi.l #$1d8, $108(a4) */         wr32(m, a[4] + 0x108u, rd32(m, a[4] + 0x108u) + 0x1D8u);
    /* 0x08CC0E addi.l #$c2, $10c(a4) */          wr32(m, a[4] + 0x10Cu, rd32(m, a[4] + 0x10Cu) + 0xC2u);
    /* 0x08CC16 move.w #$46, $218(a4) */          wr16(m, a[4] + 0x218u, 0x46u);
    /* 0x08CC1C move.l #$8cc24, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8CC24u);

/* Frame or task entry at 0x08CC24. */
L08CC24:
    /* 0x08CC24 tst.w $218(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x218u);
    /* 0x08CC28 beq.w $8cd10 */                   if (cc == 0) goto L08CD10;
    /* 0x08CC2C move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CC30 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CC32 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CC34 sub.l $100(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x100u);
    /* 0x08CC38 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CC3A add.l d0, $100(a4) */             wr32(m, a[4] + 0x100u, rd32(m, a[4] + 0x100u) + d[0]);
    /* 0x08CC3E move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CC42 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CC44 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CC46 sub.l $104(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x104u);
    /* 0x08CC4A asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CC4C add.l d0, $104(a4) */             wr32(m, a[4] + 0x104u, rd32(m, a[4] + 0x104u) + d[0]);
    /* 0x08CC50 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CC54 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CC56 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CC58 sub.l $108(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x108u);
    /* 0x08CC5C asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CC5E add.l d0, $108(a4) */             wr32(m, a[4] + 0x108u, rd32(m, a[4] + 0x108u) + d[0]);
    /* 0x08CC62 move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CC66 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CC68 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CC6A sub.l $10c(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x10Cu);
    /* 0x08CC6E asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CC70 add.l d0, $10c(a4) */             wr32(m, a[4] + 0x10Cu, rd32(m, a[4] + 0x10Cu) + d[0]);
    /* 0x08CC74 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CC78 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CC7A asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CC7C sub.l $f0(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xF0u);
    /* 0x08CC80 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CC82 add.l d0, $f0(a4) */              wr32(m, a[4] + 0xF0u, rd32(m, a[4] + 0xF0u) + d[0]);
    /* 0x08CC86 move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CC8A neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CC8C asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CC8E sub.l $f4(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xF4u);
    /* 0x08CC92 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CC94 add.l d0, $f4(a4) */              wr32(m, a[4] + 0xF4u, rd32(m, a[4] + 0xF4u) + d[0]);
    /* 0x08CC98 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CC9C neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CC9E asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CCA0 sub.l $f8(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xF8u);
    /* 0x08CCA4 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CCA6 add.l d0, $f8(a4) */              wr32(m, a[4] + 0xF8u, rd32(m, a[4] + 0xF8u) + d[0]);
    /* 0x08CCAA move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CCAE neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CCB0 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CCB2 sub.l $fc(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xFCu);
    /* 0x08CCB6 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CCB8 add.l d0, $fc(a4) */              wr32(m, a[4] + 0xFCu, rd32(m, a[4] + 0xFCu) + d[0]);
    /* 0x08CCBC move.l $f0(a4), d0 */             d[0] = rd32(m, a[4] + 0xF0u);
    /* 0x08CCC0 move.l $f4(a4), d1 */             d[1] = rd32(m, a[4] + 0xF4u);
    /* 0x08CCC4 add.l d0, $9c(a4) */              wr32(m, a[4] + 0x9Cu, rd32(m, a[4] + 0x9Cu) + d[0]);
    /* 0x08CCC8 add.l d1, $a0(a4) */              wr32(m, a[4] + 0xA0u, rd32(m, a[4] + 0xA0u) + d[1]);
    /* 0x08CCCC move.l $f8(a4), d0 */             d[0] = rd32(m, a[4] + 0xF8u);
    /* 0x08CCD0 move.l $fc(a4), d1 */             d[1] = rd32(m, a[4] + 0xFCu);
    /* 0x08CCD4 add.l d0, $a8(a4) */              wr32(m, a[4] + 0xA8u, rd32(m, a[4] + 0xA8u) + d[0]);
    /* 0x08CCD8 add.l d1, $ac(a4) */              wr32(m, a[4] + 0xACu, rd32(m, a[4] + 0xACu) + d[1]);
    /* 0x08CCDC move.l $100(a4), d0 */            d[0] = rd32(m, a[4] + 0x100u);
    /* 0x08CCE0 move.l $104(a4), d1 */            d[1] = rd32(m, a[4] + 0x104u);
    /* 0x08CCE4 add.l d0, $b4(a4) */              wr32(m, a[4] + 0xB4u, rd32(m, a[4] + 0xB4u) + d[0]);
    /* 0x08CCE8 add.l d1, $b8(a4) */              wr32(m, a[4] + 0xB8u, rd32(m, a[4] + 0xB8u) + d[1]);
    /* 0x08CCEC move.l $108(a4), d0 */            d[0] = rd32(m, a[4] + 0x108u);
    /* 0x08CCF0 move.l $10c(a4), d1 */            d[1] = rd32(m, a[4] + 0x10Cu);
    /* 0x08CCF4 add.l d0, $c0(a4) */              wr32(m, a[4] + 0xC0u, rd32(m, a[4] + 0xC0u) + d[0]);
    /* 0x08CCF8 add.l d1, $c4(a4) */              wr32(m, a[4] + 0xC4u, rd32(m, a[4] + 0xC4u) + d[1]);
    /* 0x08CCFC jsr $8d6ba(pc) */                 push_long(m, r, 0x08CD00u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08CD00 jsr $8d86e(pc) */                 push_long(m, r, 0x08CD04u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08CD04 jsr $90234(pc) */                 push_long(m, r, 0x08CD08u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08CD08 subq.w #$1, $218(a4) */           wr16(m, a[4] + 0x218u, rd16(m, a[4] + 0x218u) - 0x1u);
    /* 0x08CD0C bra.w $8e556 */                   return Gl_08E556(m, r);

L08CD10:
    /* 0x08CD10 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x08CD16 movem.l d0-d2, $84(a4) */         wr32(m, a[4] + 0x84u, d[0]);
    wr32(m, a[4] + 0x84u + 4u, d[1]);
    wr32(m, a[4] + 0x84u + 8u, d[2]);
    /* 0x08CD1C movem.l d0-d2, $90(a4) */         wr32(m, a[4] + 0x90u, d[0]);
    wr32(m, a[4] + 0x90u + 4u, d[1]);
    wr32(m, a[4] + 0x90u + 8u, d[2]);
    /* 0x08CD22 movem.l d0-d2, $cc(a4) */         wr32(m, a[4] + 0xCCu, d[0]);
    wr32(m, a[4] + 0xCCu + 4u, d[1]);
    wr32(m, a[4] + 0xCCu + 8u, d[2]);
    /* 0x08CD28 movem.l $18(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    d[2] = rd32(m, a[4] + 0x18u + 8u);
    /* 0x08CD2E movem.l d0-d2, $d8(a4) */         wr32(m, a[4] + 0xD8u, d[0]);
    wr32(m, a[4] + 0xD8u + 4u, d[1]);
    wr32(m, a[4] + 0xD8u + 8u, d[2]);
    /* 0x08CD34 movem.l d0-d2, $e4(a4) */         wr32(m, a[4] + 0xE4u, d[0]);
    wr32(m, a[4] + 0xE4u + 4u, d[1]);
    wr32(m, a[4] + 0xE4u + 8u, d[2]);
    /* 0x08CD3A move.l d0, $110(a4) */            wr32(m, a[4] + 0x110u, d[0]);
    /* 0x08CD3E move.l d1, $114(a4) */            wr32(m, a[4] + 0x114u, d[1]);
    /* 0x08CD42 subi.l #$1d8, $d8(a4) */          wr32(m, a[4] + 0xD8u, rd32(m, a[4] + 0xD8u) - 0x1D8u);
    /* 0x08CD4A subi.l #$c2, $dc(a4) */           wr32(m, a[4] + 0xDCu, rd32(m, a[4] + 0xDCu) - 0xC2u);
    /* 0x08CD52 addi.l #$1d8, $e4(a4) */          wr32(m, a[4] + 0xE4u, rd32(m, a[4] + 0xE4u) + 0x1D8u);
    /* 0x08CD5A subi.l #$c2, $e8(a4) */           wr32(m, a[4] + 0xE8u, rd32(m, a[4] + 0xE8u) - 0xC2u);
    /* 0x08CD62 addi.l #$0, $110(a4) */           wr32(m, a[4] + 0x110u, rd32(m, a[4] + 0x110u) + 0x0u);
    /* 0x08CD6A addi.l #$200, $114(a4) */         wr32(m, a[4] + 0x114u, rd32(m, a[4] + 0x114u) + 0x200u);
    /* 0x08CD72 move.w #$46, $21a(a4) */          wr16(m, a[4] + 0x21Au, 0x46u);
    /* 0x08CD78 move.w #$46, $21c(a4) */          wr16(m, a[4] + 0x21Cu, 0x46u);
    /* 0x08CD7E move.w #$1c20, $244(a4) */        wr16(m, a[4] + 0x244u, 0x1C20u);
    /* 0x08CD84 move.l #$8cd8c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8CD8Cu);

/* Frame or task entry at 0x08CD8C. */
L08CD8C:
    /* 0x08CD8C tst.w $21c(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x21Cu);
    /* 0x08CD90 beq.w $8ceb0 */                   if (cc == 0) goto L08CEB0;
    /* 0x08CD94 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CD98 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CD9A asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CD9C sub.l $d8(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xD8u);
    /* 0x08CDA0 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CDA2 add.l d0, $d8(a4) */              wr32(m, a[4] + 0xD8u, rd32(m, a[4] + 0xD8u) + d[0]);
    /* 0x08CDA6 move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CDAA neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CDAC asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CDAE sub.l $dc(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xDCu);
    /* 0x08CDB2 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CDB4 add.l d0, $dc(a4) */              wr32(m, a[4] + 0xDCu, rd32(m, a[4] + 0xDCu) + d[0]);
    /* 0x08CDB8 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CDBC neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CDBE asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CDC0 sub.l $e4(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xE4u);
    /* 0x08CDC4 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CDC6 add.l d0, $e4(a4) */              wr32(m, a[4] + 0xE4u, rd32(m, a[4] + 0xE4u) + d[0]);
    /* 0x08CDCA move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CDCE neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CDD0 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CDD2 sub.l $e8(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xE8u);
    /* 0x08CDD6 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CDD8 add.l d0, $e8(a4) */              wr32(m, a[4] + 0xE8u, rd32(m, a[4] + 0xE8u) + d[0]);
    /* 0x08CDDC move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CDE0 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CDE2 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CDE4 sub.l $100(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x100u);
    /* 0x08CDE8 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CDEA add.l d0, $100(a4) */             wr32(m, a[4] + 0x100u, rd32(m, a[4] + 0x100u) + d[0]);
    /* 0x08CDEE move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CDF2 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CDF4 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CDF6 sub.l $104(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x104u);
    /* 0x08CDFA asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CDFC add.l d0, $104(a4) */             wr32(m, a[4] + 0x104u, rd32(m, a[4] + 0x104u) + d[0]);
    /* 0x08CE00 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CE04 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CE06 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CE08 sub.l $108(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x108u);
    /* 0x08CE0C asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CE0E add.l d0, $108(a4) */             wr32(m, a[4] + 0x108u, rd32(m, a[4] + 0x108u) + d[0]);
    /* 0x08CE12 move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CE16 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CE18 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CE1A sub.l $10c(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x10Cu);
    /* 0x08CE1E asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CE20 add.l d0, $10c(a4) */             wr32(m, a[4] + 0x10Cu, rd32(m, a[4] + 0x10Cu) + d[0]);
    /* 0x08CE24 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CE28 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CE2A asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CE2C sub.l $110(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x110u);
    /* 0x08CE30 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CE32 add.l d0, $110(a4) */             wr32(m, a[4] + 0x110u, rd32(m, a[4] + 0x110u) + d[0]);
    /* 0x08CE36 move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CE3A neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CE3C asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CE3E sub.l $114(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x114u);
    /* 0x08CE42 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CE44 add.l d0, $114(a4) */             wr32(m, a[4] + 0x114u, rd32(m, a[4] + 0x114u) + d[0]);
    /* 0x08CE48 move.l $100(a4), d0 */            d[0] = rd32(m, a[4] + 0x100u);
    /* 0x08CE4C move.l $104(a4), d1 */            d[1] = rd32(m, a[4] + 0x104u);
    /* 0x08CE50 add.l d0, $b4(a4) */              wr32(m, a[4] + 0xB4u, rd32(m, a[4] + 0xB4u) + d[0]);
    /* 0x08CE54 add.l d1, $b8(a4) */              wr32(m, a[4] + 0xB8u, rd32(m, a[4] + 0xB8u) + d[1]);
    /* 0x08CE58 move.l $108(a4), d0 */            d[0] = rd32(m, a[4] + 0x108u);
    /* 0x08CE5C move.l $10c(a4), d1 */            d[1] = rd32(m, a[4] + 0x10Cu);
    /* 0x08CE60 add.l d0, $c0(a4) */              wr32(m, a[4] + 0xC0u, rd32(m, a[4] + 0xC0u) + d[0]);
    /* 0x08CE64 add.l d1, $c4(a4) */              wr32(m, a[4] + 0xC4u, rd32(m, a[4] + 0xC4u) + d[1]);
    /* 0x08CE68 move.l $d8(a4), d0 */             d[0] = rd32(m, a[4] + 0xD8u);
    /* 0x08CE6C move.l $dc(a4), d1 */             d[1] = rd32(m, a[4] + 0xDCu);
    /* 0x08CE70 add.l d0, $84(a4) */              wr32(m, a[4] + 0x84u, rd32(m, a[4] + 0x84u) + d[0]);
    /* 0x08CE74 add.l d1, $88(a4) */              wr32(m, a[4] + 0x88u, rd32(m, a[4] + 0x88u) + d[1]);
    /* 0x08CE78 move.l $e4(a4), d0 */             d[0] = rd32(m, a[4] + 0xE4u);
    /* 0x08CE7C move.l $e8(a4), d1 */             d[1] = rd32(m, a[4] + 0xE8u);
    /* 0x08CE80 add.l d0, $90(a4) */              wr32(m, a[4] + 0x90u, rd32(m, a[4] + 0x90u) + d[0]);
    /* 0x08CE84 add.l d1, $94(a4) */              wr32(m, a[4] + 0x94u, rd32(m, a[4] + 0x94u) + d[1]);
    /* 0x08CE88 move.l $110(a4), d0 */            d[0] = rd32(m, a[4] + 0x110u);
    /* 0x08CE8C move.l $114(a4), d1 */            d[1] = rd32(m, a[4] + 0x114u);
    /* 0x08CE90 add.l d0, $cc(a4) */              wr32(m, a[4] + 0xCCu, rd32(m, a[4] + 0xCCu) + d[0]);
    /* 0x08CE94 add.l d1, $d0(a4) */              wr32(m, a[4] + 0xD0u, rd32(m, a[4] + 0xD0u) + d[1]);
    /* 0x08CE98 jsr $8d6ba(pc) */                 push_long(m, r, 0x08CE9Cu);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08CE9C jsr $8d86e(pc) */                 push_long(m, r, 0x08CEA0u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08CEA0 jsr $90234(pc) */                 push_long(m, r, 0x08CEA4u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08CEA4 subq.w #$1, $21a(a4) */           wr16(m, a[4] + 0x21Au, rd16(m, a[4] + 0x21Au) - 0x1u);
    /* 0x08CEA8 subq.w #$1, $21c(a4) */           wr16(m, a[4] + 0x21Cu, rd16(m, a[4] + 0x21Cu) - 0x1u);
    /* 0x08CEAC bra.w $8e556 */                   return Gl_08E556(m, r);

L08CEB0:
    /* 0x08CEB0 tst.w $244(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x244u);
    /* 0x08CEB4 bmi.w $8d36c */                   if (cc < 0) goto L08D36C;
    /* 0x08CEB8 move.w #$78, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0x78u);
    /* 0x08CEBE move.l #$8cec6, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8CEC6u);

/* Frame or task entry at 0x08CEC6. */
L08CEC6:
    /* 0x08CEC6 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08CECA beq.w $8cffe */                   if (cc == 0) goto L08CFFE;
    /* 0x08CECE cmpi.w #$5, $22e(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x22Eu) - (int16_t)0x5u;
    /* 0x08CED4 bge.w $8cf74 */                   if (cc >= 0) goto L08CF74;
    /* 0x08CED8 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CEDC neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CEDE asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CEE0 sub.l $d8(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xD8u);
    /* 0x08CEE4 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CEE6 add.l d0, $d8(a4) */              wr32(m, a[4] + 0xD8u, rd32(m, a[4] + 0xD8u) + d[0]);
    /* 0x08CEEA move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CEEE neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CEF0 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CEF2 sub.l $dc(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xDCu);
    /* 0x08CEF6 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CEF8 add.l d0, $dc(a4) */              wr32(m, a[4] + 0xDCu, rd32(m, a[4] + 0xDCu) + d[0]);
    /* 0x08CEFC move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CF00 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CF02 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CF04 sub.l $e4(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xE4u);
    /* 0x08CF08 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CF0A add.l d0, $e4(a4) */              wr32(m, a[4] + 0xE4u, rd32(m, a[4] + 0xE4u) + d[0]);
    /* 0x08CF0E move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CF12 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CF14 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CF16 sub.l $e8(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xE8u);
    /* 0x08CF1A asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CF1C add.l d0, $e8(a4) */              wr32(m, a[4] + 0xE8u, rd32(m, a[4] + 0xE8u) + d[0]);
    /* 0x08CF20 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x08CF24 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CF26 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CF28 sub.l $110(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x110u);
    /* 0x08CF2C asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CF2E add.l d0, $110(a4) */             wr32(m, a[4] + 0x110u, rd32(m, a[4] + 0x110u) + d[0]);
    /* 0x08CF32 move.l $198(a4), d0 */            d[0] = rd32(m, a[4] + 0x198u);
    /* 0x08CF36 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x08CF38 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x08CF3A sub.l $114(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x114u);
    /* 0x08CF3E asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CF40 add.l d0, $114(a4) */             wr32(m, a[4] + 0x114u, rd32(m, a[4] + 0x114u) + d[0]);
    /* 0x08CF44 move.l $d8(a4), d0 */             d[0] = rd32(m, a[4] + 0xD8u);
    /* 0x08CF48 move.l $dc(a4), d1 */             d[1] = rd32(m, a[4] + 0xDCu);
    /* 0x08CF4C add.l d0, $84(a4) */              wr32(m, a[4] + 0x84u, rd32(m, a[4] + 0x84u) + d[0]);
    /* 0x08CF50 add.l d1, $88(a4) */              wr32(m, a[4] + 0x88u, rd32(m, a[4] + 0x88u) + d[1]);
    /* 0x08CF54 move.l $e4(a4), d0 */             d[0] = rd32(m, a[4] + 0xE4u);
    /* 0x08CF58 move.l $e8(a4), d1 */             d[1] = rd32(m, a[4] + 0xE8u);
    /* 0x08CF5C add.l d0, $90(a4) */              wr32(m, a[4] + 0x90u, rd32(m, a[4] + 0x90u) + d[0]);
    /* 0x08CF60 add.l d1, $94(a4) */              wr32(m, a[4] + 0x94u, rd32(m, a[4] + 0x94u) + d[1]);
    /* 0x08CF64 move.l $110(a4), d0 */            d[0] = rd32(m, a[4] + 0x110u);
    /* 0x08CF68 move.l $114(a4), d1 */            d[1] = rd32(m, a[4] + 0x114u);
    /* 0x08CF6C add.l d0, $cc(a4) */              wr32(m, a[4] + 0xCCu, rd32(m, a[4] + 0xCCu) + d[0]);
    /* 0x08CF70 add.l d1, $d0(a4) */              wr32(m, a[4] + 0xD0u, rd32(m, a[4] + 0xD0u) + d[1]);

L08CF74:
    /* 0x08CF74 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08CF78 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08CF7C moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x08CF7E move.l #$1e00, d3 */              d[3] = 0x1E00u;
    /* 0x08CF84 jsr $a6c2.l */                    push_long(m, r, 0x08CF8Au);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08CF8A cmpi.w #$40, d1 */                cc = (int64_t)(int16_t)d[1] - (int16_t)0x40u;
    /* 0x08CF8E ble.b $8cfba */                   if (cc <= 0) goto L08CFBA;
    /* 0x08CF90 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08CF92 jsr $9e5e.l */                    push_long(m, r, 0x08CF98u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08CF98 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CF9A sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08CF9E asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CFA0 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08CFA4 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08CFA6 jsr $9e4e.l */                    push_long(m, r, 0x08CFACu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08CFAC asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CFAE sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08CFB2 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CFB4 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08CFB8 bra.b $8cfda */                   goto L08CFDA;

L08CFBA:
    /* 0x08CFBA moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x08CFBC move.l #$1e00, d1 */              d[1] = 0x1E00u;
    /* 0x08CFC2 sub.l $8(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0x8u);
    /* 0x08CFC6 sub.l $c(a4), d1 */               d[1] = d[1] - rd32(m, a[4] + 0xCu);
    /* 0x08CFCA asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08CFCC asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x08CFCE move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x08CFD2 move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x08CFD6 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);

L08CFDA:
    /* 0x08CFDA move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08CFDE move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08CFE2 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08CFE6 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08CFEA jsr $8d6ba(pc) */                 push_long(m, r, 0x08CFEEu);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08CFEE jsr $90234(pc) */                 push_long(m, r, 0x08CFF2u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08CFF2 subq.w #$1, $244(a4) */           wr16(m, a[4] + 0x244u, rd16(m, a[4] + 0x244u) - 0x1u);
    /* 0x08CFF6 subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08CFFA bra.w $8e556 */                   return Gl_08E556(m, r);

L08CFFE:
    /* 0x08CFFE move.w #$5, $22e(a4) */           wr16(m, a[4] + 0x22Eu, 0x5u);
    /* 0x08D004 move.w #$1a4, $2f0(a4) */         wr16(m, a[4] + 0x2F0u, 0x1A4u);
    /* 0x08D00A jsr $907d6(pc) */                 push_long(m, r, 0x08D00Eu);
    if (Gl_0907D6(m, r) < 0) return -1;
    /* 0x08D00E move.l #$8d016, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D016u);

/* Frame or task entry at 0x08D016. */
L08D016:
    /* 0x08D016 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08D01A beq.b $8d034 */                   if (cc == 0) goto L08D034;
    /* 0x08D01C jsr $8d6ba(pc) */                 push_long(m, r, 0x08D020u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D020 jsr $90234(pc) */                 push_long(m, r, 0x08D024u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D024 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08D028 subq.w #$1, $244(a4) */           wr16(m, a[4] + 0x244u, rd16(m, a[4] + 0x244u) - 0x1u);
    /* 0x08D02C subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08D030 bra.w $8e556 */                   return Gl_08E556(m, r);

L08D034:
    /* 0x08D034 move.w #$12c, $2f2(a4) */         wr16(m, a[4] + 0x2F2u, 0x12Cu);
    /* 0x08D03A clr.w $2f4(a4) */                 wr16(m, a[4] + 0x2F4u, 0u);
    /* 0x08D03E clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08D042 move.w #$c000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xC000u);
    /* 0x08D048 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x08D04C clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x08D050 move.l #$8d058, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D058u);

/* Frame or task entry at 0x08D058. */
L08D058:
    /* 0x08D058 tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08D05C beq.w $8d100 */                   if (cc == 0) goto L08D100;
    /* 0x08D060 tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08D064 bne.b $8d08a */                   if (cc != 0) goto L08D08A;
    /* 0x08D066 jsr $3a8ea.l */                   push_long(m, r, 0x08D06Cu);
    if (run_state(m, r, 0x03A8EAu) < 0) return -1;
    /* 0x08D06C move.l a1, $2f8(a4) */            wr32(m, a[4] + 0x2F8u, a[1]);
    /* 0x08D070 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08D074 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08D078 move.l $8(a1), d2 */              d[2] = rd32(m, a[1] + 0x8u);
    /* 0x08D07C move.l $c(a1), d3 */              d[3] = rd32(m, a[1] + 0xCu);
    /* 0x08D080 jsr $afa4.l */                    push_long(m, r, 0x08D086u);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x08D086 move.b d0, $2f6(a4) */            wr8(m, a[4] + 0x2F6u, d[0]);

L08D08A:
    /* 0x08D08A move.b $2f6(a4), d2 */            d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x2F6u));
    /* 0x08D08E move.w #$80, d1 */                d[1] = set_word(d[1], (uint16_t)(0x80u));
    /* 0x08D092 jsr $3a9ae.l */                   push_long(m, r, 0x08D098u);
    if (Gl_03A9AE(m, r) < 0) return -1;
    /* 0x08D098 move.b $38(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x08D09C move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08D09E jsr $9e5e.l */                    push_long(m, r, 0x08D0A4u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08D0A4 asr.l #$7, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x7u);
    /* 0x08D0A6 sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08D0AA asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08D0AC add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08D0B0 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08D0B2 jsr $9e4e.l */                    push_long(m, r, 0x08D0B8u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08D0B8 asr.l #$7, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x7u);
    /* 0x08D0BA sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08D0BE asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08D0C0 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08D0C4 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08D0C8 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08D0CC add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08D0D0 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08D0D4 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08D0D8 bne.b $8d0e4 */                   if (cc != 0) goto L08D0E4;
    /* 0x08D0DA move.w #$b4, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0xB4u);
    /* 0x08D0E0 jsr $90902(pc) */                 push_long(m, r, 0x08D0E4u);
    if (Gl_090902(m, r) < 0) return -1;

L08D0E4:
    /* 0x08D0E4 jsr $8d6ba(pc) */                 push_long(m, r, 0x08D0E8u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D0E8 jsr $90234(pc) */                 push_long(m, r, 0x08D0ECu);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D0EC subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08D0F0 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08D0F4 subq.w #$1, $244(a4) */           wr16(m, a[4] + 0x244u, rd16(m, a[4] + 0x244u) - 0x1u);
    /* 0x08D0F8 subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08D0FC bra.w $8e556 */                   return Gl_08E556(m, r);

L08D100:
    /* 0x08D100 move.w #$258, $2f2(a4) */         wr16(m, a[4] + 0x2F2u, 0x258u);
    /* 0x08D106 move.l #$8d10e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D10Eu);

/* Frame or task entry at 0x08D10E. */
L08D10E:
    /* 0x08D10E tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08D112 beq.w $8d21c */                   if (cc == 0) goto L08D21C;
    /* 0x08D116 tst.l $154(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x154u);
    /* 0x08D11A bpl.b $8d124 */                   if (cc >= 0) goto L08D124;
    /* 0x08D11C tst.l $158(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x158u);
    /* 0x08D120 bmi.w $8d21c */                   if (cc < 0) goto L08D21C;

L08D124:
    /* 0x08D124 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08D128 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08D12C moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x08D12E move.l #$6400, d3 */              d[3] = 0x6400u;
    /* 0x08D134 jsr $a6c2.l */                    push_long(m, r, 0x08D13Au);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08D13A cmpi.w #$40, d1 */                cc = (int64_t)(int16_t)d[1] - (int16_t)0x40u;
    /* 0x08D13E ble.b $8d16a */                   if (cc <= 0) goto L08D16A;
    /* 0x08D140 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08D142 jsr $9e5e.l */                    push_long(m, r, 0x08D148u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08D148 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D14A sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08D14E asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D150 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08D154 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08D156 jsr $9e4e.l */                    push_long(m, r, 0x08D15Cu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08D15C asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D15E sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08D162 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D164 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08D168 bra.b $8d18a */                   goto L08D18A;

L08D16A:
    /* 0x08D16A moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x08D16C move.l #$6400, d1 */              d[1] = 0x6400u;
    /* 0x08D172 sub.l $8(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0x8u);
    /* 0x08D176 sub.l $c(a4), d1 */               d[1] = d[1] - rd32(m, a[4] + 0xCu);
    /* 0x08D17A asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D17C asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x08D17E move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x08D182 move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x08D186 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);

L08D18A:
    /* 0x08D18A move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08D18E move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08D192 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08D196 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08D19A cmpi.w #$1a4, $2f2(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F2u) - (int16_t)0x1A4u;
    /* 0x08D1A0 ble.w $8d1b8 */                   if (cc <= 0) goto L08D1B8;
    /* 0x08D1A4 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08D1A8 bne.b $8d1b4 */                   if (cc != 0) goto L08D1B4;
    /* 0x08D1AA move.w #$b4, $2f0(a4) */          wr16(m, a[4] + 0x2F0u, 0xB4u);
    /* 0x08D1B0 jsr $90902(pc) */                 push_long(m, r, 0x08D1B4u);
    if (Gl_090902(m, r) < 0) return -1;

L08D1B4:
    /* 0x08D1B4 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);

L08D1B8:
    /* 0x08D1B8 tst.l $154(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x154u);
    /* 0x08D1BC bmi.b $8d1d0 */                   if (cc < 0) goto L08D1D0;
    /* 0x08D1BE cmpi.w #$18, ([$154, a4]) */      cc = (int64_t)(int16_t)rd16(m, rd32(m, a[4] + 0x154u)) - (int16_t)0x18u;
    /* 0x08D1C6 beq.b $8d1d0 */                   if (cc == 0) goto L08D1D0;
    /* 0x08D1C8 move.l #$ffffffff, $154(a4) */    wr32(m, a[4] + 0x154u, 0xFFFFFFFFu);

L08D1D0:
    /* 0x08D1D0 tst.l $158(a4) */                 cc = (int32_t)rd32(m, a[4] + 0x158u);
    /* 0x08D1D4 bmi.b $8d1e8 */                   if (cc < 0) goto L08D1E8;
    /* 0x08D1D6 cmpi.w #$18, ([$158, a4]) */      cc = (int64_t)(int16_t)rd16(m, rd32(m, a[4] + 0x158u)) - (int16_t)0x18u;
    /* 0x08D1DE beq.b $8d1e8 */                   if (cc == 0) goto L08D1E8;
    /* 0x08D1E0 move.l #$ffffffff, $158(a4) */    wr32(m, a[4] + 0x158u, 0xFFFFFFFFu);

L08D1E8:
    /* 0x08D1E8 jsr $8d6ba(pc) */                 push_long(m, r, 0x08D1ECu);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D1EC jsr $90234(pc) */                 push_long(m, r, 0x08D1F0u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D1F0 subq.w #$1, $244(a4) */           wr16(m, a[4] + 0x244u, rd16(m, a[4] + 0x244u) - 0x1u);
    /* 0x08D1F4 subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08D1F8 bra.w $8e556 */                   return Gl_08E556(m, r);

L08D21C:
    /* 0x08D21C tst.w $244(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x244u);
    /* 0x08D220 bmi.w $8d36c */                   if (cc < 0) goto L08D36C;
    /* 0x08D224 move.w #$258, $2f0(a4) */         wr16(m, a[4] + 0x2F0u, 0x258u);
    /* 0x08D22A clr.w $2f2(a4) */                 wr16(m, a[4] + 0x2F2u, 0u);
    /* 0x08D22E move.l #$8d236, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D236u);

/* Frame or task entry at 0x08D236. */
L08D236:
    /* 0x08D236 tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08D23A beq.w $8ceb0 */                   if (cc == 0) goto L08CEB0;
    /* 0x08D23E jsr $8d6ba(pc) */                 push_long(m, r, 0x08D242u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D242 jsr $90234(pc) */                 push_long(m, r, 0x08D246u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D246 cmpi.w #$3c, $2f0(a4) */          cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F0u) - (int16_t)0x3Cu;
    /* 0x08D24C ble.b $8d262 */                   if (cc <= 0) goto L08D262;
    /* 0x08D24E tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08D252 bne.b $8d262 */                   if (cc != 0) goto L08D262;
    /* 0x08D254 move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x08D258 move.w $8d1fc(pc, d0.w), $2f2(a4) */ wr16(m, a[4] + 0x2F2u, rd16(m, 0x8D1FCu + (uint32_t)(int16_t)d[0] * 2u));
    /* 0x08D25E jsr $907b8(pc) */                 push_long(m, r, 0x08D262u);
    if (Gl_0907B8(m, r) < 0) return -1;

L08D262:
    /* 0x08D262 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08D266 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08D26A subq.w #$1, $244(a4) */           wr16(m, a[4] + 0x244u, rd16(m, a[4] + 0x244u) - 0x1u);
    /* 0x08D26E subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08D272 bra.w $8e556 */                   return Gl_08E556(m, r);

L08D276:
    /* 0x08D276 move.w #$4, $22e(a4) */           wr16(m, a[4] + 0x22Eu, 0x4u);
    /* 0x08D27C clr.w $2f0(a4) */                 wr16(m, a[4] + 0x2F0u, 0u);
    /* 0x08D280 move.w #$14, $2f2(a4) */          wr16(m, a[4] + 0x2F2u, 0x14u);
    /* 0x08D286 move.l #$8d28e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D28Eu);

/* Frame or task entry at 0x08D28E. */
L08D28E:
    /* 0x08D28E tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08D292 bne.b $8d30c */                   if (cc != 0) goto L08D30C;
    /* 0x08D294 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08D298 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08D29C moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x08D29E move.l #$3800, d3 */              d[3] = 0x3800u;
    /* 0x08D2A4 jsr $a6c2.l */                    push_long(m, r, 0x08D2AAu);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08D2AA cmpi.w #$4, d1 */                 cc = (int64_t)(int16_t)d[1] - (int16_t)0x4u;
    /* 0x08D2AE ble.w $8cafc */                   if (cc <= 0) goto L08CAFC;
    /* 0x08D2B2 cmpi.w #$40, d1 */                cc = (int64_t)(int16_t)d[1] - (int16_t)0x40u;
    /* 0x08D2B6 ble.b $8d2e2 */                   if (cc <= 0) goto L08D2E2;
    /* 0x08D2B8 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08D2BA jsr $9e5e.l */                    push_long(m, r, 0x08D2C0u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08D2C0 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08D2C2 sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08D2C6 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D2C8 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08D2CC move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08D2CE jsr $9e4e.l */                    push_long(m, r, 0x08D2D4u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08D2D4 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08D2D6 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08D2DA asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D2DC add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08D2E0 bra.b $8d34c */                   goto L08D34C;

L08D2E2:
    /* 0x08D2E2 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x08D2E4 move.l #$3800, d1 */              d[1] = 0x3800u;
    /* 0x08D2EA sub.l $8(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0x8u);
    /* 0x08D2EE sub.l $c(a4), d1 */               d[1] = d[1] - rd32(m, a[4] + 0xCu);
    /* 0x08D2F2 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08D2F4 asr.l #$5, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x5u);
    /* 0x08D2F6 sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08D2FA sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x08D2FE asr.l #$2, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x2u);
    /* 0x08D300 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x08D302 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08D306 add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x08D30A bra.b $8d34c */                   goto L08D34C;

L08D30C:
    /* 0x08D30C move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08D310 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08D314 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x08D316 asr.l #$5, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x5u);
    /* 0x08D318 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x08D31C sub.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[1]);
    /* 0x08D320 tst.l $18(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x18u);
    /* 0x08D324 bmi.b $8d334 */                   if (cc < 0) goto L08D334;
    /* 0x08D326 cmpi.l #$20, $18(a4) */           cc = (int64_t)(int32_t)rd32(m, a[4] + 0x18u) - (int32_t)0x20u;
    /* 0x08D32E bge.b $8d334 */                   if (cc >= 0) goto L08D334;
    /* 0x08D330 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);

L08D334:
    /* 0x08D334 tst.l $1c(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x1Cu);
    /* 0x08D338 bmi.b $8d348 */                   if (cc < 0) goto L08D348;
    /* 0x08D33A cmpi.l #$20, $1c(a4) */           cc = (int64_t)(int32_t)rd32(m, a[4] + 0x1Cu) - (int32_t)0x20u;
    /* 0x08D342 bge.b $8d348 */                   if (cc >= 0) goto L08D348;
    /* 0x08D344 clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);

L08D348:
    /* 0x08D348 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);

L08D34C:
    /* 0x08D34C move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08D350 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08D354 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08D358 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08D35C jsr $8d6ba(pc) */                 push_long(m, r, 0x08D360u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D360 jsr $8d86e(pc) */                 push_long(m, r, 0x08D364u);
    if (Gl_08D86E(m, r) < 0) return -1;
    /* 0x08D364 jsr $90234(pc) */                 push_long(m, r, 0x08D368u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D368 bra.w $8e414 */                   return Gl_08E414(m, r);

L08D36C:
    /* 0x08D36C move.w #$1c20, $244(a4) */        wr16(m, a[4] + 0x244u, 0x1C20u);
    /* 0x08D372 move.l #$8d37a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D37Au);

/* Frame or task entry at 0x08D37A. */
L08D37A:
    /* 0x08D37A jsr $8d678(pc) */                 push_long(m, r, 0x08D37Eu);
    if (Gl_08D678(m, r) < 0) return -1;
    cc = d[0];
    /* 0x08D37E bne.w $8ceb0 */                   if (cc != 0) goto L08CEB0;
    /* 0x08D382 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x08D386 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x08D38A moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x08D38C move.l #$8c00, d3 */              d[3] = 0x8C00u;
    /* 0x08D392 jsr $a6c2.l */                    push_long(m, r, 0x08D398u);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x08D398 cmpi.w #$8, d1 */                 cc = (int64_t)(int16_t)d[1] - (int16_t)0x8u;
    /* 0x08D39C ble.b $8d40e */                   if (cc <= 0) goto L08D40E;
    /* 0x08D39E cmpi.w #$30, d1 */                cc = (int64_t)(int16_t)d[1] - (int16_t)0x30u;
    /* 0x08D3A2 ble.b $8d3ce */                   if (cc <= 0) goto L08D3CE;
    /* 0x08D3A4 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x08D3A6 jsr $9e5e.l */                    push_long(m, r, 0x08D3ACu);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x08D3AC asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D3AE sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x08D3B2 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D3B4 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x08D3B8 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x08D3BA jsr $9e4e.l */                    push_long(m, r, 0x08D3C0u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x08D3C0 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D3C2 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x08D3C6 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D3C8 add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x08D3CC bra.b $8d3ee */                   goto L08D3EE;

L08D3CE:
    /* 0x08D3CE moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x08D3D0 move.l #$8c00, d1 */              d[1] = 0x8C00u;
    /* 0x08D3D6 sub.l $8(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0x8u);
    /* 0x08D3DA sub.l $c(a4), d1 */               d[1] = d[1] - rd32(m, a[4] + 0xCu);
    /* 0x08D3DE asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x08D3E0 asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x08D3E2 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x08D3E6 move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x08D3EA subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);

L08D3EE:
    /* 0x08D3EE move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x08D3F2 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x08D3F6 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x08D3FA add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x08D3FE jsr $8d6ba(pc) */                 push_long(m, r, 0x08D402u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D402 jsr $90234(pc) */                 push_long(m, r, 0x08D406u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D406 subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08D40A bra.w $8e556 */                   return Gl_08E556(m, r);

L08D40E:
    /* 0x08D40E move.w #$258, $2f0(a4) */         wr16(m, a[4] + 0x2F0u, 0x258u);
    /* 0x08D414 clr.w $2f2(a4) */                 wr16(m, a[4] + 0x2F2u, 0u);
    /* 0x08D418 move.w #$3c, $2f4(a4) */          wr16(m, a[4] + 0x2F4u, 0x3Cu);
    /* 0x08D41E move.w #$63, $22a(a4) */          wr16(m, a[4] + 0x22Au, 0x63u);
    /* 0x08D424 move.w #$63, $22c(a4) */          wr16(m, a[4] + 0x22Cu, 0x63u);
    /* 0x08D42A move.l #$8d432, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D432u);

/* Frame or task entry at 0x08D432. */
L08D432:
    /* 0x08D432 jsr $8d678(pc) */                 push_long(m, r, 0x08D436u);
    if (Gl_08D678(m, r) < 0) return -1;
    cc = d[0];
    /* 0x08D436 bne.w $8ceb0 */                   if (cc != 0) goto L08CEB0;
    /* 0x08D43A tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08D43E beq.w $8d4a2 */                   if (cc == 0) goto L08D4A2;
    /* 0x08D442 cmpi.w #$5a, $2f0(a4) */          cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F0u) - (int16_t)0x5Au;
    /* 0x08D448 ble.b $8d45a */                   if (cc <= 0) goto L08D45A;
    /* 0x08D44A tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08D44E bne.b $8d45a */                   if (cc != 0) goto L08D45A;
    /* 0x08D450 move.w #$7, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, 0x7u);
    /* 0x08D456 jsr $90840(pc) */                 push_long(m, r, 0x08D45Au);
    if (Gl_090840(m, r) < 0) return -1;

L08D45A:
    /* 0x08D45A subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08D45E tst.w $2f4(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F4u);
    /* 0x08D462 bmi.b $8d46e */                   if (cc < 0) goto L08D46E;
    /* 0x08D464 bne.b $8d46a */                   if (cc != 0) goto L08D46A;
    /* 0x08D466 jsr $90790(pc) */                 push_long(m, r, 0x08D46Au);
    if (Gl_090790(m, r) < 0) return -1;

L08D46A:
    /* 0x08D46A subq.w #$1, $2f4(a4) */           wr16(m, a[4] + 0x2F4u, rd16(m, a[4] + 0x2F4u) - 0x1u);

L08D46E:
    /* 0x08D46E jsr $8d6ba(pc) */                 push_long(m, r, 0x08D472u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D472 jsr $90234(pc) */                 push_long(m, r, 0x08D476u);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D476 subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08D47A subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08D47E bra.w $8e556 */                   return Gl_08E556(m, r);

L08D4A2:
    /* 0x08D4A2 move.w #$1e0, $2f0(a4) */         wr16(m, a[4] + 0x2F0u, 0x1E0u);
    /* 0x08D4A8 clr.w $2f2(a4) */                 wr16(m, a[4] + 0x2F2u, 0u);
    /* 0x08D4AC move.l #$8d4b4, $4(a4) */         wr32(m, a[4] + 0x4u, 0x8D4B4u);

/* Frame or task entry at 0x08D4B4. */
L08D4B4:
    /* 0x08D4B4 jsr $8d678(pc) */                 push_long(m, r, 0x08D4B8u);
    if (Gl_08D678(m, r) < 0) return -1;
    cc = d[0];
    /* 0x08D4B8 bne.w $8ceb0 */                   if (cc != 0) goto L08CEB0;
    /* 0x08D4BC tst.w $2f0(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F0u);
    /* 0x08D4C0 beq.w $8d40e */                   if (cc == 0) goto L08D40E;
    /* 0x08D4C4 cmpi.w #$78, $2f0(a4) */          cc = (int64_t)(int16_t)rd16(m, a[4] + 0x2F0u) - (int16_t)0x78u;
    /* 0x08D4CA ble.b $8d4e0 */                   if (cc <= 0) goto L08D4E0;
    /* 0x08D4CC tst.w $2f2(a4) */                 cc = (int16_t)rd16(m, a[4] + 0x2F2u);
    /* 0x08D4D0 bne.b $8d4e0 */                   if (cc != 0) goto L08D4E0;
    /* 0x08D4D2 move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x08D4D6 move.w $8d482(pc, d0.w), $2f2(a4) */ wr16(m, a[4] + 0x2F2u, rd16(m, 0x8D482u + (uint32_t)(int16_t)d[0] * 2u));
    /* 0x08D4DC jsr $907b8(pc) */                 push_long(m, r, 0x08D4E0u);
    if (Gl_0907B8(m, r) < 0) return -1;

L08D4E0:
    /* 0x08D4E0 subq.w #$1, $2f2(a4) */           wr16(m, a[4] + 0x2F2u, rd16(m, a[4] + 0x2F2u) - 0x1u);
    /* 0x08D4E4 jsr $8d6ba(pc) */                 push_long(m, r, 0x08D4E8u);
    if (Gl_08D6BA(m, r) < 0) return -1;
    /* 0x08D4E8 jsr $90234(pc) */                 push_long(m, r, 0x08D4ECu);
    if (run_state(m, r, 0x090234u) < 0) return -1;
    /* 0x08D4EC subq.w #$1, $2f0(a4) */           wr16(m, a[4] + 0x2F0u, rd16(m, a[4] + 0x2F0u) - 0x1u);
    /* 0x08D4F0 subq.w #$1, $246(a4) */           wr16(m, a[4] + 0x246u, rd16(m, a[4] + 0x246u) - 0x1u);
    /* 0x08D4F4 bra.w $8e556 */                   return Gl_08E556(m, r);

/* ROM 0x090234: Steer the boss using its orientation and turn rate. */
L090234:
    /* 0x090234 move.w $224(a4), d0 */            d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x224u)));
    /* 0x090238 move.w #$200, d1 */               d[1] = set_word(d[1], (uint16_t)(0x200u));
    /* 0x09023C move.b $222(a4), d2 */            d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x222u));
    /* 0x090240 jsr $3a982.l */                   push_long(m, r, 0x090246u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x090246 move.w d0, $224(a4) */            wr16(m, a[4] + 0x224u, d[0]);
    /* 0x09024A move.b $224(a4), d0 */            d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x224u));
    /* 0x09024E move.w $226(a4), d2 */            d[2] = set_word(d[2], (uint16_t)(rd16(m, a[4] + 0x226u)));
    /* 0x090252 move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x090254 jsr $9e5e.l */                    push_long(m, r, 0x09025Au);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x09025A muls.w d2, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[2]);
    /* 0x09025C asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x09025E move.l d0, $118(a4) */            wr32(m, a[4] + 0x118u, d[0]);
    /* 0x090262 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x090264 jsr $9e4e.l */                    push_long(m, r, 0x09026Au);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x09026A muls.w d2, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[2]);
    /* 0x09026C asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x09026E move.l d0, $11c(a4) */            wr32(m, a[4] + 0x11Cu, d[0]);
    /* 0x090272 move.w $228(a4), d1 */            d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x228u)));
    /* 0x090276 move.l $118(a4), d0 */            d[0] = rd32(m, a[4] + 0x118u);
    /* 0x09027A sub.l $194(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x194u);
    /* 0x09027E asr.l d1, d0 */                   d[0] = shift_right(d[0], d[1]);
    /* 0x090280 add.l d0, $194(a4) */             wr32(m, a[4] + 0x194u, rd32(m, a[4] + 0x194u) + d[0]);
    /* 0x090284 move.l $11c(a4), d0 */            d[0] = rd32(m, a[4] + 0x11Cu);
    /* 0x090288 sub.l $198(a4), d0 */             d[0] = d[0] - rd32(m, a[4] + 0x198u);
    /* 0x09028C asr.l d1, d0 */                   d[0] = shift_right(d[0], d[1]);
    /* 0x09028E add.l d0, $198(a4) */             wr32(m, a[4] + 0x198u, rd32(m, a[4] + 0x198u) + d[0]);
    /* 0x090292 move.l $194(a4), d0 */            d[0] = rd32(m, a[4] + 0x194u);
    /* 0x090296 move.l $198(a4), d1 */            d[1] = rd32(m, a[4] + 0x198u);
    /* 0x09029A add.l d0, -$7f40(a5) */           wr32(m, a[5] - 0x7F40u, rd32(m, a[5] - 0x7F40u) + d[0]);
    /* 0x09029E add.l d1, -$7f3c(a5) */           wr32(m, a[5] - 0x7F3Cu, rd32(m, a[5] - 0x7F3Cu) + d[1]);
    /* 0x0902A2 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x0B55EA: Copy a counted byte sequence to the indexed destination. */
L0B55EA:
    /* 0x0B55EA lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B55EE moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B55F0 move.b (a2)+, d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[2]));
    a[2] += 1u;
    /* 0x0B55F2 move.b d0, (a1, d1.w) */          wr8(m, a[1] + (uint32_t)(int16_t)d[1], d[0]);
    /* 0x0B55F6 subq.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] - 0x1u));
    /* 0x0B55F8 bra.b $b55fe */                   goto L0B55FE;

L0B55FA:
    /* 0x0B55FA move.b (a2)+, (a1, d1.w) */       wr8(m, a[1] + (uint32_t)(int16_t)d[1], rd8(m, a[2]));
    a[2] += 1u;

L0B55FE:
    /* 0x0B55FE addq.w #$1, d1 */                 d[1] = set_word(d[1], (uint16_t)(d[1] + 0x1u));
    /* 0x0B5600 andi.w #$3ff, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] & 0x3FFu));
    /* 0x0B5604 dbra d0, $b55fa */                d[0] = set_word(d[0], (uint16_t)(d[0] - 1u));
    if ((uint16_t)d[0] != 0xffffu) goto L0B55FA;
    /* 0x0B5608 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x0B562A: Check global flags and dispatch the record handler. */
L0B562A:
    /* 0x0B562A tst.b -$5d1c(a5) */               cc = (int8_t)rd8(m, a[5] - 0x5D1Cu);
    /* 0x0B562E bmi.b $b563e */                   if (cc < 0) goto L0B563E;
    /* 0x0B5630 tst.b -$5d50(a5) */               cc = (int8_t)rd8(m, a[5] - 0x5D50u);
    /* 0x0B5634 beq.b $b563c */                   if (cc == 0) goto L0B563C;
    /* 0x0B5636 tst.b -$5cf7(a5) */               cc = (int8_t)rd8(m, a[5] - 0x5CF7u);
    /* 0x0B563A bne.b $b563e */                   if (cc != 0) goto L0B563E;

L0B563C:
    /* 0x0B563C rts */                            a[7] += 4u;
    return 0;

L0B563E:
    /* 0x0B563E tst.b -$7f5c(a5) */               cc = (int8_t)rd8(m, a[5] - 0x7F5Cu);
    /* 0x0B5642 bmi.b $b563c */                   if (cc < 0) goto L0B563C;
    /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */     push_long(m, r, a[2]);
    push_long(m, r, a[1]);
    push_long(m, r, a[0]);
    push_long(m, r, d[2]);
    push_long(m, r, d[1]);
    push_long(m, r, d[0]);
    /* 0x0B5648 tst.b $70a0(a5) */                cc = (int8_t)rd8(m, a[5] + 0x70A0u);
    /* 0x0B564C bne.b $b5688 */                   if (cc != 0) goto L0B5688;
    /* 0x0B564E move.w $1c(a7), d0 */             cc = (int16_t)(rd16(m, a[7] + 0x1Cu));
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x0B5652 bmi.b $b5688 */                   if (cc < 0) goto L0B5688;
    /* 0x0B5654 move.w $b5eb4.l, d2 */            d[2] = set_word(d[2], (uint16_t)(rd16(m, 0xB5EB4u)));
    /* 0x0B565A cmp.w d2, d0 */                   cc = (int64_t)(int16_t)d[0] - (int16_t)d[2];
    /* 0x0B565C bgt.b $b5688 */                   if (cc > 0) goto L0B5688;
    /* 0x0B565E lea.l $c00000.l, a1 */            a[1] = 0xC00000u;
    /* 0x0B5664 move.w $480(a1), d1 */            d[1] = set_word(d[1], (uint16_t)(rd16(m, a[1] + 0x480u)));
    /* 0x0B5668 lsr.w #$1, d1 */                  d[1] = set_word(d[1], (uint16_t)((uint16_t)d[1] >> 0x1u));
    /* 0x0B566A movea.l $709c(a5), a0 */          a[0] = rd32(m, a[5] + 0x709Cu);
    /* 0x0B566E movea.l (a0, d0.w * 4), a0 */     a[0] = rd32(m, a[0] + (uint32_t)(int16_t)d[0] * 4u);
    /* 0x0B5672 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B5674 move.b (a0)+, d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    a[0] += 1u;
    /* 0x0B5676 move.w $b568e(pc, d0.w), d0 */    d[0] = set_word(d[0], (uint16_t)(rd16(m, 0xB568Eu + (uint32_t)(int16_t)d[0] * 2u)));
    /* 0x0B567A nop */                            (void)0;
    /* 0x0B567C nop */                            (void)0;
    /* 0x0B567E jsr $b568e(pc, d0.w) */           push_long(m, r, 0xB5682u);
    switch (0xB568Eu + (int16_t)d[0]) {
    case 0x0B5698u: if (Gl_0B5698(m, r) < 0) return -1; break;
    case 0x0B570Au: if (run_state(m, r, 0x0B570Au) < 0) return -1; break;
    case 0x0B574Eu: if (run_state(m, r, 0x0B574Eu) < 0) return -1; break;
    case 0x0B57BAu: if (run_state(m, r, 0x0B57BAu) < 0) return -1; break;
    case 0x0B57D0u: if (run_state(m, r, 0x0B57D0u) < 0) return -1; break;
    default: return -1;
    }
    /* 0x0B5682 add.w d1, d1 */                   d[1] = set_word(d[1], (uint16_t)(d[1] + d[1]));
    /* 0x0B5684 move.w d1, $480(a1) */            wr16(m, a[1] + 0x480u, d[1]);

L0B5688:
    /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */     d[0] = rd32(m, a[7]);
    d[1] = rd32(m, a[7] + 4u);
    d[2] = rd32(m, a[7] + 8u);
    a[0] = rd32(m, a[7] + 12u);
    a[1] = rd32(m, a[7] + 16u);
    a[2] = rd32(m, a[7] + 20u);
    a[7] += 24u;
    /* 0x0B568C rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B570A. */
L0B570A:
    /* 0x0B570A moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B570C move.b (a0), d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    /* 0x0B570E andi.w #$7f, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0x7Fu));
    /* 0x0B5712 lea.l $70a2(a5), a2 */            a[2] = a[5] + 0x70A2u;
    /* 0x0B5716 move.b (a0), (a2, d0.w) */        wr8(m, a[2] + (uint32_t)(int16_t)d[0], rd8(m, a[0]));
    /* 0x0B571A lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B571E move.w #$381, (a2)+ */            wr16(m, a[2], 0x381u);
    a[2] += 2u;
    /* 0x0B5722 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5724 bsr.w $b55ea */                   push_long(m, r, 0x0B5728u);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B5728 lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B572C move.w #$486, (a2)+ */            wr16(m, a[2], 0x486u);
    a[2] += 2u;
    /* 0x0B5730 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5732 move.b $1(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x1u));
    a[2] += 1u;
    /* 0x0B5736 bsr.w $b55ea */                   push_long(m, r, 0x0B573Au);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B573A lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B573E move.w #$488, (a2)+ */            wr16(m, a[2], 0x488u);
    a[2] += 2u;
    /* 0x0B5742 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5744 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B5748 bsr.w $b55ea */                   push_long(m, r, 0x0B574Cu);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B574C rts */                            a[7] += 4u;
    return 0;

/* ROM 0x0B574E: Index eight-byte records with the one-based selector in A0. */
L0B574E:
    /* 0x0B574E moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B5750 move.b (a0), d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    /* 0x0B5752 subi.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] - 0x1u));
    /* 0x0B5756 asl.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)(d[0] << 0x3u));
    /* 0x0B5758 add.b $2(a0), d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + rd8(m, a[0] + 0x2u));
    /* 0x0B575C pea.l $7075(a5, d0.w) */          push_long(m, r, a[5] + 0x7075u + (uint32_t)(int16_t)d[0]);
    /* 0x0B5762 move.b $7075(a5, d0.w), d0 */     cc = (int8_t)(rd8(m, a[5] + 0x7075u + (uint32_t)(int16_t)d[0]));
    d[0] = (d[0] & 0xffffff00u) | (uint8_t)((uint32_t)cc);
    /* 0x0B5768 beq.b $b577e */                   if (cc == 0) goto L0B577E;
    /* 0x0B576A lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B576E move.w #$58f, (a2)+ */            wr16(m, a[2], 0x58Fu);
    a[2] += 2u;
    /* 0x0B5772 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5774 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B5778 move.b d0, (a2)+ */               wr8(m, a[2], d[0]);
    a[2] += 1u;
    /* 0x0B577A bsr.w $b55ea */                   push_long(m, r, 0x0B577Eu);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;

L0B577E:
    /* 0x0B577E lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B5782 move.w #$68d, (a2)+ */            wr16(m, a[2], 0x68Du);
    a[2] += 2u;
    /* 0x0B5786 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B5788 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B578C move.b $3(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x3u));
    a[2] += 1u;
    /* 0x0B5790 move.b $4(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x4u));
    a[2] += 1u;
    /* 0x0B5794 bsr.w $b55ea */                   push_long(m, r, 0x0B5798u);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B5798 lea.l $7122(a5), a2 */            a[2] = a[5] + 0x7122u;
    /* 0x0B579C move.w #$68e, (a2)+ */            wr16(m, a[2], 0x68Eu);
    a[2] += 2u;
    /* 0x0B57A0 move.b (a0), (a2)+ */             wr8(m, a[2], rd8(m, a[0]));
    a[2] += 1u;
    /* 0x0B57A2 move.b $2(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x2u));
    a[2] += 1u;
    /* 0x0B57A6 move.b $5(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x5u));
    a[2] += 1u;
    /* 0x0B57AA move.b $1(a0), (a2)+ */           wr8(m, a[2], rd8(m, a[0] + 0x1u));
    a[2] += 1u;
    /* 0x0B57AE bsr.w $b55ea */                   push_long(m, r, 0x0B57B2u);
    if (run_state(m, r, 0x0B55EAu) < 0) return -1;
    /* 0x0B57B2 movea.l (a7)+, a2 */              a[2] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x0B57B4 move.b $5(a0), (a2) */            wr8(m, a[2], rd8(m, a[0] + 0x5u));
    /* 0x0B57B8 rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B57BA. */
L0B57BA:
    /* 0x0B57BA moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0B57BC move.b (a0)+, d0 */               d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[0]));
    a[0] += 1u;
    /* 0x0B57BE bra.b $b57ca */                   goto L0B57CA;

L0B57C0:
    /* 0x0B57C0 move.b (a0)+, (a1, d1.w) */       wr8(m, a[1] + (uint32_t)(int16_t)d[1], rd8(m, a[0]));
    a[0] += 1u;
    /* 0x0B57C4 addq.w #$1, d1 */                 d[1] = set_word(d[1], (uint16_t)(d[1] + 0x1u));
    /* 0x0B57C6 andi.w #$3ff, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] & 0x3FFu));

L0B57CA:
    /* 0x0B57CA dbra d0, $b57c0 */                d[0] = set_word(d[0], (uint16_t)(d[0] - 1u));
    if ((uint16_t)d[0] != 0xffffu) goto L0B57C0;
    /* 0x0B57CE rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B57D0. */
L0B57D0:
    /* 0x0B57D0 rts */                            a[7] += 4u;
    return 0;
}

int Gl_08B82E(const f3mem_t *m, f3regs_t *r)
{
    /* A normal call starts at the initializer. A saved PC can also
     * identify a later callback in the same ROM span. */
    uint32_t entry = r->pc;
    switch (entry) {
    case 0x08B9ACu:
    case 0x08BA68u:
    case 0x08BB3Au:
    case 0x08BB8Cu:
    case 0x08BC4Cu:
    case 0x08BCBEu:
    case 0x08BD08u:
    case 0x08BD5Au:
    case 0x08BDD8u:
    case 0x08BE9Au:
    case 0x08BFDEu:
    case 0x08C02Eu:
    case 0x08C06Eu:
    case 0x08C0A6u:
    case 0x08C164u:
    case 0x08C1D2u:
    case 0x08C25Au:
    case 0x08C27Au:
    case 0x08C28Eu:
    case 0x08C2ECu:
    case 0x08C416u:
    case 0x08C518u:
    case 0x08C58Au:
    case 0x08C65Au:
    case 0x08C708u:
    case 0x08C878u:
    case 0x08C8AAu:
    case 0x08C948u:
    case 0x08CA6Au:
    case 0x08CB4Eu:
    case 0x08CC24u:
    case 0x08CD8Cu:
    case 0x08CEC6u:
    case 0x08D016u:
    case 0x08D058u:
    case 0x08D10Eu:
    case 0x08D236u:
    case 0x08D28Eu:
    case 0x08D37Au:
    case 0x08D432u:
    case 0x08D4B4u:
        break;
    default: entry = 0x08B82Eu; break;
    }
    uint32_t sp = r->a[7];
    int result = run_state(m, r, entry);
    if (result == 0 && r->a[7] == sp + 4u)
        r->pc = rd32(m, sp) & 0xffffffu;
    return result;
}
