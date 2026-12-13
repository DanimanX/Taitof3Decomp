/* ROM 0x06E1E4: Encounter initialization, scroll gate, flight and landing states. */
#include "gl_auto.h"

/* DATA 0x06E290-0x06E29B: three scroll thresholds indexed at 0x06E282 */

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
    case 0x0307F4u: goto L0307F4;
    case 0x030880u: goto L030880;
    case 0x03A606u: goto L03A606;
    case 0x03C830u: goto L03C830;
    case 0x047DEAu: goto L047DEA;
    case 0x047E32u: goto L047E32;
    case 0x049E5Cu: goto L049E5C;
    case 0x049E78u: goto L049E78;
    case 0x04B58Au: goto L04B58A;
    case 0x04B638u: goto L04B638;
    case 0x06E1E4u: goto L06E1E4;
    case 0x06E27Cu: goto L06E27C;
    case 0x06E2A4u: goto L06E2A4;
    case 0x06E2C4u: goto L06E2C4;
    case 0x06E2E4u: goto L06E2E4;
    case 0x06E372u: goto L06E372;
    case 0x06E3B4u: goto L06E3B4;
    case 0x06E44Cu: goto L06E44C;
    case 0x06E484u: goto L06E484;
    case 0x06E4E2u: goto L06E4E2;
    case 0x06E54Au: goto L06E54A;
    case 0x06E596u: goto L06E596;
    case 0x06E608u: goto L06E608;
    case 0x06E688u: goto L06E688;
    case 0x06E6A6u: goto L06E6A6;
    case 0x06E702u: goto L06E702;
    case 0x06E782u: goto L06E782;
    case 0x06E7A0u: goto L06E7A0;
    case 0x06E7F6u: goto L06E7F6;
    case 0x06E846u: goto L06E846;
    case 0x06E86Au: goto L06E86A;
    case 0x06EB56u: goto L06EB56;
    case 0x06EBE4u: goto L06EBE4;
    case 0x06ED10u: goto L06ED10;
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

/* ROM 0x0307F4: Pass the object field at +0x3C to 0307F8. */
L0307F4:
    /* 0x0307F4 lea.l $3c(a4), a0 */              a[0] = a[4] + 0x3Cu;
    return Gl_0307F8(m, r);

/* ROM 0x030880: Pass the object field at +0x3C to 030884. */
L030880:
    /* 0x030880 lea.l $3c(a4), a0 */              a[0] = a[4] + 0x3Cu;
    return Gl_030884(m, r);

/* ROM 0x03A606: Search the 0x80-byte slot pool, alternating search direction. */
L03A606:
    /* 0x03A606 move.l d7, -(a7) */               push_long(m, r, d[7]);
    /* 0x03A608 not.b $620d(a5) */                cc = (int8_t)(~rd8(m, a[5] + 0x620Du));
    wr8(m, a[5] + 0x620Du, (uint32_t)cc);
    /* 0x03A60C bmi.b $3a62c */                   if (cc < 0) goto L03A62C;
    /* 0x03A60E lea.l $41c608.l, a1 */            a[1] = 0x41C608u;
    /* 0x03A614 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A618:
    /* 0x03A618 tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A61A beq.b $3a64a */                   if (cc == 0) goto L03A64A;
    /* 0x03A61C lea.l $80(a1), a1 */              a[1] = a[1] + 0x80u;
    /* 0x03A620 dbra d7, $3a618 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A618;
    /* 0x03A624 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A626 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A628 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A62A rts */                            a[7] += 4u;
    return 0;

L03A62C:
    /* 0x03A62C lea.l $41de08.l, a1 */            a[1] = 0x41DE08u;
    /* 0x03A632 move.w #$2f, d7 */                d[7] = set_word(d[7], (uint16_t)(0x2Fu));

L03A636:
    /* 0x03A636 lea.l -$80(a1), a1 */             a[1] = a[1] - 0x80u;
    /* 0x03A63A tst.w (a1) */                     cc = (int16_t)rd16(m, a[1]);
    /* 0x03A63C beq.b $3a64a */                   if (cc == 0) goto L03A64A;
    /* 0x03A63E dbra d7, $3a636 */                d[7] = set_word(d[7], (uint16_t)(d[7] - 1u));
    if ((uint16_t)d[7] != 0xffffu) goto L03A636;
    /* 0x03A642 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A644 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03A646 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A648 rts */                            a[7] += 4u;
    return 0;

L03A64A:
    /* 0x03A64A move.w d3, (a1) */                wr16(m, a[1], d[3]);
    /* 0x03A64C move.l $ee66(a16, d3.w * 4), $4(a1) */ wr32(m, a[1] + 0x4u, rd32(m, 0x394B4u + (uint32_t)(int16_t)d[3] * 4u));
    /* 0x03A654 movem.l d0-d2, $8(a1) */          wr32(m, a[1] + 0x8u, d[0]);
    wr32(m, a[1] + 0x8u + 4u, d[1]);
    wr32(m, a[1] + 0x8u + 8u, d[2]);
    /* 0x03A65A move.l d4, $40(a1) */             wr32(m, a[1] + 0x40u, d[4]);
    /* 0x03A65E clr.l $3c(a1) */                  wr32(m, a[1] + 0x3Cu, 0u);
    /* 0x03A662 clr.w $34(a1) */                  wr16(m, a[1] + 0x34u, 0u);
    /* 0x03A666 clr.w $3a(a1) */                  wr16(m, a[1] + 0x3Au, 0u);
    /* 0x03A66A move.w #$7ff, $24(a1) */          wr16(m, a[1] + 0x24u, 0x7FFu);
    /* 0x03A670 move.w #$7ff, $26(a1) */          wr16(m, a[1] + 0x26u, 0x7FFu);
    /* 0x03A676 move.l (a7)+, d7 */               d[7] = rd32(m, a[7]);
    a[7] += 4u;
    /* 0x03A678 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03A67A rts */                            a[7] += 4u;
    return 0;

L03B3AC:
    /* 0x03B3AC move.l #$3b9d7, $60(a4) */        wr32(m, a[4] + 0x60u, 0x3B9D7u);
    /* 0x03B3B4 move.l #$c4d08, $64(a4) */        wr32(m, a[4] + 0x64u, 0xC4D08u);
    /* 0x03B3BC bra.w $3b450 */                   return Gl_03B450(m, r);

L03B758:
    /* 0x03B758 move.l #$3b9d7, $60(a4) */        wr32(m, a[4] + 0x60u, 0x3B9D7u);
    /* 0x03B760 move.l #$c4d08, $64(a4) */        wr32(m, a[4] + 0x64u, 0xC4D08u);
    /* 0x03B768 bra.w $3b7c6 */                   return Gl_03B7C6(m, r);

/* ROM 0x03C830: Select a 16-byte record using the low two bits of D4. */
L03C830:
    /* 0x03C830 jsr $3c61c(pc) */                 push_long(m, r, 0x03C834u);
    if (Gl_03C61C(m, r) < 0) return -1;
    /* 0x03C834 andi.w #$3, d4 */                 d[4] = set_word(d[4], (uint16_t)(d[4] & 0x3u));
    /* 0x03C838 lsl.w #$4, d4 */                  d[4] = set_word(d[4], (uint16_t)(d[4] << 0x4u));
    /* 0x03C83A add.w -$5cf0(a5), d4 */           d[4] = set_word(d[4], (uint16_t)(d[4] + rd16(m, a[5] - 0x5CF0u)));
    /* 0x03C83E move.w $fd5c(a16, d4.w * 2), d4 */ d[4] = set_word(d[4], (uint16_t)(rd16(m, 0x3C59Cu + (uint32_t)(int16_t)d[4] * 2u)));
    /* 0x03C844 tst.b -$34ef(a5) */               cc = (int8_t)rd8(m, a[5] - 0x34EFu);
    /* 0x03C848 beq.w $3c87a */                   if (cc == 0) goto L03C87A;
    /* 0x03C84C move.b d5, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[5]);
    /* 0x03C84E move.b d0, d1 */                  d[1] = (d[1] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x03C850 jsr $9e5e.l */                    push_long(m, r, 0x03C856u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x03C856 muls.w d4, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[4]);
    /* 0x03C858 asl.l #$6, d0 */                  d[0] = d[0] << 0x6u;
    /* 0x03C85A swap d0 */                        d[0] = (d[0] << 16) | (d[0] >> 16);
    /* 0x03C85C ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x03C85E move.l d0, $14(a1) */             wr32(m, a[1] + 0x14u, d[0]);
    /* 0x03C862 move.b d1, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[1]);
    /* 0x03C864 jsr $9e4e.l */                    push_long(m, r, 0x03C86Au);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x03C86A muls.w d4, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[4]);
    /* 0x03C86C asl.l #$6, d0 */                  d[0] = d[0] << 0x6u;
    /* 0x03C86E swap d0 */                        d[0] = (d[0] << 16) | (d[0] >> 16);
    /* 0x03C870 ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x03C872 move.l d0, $18(a1) */             wr32(m, a[1] + 0x18u, d[0]);
    /* 0x03C876 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03C878 rts */                            a[7] += 4u;
    return 0;

L03C87A:
    /* 0x03C87A move.l #$ffffffff, (a1) */        wr32(m, a[1], 0xFFFFFFFFu);
    /* 0x03C880 suba.l a1, a1 */                  a[1] = a[1] - a[1];
    /* 0x03C882 tst.l a1 */                       cc = (int32_t)a[1];
    /* 0x03C884 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x047DEA: Initialize the sequence cursor and callback in A3. */
L047DEA:
    /* 0x047DEA move.w #$ffff, (a3) */            wr16(m, a[3], 0xFFFFu);
    /* 0x047DEE move.l $dc(a16, d1.w * 4), $c(a3) */ wr32(m, a[3] + 0xCu, rd32(m, 0x47ECCu + (uint32_t)(int16_t)d[1] * 4u));
    /* 0x047DF6 movea.l $f4(a16, d0.w * 4), a0 */ a[0] = rd32(m, 0x47EECu + (uint32_t)(int16_t)d[0] * 4u);
    /* 0x047DFC move.l (a0)+, $8(a3) */           wr32(m, a[3] + 0x8u, rd32(m, a[0]));
    a[0] += 4u;
    /* 0x047E00 move.w (a0)+, $2(a3) */           wr16(m, a[3] + 0x2u, rd16(m, a[0]));
    a[0] += 2u;
    /* 0x047E04 move.l a0, $4(a3) */              wr32(m, a[3] + 0x4u, a[0]);
    /* 0x047E08 rts */                            a[7] += 4u;
    return 0;

L047E0A:
    /* 0x047E0A jsr $4b65c.l */                   push_long(m, r, 0x047E10u);
    if (Gl_04B65C(m, r) < 0) return -1;
    /* 0x047E10 add.l $8(a4), d0 */               d[0] = d[0] + rd32(m, a[4] + 0x8u);
    /* 0x047E14 add.l $c(a4), d1 */               d[1] = d[1] + rd32(m, a[4] + 0xCu);
    /* 0x047E18 move.l $10(a4), d2 */             d[2] = rd32(m, a[4] + 0x10u);
    /* 0x047E1C move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x047E20 bra.b $47e32 */                   goto L047E32;

/* ROM 0x047E32: Advance the sequence cursor and dispatch its next command. */
L047E32:
    /* 0x047E32 addi.l #$100, d2 */               d[2] = d[2] + 0x100u;
    /* 0x047E38 movea.l $4(a3), a0 */             a[0] = rd32(m, a[3] + 0x4u);
    /* 0x047E3C addq.w #$1, (a3) */               wr16(m, a[3], rd16(m, a[3]) + 0x1u);
    /* 0x047E3E move.w (a3), d6 */                d[6] = set_word(d[6], (uint16_t)(rd16(m, a[3])));
    /* 0x047E40 move.w (a0, d6.w * 2), d6 */      cc = (int16_t)(rd16(m, a[0] + (uint32_t)(int16_t)d[6] * 2u));
    d[6] = set_word(d[6], (uint16_t)((uint32_t)cc));
    /* 0x047E44 bpl.b $47e4a */                   if (cc >= 0) goto L047E4A;
    /* 0x047E46 moveq #$0, d6 */                  d[6] = 0x0u;
    /* 0x047E48 clr.w (a3) */                     wr16(m, a[3], 0u);

L047E4A:
    /* 0x047E4A swap d3 */                        d[3] = (d[3] << 16) | (d[3] >> 16);
    /* 0x047E4C move.w $2(a3), d3 */              d[3] = set_word(d[3], (uint16_t)(rd16(m, a[3] + 0x2u)));
    /* 0x047E50 jmp ([$47e56, pc, d3.w * 4]) */   switch (rd32(m, 0x047E56u + 4u * (uint16_t)d[3])) {
    case 0x047E6Au: goto L047E6A;
    case 0x047E76u: goto L047E76;
    case 0x047E82u: goto L047E82;
    case 0x047E8Au: goto L047E8A;
    case 0x047EAAu: goto L047EAA;
    default: return -1;
    }

L047E6A:
    /* 0x047E6A lsl.w #$5, d6 */                  d[6] = set_word(d[6], (uint16_t)(d[6] << 0x5u));
    /* 0x047E6C addq.w #$4, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] + 0x4u));
    /* 0x047E6E andi.w #$ff, d5 */                d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFFu));
    /* 0x047E72 lsr.w #$3, d5 */                  d[5] = set_word(d[5], (uint16_t)((uint16_t)d[5] >> 0x3u));
    /* 0x047E74 bra.b $47eae */                   goto L047EAE;

L047E76:
    /* 0x047E76 lsl.w #$4, d6 */                  d[6] = set_word(d[6], (uint16_t)(d[6] << 0x4u));
    /* 0x047E78 addq.w #$8, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] + 0x8u));
    /* 0x047E7A andi.w #$ff, d5 */                d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFFu));
    /* 0x047E7E lsr.w #$4, d5 */                  d[5] = set_word(d[5], (uint16_t)((uint16_t)d[5] >> 0x4u));
    /* 0x047E80 bra.b $47eae */                   goto L047EAE;

L047E82:
    /* 0x047E82 move.w d6, d3 */                  d[3] = set_word(d[3], (uint16_t)(d[6]));
    /* 0x047E84 lsl.w #$3, d6 */                  d[6] = set_word(d[6], (uint16_t)(d[6] << 0x3u));
    /* 0x047E86 sub.w d3, d6 */                   d[6] = set_word(d[6], (uint16_t)(d[6] - d[3]));
    /* 0x047E88 bra.b $47eae */                   goto L047EAE;

L047E8A:
    /* 0x047E8A move.w d6, d3 */                  d[3] = set_word(d[3], (uint16_t)(d[6]));
    /* 0x047E8C lsl.w #$3, d6 */                  d[6] = set_word(d[6], (uint16_t)(d[6] << 0x3u));
    /* 0x047E8E sub.w d3, d6 */                   d[6] = set_word(d[6], (uint16_t)(d[6] - d[3]));
    /* 0x047E90 move.w d5, d3 */                  d[3] = set_word(d[3], (uint16_t)(d[5]));
    /* 0x047E92 lsr.w #$8, d3 */                  d[3] = set_word(d[3], (uint16_t)((uint16_t)d[3] >> 0x8u));
    /* 0x047E94 andi.w #$f0, d3 */                d[3] = set_word(d[3], (uint16_t)(d[3] & 0xF0u));
    /* 0x047E98 andi.w #$f, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFu));
    /* 0x047E9C swap d5 */                        d[5] = (d[5] << 16) | (d[5] >> 16);
    /* 0x047E9E move.w d3, d5 */                  d[5] = set_word(d[5], (uint16_t)(d[3]));
    /* 0x047EA0 lsr.w #$3, d3 */                  d[3] = set_word(d[3], (uint16_t)((uint16_t)d[3] >> 0x3u));
    /* 0x047EA2 sub.w d3, d5 */                   d[5] = set_word(d[5], (uint16_t)(d[5] - d[3]));
    /* 0x047EA4 add.w d5, d6 */                   d[6] = set_word(d[6], (uint16_t)(d[6] + d[5]));
    /* 0x047EA6 swap d5 */                        d[5] = (d[5] << 16) | (d[5] >> 16);
    /* 0x047EA8 bra.b $47eae */                   goto L047EAE;

L047EAA:
    /* 0x047EAA exg.l d5, d6 */                   { uint32_t tmp = d[5]; d[5] = d[6]; d[6] = tmp; }
    /* 0x047EAC add.w d6, d6 */                   d[6] = set_word(d[6], (uint16_t)(d[6] + d[6]));

L047EAE:
    /* 0x047EAE move.w d6, d3 */                  d[3] = set_word(d[3], (uint16_t)(d[6]));
    /* 0x047EB0 lsl.w #$2, d6 */                  d[6] = set_word(d[6], (uint16_t)(d[6] << 0x2u));
    /* 0x047EB2 add.w d3, d3 */                   d[3] = set_word(d[3], (uint16_t)(d[3] + d[3]));
    /* 0x047EB4 add.w d3, d6 */                   d[6] = set_word(d[6], (uint16_t)(d[6] + d[3]));
    /* 0x047EB6 swap d3 */                        d[3] = (d[3] << 16) | (d[3] >> 16);
    /* 0x047EB8 andi.w #$c0, d3 */                d[3] = set_word(d[3], (uint16_t)(d[3] & 0xC0u));
    /* 0x047EBC addi.w #$12, d3 */                d[3] = set_word(d[3], (uint16_t)(d[3] + 0x12u));
    /* 0x047EC0 movea.l $8(a3), a0 */             a[0] = rd32(m, a[3] + 0x8u);
    /* 0x047EC4 adda.w d6, a0 */                  a[0] = a[0] + (uint32_t)(int16_t)d[6];
    /* 0x047EC6 movea.l $c(a3), a3 */             a[3] = rd32(m, a[3] + 0xCu);
    /* 0x047ECA jmp (a3) */                       switch (a[3]) {
    case 0x029BD8u: return Gl_029BD8(m, r);
    case 0x02A04Eu: return Gl_02A04E(m, r);
    case 0x02D244u: return Gl_02D244(m, r);
    case 0x02DB44u: return Gl_02DB44(m, r);
    case 0x02DE44u: return Gl_02DE44(m, r);
    case 0x02D284u: return Gl_02D284(m, r);
    case 0x02DE84u: return Gl_02DE84(m, r);
    default: return -1;
    }

/* ROM 0x049E5C: Reset the counters in A3 and save the selector byte. */
L049E5C:
    /* 0x049E5C sf.b (a3) */                      wr8(m, a[3], 0u);
    /* 0x049E5E move.b d0, $1(a3) */              wr8(m, a[3] + 0x1u, d[0]);
    /* 0x049E62 clr.w $2(a3) */                   wr16(m, a[3] + 0x2u, 0u);
    /* 0x049E66 rts */                            a[7] += 4u;
    return 0;

/* ROM 0x049E78: Enter 049E88 with a loop count of three. */
L049E78:
    /* 0x049E78 moveq #$2, d7 */                  d[7] = 0x2u;
    /* 0x049E7A bra.b $49e88 */                   return Gl_049E88(m, r);

/* ROM 0x04B58A: Load the object coordinates for 04B590. */
L04B58A:
    /* 0x04B58A movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    return Gl_04B590(m, r);

/* ROM 0x04B638: Resolve magnitude and angle into coordinate components. */
L04B638:
    /* 0x04B638 move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x04B63A move.w d1, d3 */                  d[3] = set_word(d[3], (uint16_t)(d[1]));
    /* 0x04B63C jsr $9e4e.l */                    push_long(m, r, 0x04B642u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x04B642 muls.w d0, d1 */                  d[1] = (uint32_t)((int32_t)(int16_t)d[1] * (int32_t)(int16_t)d[0]);
    /* 0x04B644 asl.l #$2, d1 */                  d[1] = d[1] << 0x2u;
    /* 0x04B646 swap d1 */                        d[1] = (d[1] << 16) | (d[1] >> 16);
    /* 0x04B648 ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x04B64A move.b d2, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[2]);
    /* 0x04B64C jsr $9e5e.l */                    push_long(m, r, 0x04B652u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x04B652 muls.w d3, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[3]);
    /* 0x04B654 asl.l #$2, d0 */                  d[0] = d[0] << 0x2u;
    /* 0x04B656 swap d0 */                        d[0] = (d[0] << 16) | (d[0] >> 16);
    /* 0x04B658 ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x04B65A rts */                            a[7] += 4u;
    return 0;

/* Initialization at 0x06E1E4. */
L06E1E4:
    /* 0x06E1E4 move.w #$53f, $36(a4) */          wr16(m, a[4] + 0x36u, 0x53Fu);
    /* 0x06E1EA move.w #$66, $46(a4) */           wr16(m, a[4] + 0x46u, 0x66u);
    /* 0x06E1F0 move.l #$1400, d0 */              d[0] = 0x1400u;
    /* 0x06E1F6 move.l d0, $28(a4) */             wr32(m, a[4] + 0x28u, d[0]);
    /* 0x06E1FA move.l d0, $2c(a4) */             wr32(m, a[4] + 0x2Cu, d[0]);
    /* 0x06E1FE move.w #$c000, d0 */              d[0] = set_word(d[0], (uint16_t)(0xC000u));
    /* 0x06E202 move.w d0, $38(a4) */             wr16(m, a[4] + 0x38u, d[0]);
    /* 0x06E206 move.w d0, $70(a4) */             wr16(m, a[4] + 0x70u, d[0]);
    /* 0x06E20A move.w d0, $90(a4) */             wr16(m, a[4] + 0x90u, d[0]);
    /* 0x06E20E movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x06E214 movem.l d0-d2, $94(a4) */         wr32(m, a[4] + 0x94u, d[0]);
    wr32(m, a[4] + 0x94u + 4u, d[1]);
    wr32(m, a[4] + 0x94u + 8u, d[2]);
    /* 0x06E21A move.b -$7f0a(a5), d0 */          d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F0Au));
    /* 0x06E21E extb.l d0 */                      d[0] = (uint32_t)(int8_t)d[0];
    /* 0x06E220 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x06E224 move.l #$fffffb40, $1c(a4) */     wr32(m, a[4] + 0x1Cu, 0xFFFFFB40u);
    /* 0x06E22C clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);
    /* 0x06E230 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x06E232 move.b $41(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x41u));
    /* 0x06E236 ext.w d0 */                       d[0] = set_word(d[0], (uint16_t)((uint32_t)(int8_t)d[0]));
    /* 0x06E238 swap d0 */                        d[0] = (d[0] << 16) | (d[0] >> 16);
    /* 0x06E23A asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E23C move.l d0, $80(a4) */             wr32(m, a[4] + 0x80u, d[0]);
    /* 0x06E240 moveq #$2, d0 */                  d[0] = 0x2u;
    /* 0x06E242 moveq #$6, d1 */                  d[1] = 0x6u;
    /* 0x06E244 lea.l $b0(a4), a3 */              a[3] = a[4] + 0xB0u;
    /* 0x06E248 jsr $47dea.l */                   push_long(m, r, 0x06E24Eu);
    if (run_state(m, r, 0x047DEAu) < 0) return -1;
    /* 0x06E24E moveq #$3, d0 */                  d[0] = 0x3u;
    /* 0x06E250 moveq #$7, d1 */                  d[1] = 0x7u;
    /* 0x06E252 lea.l $c0(a4), a3 */              a[3] = a[4] + 0xC0u;
    /* 0x06E256 jsr $47dea.l */                   push_long(m, r, 0x06E25Cu);
    if (run_state(m, r, 0x047DEAu) < 0) return -1;
    /* 0x06E25C moveq #$3, d0 */                  d[0] = 0x3u;
    /* 0x06E25E moveq #$7, d1 */                  d[1] = 0x7u;
    /* 0x06E260 lea.l $d0(a4), a3 */              a[3] = a[4] + 0xD0u;
    /* 0x06E264 jsr $47dea.l */                   push_long(m, r, 0x06E26Au);
    if (run_state(m, r, 0x047DEAu) < 0) return -1;
    /* 0x06E26A sf.b $66(a4) */                   wr8(m, a[4] + 0x66u, 0u);
    /* 0x06E26E move.w #$1, $6a(a4) */            wr16(m, a[4] + 0x6Au, 0x1u);
    /* 0x06E274 move.l #$6e27c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E27Cu);

/* Wait for the scroll threshold selected by the object subtype. */
L06E27C:
    /* 0x06E27C moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x06E27E move.b $43(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x43u));
    /* 0x06E282 move.l $c(a16, d0.w * 4), d0 */   d[0] = rd32(m, 0x6E290u + (uint32_t)(int16_t)d[0] * 4u);
    /* 0x06E288 cmp.l -$2964(a5), d0 */           cc = (int64_t)(uint32_t)d[0] - (uint32_t)rd32(m, a[5] - 0x2964u);
    /* 0x06E28C bls.b $6e29c */                   if (cc <= 0) goto L06E29C;
    /* 0x06E28E rts */                            a[7] += 4u;
    return 0;

L06E29C:
    /* 0x06E29C move.l #$6e2a4, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E2A4u);

/* Frame or task entry at 0x06E2A4. */
L06E2A4:
    /* 0x06E2A4 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x06E2A8 addi.l #$a000, d0 */              d[0] = d[0] + 0xA000u;
    /* 0x06E2AE cmp.l $c(a4), d0 */               cc = (int64_t)(int32_t)d[0] - (int32_t)rd32(m, a[4] + 0xCu);
    /* 0x06E2B2 blt.w $6e8e2 */                   if (cc < 0) goto L06E8E2;
    /* 0x06E2B6 move.l #$6e2c4, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E2C4u);
    /* 0x06E2BE move.b #$1, $66(a4) */            wr8(m, a[4] + 0x66u, 0x1u);

/* Frame or task entry at 0x06E2C4. */
L06E2C4:
    /* 0x06E2C4 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x06E2C8 addi.l #$8000, d0 */              d[0] = d[0] + 0x8000u;
    /* 0x06E2CE cmp.l $c(a4), d0 */               cc = (int64_t)(int32_t)d[0] - (int32_t)rd32(m, a[4] + 0xCu);
    /* 0x06E2D2 blt.w $6e8e2 */                   if (cc < 0) goto L06E8E2;
    /* 0x06E2D6 move.l #$6e2e4, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E2E4u);
    /* 0x06E2DE move.b #$3, $66(a4) */            wr8(m, a[4] + 0x66u, 0x3u);

/* Frame or task entry at 0x06E2E4. */
L06E2E4:
    /* 0x06E2E4 tst.l $10(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x10u);
    /* 0x06E2E8 beq.b $6e34e */                   if (cc == 0) goto L06E34E;
    /* 0x06E2EA move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x06E2EE asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E2F0 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06E2F4 move.l #$ffffff00, d1 */          d[1] = 0xFFFFFF00u;
    /* 0x06E2FA cmpi.l #$4000, $10(a4) */         cc = (int64_t)(uint32_t)rd32(m, a[4] + 0x10u) - (uint32_t)0x4000u;
    /* 0x06E302 bhi.b $6e310 */                   if (cc > 0) goto L06E310;
    /* 0x06E304 move.w #$26, $46(a4) */           wr16(m, a[4] + 0x46u, 0x26u);
    /* 0x06E30A move.l #$c0, d1 */                d[1] = 0xC0u;

L06E310:
    /* 0x06E310 sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x06E314 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E316 add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x06E31A move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x06E31E asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E320 cmpi.l #$5c0, d0 */               cc = (int64_t)(int32_t)d[0] - (int32_t)0x5C0u;
    /* 0x06E326 ble.b $6e330 */                   if (cc <= 0) goto L06E330;
    /* 0x06E328 move.l #$5c0, d0 */               d[0] = 0x5C0u;
    /* 0x06E32E bra.b $6e33e */                   goto L06E33E;

L06E330:
    /* 0x06E330 cmpi.l #$c0, d0 */                cc = (int64_t)(int32_t)d[0] - (int32_t)0xC0u;
    /* 0x06E336 bge.b $6e33e */                   if (cc >= 0) goto L06E33E;
    /* 0x06E338 move.l #$c0, d0 */                d[0] = 0xC0u;

L06E33E:
    /* 0x06E33E neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x06E340 sub.l $20(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x20u);
    /* 0x06E344 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E346 add.l d0, $20(a4) */              wr32(m, a[4] + 0x20u, rd32(m, a[4] + 0x20u) + d[0]);
    /* 0x06E34A bra.w $6e8e2 */                   goto L06E8E2;

L06E34E:
    /* 0x06E34E move.l #$6e372, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E372u);
    /* 0x06E356 move.w #$1e, $46(a4) */           wr16(m, a[4] + 0x46u, 0x1Eu);
    /* 0x06E35C move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x06E360 lsr.w #$1, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x1u));
    /* 0x06E362 neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x06E364 addi.w #$20, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x20u));
    /* 0x06E368 move.w d0, $60(a4) */             wr16(m, a[4] + 0x60u, d[0]);
    /* 0x06E36C move.b #$1, $66(a4) */            wr8(m, a[4] + 0x66u, 0x1u);

/* Frame or task entry at 0x06E372. */
L06E372:
    /* 0x06E372 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E376 bmi.b $6e396 */                   if (cc < 0) goto L06E396;
    /* 0x06E378 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x06E37C asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x06E37E sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06E382 move.l #$80, d1 */                d[1] = 0x80u;
    /* 0x06E388 sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x06E38C asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E38E add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x06E392 bra.w $6e8e2 */                   goto L06E8E2;

L06E396:
    /* 0x06E396 move.l #$6e3b4, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E3B4u);
    /* 0x06E39E clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x06E3A2 move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x06E3A6 addq.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] + 0x1u));
    /* 0x06E3A8 lsr.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x3u));
    /* 0x06E3AA addq.w #$6, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] + 0x6u));
    /* 0x06E3AC move.w d0, $62(a4) */             wr16(m, a[4] + 0x62u, d[0]);
    /* 0x06E3B0 clr.w $60(a4) */                  wr16(m, a[4] + 0x60u, 0u);

/* Frame or task entry at 0x06E3B4. */
L06E3B4:
    /* 0x06E3B4 tst.b -$34ef(a5) */               cc = (int8_t)rd8(m, a[5] - 0x34EFu);
    /* 0x06E3B8 beq.w $6e7d8 */                   if (cc == 0) goto L06E7D8;
    /* 0x06E3BC subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E3C0 bpl.w $6e8e2 */                   if (cc >= 0) goto L06E8E2;
    /* 0x06E3C4 subq.w #$1, $62(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x62u) - 0x1u);
    wr16(m, a[4] + 0x62u, (uint32_t)cc);
    /* 0x06E3C8 bmi.b $6e438 */                   if (cc < 0) goto L06E438;
    /* 0x06E3CA move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x06E3CE addq.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] + 0x1u));
    /* 0x06E3D0 lsr.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x3u));
    /* 0x06E3D2 neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x06E3D4 addi.w #$9, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] + 0x9u));
    /* 0x06E3D8 move.w d0, $60(a4) */             wr16(m, a[4] + 0x60u, d[0]);
    /* 0x06E3DC movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x06E3E2 subi.l #$b00, d0 */               d[0] = d[0] - 0xB00u;
    /* 0x06E3E8 subi.l #$400, d1 */               d[1] = d[1] - 0x400u;
    /* 0x06E3EE move.l #$70000, d4 */             d[4] = 0x70000u;
    /* 0x06E3F4 move.w -$7f0a(a5), d5 */          d[5] = set_word(d[5], (uint16_t)(rd16(m, a[5] - 0x7F0Au)));
    /* 0x06E3F8 asr.b #$3, d5 */                  d[5] = (d[5] & 0xffffff00u) | (uint8_t)((uint32_t)((int8_t)d[5] >> 0x3u));
    /* 0x06E3FA addi.b #$b8, d5 */                d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0xB8u);
    /* 0x06E3FE lea.l $8(a4), a0 */               a[0] = a[4] + 0x8u;
    /* 0x06E402 jsr $3c830.l */                   push_long(m, r, 0x06E408u);
    if (run_state(m, r, 0x03C830u) < 0) return -1;
    /* 0x06E408 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x06E40E addi.l #$b00, d0 */               d[0] = d[0] + 0xB00u;
    /* 0x06E414 subi.l #$400, d1 */               d[1] = d[1] - 0x400u;
    /* 0x06E41A move.l #$70000, d4 */             d[4] = 0x70000u;
    /* 0x06E420 move.w -$7f08(a5), d5 */          d[5] = set_word(d[5], (uint16_t)(rd16(m, a[5] - 0x7F08u)));
    /* 0x06E424 asr.b #$3, d5 */                  d[5] = (d[5] & 0xffffff00u) | (uint8_t)((uint32_t)((int8_t)d[5] >> 0x3u));
    /* 0x06E426 addi.b #$c8, d5 */                d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0xC8u);
    /* 0x06E42A lea.l $8(a4), a0 */               a[0] = a[4] + 0x8u;
    /* 0x06E42E jsr $3c830.l */                   push_long(m, r, 0x06E434u);
    if (run_state(m, r, 0x03C830u) < 0) return -1;
    /* 0x06E434 bra.w $6e8e2 */                   goto L06E8E2;

L06E438:
    /* 0x06E438 move.l #$6e44c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E44Cu);
    /* 0x06E440 move.l #$6ece4, $6c(a4) */        wr32(m, a[4] + 0x6Cu, 0x6ECE4u);
    /* 0x06E448 clr.w $68(a4) */                  wr16(m, a[4] + 0x68u, 0u);

/* Frame or task entry at 0x06E44C. */
L06E44C:
    /* 0x06E44C subq.w #$1, $68(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x68u) - 0x1u);
    wr16(m, a[4] + 0x68u, (uint32_t)cc);
    /* 0x06E450 bpl.w $6e8e2 */                   if (cc >= 0) goto L06E8E2;
    /* 0x06E454 movea.l $6c(a4), a0 */            a[0] = rd32(m, a[4] + 0x6Cu);
    /* 0x06E458 move.w (a0)+, $68(a4) */          cc = (int16_t)(rd16(m, a[0]));
    wr16(m, a[4] + 0x68u, (uint32_t)cc);
    a[0] += 2u;
    /* 0x06E45C bmi.b $6e46a */                   if (cc < 0) goto L06E46A;
    /* 0x06E45E move.w (a0)+, $6a(a4) */          wr16(m, a[4] + 0x6Au, rd16(m, a[0]));
    a[0] += 2u;
    /* 0x06E462 move.l a0, $6c(a4) */             wr32(m, a[4] + 0x6Cu, a[0]);
    /* 0x06E466 bra.w $6e8e2 */                   goto L06E8E2;

L06E46A:
    /* 0x06E46A move.l #$6e484, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E484u);
    /* 0x06E472 clr.w $64(a4) */                  wr16(m, a[4] + 0x64u, 0u);
    /* 0x06E476 move.b -$7f0a(a5), d0 */          d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F0Au));
    /* 0x06E47A asr.b #$3, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)((uint32_t)((int8_t)d[0] >> 0x3u));
    /* 0x06E47C addi.b #$c0, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + 0xC0u);
    /* 0x06E480 move.b d0, $70(a4) */             wr8(m, a[4] + 0x70u, d[0]);

/* Frame or task entry at 0x06E484. */
L06E484:
    /* 0x06E484 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x06E488 addi.l #$3000, d0 */              d[0] = d[0] + 0x3000u;
    /* 0x06E48E cmp.l $c(a4), d0 */               cc = (int64_t)(int32_t)d[0] - (int32_t)rd32(m, a[4] + 0xCu);
    /* 0x06E492 bge.b $6e4d4 */                   if (cc >= 0) goto L06E4D4;
    /* 0x06E494 jsr $4b58a.l */                   push_long(m, r, 0x06E49Au);
    if (run_state(m, r, 0x04B58Au) < 0) return -1;
    /* 0x06E49A move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x06E49C move.w $70(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x70u)));
    /* 0x06E4A0 move.w #$180, d1 */               d[1] = set_word(d[1], (uint16_t)(0x180u));
    /* 0x06E4A4 jsr $3a982.l */                   push_long(m, r, 0x06E4AAu);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x06E4AA move.w d0, $70(a4) */             wr16(m, a[4] + 0x70u, d[0]);
    /* 0x06E4AE move.b $70(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x70u));
    /* 0x06E4B2 move.w #$280, d1 */               d[1] = set_word(d[1], (uint16_t)(0x280u));
    /* 0x06E4B6 jsr $4b638.l */                   push_long(m, r, 0x06E4BCu);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E4BC sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x06E4C0 sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x06E4C4 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E4C6 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E4C8 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x06E4CC add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x06E4D0 bra.w $6e8e2 */                   goto L06E8E2;

L06E4D4:
    /* 0x06E4D4 move.l #$6e4e2, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E4E2u);
    /* 0x06E4DC move.w #$28, $60(a4) */           wr16(m, a[4] + 0x60u, 0x28u);

/* Frame or task entry at 0x06E4E2. */
L06E4E2:
    /* 0x06E4E2 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E4E6 bmi.b $6e536 */                   if (cc < 0) goto L06E536;
    /* 0x06E4E8 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x06E4EE moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x06E4F0 move.l #$8000, d3 */              d[3] = 0x8000u;
    /* 0x06E4F6 jsr $afa4.l */                    push_long(m, r, 0x06E4FCu);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x06E4FC move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x06E4FE move.w $70(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x70u)));
    /* 0x06E502 move.w #$480, d1 */               d[1] = set_word(d[1], (uint16_t)(0x480u));
    /* 0x06E506 jsr $3a982.l */                   push_long(m, r, 0x06E50Cu);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x06E50C move.w d0, $70(a4) */             wr16(m, a[4] + 0x70u, d[0]);
    /* 0x06E510 move.b $70(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x70u));
    /* 0x06E514 move.w #$c0, d1 */                d[1] = set_word(d[1], (uint16_t)(0xC0u));
    /* 0x06E518 jsr $4b638.l */                   push_long(m, r, 0x06E51Eu);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E51E sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x06E522 sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x06E526 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E528 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E52A add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x06E52E add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x06E532 bra.w $6e8e2 */                   goto L06E8E2;

L06E536:
    /* 0x06E536 tst.b $42(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x42u);
    /* 0x06E53A beq.w $6e5da */                   if (cc == 0) goto L06E5DA;
    /* 0x06E53E bra.w $6e6d4 */                   goto L06E6D4;

L06E542:
    /* 0x06E542 move.l #$6e54a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E54Au);

/* Frame or task entry at 0x06E54A. */
L06E54A:
    /* 0x06E54A move.b #$d0, d2 */                d[2] = (d[2] & 0xffffff00u) | (uint8_t)(0xD0u);
    /* 0x06E54E cmp.b $70(a4), d2 */              cc = (int64_t)(int8_t)d[2] - (int8_t)rd8(m, a[4] + 0x70u);
    /* 0x06E552 beq.w $6e6d4 */                   if (cc == 0) goto L06E6D4;
    /* 0x06E556 move.w $70(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x70u)));
    /* 0x06E55A move.w #$400, d1 */               d[1] = set_word(d[1], (uint16_t)(0x400u));
    /* 0x06E55E jsr $3a982.l */                   push_long(m, r, 0x06E564u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x06E564 move.w d0, $70(a4) */             wr16(m, a[4] + 0x70u, d[0]);
    /* 0x06E568 move.b $70(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x70u));
    /* 0x06E56C move.w #$1c0, d1 */               d[1] = set_word(d[1], (uint16_t)(0x1C0u));
    /* 0x06E570 jsr $4b638.l */                   push_long(m, r, 0x06E576u);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E576 sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x06E57A sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x06E57E asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E580 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E582 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x06E586 add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x06E58A bra.w $6e8e2 */                   goto L06E8E2;

L06E58E:
    /* 0x06E58E move.l #$6e596, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E596u);

/* Frame or task entry at 0x06E596. */
L06E596:
    /* 0x06E596 move.b #$b0, d2 */                d[2] = (d[2] & 0xffffff00u) | (uint8_t)(0xB0u);
    /* 0x06E59A cmp.b $70(a4), d2 */              cc = (int64_t)(int8_t)d[2] - (int8_t)rd8(m, a[4] + 0x70u);
    /* 0x06E59E beq.w $6e5da */                   if (cc == 0) goto L06E5DA;
    /* 0x06E5A2 move.w $70(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x70u)));
    /* 0x06E5A6 move.w #$400, d1 */               d[1] = set_word(d[1], (uint16_t)(0x400u));
    /* 0x06E5AA jsr $3a982.l */                   push_long(m, r, 0x06E5B0u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x06E5B0 move.w d0, $70(a4) */             wr16(m, a[4] + 0x70u, d[0]);
    /* 0x06E5B4 move.b $70(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x70u));
    /* 0x06E5B8 move.w #$1c0, d1 */               d[1] = set_word(d[1], (uint16_t)(0x1C0u));
    /* 0x06E5BC jsr $4b638.l */                   push_long(m, r, 0x06E5C2u);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E5C2 sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x06E5C6 sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x06E5CA asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E5CC asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E5CE add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x06E5D2 add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x06E5D6 bra.w $6e8e2 */                   goto L06E8E2;

L06E5DA:
    /* 0x06E5DA move.l #$6e608, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E608u);
    /* 0x06E5E2 move.w #$d000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xD000u);
    /* 0x06E5E8 move.w #$2000, $70(a4) */         wr16(m, a[4] + 0x70u, 0x2000u);
    /* 0x06E5EE move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x06E5F2 lsr.w #$1, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x1u));
    /* 0x06E5F4 neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x06E5F6 addi.w #$20, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x20u));
    /* 0x06E5FA move.w d0, $60(a4) */             wr16(m, a[4] + 0x60u, d[0]);
    /* 0x06E5FE lea.l $e0(a4), a3 */              a[3] = a[4] + 0xE0u;
    /* 0x06E602 jsr $49e5c.l */                   push_long(m, r, 0x06E608u);
    if (run_state(m, r, 0x049E5Cu) < 0) return -1;

/* Frame or task entry at 0x06E608. */
L06E608:
    /* 0x06E608 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E60C bmi.b $6e640 */                   if (cc < 0) goto L06E640;
    /* 0x06E60E movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x06E614 subi.l #$1a00, d0 */              d[0] = d[0] - 0x1A00u;
    /* 0x06E61A subi.l #$2000, d1 */              d[1] = d[1] - 0x2000u;
    /* 0x06E620 lea.l $e0(a4), a3 */              a[3] = a[4] + 0xE0u;
    /* 0x06E624 jsr $49e78.l */                   push_long(m, r, 0x06E62Au);
    if (run_state(m, r, 0x049E78u) < 0) return -1;
    /* 0x06E62A movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06E630 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E632 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E634 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06E638 sub.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[1]);
    /* 0x06E63C bra.w $6e8e2 */                   goto L06E8E2;

L06E640:
    /* 0x06E640 move.l #$6e688, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E688u);
    /* 0x06E648 move.w #$c000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xC000u);
    /* 0x06E64E movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x06E654 subi.l #$1a00, d0 */              d[0] = d[0] - 0x1A00u;
    /* 0x06E65A subi.l #$2000, d1 */              d[1] = d[1] - 0x2000u;
    /* 0x06E660 moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06E662 move.b #$bc, d5 */                d[5] = (d[5] & 0xffffff00u) | (uint8_t)(0xBCu);
    /* 0x06E666 lea.l $8(a4), a0 */               a[0] = a[4] + 0x8u;
    /* 0x06E66A jsr $49c30.l */                   push_long(m, r, 0x06E670u);
    if (Gl_049C30(m, r) < 0) return -1;
    cc = d[0];
    /* 0x06E670 beq.w $6e7ca */                   if (cc == 0) goto L06E7CA;
    /* 0x06E674 move.l #$280, $18(a4) */          wr32(m, a[4] + 0x18u, 0x280u);
    /* 0x06E67C move.l #$980, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x980u);
    /* 0x06E684 bra.w $6e8e2 */                   goto L06E8E2;

/* Frame or task entry at 0x06E688. */
L06E688:
    /* 0x06E688 move.l #$6e6a6, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E6A6u);
    /* 0x06E690 move.l #$100, $18(a4) */          wr32(m, a[4] + 0x18u, 0x100u);
    /* 0x06E698 move.l #$2c0, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x2C0u);
    /* 0x06E6A0 move.w #$14, $60(a4) */           wr16(m, a[4] + 0x60u, 0x14u);

/* Frame or task entry at 0x06E6A6. */
L06E6A6:
    /* 0x06E6A6 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E6AA bmi.b $6e6c2 */                   if (cc < 0) goto L06E6C2;
    /* 0x06E6AC movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06E6B2 asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x06E6B4 asr.l #$3, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x3u);
    /* 0x06E6B6 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06E6BA sub.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[1]);
    /* 0x06E6BE bra.w $6e8e2 */                   goto L06E8E2;

L06E6C2:
    /* 0x06E6C2 addq.w #$1, $64(a4) */            wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x1u);
    /* 0x06E6C6 cmpi.w #$2, $64(a4) */            cc = (int64_t)(uint16_t)rd16(m, a[4] + 0x64u) - (uint16_t)0x2u;
    /* 0x06E6CC bcs.w $6e542 */                   if (cc < 0) goto L06E542;
    /* 0x06E6D0 bra.w $6e7ca */                   goto L06E7CA;

L06E6D4:
    /* 0x06E6D4 move.l #$6e702, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E702u);
    /* 0x06E6DC move.w #$b000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xB000u);
    /* 0x06E6E2 move.w #$6000, $70(a4) */         wr16(m, a[4] + 0x70u, 0x6000u);
    /* 0x06E6E8 move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x06E6EC lsr.w #$1, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x1u));
    /* 0x06E6EE neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x06E6F0 addi.w #$20, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x20u));
    /* 0x06E6F4 move.w d0, $60(a4) */             wr16(m, a[4] + 0x60u, d[0]);
    /* 0x06E6F8 lea.l $e0(a4), a3 */              a[3] = a[4] + 0xE0u;
    /* 0x06E6FC jsr $49e5c.l */                   push_long(m, r, 0x06E702u);
    if (run_state(m, r, 0x049E5Cu) < 0) return -1;

/* Frame or task entry at 0x06E702. */
L06E702:
    /* 0x06E702 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E706 bmi.b $6e73a */                   if (cc < 0) goto L06E73A;
    /* 0x06E708 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x06E70E addi.l #$1a00, d0 */              d[0] = d[0] + 0x1A00u;
    /* 0x06E714 subi.l #$2000, d1 */              d[1] = d[1] - 0x2000u;
    /* 0x06E71A lea.l $e0(a4), a3 */              a[3] = a[4] + 0xE0u;
    /* 0x06E71E jsr $49e78.l */                   push_long(m, r, 0x06E724u);
    if (run_state(m, r, 0x049E78u) < 0) return -1;
    /* 0x06E724 movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06E72A asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x06E72C asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E72E sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06E732 sub.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[1]);
    /* 0x06E736 bra.w $6e8e2 */                   goto L06E8E2;

L06E73A:
    /* 0x06E73A move.l #$6e782, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E782u);
    /* 0x06E742 move.w #$c000, $38(a4) */         wr16(m, a[4] + 0x38u, 0xC000u);
    /* 0x06E748 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x06E74E addi.l #$1a00, d0 */              d[0] = d[0] + 0x1A00u;
    /* 0x06E754 subi.l #$2000, d1 */              d[1] = d[1] - 0x2000u;
    /* 0x06E75A moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06E75C move.b #$c4, d5 */                d[5] = (d[5] & 0xffffff00u) | (uint8_t)(0xC4u);
    /* 0x06E760 lea.l $8(a4), a0 */               a[0] = a[4] + 0x8u;
    /* 0x06E764 jsr $49c30.l */                   push_long(m, r, 0x06E76Au);
    if (Gl_049C30(m, r) < 0) return -1;
    cc = d[0];
    /* 0x06E76A beq.w $6e7ca */                   if (cc == 0) goto L06E7CA;
    /* 0x06E76E move.l #$fffffd80, $18(a4) */     wr32(m, a[4] + 0x18u, 0xFFFFFD80u);
    /* 0x06E776 move.l #$980, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x980u);
    /* 0x06E77E bra.w $6e8e2 */                   goto L06E8E2;

/* Frame or task entry at 0x06E782. */
L06E782:
    /* 0x06E782 move.l #$6e7a0, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E7A0u);
    /* 0x06E78A move.l #$ffffff00, $18(a4) */     wr32(m, a[4] + 0x18u, 0xFFFFFF00u);
    /* 0x06E792 move.l #$2c0, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x2C0u);
    /* 0x06E79A move.w #$14, $60(a4) */           wr16(m, a[4] + 0x60u, 0x14u);

/* Frame or task entry at 0x06E7A0. */
L06E7A0:
    /* 0x06E7A0 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E7A4 bmi.b $6e7bc */                   if (cc < 0) goto L06E7BC;
    /* 0x06E7A6 movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06E7AC asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x06E7AE asr.l #$3, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x3u);
    /* 0x06E7B0 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06E7B4 sub.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[1]);
    /* 0x06E7B8 bra.w $6e8e2 */                   goto L06E8E2;

L06E7BC:
    /* 0x06E7BC addq.w #$1, $64(a4) */            wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x1u);
    /* 0x06E7C0 cmpi.w #$2, $64(a4) */            cc = (int64_t)(uint16_t)rd16(m, a[4] + 0x64u) - (uint16_t)0x2u;
    /* 0x06E7C6 bcs.w $6e58e */                   if (cc < 0) goto L06E58E;

L06E7CA:
    /* 0x06E7CA move.l #$6ecfa, $6c(a4) */        wr32(m, a[4] + 0x6Cu, 0x6ECFAu);
    /* 0x06E7D2 clr.w $68(a4) */                  wr16(m, a[4] + 0x68u, 0u);
    /* 0x06E7D6 bra.b $6e7de */                   goto L06E7DE;

L06E7D8:
    /* 0x06E7D8 move.w #$ffff, $68(a4) */         wr16(m, a[4] + 0x68u, 0xFFFFu);

L06E7DE:
    /* 0x06E7DE move.l #$6e7f6, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E7F6u);
    /* 0x06E7E6 move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x06E7EA lsr.w #$1, d0 */                  d[0] = set_word(d[0], (uint16_t)((uint16_t)d[0] >> 0x1u));
    /* 0x06E7EC neg.w d0 */                       d[0] = set_word(d[0], (uint16_t)(0u - d[0]));
    /* 0x06E7EE addi.w #$12, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x12u));
    /* 0x06E7F2 move.w d0, $60(a4) */             wr16(m, a[4] + 0x60u, d[0]);

/* Frame or task entry at 0x06E7F6. */
L06E7F6:
    /* 0x06E7F6 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E7FA bmi.b $6e814 */                   if (cc < 0) goto L06E814;
    /* 0x06E7FC move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x06E800 asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x06E802 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06E806 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x06E80A asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06E80C sub.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[1]);
    /* 0x06E810 bra.w $6e8c4 */                   goto L06E8C4;

L06E814:
    /* 0x06E814 move.l #$6e846, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E846u);
    /* 0x06E81C sf.b $66(a4) */                   wr8(m, a[4] + 0x66u, 0u);
    /* 0x06E820 move.b -$7f0a(a5), d0 */          d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F0Au));
    /* 0x06E824 asr.b #$3, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)((uint32_t)((int8_t)d[0] >> 0x3u));
    /* 0x06E826 addi.b #$c0, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + 0xC0u);
    /* 0x06E82A move.b d0, $64(a4) */             wr8(m, a[4] + 0x64u, d[0]);
    /* 0x06E82E clr.w $70(a4) */                  wr16(m, a[4] + 0x70u, 0u);
    /* 0x06E832 move.b -$7f09(a5), d0 */          d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F09u));
    /* 0x06E836 asr.b #$4, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)((uint32_t)((int8_t)d[0] >> 0x4u));
    /* 0x06E838 addi.b #$c0, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + 0xC0u);
    /* 0x06E83C move.b d0, $70(a4) */             wr8(m, a[4] + 0x70u, d[0]);
    /* 0x06E840 move.w #$e, $60(a4) */            wr16(m, a[4] + 0x60u, 0xEu);

/* Frame or task entry at 0x06E846. */
L06E846:
    /* 0x06E846 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06E84A bmi.b $6e862 */                   if (cc < 0) goto L06E862;
    /* 0x06E84C move.b $70(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x70u));
    /* 0x06E850 move.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(0x100u));
    /* 0x06E854 jsr $4b638.l */                   push_long(m, r, 0x06E85Au);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E85A movem.l d0-d1, $74(a4) */         wr32(m, a[4] + 0x74u, d[0]);
    wr32(m, a[4] + 0x74u + 4u, d[1]);
    /* 0x06E860 bra.b $6e87e */                   goto L06E87E;

L06E862:
    /* 0x06E862 move.l #$6e86a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6E86Au);

/* Frame or task entry at 0x06E86A. */
L06E86A:
    /* 0x06E86A move.b $70(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x70u));
    /* 0x06E86E move.w #$700, d1 */               d[1] = set_word(d[1], (uint16_t)(0x700u));
    /* 0x06E872 jsr $4b638.l */                   push_long(m, r, 0x06E878u);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E878 movem.l d0-d1, $74(a4) */         wr32(m, a[4] + 0x74u, d[0]);
    wr32(m, a[4] + 0x74u + 4u, d[1]);

L06E87E:
    /* 0x06E87E move.w $70(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x70u)));
    /* 0x06E882 move.w #$30, d1 */                d[1] = set_word(d[1], (uint16_t)(0x30u));
    /* 0x06E886 move.b $64(a4), d2 */             d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x64u));
    /* 0x06E88A jsr $3a982.l */                   push_long(m, r, 0x06E890u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x06E890 move.w d0, $70(a4) */             wr16(m, a[4] + 0x70u, d[0]);
    /* 0x06E894 movem.l $74(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x74u);
    d[1] = rd32(m, a[4] + 0x74u + 4u);
    /* 0x06E89A sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x06E89E sub.l $1c(a4), d1 */              d[1] = d[1] - rd32(m, a[4] + 0x1Cu);
    /* 0x06E8A2 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x06E8A4 asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x06E8A6 add.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[0]);
    /* 0x06E8AA add.l d1, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[1]);
    /* 0x06E8AE move.w $38(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x38u)));
    /* 0x06E8B2 move.w #$1c0, d1 */               d[1] = set_word(d[1], (uint16_t)(0x1C0u));
    /* 0x06E8B6 move.b #$c0, d2 */                d[2] = (d[2] & 0xffffff00u) | (uint8_t)(0xC0u);
    /* 0x06E8BA jsr $3a982.l */                   push_long(m, r, 0x06E8C0u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x06E8C0 move.w d0, $38(a4) */             wr16(m, a[4] + 0x38u, d[0]);

L06E8C4:
    /* 0x06E8C4 tst.w $68(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x68u);
    /* 0x06E8C8 bmi.b $6e8e2 */                   if (cc < 0) goto L06E8E2;
    /* 0x06E8CA subq.w #$1, $68(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x68u) - 0x1u);
    wr16(m, a[4] + 0x68u, (uint32_t)cc);
    /* 0x06E8CE bpl.b $6e8e2 */                   if (cc >= 0) goto L06E8E2;
    /* 0x06E8D0 movea.l $6c(a4), a0 */            a[0] = rd32(m, a[4] + 0x6Cu);
    /* 0x06E8D4 move.w (a0)+, $68(a4) */          cc = (int16_t)(rd16(m, a[0]));
    wr16(m, a[4] + 0x68u, (uint32_t)cc);
    a[0] += 2u;
    /* 0x06E8D8 bmi.b $6e8e2 */                   if (cc < 0) goto L06E8E2;
    /* 0x06E8DA move.w (a0)+, $6a(a4) */          wr16(m, a[4] + 0x6Au, rd16(m, a[0]));
    a[0] += 2u;
    /* 0x06E8DE move.l a0, $6c(a4) */             wr32(m, a[4] + 0x6Cu, a[0]);

L06E8E2:
    /* 0x06E8E2 movem.l $18(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    d[2] = rd32(m, a[4] + 0x18u + 8u);
    /* 0x06E8E8 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x06E8EC add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x06E8F0 add.l d2, $10(a4) */              cc = (int32_t)(rd32(m, a[4] + 0x10u) + d[2]);
    wr32(m, a[4] + 0x10u, (uint32_t)cc);
    /* 0x06E8F4 bpl.b $6e8fe */                   if (cc >= 0) goto L06E8FE;
    /* 0x06E8F6 clr.l $10(a4) */                  wr32(m, a[4] + 0x10u, 0u);
    /* 0x06E8FA clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);

L06E8FE:
    /* 0x06E8FE move.l $10(a4), $9c(a4) */        wr32(m, a[4] + 0x9Cu, rd32(m, a[4] + 0x10u));
    /* 0x06E904 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x06E906 moveq #$0, d1 */                  d[1] = 0x0u;
    /* 0x06E908 move.l $94(a4), d2 */             d[2] = rd32(m, a[4] + 0x94u);
    /* 0x06E90C sub.l $8(a4), d2 */               d[2] = d[2] - rd32(m, a[4] + 0x8u);
    /* 0x06E910 move.l $98(a4), d3 */             d[3] = rd32(m, a[4] + 0x98u);
    /* 0x06E914 sub.l $c(a4), d3 */               d[3] = d[3] - rd32(m, a[4] + 0xCu);
    /* 0x06E918 jsr $a6ea.l */                    push_long(m, r, 0x06E91Eu);
    if (Gl_00A6EA(m, r) < 0) return -1;
    /* 0x06E91E cmpi.w #$100, d1 */               cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x100u;
    /* 0x06E922 bls.b $6e960 */                   if (cc <= 0) goto L06E960;
    /* 0x06E924 cmpi.w #$500, d1 */               cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x500u;
    /* 0x06E928 bcc.b $6e946 */                   if (cc >= 0) goto L06E946;
    /* 0x06E92A lsr.w #$2, d1 */                  d[1] = set_word(d[1], (uint16_t)((uint16_t)d[1] >> 0x2u));
    /* 0x06E92C cmpi.w #$80, d1 */                cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x80u;
    /* 0x06E930 bcc.b $6e936 */                   if (cc >= 0) goto L06E936;
    /* 0x06E932 move.w #$80, d1 */                d[1] = set_word(d[1], (uint16_t)(0x80u));

L06E936:
    /* 0x06E936 jsr $4b638.l */                   push_long(m, r, 0x06E93Cu);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E93C sub.l d0, $94(a4) */              wr32(m, a[4] + 0x94u, rd32(m, a[4] + 0x94u) - d[0]);
    /* 0x06E940 sub.l d1, $98(a4) */              wr32(m, a[4] + 0x98u, rd32(m, a[4] + 0x98u) - d[1]);
    /* 0x06E944 bra.b $6e96c */                   goto L06E96C;

L06E946:
    /* 0x06E946 move.w #$400, d1 */               d[1] = set_word(d[1], (uint16_t)(0x400u));
    /* 0x06E94A jsr $4b638.l */                   push_long(m, r, 0x06E950u);
    if (run_state(m, r, 0x04B638u) < 0) return -1;
    /* 0x06E950 add.l $8(a4), d0 */               d[0] = d[0] + rd32(m, a[4] + 0x8u);
    /* 0x06E954 add.l $c(a4), d1 */               d[1] = d[1] + rd32(m, a[4] + 0xCu);
    /* 0x06E958 movem.l d0-d1, $94(a4) */         wr32(m, a[4] + 0x94u, d[0]);
    wr32(m, a[4] + 0x94u + 4u, d[1]);
    /* 0x06E95E bra.b $6e96c */                   goto L06E96C;

L06E960:
    /* 0x06E960 move.l $8(a4), $94(a4) */         wr32(m, a[4] + 0x94u, rd32(m, a[4] + 0x8u));
    /* 0x06E966 move.l $c(a4), $98(a4) */         wr32(m, a[4] + 0x98u, rd32(m, a[4] + 0xCu));

L06E96C:
    /* 0x06E96C tst.l $10(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x10u);
    /* 0x06E970 bne.b $6e99c */                   if (cc != 0) goto L06E99C;
    /* 0x06E972 jsr $25632.l */                   push_long(m, r, 0x06E978u);
    if (Gl_025632(m, r) < 0) return -1;
    /* 0x06E978 move.w d1, d0 */                  cc = (int16_t)(d[1]);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x06E97A beq.b $6e99c */                   if (cc == 0) goto L06E99C;
    /* 0x06E97C andi.w #$3fff, d0 */              d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3FFFu));
    /* 0x06E980 move.w d0, d2 */                  d[2] = set_word(d[2], (uint16_t)(d[0]));
    /* 0x06E982 lsr.w #$2, d2 */                  d[2] = set_word(d[2], (uint16_t)((uint16_t)d[2] >> 0x2u));
    /* 0x06E984 add.w d0, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[0]));
    /* 0x06E986 sub.w d2, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] - d[2]));
    /* 0x06E988 sub.w d0, $36(a4) */              cc = (int16_t)(rd16(m, a[4] + 0x36u) - d[0]);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x06E98C bmi.w $6ea90 */                   if (cc < 0) goto L06EA90;
    /* 0x06E990 tst.w $3a(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x3Au);
    /* 0x06E994 bpl.b $6e99c */                   if (cc >= 0) goto L06E99C;
    /* 0x06E996 move.w #$1, $3a(a4) */            wr16(m, a[4] + 0x3Au, 0x1u);

L06E99C:
    /* 0x06E99C jsr $307f4.l */                   push_long(m, r, 0x06E9A2u);
    if (run_state(m, r, 0x0307F4u) < 0) return -1;
    cc = (uint16_t)d[1];
    /* 0x06E9A2 beq.b $6e9be */                   if (cc == 0) goto L06E9BE;
    /* 0x06E9A4 move.w d1, d0 */                  d[0] = set_word(d[0], (uint16_t)(d[1]));
    /* 0x06E9A6 andi.w #$3fff, d0 */              d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3FFFu));
    /* 0x06E9AA sub.w d0, $36(a4) */              cc = (int16_t)(rd16(m, a[4] + 0x36u) - d[0]);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x06E9AE bmi.w $6ea90 */                   if (cc < 0) goto L06EA90;
    /* 0x06E9B2 tst.w $3a(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x3Au);
    /* 0x06E9B6 bpl.b $6e9be */                   if (cc >= 0) goto L06E9BE;
    /* 0x06E9B8 move.w #$1, $3a(a4) */            wr16(m, a[4] + 0x3Au, 0x1u);

L06E9BE:
    /* 0x06E9BE move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x06E9C2 tst.w $3a(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x3Au);
    /* 0x06E9C6 bmi.b $6e9d6 */                   if (cc < 0) goto L06E9D6;
    /* 0x06E9C8 subq.w #$1, $3a(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x3Au) - 0x1u);
    wr16(m, a[4] + 0x3Au, (uint32_t)cc);
    /* 0x06E9CC bmi.b $6e9d6 */                   if (cc < 0) goto L06E9D6;
    /* 0x06E9CE andi.w #$c0, d3 */                d[3] = set_word(d[3], (uint16_t)(d[3] & 0xC0u));
    /* 0x06E9D2 addi.w #$2, d3 */                 d[3] = set_word(d[3], (uint16_t)(d[3] + 0x2u));

L06E9D6:
    /* 0x06E9D6 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x06E9DC move.w $6a(a4), d5 */             cc = (int16_t)(rd16(m, a[4] + 0x6Au));
    d[5] = set_word(d[5], (uint16_t)((uint32_t)cc));
    /* 0x06E9E0 bne.b $6e9f4 */                   if (cc != 0) goto L06E9F4;
    /* 0x06E9E2 move.b $38(a4), d5 */             d[5] = (d[5] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x06E9E6 addi.b #$8, d5 */                 d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0x8u);
    /* 0x06E9EA lsr.w #$4, d5 */                  d[5] = set_word(d[5], (uint16_t)((uint16_t)d[5] >> 0x4u));
    /* 0x06E9EC lea.l $c3be6.l, a0 */             a[0] = 0xC3BE6u;
    /* 0x06E9F2 bra.b $6e9fc */                   goto L06E9FC;

L06E9F4:
    /* 0x06E9F4 subq.w #$1, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] - 0x1u));
    /* 0x06E9F6 lea.l $c3ca6.l, a0 */             a[0] = 0xC3CA6u;

L06E9FC:
    /* 0x06E9FC tst.l d2 */                       cc = (int32_t)d[2];
    /* 0x06E9FE bne.b $6ea0a */                   if (cc != 0) goto L06EA0A;
    /* 0x06EA00 jsr $2db44.l */                   push_long(m, r, 0x06EA06u);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x06EA06 moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06EA08 bra.b $6ea10 */                   goto L06EA10;

L06EA0A:
    /* 0x06EA0A jsr $29bd8.l */                   push_long(m, r, 0x06EA10u);
    if (Gl_029BD8(m, r) < 0) return -1;

L06EA10:
    /* 0x06EA10 movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x06EA16 move.b d4, $44(a4) */             wr8(m, a[4] + 0x44u, d[4]);
    /* 0x06EA1A movem.l $94(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x94u);
    d[1] = rd32(m, a[4] + 0x94u + 4u);
    d[2] = rd32(m, a[4] + 0x94u + 8u);
    /* 0x06EA20 moveq #$0, d5 */                  d[5] = 0x0u;
    /* 0x06EA22 move.b $90(a4), d5 */             d[5] = (d[5] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x90u));
    /* 0x06EA26 addi.b #$8, d5 */                 d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0x8u);
    /* 0x06EA2A lsr.w #$4, d5 */                  d[5] = set_word(d[5], (uint16_t)((uint16_t)d[5] >> 0x4u));
    /* 0x06EA2C lea.l $c3c46.l, a0 */             a[0] = 0xC3C46u;
    /* 0x06EA32 tst.l d2 */                       cc = (int32_t)d[2];
    /* 0x06EA34 bne.b $6ea3e */                   if (cc != 0) goto L06EA3E;
    /* 0x06EA36 jsr $2db44.l */                   push_long(m, r, 0x06EA3Cu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x06EA3C bra.b $6ea4a */                   goto L06EA4A;

L06EA3E:
    /* 0x06EA3E addi.l #$100, d2 */               d[2] = d[2] + 0x100u;
    /* 0x06EA44 jsr $29bd8.l */                   push_long(m, r, 0x06EA4Au);
    if (Gl_029BD8(m, r) < 0) return -1;

L06EA4A:
    /* 0x06EA4A jsr $6ed10(pc) */                 push_long(m, r, 0x06EA4Eu);
    if (run_state(m, r, 0x06ED10u) < 0) return -1;
    /* 0x06EA4E movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x06EA54 addi.w #$120, d0 */               d[0] = set_word(d[0], (uint16_t)(d[0] + 0x120u));
    /* 0x06EA58 cmpi.w #$240, d0 */               cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x240u;
    /* 0x06EA5C bhi.b $6ea68 */                   if (cc > 0) goto L06EA68;
    /* 0x06EA5E addi.w #$110, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x110u));
    /* 0x06EA62 cmpi.w #$220, d1 */               cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x220u;
    /* 0x06EA66 bls.b $6ea72 */                   if (cc <= 0) goto L06EA72;

L06EA68:
    /* 0x06EA68 jsr $30880.l */                   push_long(m, r, 0x06EA6Eu);
    if (run_state(m, r, 0x030880u) < 0) return -1;
    /* 0x06EA6E clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x06EA70 rts */                            a[7] += 4u;
    return 0;

L06EA72:
    /* 0x06EA72 tst.w $36(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x36u);
    /* 0x06EA76 bmi.b $6ea8e */                   if (cc < 0) goto L06EA8E;
    /* 0x06EA78 tst.l $10(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x10u);
    /* 0x06EA7C beq.l $30738 */                   if (cc == 0) return Gl_030738(m, r);
    /* 0x06EA82 moveq #$6, d2 */                  d[2] = 0x6u;
    /* 0x06EA84 move.b $44(a4), d4 */             d[4] = (d[4] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x44u));
    /* 0x06EA88 jmp $3058a.l */                   return Gl_03058A(m, r);

L06EA8E:
    /* 0x06EA8E rts */                            a[7] += 4u;
    return 0;

L06EA90:
    /* 0x06EA90 move.l #$1500, d0 */              d[0] = 0x1500u;
    /* 0x06EA96 jsr $1f24.l */                    push_long(m, r, 0x06EA9Cu);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x06EA9C jsr $30880.l */                   push_long(m, r, 0x06EAA2u);
    if (run_state(m, r, 0x030880u) < 0) return -1;
    /* 0x06EAA2 addq.w #$4, -$4732(a5) */         wr16(m, a[5] - 0x4732u, rd16(m, a[5] - 0x4732u) + 0x4u);
    /* 0x06EAA6 sf.b $66(a4) */                   wr8(m, a[4] + 0x66u, 0u);
    /* 0x06EAAA move.b #$c0, $38(a4) */           wr8(m, a[4] + 0x38u, 0xC0u);
    /* 0x06EAB0 cmpi.l #$380, $1c(a4) */          cc = (int64_t)(int32_t)rd32(m, a[4] + 0x1Cu) - (int32_t)0x380u;
    /* 0x06EAB8 blt.b $6eac2 */                   if (cc < 0) goto L06EAC2;
    /* 0x06EABA move.l #$380, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x380u);

L06EAC2:
    /* 0x06EAC2 addi.l #$100, $9c(a4) */          wr32(m, a[4] + 0x9Cu, rd32(m, a[4] + 0x9Cu) + 0x100u);
    /* 0x06EACA move.l #$60, $a8(a4) */           wr32(m, a[4] + 0xA8u, 0x60u);
    /* 0x06EAD2 movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06EAD8 asr.l #$2, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x2u);
    /* 0x06EADA asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x06EADC move.b -$7f0a(a5), d2 */          d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F0Au));
    /* 0x06EAE0 ext.w d2 */                       d[2] = set_word(d[2], (uint16_t)((uint32_t)(int8_t)d[2]));
    /* 0x06EAE2 ext.l d2 */                       d[2] = (uint32_t)(int16_t)d[2];
    /* 0x06EAE4 add.l d2, d0 */                   d[0] = d[0] + d[2];
    /* 0x06EAE6 move.l d0, $a0(a4) */             wr32(m, a[4] + 0xA0u, d[0]);
    /* 0x06EAEA move.b -$7f09(a5), d2 */          d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F09u));
    /* 0x06EAEE ext.w d2 */                       d[2] = set_word(d[2], (uint16_t)((uint32_t)(int8_t)d[2]));
    /* 0x06EAF0 ext.l d2 */                       d[2] = (uint32_t)(int16_t)d[2];
    /* 0x06EAF2 add.l d2, d1 */                   d[1] = d[1] + d[2];
    /* 0x06EAF4 move.l d1, $a4(a4) */             wr32(m, a[4] + 0xA4u, d[1]);
    /* 0x06EAF8 move.b -$7f08(a5), d2 */          d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F08u));
    /* 0x06EAFC ext.w d2 */                       d[2] = set_word(d[2], (uint16_t)((uint32_t)(int8_t)d[2]));
    /* 0x06EAFE ext.l d2 */                       d[2] = (uint32_t)(int16_t)d[2];
    /* 0x06EB00 add.l d2, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) + d[2]);
    /* 0x06EB04 move.b -$7f07(a5), d2 */          d[2] = (d[2] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F07u));
    /* 0x06EB08 ext.w d2 */                       d[2] = set_word(d[2], (uint16_t)((uint32_t)(int8_t)d[2]));
    /* 0x06EB0A ext.l d2 */                       d[2] = (uint32_t)(int16_t)d[2];
    /* 0x06EB0C add.l d2, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[2]);
    /* 0x06EB10 move.l #$6eb56, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6EB56u);
    /* 0x06EB18 move.w #$a, $64(a4) */            wr16(m, a[4] + 0x64u, 0xAu);
    /* 0x06EB1E move.w #$5, $60(a4) */            wr16(m, a[4] + 0x60u, 0x5u);
    /* 0x06EB24 move.w #$31, -(a7) */             push_word(m, r, 0x31u);
    /* 0x06EB28 jsr $b562a.l */                   push_long(m, r, 0x06EB2Eu);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x06EB2E addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x06EB30 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x06EB36 addi.l #$100, d2 */               d[2] = d[2] + 0x100u;
    /* 0x06EB3C moveq #$47, d3 */                 d[3] = 0x47u;
    /* 0x06EB3E moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06EB40 jsr $3a606.l */                   push_long(m, r, 0x06EB46u);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x06EB46 beq.b $6eb56 */                   if (cc == 0) goto L06EB56;
    /* 0x06EB48 movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06EB4E clr.l d2 */                       d[2] = 0u;
    /* 0x06EB50 movem.l d0-d2, $18(a1) */         wr32(m, a[1] + 0x18u, d[0]);
    wr32(m, a[1] + 0x18u + 4u, d[1]);
    wr32(m, a[1] + 0x18u + 8u, d[2]);

/* Frame or task entry at 0x06EB56. */
L06EB56:
    /* 0x06EB56 subq.w #$1, $60(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x60u) - 0x1u);
    wr16(m, a[4] + 0x60u, (uint32_t)cc);
    /* 0x06EB5A bpl.w $6ec30 */                   if (cc >= 0) goto L06EC30;
    /* 0x06EB5E subq.w #$1, $64(a4) */            cc = (int16_t)(rd16(m, a[4] + 0x64u) - 0x1u);
    wr16(m, a[4] + 0x64u, (uint32_t)cc);
    /* 0x06EB62 bmi.w $6ec94 */                   if (cc < 0) goto L06EC94;
    /* 0x06EB66 move.b -$7f0a(a5), d0 */          d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F0Au));
    /* 0x06EB6A andi.w #$1, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] & 0x1u));
    /* 0x06EB6E addq.w #$2, d0 */                 d[0] = set_word(d[0], (uint16_t)(d[0] + 0x2u));
    /* 0x06EB70 move.w d0, $60(a4) */             wr16(m, a[4] + 0x60u, d[0]);
    /* 0x06EB74 move.w #$31, -(a7) */             push_word(m, r, 0x31u);
    /* 0x06EB78 jsr $b562a.l */                   push_long(m, r, 0x06EB7Eu);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x06EB7E addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x06EB80 move.w -$7f0a(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x7F0Au)));
    /* 0x06EB84 ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x06EB86 move.l d0, d2 */                  d[2] = d[0];
    /* 0x06EB88 asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x06EB8A asr.l #$4, d2 */                  d[2] = (uint32_t)((int32_t)d[2] >> 0x4u);
    /* 0x06EB8C add.l d2, d0 */                   d[0] = d[0] + d[2];
    /* 0x06EB8E add.l $8(a4), d0 */               d[0] = d[0] + rd32(m, a[4] + 0x8u);
    /* 0x06EB92 move.w -$7f08(a5), d1 */          d[1] = set_word(d[1], (uint16_t)(rd16(m, a[5] - 0x7F08u)));
    /* 0x06EB96 ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x06EB98 asr.l #$3, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x3u);
    /* 0x06EB9A add.l $c(a4), d1 */               d[1] = d[1] + rd32(m, a[4] + 0xCu);
    /* 0x06EB9E moveq #$3e, d3 */                 d[3] = 0x3Eu;
    /* 0x06EBA0 move.l $10(a4), d2 */             cc = (int32_t)(rd32(m, a[4] + 0x10u));
    d[2] = (uint32_t)cc;
    /* 0x06EBA4 beq.b $6ebb0 */                   if (cc == 0) goto L06EBB0;
    /* 0x06EBA6 subi.l #$100, d2 */               d[2] = d[2] - 0x100u;
    /* 0x06EBAC moveq #$4e, d3 */                 d[3] = 0x4Eu;
    /* 0x06EBAE moveq #$0, d4 */                  d[4] = 0x0u;

L06EBB0:
    /* 0x06EBB0 jsr $3a606.l */                   push_long(m, r, 0x06EBB6u);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x06EBB6 beq.b $6ebce */                   if (cc == 0) goto L06EBCE;
    /* 0x06EBB8 movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06EBBE neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x06EBC0 neg.l d1 */                       d[1] = 0u - d[1];
    /* 0x06EBC2 asr.l #$2, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x2u);
    /* 0x06EBC4 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x06EBC6 clr.l d2 */                       d[2] = 0u;
    /* 0x06EBC8 movem.l d0-d2, $18(a1) */         wr32(m, a[1] + 0x18u, d[0]);
    wr32(m, a[1] + 0x18u + 4u, d[1]);
    wr32(m, a[1] + 0x18u + 8u, d[2]);

L06EBCE:
    /* 0x06EBCE btst.b #$0, $65(a4) */            cc = rd8(m, a[4] + 0x65u) & (1u << (0x0u & 7u));
    /* 0x06EBD4 bne.w $6ec30 */                   if (cc != 0) goto L06EC30;
    /* 0x06EBD8 move.l #$6ebe4, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6EBE4u);
    /* 0x06EBE0 bra.w $6ec30 */                   goto L06EC30;

/* Frame or task entry at 0x06EBE4. */
L06EBE4:
    /* 0x06EBE4 move.w -$7f0a(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x7F0Au)));
    /* 0x06EBE8 ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x06EBEA asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x06EBEC add.l $94(a4), d0 */              d[0] = d[0] + rd32(m, a[4] + 0x94u);
    /* 0x06EBF0 move.w -$7f08(a5), d1 */          d[1] = set_word(d[1], (uint16_t)(rd16(m, a[5] - 0x7F08u)));
    /* 0x06EBF4 ext.l d1 */                       d[1] = (uint32_t)(int16_t)d[1];
    /* 0x06EBF6 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x06EBF8 add.l $98(a4), d1 */              d[1] = d[1] + rd32(m, a[4] + 0x98u);
    /* 0x06EBFC move.l $9c(a4), d2 */             d[2] = rd32(m, a[4] + 0x9Cu);
    /* 0x06EC00 subi.l #$100, d2 */               d[2] = d[2] - 0x100u;
    /* 0x06EC06 moveq #$4e, d3 */                 d[3] = 0x4Eu;
    /* 0x06EC08 moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06EC0A jsr $3a606.l */                   push_long(m, r, 0x06EC10u);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x06EC10 beq.b $6ec28 */                   if (cc == 0) goto L06EC28;
    /* 0x06EC12 movem.l $a0(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0xA0u);
    d[1] = rd32(m, a[4] + 0xA0u + 4u);
    /* 0x06EC18 neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x06EC1A neg.l d1 */                       d[1] = 0u - d[1];
    /* 0x06EC1C asr.l #$2, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x2u);
    /* 0x06EC1E asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x06EC20 moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x06EC22 movem.l d0-d2, $18(a1) */         wr32(m, a[1] + 0x18u, d[0]);
    wr32(m, a[1] + 0x18u + 4u, d[1]);
    wr32(m, a[1] + 0x18u + 8u, d[2]);

L06EC28:
    /* 0x06EC28 move.l #$6eb56, $4(a4) */         wr32(m, a[4] + 0x4u, 0x6EB56u);

L06EC30:
    /* 0x06EC30 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x06EC34 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x06EC36 sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x06EC3A move.l -$294c(a5), d0 */          d[0] = rd32(m, a[5] - 0x294Cu);
    /* 0x06EC3E asr.l #$2, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x2u);
    /* 0x06EC40 move.l d0, d1 */                  d[1] = d[0];
    /* 0x06EC42 asr.l #$1, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x1u);
    /* 0x06EC44 add.l d1, d0 */                   d[0] = d[0] + d[1];
    /* 0x06EC46 sub.l $1c(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x1Cu);
    /* 0x06EC4A asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x06EC4C add.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) + d[0]);
    /* 0x06EC50 move.l $a0(a4), d0 */             d[0] = rd32(m, a[4] + 0xA0u);
    /* 0x06EC54 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x06EC56 sub.l d0, $a0(a4) */              wr32(m, a[4] + 0xA0u, rd32(m, a[4] + 0xA0u) - d[0]);
    /* 0x06EC5A move.l -$294c(a5), d0 */          d[0] = rd32(m, a[5] - 0x294Cu);
    /* 0x06EC5E asr.l #$2, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x2u);
    /* 0x06EC60 move.l d0, d1 */                  d[1] = d[0];
    /* 0x06EC62 asr.l #$1, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x1u);
    /* 0x06EC64 add.l d1, d0 */                   d[0] = d[0] + d[1];
    /* 0x06EC66 sub.l $a4(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0xA4u);
    /* 0x06EC6A asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x06EC6C add.l d0, $a4(a4) */              wr32(m, a[4] + 0xA4u, rd32(m, a[4] + 0xA4u) + d[0]);
    /* 0x06EC70 movem.l $18(a4), d0-d1 */         d[0] = rd32(m, a[4] + 0x18u);
    d[1] = rd32(m, a[4] + 0x18u + 4u);
    /* 0x06EC76 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x06EC7A add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x06EC7E movem.l $a0(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0xA0u);
    d[1] = rd32(m, a[4] + 0xA0u + 4u);
    d[2] = rd32(m, a[4] + 0xA0u + 8u);
    /* 0x06EC84 add.l d0, $94(a4) */              wr32(m, a[4] + 0x94u, rd32(m, a[4] + 0x94u) + d[0]);
    /* 0x06EC88 add.l d1, $98(a4) */              wr32(m, a[4] + 0x98u, rd32(m, a[4] + 0x98u) + d[1]);
    /* 0x06EC8C add.l d2, $9c(a4) */              wr32(m, a[4] + 0x9Cu, rd32(m, a[4] + 0x9Cu) + d[2]);
    /* 0x06EC90 bra.w $6e9be */                   goto L06E9BE;

L06EC94:
    /* 0x06EC94 move.w #$32, -(a7) */             push_word(m, r, 0x32u);
    /* 0x06EC98 jsr $b562a.l */                   push_long(m, r, 0x06EC9Eu);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x06EC9E addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x06ECA0 move.w #$33, -(a7) */             push_word(m, r, 0x33u);
    /* 0x06ECA4 jsr $b562a.l */                   push_long(m, r, 0x06ECAAu);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x06ECAA addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x06ECAC movem.l $94(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x94u);
    d[1] = rd32(m, a[4] + 0x94u + 4u);
    d[2] = rd32(m, a[4] + 0x94u + 8u);
    /* 0x06ECB2 subi.l #$100, d2 */               d[2] = d[2] - 0x100u;
    /* 0x06ECB8 moveq #$4c, d3 */                 d[3] = 0x4Cu;
    /* 0x06ECBA moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06ECBC jsr $3a606.l */                   push_long(m, r, 0x06ECC2u);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x06ECC2 beq.b $6ecd0 */                   if (cc == 0) goto L06ECD0;
    /* 0x06ECC4 movem.l $a0(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0xA0u);
    d[1] = rd32(m, a[4] + 0xA0u + 4u);
    d[2] = rd32(m, a[4] + 0xA0u + 8u);
    /* 0x06ECCA movem.l d0-d2, $18(a1) */         wr32(m, a[1] + 0x18u, d[0]);
    wr32(m, a[1] + 0x18u + 4u, d[1]);
    wr32(m, a[1] + 0x18u + 8u, d[2]);

L06ECD0:
    /* 0x06ECD0 tst.l $10(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x10u);
    /* 0x06ECD4 beq.l $3b3ac */                   if (cc == 0) goto L03B3AC;
    /* 0x06ECDA clr.l $40(a4) */                  wr32(m, a[4] + 0x40u, 0u);
    /* 0x06ECDE jmp $3b758.l */                   goto L03B758;

/* ROM 0x06ED10: Update the optional encounter component selected by bit 0. */
L06ED10:
    /* 0x06ED10 btst.b #$0, $66(a4) */            cc = rd8(m, a[4] + 0x66u) & (1u << (0x0u & 7u));
    /* 0x06ED16 beq.b $6ed84 */                   if (cc == 0) goto L06ED84;
    /* 0x06ED18 movem.l $94(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x94u);
    d[1] = rd32(m, a[4] + 0x94u + 4u);
    d[2] = rd32(m, a[4] + 0x94u + 8u);
    /* 0x06ED1E subi.l #$1200, d0 */              d[0] = d[0] - 0x1200u;
    /* 0x06ED24 subi.l #$1400, d1 */              d[1] = d[1] - 0x1400u;
    /* 0x06ED2A move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x06ED2E moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06ED30 move.b $44(a4), d4 */             d[4] = (d[4] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x44u));
    /* 0x06ED34 addi.w #$60, d4 */                d[4] = set_word(d[4], (uint16_t)(d[4] + 0x60u));
    /* 0x06ED38 cmpi.w #$ff, d4 */                cc = (int64_t)(uint16_t)d[4] - (uint16_t)0xFFu;
    /* 0x06ED3C bls.b $6ed42 */                   if (cc <= 0) goto L06ED42;
    /* 0x06ED3E move.b #$ff, d4 */                d[4] = (d[4] & 0xffffff00u) | (uint8_t)(0xFFu);

L06ED42:
    /* 0x06ED42 moveq #$3, d5 */                  d[5] = 0x3u;
    /* 0x06ED44 lea.l $c0(a4), a3 */              a[3] = a[4] + 0xC0u;
    /* 0x06ED48 jsr $47e32.l */                   push_long(m, r, 0x06ED4Eu);
    if (run_state(m, r, 0x047E32u) < 0) return -1;
    /* 0x06ED4E movem.l $94(a4), d0-d2 */         d[0] = rd32(m, a[4] + 0x94u);
    d[1] = rd32(m, a[4] + 0x94u + 4u);
    d[2] = rd32(m, a[4] + 0x94u + 8u);
    /* 0x06ED54 addi.l #$1200, d0 */              d[0] = d[0] + 0x1200u;
    /* 0x06ED5A subi.l #$1400, d1 */              d[1] = d[1] - 0x1400u;
    /* 0x06ED60 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x06ED64 moveq #$0, d4 */                  d[4] = 0x0u;
    /* 0x06ED66 move.b $44(a4), d4 */             d[4] = (d[4] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x44u));
    /* 0x06ED6A addi.w #$60, d4 */                d[4] = set_word(d[4], (uint16_t)(d[4] + 0x60u));
    /* 0x06ED6E cmpi.w #$ff, d4 */                cc = (int64_t)(uint16_t)d[4] - (uint16_t)0xFFu;
    /* 0x06ED72 bls.b $6ed78 */                   if (cc <= 0) goto L06ED78;
    /* 0x06ED74 move.b #$ff, d4 */                d[4] = (d[4] & 0xffffff00u) | (uint8_t)(0xFFu);

L06ED78:
    /* 0x06ED78 moveq #$3, d5 */                  d[5] = 0x3u;
    /* 0x06ED7A lea.l $d0(a4), a3 */              a[3] = a[4] + 0xD0u;
    /* 0x06ED7E jsr $47e32.l */                   push_long(m, r, 0x06ED84u);
    if (run_state(m, r, 0x047E32u) < 0) return -1;

L06ED84:
    /* 0x06ED84 btst.b #$1, $66(a4) */            cc = rd8(m, a[4] + 0x66u) & (1u << (0x1u & 7u));
    /* 0x06ED8A beq.b $6edaa */                   if (cc == 0) goto L06EDAA;
    /* 0x06ED8C move.w #$80, d0 */                d[0] = set_word(d[0], (uint16_t)(0x80u));
    /* 0x06ED90 moveq #$10, d1 */                 d[1] = 0x10u;
    /* 0x06ED92 move.b $38(a4), d5 */             d[5] = (d[5] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x06ED96 addi.b #$8, d5 */                 d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0x8u);
    /* 0x06ED9A andi.b #$f0, d5 */                d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] & 0xF0u);
    /* 0x06ED9E add.b d5, d0 */                   d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[0] + d[5]);
    /* 0x06EDA0 lea.l $b0(a4), a3 */              a[3] = a[4] + 0xB0u;
    /* 0x06EDA4 jmp $47e0a.l */                   goto L047E0A;

L06EDAA:
    /* 0x06EDAA rts */                            a[7] += 4u;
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

int Gl_06E1E4(const f3mem_t *m, f3regs_t *r)
{
    /* A normal call starts at the initializer. A saved PC can also
     * identify a later callback in the same ROM span. */
    uint32_t entry = r->pc;
    switch (entry) {
    case 0x06E27Cu:
    case 0x06E2A4u:
    case 0x06E2C4u:
    case 0x06E2E4u:
    case 0x06E372u:
    case 0x06E3B4u:
    case 0x06E44Cu:
    case 0x06E484u:
    case 0x06E4E2u:
    case 0x06E54Au:
    case 0x06E596u:
    case 0x06E608u:
    case 0x06E688u:
    case 0x06E6A6u:
    case 0x06E702u:
    case 0x06E782u:
    case 0x06E7A0u:
    case 0x06E7F6u:
    case 0x06E846u:
    case 0x06E86Au:
    case 0x06EB56u:
    case 0x06EBE4u:
        break;
    default: entry = 0x06E1E4u; break;
    }
    uint32_t sp = r->a[7];
    int result = run_state(m, r, entry);
    if (result == 0 && r->a[7] == sp + 4u)
        r->pc = rd32(m, sp) & 0xffffffu;
    return result;
}
