/* ROM 0x0752F4: Object variants, steering, attack timers and projection. */
#include "gl_auto.h"

static uint32_t divide_word(uint32_t dividend, uint16_t divisor, int sign)
{
    int64_t x = dividend, y = divisor;
    if (sign) {
        x = (int32_t)dividend;
        y = (int16_t)divisor;
    }
    if (!y) return dividend;
    int64_t q = x / y;
    if (sign ? q < -32768 || q > 32767 : q > 65535) return dividend;
    return ((uint32_t)(x % y) << 16) | (uint16_t)q;
}

static uint32_t rotate_right(uint32_t x, unsigned n, unsigned bits)
{
    n &= bits - 1u;
    if (bits == 16u) x &= 0xffffu;
    return n ? (x >> n) | (x << (bits - n)) : x;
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
    case 0x030880u: goto L030880;
    case 0x03A3B8u: goto L03A3B8;
    case 0x03A606u: goto L03A606;
    case 0x03A8EAu: goto L03A8EA;
    case 0x03CDCEu: goto L03CDCE;
    case 0x047DEAu: goto L047DEA;
    case 0x0752F4u: goto L0752F4;
    case 0x0753BEu: goto L0753BE;
    case 0x07546Au: goto L07546A;
    case 0x07551Cu: goto L07551C;
    case 0x075572u: goto L075572;
    case 0x075652u: goto L075652;
    case 0x07571Au: goto L07571A;
    case 0x07581Eu: goto L07581E;
    case 0x0758BAu: goto L0758BA;
    case 0x07594Cu: goto L07594C;
    case 0x075A8Au: goto L075A8A;
    case 0x075C96u: goto L075C96;
    case 0x075F84u: goto L075F84;
    case 0x0761A8u: goto L0761A8;
    case 0x076266u: goto L076266;
    case 0x0768B0u: goto L0768B0;
    case 0x0769C8u: goto L0769C8;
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

/* ROM 0x030880: Pass the object field at +0x3C to 030884. */
L030880:
    /* 0x030880 lea.l $3c(a4), a0 */              a[0] = a[4] + 0x3Cu;
    return Gl_030884(m, r);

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

/* Local subroutine at 0x03A606. */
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

/* Local subroutine at 0x03CDCE. */
L03CDCE:
    /* 0x03CDCE lea.l $80(a4), a0 */              a[0] = a[4] + 0x80u;
    /* 0x03CDD2 moveq #$7, d1 */                  d[1] = 0x7u;
    /* 0x03CDD4 moveq #$0, d0 */                  d[0] = 0x0u;

L03CDD6:
    /* 0x03CDD6 move.l d0, (a0) */                wr32(m, a[0], d[0]);
    /* 0x03CDD8 lea.l $20(a0), a0 */              a[0] = a[0] + 0x20u;
    /* 0x03CDDC dbra d1, $3cdd6 */                d[1] = set_word(d[1], (uint16_t)(d[1] - 1u));
    if ((uint16_t)d[1] != 0xffffu) goto L03CDD6;
    /* 0x03CDE0 rts */                            a[7] += 4u;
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

/* Initialization at 0x0752F4. */
L0752F4:
    /* 0x0752F4 tst.b $41(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x41u);
    /* 0x0752F8 bne.w $76822 */                   if (cc != 0) goto L076822;
    /* 0x0752FC move.l -$7f0a(a5), d0 */          d[0] = rd32(m, a[5] - 0x7F0Au);
    /* 0x075300 move.w $2(a4), d1 */              d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x2u)));
    /* 0x075304 andi.w #$1f, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] & 0x1Fu));
    /* 0x075308 ror.l d1, d0 */                   d[0] = rotate_right(d[0], d[1], 32u);
    /* 0x07530A move.l d0, $78(a4) */             wr32(m, a[4] + 0x78u, d[0]);
    /* 0x07530E moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x075310 moveq #$6, d1 */                  d[1] = 0x6u;
    /* 0x075312 lea.l $e0(a4), a3 */              a[3] = a[4] + 0xE0u;
    /* 0x075316 jsr $47dea.l */                   push_long(m, r, 0x07531Cu);
    if (run_state(m, r, 0x047DEAu) < 0) return -1;
    /* 0x07531C moveq #$22, d0 */                 d[0] = 0x22u;
    /* 0x07531E tst.b $40(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x40u);
    /* 0x075322 beq.b $75326 */                   if (cc == 0) goto L075326;
    /* 0x075324 moveq #$3a, d0 */                 d[0] = 0x3Au;

L075326:
    /* 0x075326 move.w d0, $46(a4) */             wr16(m, a[4] + 0x46u, d[0]);
    /* 0x07532A jsr $28c52.l */                   push_long(m, r, 0x075330u);
    if (Gl_028C52(m, r) < 0) return -1;
    /* 0x075330 move.w #$2b, $36(a4) */           wr16(m, a[4] + 0x36u, 0x2Bu);
    /* 0x075336 move.l #$d00, $28(a4) */          wr32(m, a[4] + 0x28u, 0xD00u);
    /* 0x07533E move.l #$c00, $2c(a4) */          wr32(m, a[4] + 0x2Cu, 0xC00u);
    /* 0x075346 clr.l $6c(a4) */                  wr32(m, a[4] + 0x6Cu, 0u);
    /* 0x07534A sf.b $70(a4) */                   wr8(m, a[4] + 0x70u, 0u);
    /* 0x07534E cmpi.b #$1, $43(a4) */            cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0x1u;
    /* 0x075354 beq.w $7577c */                   if (cc == 0) goto L07577C;
    /* 0x075358 cmpi.b #$2, $43(a4) */            cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0x2u;
    /* 0x07535E beq.w $75880 */                   if (cc == 0) goto L075880;
    /* 0x075362 cmpi.b #$3, $43(a4) */            cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0x3u;
    /* 0x075368 beq.w $758fc */                   if (cc == 0) goto L0758FC;
    /* 0x07536C tst.b $43(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x43u);
    /* 0x075370 bmi.w $75378 */                   if (cc < 0) goto L075378;
    /* 0x075374 bra.w $7569c */                   goto L07569C;

L075378:
    /* 0x075378 cmpi.b #$fd, $43(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0xFDu;
    /* 0x07537E beq.w $754b6 */                   if (cc == 0) goto L0754B6;
    /* 0x075382 cmpi.b #$fc, $43(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0xFCu;
    /* 0x075388 beq.w $754b6 */                   if (cc == 0) goto L0754B6;
    /* 0x07538C moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x07538E move.b $42(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x42u));
    /* 0x075392 add.w d0, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[0]));
    /* 0x075394 add.w d0, d0 */                   d[0] = set_word(d[0], (uint16_t)(d[0] + d[0]));
    /* 0x075396 move.w d0, $a0(a4) */             wr16(m, a[4] + 0xA0u, d[0]);
    /* 0x07539A clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x07539E clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x0753A2 clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);
    /* 0x0753A6 move.l #$8000, $64(a4) */         wr32(m, a[4] + 0x64u, 0x8000u);
    /* 0x0753AE clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x0753B2 sf.b $a2(a4) */                   wr8(m, a[4] + 0xA2u, 0u);
    /* 0x0753B6 move.l #$753be, $4(a4) */         wr32(m, a[4] + 0x4u, 0x753BEu);

/* Frame or task entry at 0x0753BE. */
L0753BE:
    /* 0x0753BE subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x0753C2 bmi.b $75406 */                   if (cc < 0) goto L075406;
    /* 0x0753C4 move.l #$c00, d0 */               d[0] = 0xC00u;
    /* 0x0753CA add.l -$294c(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x294Cu);
    /* 0x0753CE move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x0753D2 add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x0753D6 move.l -$2950(a5), d0 */          d[0] = rd32(m, a[5] - 0x2950u);
    /* 0x0753DA neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x0753DC move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x0753E0 add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x0753E4 tst.b $a2(a4) */                  cc = (int8_t)rd8(m, a[4] + 0xA2u);
    /* 0x0753E8 bmi.w $76330 */                   if (cc < 0) goto L076330;
    /* 0x0753EC move.w $11(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x11u)));
    /* 0x0753F0 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x0753F4 move.l $c(a4), d0 */              d[0] = rd32(m, a[4] + 0xCu);
    /* 0x0753F8 divs.w d1, d0 */                  d[0] = divide_word(d[0], d[1], 1);
    /* 0x0753FA cmpi.w #$b8, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0xB8u;
    /* 0x0753FE bge.b $75404 */                   if (cc >= 0) goto L075404;
    /* 0x075400 st.b $a2(a4) */                   wr8(m, a[4] + 0xA2u, 0xffu);

L075404:
    /* 0x075404 rts */                            a[7] += 4u;
    return 0;

L075406:
    /* 0x075406 move.b #$40, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(0x40u);
    /* 0x07540A moveq #$0, d1 */                  d[1] = 0x0u;
    /* 0x07540C move.b $45(a4), d1 */             d[1] = (d[1] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x45u));
    /* 0x075410 neg.w d1 */                       d[1] = set_word(d[1], (uint16_t)(0u - d[1]));
    /* 0x075412 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x075416 muls.w #$18, d1 */                d[1] = (uint32_t)((int32_t)(int16_t)d[1] * (int32_t)(int16_t)0x18u);
    /* 0x07541A asr.l #$8, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x8u);
    /* 0x07541C move.l #$10000, d2 */             d[2] = 0x10000u;
    /* 0x075422 move.w $44(a4), d2 */             d[2] = set_word(d[2], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x075426 jsr $3d370.l */                   push_long(m, r, 0x07542Cu);
    if (Gl_03D370(m, r) < 0) return -1;
    /* 0x07542C cmpi.b #$fe, $43(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0xFEu;
    /* 0x075432 beq.b $75444 */                   if (cc == 0) goto L075444;
    /* 0x075434 move.l #$fffff400, $80(a4) */     wr32(m, a[4] + 0x80u, 0xFFFFF400u);
    /* 0x07543C addi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x20u);
    /* 0x075442 bra.b $75452 */                   goto L075452;

L075444:
    /* 0x075444 move.l #$c00, $80(a4) */          wr32(m, a[4] + 0x80u, 0xC00u);
    /* 0x07544C subi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) - 0x20u);

L075452:
    /* 0x075452 move.l #$c00, $84(a4) */          wr32(m, a[4] + 0x84u, 0xC00u);
    /* 0x07545A clr.l $88(a4) */                  wr32(m, a[4] + 0x88u, 0u);
    /* 0x07545E clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x075462 move.l #$7546a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x7546Au);

/* Frame or task entry at 0x07546A. */
L07546A:
    /* 0x07546A move.l $20(a4), d1 */             d[1] = rd32(m, a[4] + 0x20u);
    /* 0x07546E subi.l #$c, d1 */                 d[1] = d[1] - 0xCu;
    /* 0x075474 move.l d1, $20(a4) */             wr32(m, a[4] + 0x20u, d[1]);
    /* 0x075478 add.l d1, $10(a4) */              cc = (int32_t)(rd32(m, a[4] + 0x10u) + d[1]);
    wr32(m, a[4] + 0x10u, (uint32_t)cc);
    /* 0x07547C bpl.b $75482 */                   if (cc >= 0) goto L075482;
    /* 0x07547E clr.l $10(a4) */                  wr32(m, a[4] + 0x10u, 0u);

L075482:
    /* 0x075482 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x075486 move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x07548A sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x07548C asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x07548E add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x075490 move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x075494 add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x075498 move.l $84(a4), d1 */             d[1] = rd32(m, a[4] + 0x84u);
    /* 0x07549C addq.l #$8, d1 */                 d[1] = d[1] + 0x8u;
    /* 0x07549E move.l d1, $84(a4) */             wr32(m, a[4] + 0x84u, d[1]);
    /* 0x0754A2 add.l -$294c(a5), d1 */           d[1] = d[1] + rd32(m, a[5] - 0x294Cu);
    /* 0x0754A6 move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x0754AA add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x0754AE jsr $762be(pc) */                 push_long(m, r, 0x0754B2u);
    if (Gl_0762BE(m, r) < 0) return -1;
    /* 0x0754B2 bra.w $76330 */                   goto L076330;

L0754B6:
    /* 0x0754B6 clr.l $10(a4) */                  wr32(m, a[4] + 0x10u, 0u);
    /* 0x0754BA move.l #$8000, $8(a4) */          wr32(m, a[4] + 0x8u, 0x8000u);
    /* 0x0754C2 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x0754C6 move.l #$fffffff0, $a4(a4) */     wr32(m, a[4] + 0xA4u, 0xFFFFFFF0u);
    /* 0x0754CE clr.l $1c(a4) */                  wr32(m, a[4] + 0x1Cu, 0u);
    /* 0x0754D2 move.l #$800, $20(a4) */          wr32(m, a[4] + 0x20u, 0x800u);
    /* 0x0754DA move.l #$fffe8000, $64(a4) */     wr32(m, a[4] + 0x64u, 0xFFFE8000u);
    /* 0x0754E2 clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x0754E6 move.l #$f00, $84(a4) */          wr32(m, a[4] + 0x84u, 0xF00u);
    /* 0x0754EE cmpi.b #$fd, $43(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0xFDu;
    /* 0x0754F4 beq.b $75506 */                   if (cc == 0) goto L075506;
    /* 0x0754F6 neg.l $8(a4) */                   wr32(m, a[4] + 0x8u, 0u - rd32(m, a[4] + 0x8u));
    /* 0x0754FA neg.l $a4(a4) */                  wr32(m, a[4] + 0xA4u, 0u - rd32(m, a[4] + 0xA4u));
    /* 0x0754FE move.l #$28000, $64(a4) */        wr32(m, a[4] + 0x64u, 0x28000u);

L075506:
    /* 0x075506 move.l -$2968(a5), d0 */          d[0] = rd32(m, a[5] - 0x2968u);
    /* 0x07550A add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x07550E move.w #$3c, $a0(a4) */           wr16(m, a[4] + 0xA0u, 0x3Cu);
    /* 0x075514 move.l #$7551c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x7551Cu);

/* Frame or task entry at 0x07551C. */
L07551C:
    /* 0x07551C subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x075520 bmi.b $75558 */                   if (cc < 0) goto L075558;
    /* 0x075522 move.l $84(a4), d0 */             d[0] = rd32(m, a[4] + 0x84u);
    /* 0x075526 add.l -$294c(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x294Cu);
    /* 0x07552A move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x07552E add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x075532 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x075536 add.l $a4(a4), d0 */              d[0] = d[0] + rd32(m, a[4] + 0xA4u);
    /* 0x07553A move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x07553E add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x075542 move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x075546 subi.l #$10, d0 */                d[0] = d[0] - 0x10u;
    /* 0x07554C move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x075550 add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x075554 bra.w $76330 */                   goto L076330;

L075558:
    /* 0x075558 move.l $a4(a4), d0 */             d[0] = rd32(m, a[4] + 0xA4u);
    /* 0x07555C asr.l #$1, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x1u);
    /* 0x07555E neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x075560 move.l d0, $a4(a4) */             wr32(m, a[4] + 0xA4u, d[0]);
    /* 0x075564 move.w #$3c, $a0(a4) */           wr16(m, a[4] + 0xA0u, 0x3Cu);
    /* 0x07556A move.l #$75572, $4(a4) */         wr32(m, a[4] + 0x4u, 0x75572u);

/* Frame or task entry at 0x075572. */
L075572:
    /* 0x075572 subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x075576 bmi.b $755ee */                   if (cc < 0) goto L0755EE;
    /* 0x075578 move.l $84(a4), d0 */             d[0] = rd32(m, a[4] + 0x84u);
    /* 0x07557C subq.l #$8, d0 */                 d[0] = d[0] - 0x8u;
    /* 0x07557E move.l d0, $84(a4) */             wr32(m, a[4] + 0x84u, d[0]);
    /* 0x075582 add.l -$294c(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x294Cu);
    /* 0x075586 move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x07558A add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x07558E move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x075592 add.l $a4(a4), d0 */              d[0] = d[0] + rd32(m, a[4] + 0xA4u);
    /* 0x075596 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x07559A add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x07559E move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x0755A2 move.l d0, d1 */                  d[1] = d[0];
    /* 0x0755A4 asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x0755A6 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x0755A8 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x0755AC add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x0755B0 move.l $64(a4), d0 */             d[0] = rd32(m, a[4] + 0x64u);
    /* 0x0755B4 cmpi.b #$fd, $43(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0xFDu;
    /* 0x0755BA bne.b $755d2 */                   if (cc != 0) goto L0755D2;
    /* 0x0755BC addi.l #$c00, d0 */               d[0] = d[0] + 0xC00u;
    /* 0x0755C2 cmpi.l #$18000, d0 */             cc = (int64_t)(int32_t)d[0] - (int32_t)0x18000u;
    /* 0x0755C8 ble.b $755e6 */                   if (cc <= 0) goto L0755E6;
    /* 0x0755CA move.l #$18000, d0 */             d[0] = 0x18000u;
    /* 0x0755D0 bra.b $755e6 */                   goto L0755E6;

L0755D2:
    /* 0x0755D2 subi.l #$c00, d0 */               d[0] = d[0] - 0xC00u;
    /* 0x0755D8 cmpi.l #$ffff8000, d0 */          cc = (int64_t)(int32_t)d[0] - (int32_t)0xFFFF8000u;
    /* 0x0755DE bge.b $755e6 */                   if (cc >= 0) goto L0755E6;
    /* 0x0755E0 move.l #$ffff8000, d0 */          d[0] = 0xFFFF8000u;

L0755E6:
    /* 0x0755E6 move.l d0, $64(a4) */             wr32(m, a[4] + 0x64u, d[0]);
    /* 0x0755EA bra.w $76330 */                   goto L076330;

L0755EE:
    /* 0x0755EE move.b #$40, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(0x40u);
    /* 0x0755F2 moveq #$0, d1 */                  d[1] = 0x0u;
    /* 0x0755F4 move.b $45(a4), d1 */             d[1] = (d[1] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x45u));
    /* 0x0755F8 neg.w d1 */                       d[1] = set_word(d[1], (uint16_t)(0u - d[1]));
    /* 0x0755FA addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x0755FE muls.w #$18, d1 */                d[1] = (uint32_t)((int32_t)(int16_t)d[1] * (int32_t)(int16_t)0x18u);
    /* 0x075602 asr.l #$8, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x8u);
    /* 0x075604 move.l #$10000, d2 */             d[2] = 0x10000u;
    /* 0x07560A move.w $44(a4), d2 */             d[2] = set_word(d[2], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x07560E jsr $3d370.l */                   push_long(m, r, 0x075614u);
    if (Gl_03D370(m, r) < 0) return -1;
    /* 0x075614 cmpi.b #$fd, $43(a4) */           cc = (int64_t)(int8_t)rd8(m, a[4] + 0x43u) - (int8_t)0xFDu;
    /* 0x07561A bne.b $75634 */                   if (cc != 0) goto L075634;
    /* 0x07561C subi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) - 0x20u);
    /* 0x075622 move.l #$10, $a4(a4) */           wr32(m, a[4] + 0xA4u, 0x10u);
    /* 0x07562A move.l #$800, $80(a4) */          wr32(m, a[4] + 0x80u, 0x800u);
    /* 0x075632 bra.b $7564a */                   goto L07564A;

L075634:
    /* 0x075634 addi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x20u);
    /* 0x07563A move.l #$fffffff0, $a4(a4) */     wr32(m, a[4] + 0xA4u, 0xFFFFFFF0u);
    /* 0x075642 move.l #$fffff800, $80(a4) */     wr32(m, a[4] + 0x80u, 0xFFFFF800u);

L07564A:
    /* 0x07564A move.l #$75652, $4(a4) */         wr32(m, a[4] + 0x4u, 0x75652u);

/* Frame or task entry at 0x075652. */
L075652:
    /* 0x075652 move.l $84(a4), d0 */             d[0] = rd32(m, a[4] + 0x84u);
    /* 0x075656 addi.l #$10, d0 */                d[0] = d[0] + 0x10u;
    /* 0x07565C move.l d0, $84(a4) */             wr32(m, a[4] + 0x84u, d[0]);
    /* 0x075660 add.l -$294c(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x294Cu);
    /* 0x075664 move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x075668 add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x07566C move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x075670 add.l $a4(a4), d0 */              d[0] = d[0] + rd32(m, a[4] + 0xA4u);
    /* 0x075674 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x075678 add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x07567C move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x075680 subi.l #$10, d0 */                d[0] = d[0] - 0x10u;
    /* 0x075686 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x07568A add.l d0, $10(a4) */              cc = (int32_t)(rd32(m, a[4] + 0x10u) + d[0]);
    wr32(m, a[4] + 0x10u, (uint32_t)cc);
    /* 0x07568E bpl.b $75694 */                   if (cc >= 0) goto L075694;
    /* 0x075690 clr.l $10(a4) */                  wr32(m, a[4] + 0x10u, 0u);

L075694:
    /* 0x075694 jsr $762be(pc) */                 push_long(m, r, 0x075698u);
    if (Gl_0762BE(m, r) < 0) return -1;
    /* 0x075698 bra.w $76330 */                   goto L076330;

L07569C:
    /* 0x07569C move.l #$c000, $10(a4) */         wr32(m, a[4] + 0x10u, 0xC000u);
    /* 0x0756A4 move.l #$500, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x500u);
    /* 0x0756AC move.l #$300, $20(a4) */          wr32(m, a[4] + 0x20u, 0x300u);
    /* 0x0756B4 clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x0756B8 move.l #$11800, d7 */             d[7] = 0x11800u;
    /* 0x0756BE tst.l $8(a4) */                   cc = (int32_t)rd32(m, a[4] + 0x8u);
    /* 0x0756C2 bpl.b $756e0 */                   if (cc >= 0) goto L0756E0;
    /* 0x0756C4 neg.l d7 */                       d[7] = 0u - d[7];
    /* 0x0756C6 move.l #$100, $18(a4) */          wr32(m, a[4] + 0x18u, 0x100u);
    /* 0x0756CE move.l #$400, $80(a4) */          wr32(m, a[4] + 0x80u, 0x400u);
    /* 0x0756D6 move.l #$28000, $64(a4) */        wr32(m, a[4] + 0x64u, 0x28000u);
    /* 0x0756DE bra.b $756f8 */                   goto L0756F8;

L0756E0:
    /* 0x0756E0 move.l #$ffffff00, $18(a4) */     wr32(m, a[4] + 0x18u, 0xFFFFFF00u);
    /* 0x0756E8 move.l #$fffffc00, $80(a4) */     wr32(m, a[4] + 0x80u, 0xFFFFFC00u);
    /* 0x0756F0 move.l #$fffe8000, $64(a4) */     wr32(m, a[4] + 0x64u, 0xFFFE8000u);

L0756F8:
    /* 0x0756F8 add.l -$2968(a5), d7 */           d[7] = d[7] + rd32(m, a[5] - 0x2968u);
    /* 0x0756FC move.l d7, $8(a4) */              wr32(m, a[4] + 0x8u, d[7]);
    /* 0x075700 move.w #$18, $a0(a4) */           wr16(m, a[4] + 0xA0u, 0x18u);
    /* 0x075706 move.w $78(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x78u)));
    /* 0x07570A andi.w #$3f, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3Fu));
    /* 0x07570E add.w d0, $a0(a4) */              wr16(m, a[4] + 0xA0u, rd16(m, a[4] + 0xA0u) + d[0]);
    /* 0x075712 move.l #$7571a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x7571Au);

/* Frame or task entry at 0x07571A. */
L07571A:
    /* 0x07571A subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x07571E bmi.w $75966 */                   if (cc < 0) goto L075966;
    /* 0x075722 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x075726 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075728 asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x07572A sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x07572C move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x075730 add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x075734 move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x075738 move.l d0, d1 */                  d[1] = d[0];
    /* 0x07573A asr.l #$5, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x5u);
    /* 0x07573C sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x07573E cmpi.l #$40, d0 */                cc = (int64_t)(int32_t)d[0] - (int32_t)0x40u;
    /* 0x075744 bge.b $75748 */                   if (cc >= 0) goto L075748;
    /* 0x075746 moveq #$0, d0 */                  d[0] = 0x0u;

L075748:
    /* 0x075748 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x07574C add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x075750 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x075754 move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x075758 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x07575A asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x07575C add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x07575E move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x075762 add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x075766 cmpi.l #$ff00, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xFF00u;
    /* 0x07576E ble.b $75778 */                   if (cc <= 0) goto L075778;
    /* 0x075770 move.l #$ff00, $10(a4) */         wr32(m, a[4] + 0x10u, 0xFF00u);

L075778:
    /* 0x075778 bra.w $76330 */                   goto L076330;

L07577C:
    /* 0x07577C move.l $78(a4), d0 */             d[0] = rd32(m, a[4] + 0x78u);
    /* 0x075780 andi.l #$3fff, d0 */              d[0] = d[0] & 0x3FFFu;
    /* 0x075786 addi.l #$8000, d0 */              d[0] = d[0] + 0x8000u;
    /* 0x07578C move.l d0, $10(a4) */             wr32(m, a[4] + 0x10u, d[0]);
    /* 0x075790 move.w #$ff30, d0 */              d[0] = set_word(d[0], (uint16_t)(0xFF30u));
    /* 0x075794 move.w $11(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x11u)));
    /* 0x075798 addi.w #$100, d1 */               d[1] = set_word(d[1], (uint16_t)(d[1] + 0x100u));
    /* 0x07579C muls.w d1, d0 */                  d[0] = (uint32_t)((int32_t)(int16_t)d[0] * (int32_t)(int16_t)d[1]);
    /* 0x07579E move.l d0, $c(a4) */              wr32(m, a[4] + 0xCu, d[0]);
    /* 0x0757A2 move.l $78(a4), d0 */             d[0] = rd32(m, a[4] + 0x78u);
    /* 0x0757A6 andi.l #$7f00, d0 */              d[0] = d[0] & 0x7F00u;
    /* 0x0757AC addi.l #$8000, d0 */              d[0] = d[0] + 0x8000u;
    /* 0x0757B2 move.l d0, $8(a4) */              wr32(m, a[4] + 0x8u, d[0]);
    /* 0x0757B6 move.l #$500, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x500u);
    /* 0x0757BE move.l #$300, $20(a4) */          wr32(m, a[4] + 0x20u, 0x300u);
    /* 0x0757C6 clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x0757CA btst.b #$0, $3(a4) */             cc = rd8(m, a[4] + 0x3u) & (1u << (0x0u & 7u));
    /* 0x0757D0 beq.b $757f0 */                   if (cc == 0) goto L0757F0;
    /* 0x0757D2 neg.l $8(a4) */                   wr32(m, a[4] + 0x8u, 0u - rd32(m, a[4] + 0x8u));
    /* 0x0757D6 move.l #$100, $18(a4) */          wr32(m, a[4] + 0x18u, 0x100u);
    /* 0x0757DE move.l #$400, $80(a4) */          wr32(m, a[4] + 0x80u, 0x400u);
    /* 0x0757E6 move.l #$28000, $64(a4) */        wr32(m, a[4] + 0x64u, 0x28000u);
    /* 0x0757EE bra.b $75808 */                   goto L075808;

L0757F0:
    /* 0x0757F0 move.l #$ffffff00, $18(a4) */     wr32(m, a[4] + 0x18u, 0xFFFFFF00u);
    /* 0x0757F8 move.l #$fffffc00, $80(a4) */     wr32(m, a[4] + 0x80u, 0xFFFFFC00u);
    /* 0x075800 move.l #$fffe8000, $64(a4) */     wr32(m, a[4] + 0x64u, 0xFFFE8000u);

L075808:
    /* 0x075808 move.l -$2968(a5), d0 */          d[0] = rd32(m, a[5] - 0x2968u);
    /* 0x07580C add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x075810 move.w #$30, $a0(a4) */           wr16(m, a[4] + 0xA0u, 0x30u);
    /* 0x075816 move.l #$7581e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x7581Eu);

/* Frame or task entry at 0x07581E. */
L07581E:
    /* 0x07581E subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x075822 bmi.w $75966 */                   if (cc < 0) goto L075966;
    /* 0x075826 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x07582A move.l d0, d1 */                  d[1] = d[0];
    /* 0x07582C asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x07582E sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075830 move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x075834 add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x075838 move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x07583C move.l d0, d1 */                  d[1] = d[0];
    /* 0x07583E asr.l #$5, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x5u);
    /* 0x075840 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075842 cmpi.l #$40, d0 */                cc = (int64_t)(int32_t)d[0] - (int32_t)0x40u;
    /* 0x075848 bge.b $7584c */                   if (cc >= 0) goto L07584C;
    /* 0x07584A moveq #$0, d0 */                  d[0] = 0x0u;

L07584C:
    /* 0x07584C move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x075850 add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x075854 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x075858 move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x07585C sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x07585E asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x075860 add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x075862 move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x075866 add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x07586A cmpi.l #$ff00, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xFF00u;
    /* 0x075872 ble.b $7587c */                   if (cc <= 0) goto L07587C;
    /* 0x075874 move.l #$ff00, $10(a4) */         wr32(m, a[4] + 0x10u, 0xFF00u);

L07587C:
    /* 0x07587C bra.w $76330 */                   goto L076330;

L075880:
    /* 0x075880 move.l #$4000, $10(a4) */         wr32(m, a[4] + 0x10u, 0x4000u);
    /* 0x075888 move.l #$700, $1c(a4) */          wr32(m, a[4] + 0x1Cu, 0x700u);
    /* 0x075890 move.l #$400, $20(a4) */          wr32(m, a[4] + 0x20u, 0x400u);
    /* 0x075898 clr.l $18(a4) */                  wr32(m, a[4] + 0x18u, 0u);
    /* 0x07589C clr.l $80(a4) */                  wr32(m, a[4] + 0x80u, 0u);
    /* 0x0758A0 clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x0758A4 move.l #$8000, $64(a4) */         wr32(m, a[4] + 0x64u, 0x8000u);
    /* 0x0758AC move.w #$78, $a0(a4) */           wr16(m, a[4] + 0xA0u, 0x78u);
    /* 0x0758B2 move.l #$758ba, $4(a4) */         wr32(m, a[4] + 0x4u, 0x758BAu);

/* Frame or task entry at 0x0758BA. */
L0758BA:
    /* 0x0758BA subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x0758BE bmi.w $75966 */                   if (cc < 0) goto L075966;
    /* 0x0758C2 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x0758C6 move.l d0, d1 */                  d[1] = d[0];
    /* 0x0758C8 asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x0758CA sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x0758CC move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x0758D0 add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x0758D4 move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x0758D8 subi.l #$c, d0 */                 d[0] = d[0] - 0xCu;
    /* 0x0758DE move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x0758E2 add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x0758E6 cmpi.l #$ff00, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xFF00u;
    /* 0x0758EE ble.b $758f8 */                   if (cc <= 0) goto L0758F8;
    /* 0x0758F0 move.l #$ff00, $10(a4) */         wr32(m, a[4] + 0x10u, 0xFF00u);

L0758F8:
    /* 0x0758F8 bra.w $76330 */                   goto L076330;

L0758FC:
    /* 0x0758FC moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0758FE move.l d0, $10(a4) */             wr32(m, a[4] + 0x10u, d[0]);
    /* 0x075902 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x075906 move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x07590A move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x07590E move.l #$b800, $c(a4) */          wr32(m, a[4] + 0xCu, 0xB800u);
    /* 0x075916 move.l -$2968(a5), d0 */          d[0] = rd32(m, a[5] - 0x2968u);
    /* 0x07591A add.l d0, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[0]);
    /* 0x07591E clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x075922 move.l #$8000, $64(a4) */         wr32(m, a[4] + 0x64u, 0x8000u);
    /* 0x07592A moveq #$20, d0 */                 d[0] = 0x20u;
    /* 0x07592C tst.b $40(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x40u);
    /* 0x075930 beq.b $75934 */                   if (cc == 0) goto L075934;
    /* 0x075932 moveq #$38, d0 */                 d[0] = 0x38u;

L075934:
    /* 0x075934 move.w d0, $46(a4) */             wr16(m, a[4] + 0x46u, d[0]);
    /* 0x075938 jsr $28c52.l */                   push_long(m, r, 0x07593Eu);
    if (Gl_028C52(m, r) < 0) return -1;
    /* 0x07593E move.w #$3c, $a0(a4) */           wr16(m, a[4] + 0xA0u, 0x3Cu);
    /* 0x075944 move.l #$7594c, $4(a4) */         wr32(m, a[4] + 0x4u, 0x7594Cu);

/* Frame or task entry at 0x07594C. */
L07594C:
    /* 0x07594C subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x075950 bmi.w $75d5a */                   if (cc < 0) goto L075D5A;
    /* 0x075954 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x075958 subq.l #$6, d0 */                 d[0] = d[0] - 0x6u;
    /* 0x07595A move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x07595E add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x075962 bra.w $7643c */                   goto L07643C;

L075966:
    /* 0x075966 sf.b $a8(a4) */                   wr8(m, a[4] + 0xA8u, 0u);

L07596A:
    /* 0x07596A tst.b ([$30, a4], $69) */         cc = (int8_t)rd8(m, rd32(m, a[4] + 0x30u) + 0x69u);
    /* 0x075972 bmi.w $7622a */                   if (cc < 0) goto L07622A;
    /* 0x075976 tst.b -$34ef(a5) */               cc = (int8_t)rd8(m, a[5] - 0x34EFu);
    /* 0x07597A bne.b $75980 */                   if (cc != 0) goto L075980;
    /* 0x07597C bra.w $7622a */                   goto L07622A;

L075980:
    /* 0x075980 move.w $24(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x075984 cmpi.w #$ff90, d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)0xFF90u;
    /* 0x075988 ble.b $759c6 */                   if (cc <= 0) goto L0759C6;
    /* 0x07598A cmpi.w #$70, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0x70u;
    /* 0x07598E bge.b $759e4 */                   if (cc >= 0) goto L0759E4;
    /* 0x075990 tst.b $a8(a4) */                  cc = (int8_t)rd8(m, a[4] + 0xA8u);
    /* 0x075994 beq.b $7599a */                   if (cc == 0) goto L07599A;
    /* 0x075996 bpl.b $759c6 */                   if (cc >= 0) goto L0759C6;
    /* 0x075998 bra.b $759e4 */                   goto L0759E4;

L07599A:
    /* 0x07599A move.b $78(a4), d6 */             d[6] = (d[6] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x78u));
    /* 0x07599E andi.l #$f, d6 */                 d[6] = d[6] & 0xFu;
    /* 0x0759A4 addi.l #$10, d6 */                d[6] = d[6] + 0x10u;
    /* 0x0759AA asl.l #$4, d6 */                  d[6] = d[6] << 0x4u;
    /* 0x0759AC cmpi.w #$ffac, d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)0xFFACu;
    /* 0x0759B0 ble.b $759c0 */                   if (cc <= 0) goto L0759C0;
    /* 0x0759B2 cmpi.w #$54, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0x54u;
    /* 0x0759B6 bge.b $759be */                   if (cc >= 0) goto L0759BE;
    /* 0x0759B8 tst.b $78(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x78u);
    /* 0x0759BC bpl.b $759c0 */                   if (cc >= 0) goto L0759C0;

L0759BE:
    /* 0x0759BE neg.l d6 */                       d[6] = 0u - d[6];

L0759C0:
    /* 0x0759C0 move.l d6, $80(a4) */             wr32(m, a[4] + 0x80u, d[6]);
    /* 0x0759C4 bra.b $75a02 */                   goto L075A02;

L0759C6:
    /* 0x0759C6 subi.w #$10, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) - 0x10u);
    /* 0x0759CC move.b $78(a4), d6 */             d[6] = (d[6] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x78u));
    /* 0x0759D0 andi.l #$f, d6 */                 d[6] = d[6] & 0xFu;
    /* 0x0759D6 addi.l #$62, d6 */                d[6] = d[6] + 0x62u;
    /* 0x0759DC asl.l #$4, d6 */                  d[6] = d[6] << 0x4u;
    /* 0x0759DE move.l d6, $80(a4) */             wr32(m, a[4] + 0x80u, d[6]);
    /* 0x0759E2 bra.b $75a02 */                   goto L075A02;

L0759E4:
    /* 0x0759E4 addi.w #$10, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x10u);
    /* 0x0759EA move.b $78(a4), d6 */             d[6] = (d[6] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x78u));
    /* 0x0759EE andi.l #$f, d6 */                 d[6] = d[6] & 0xFu;
    /* 0x0759F4 addi.l #$62, d6 */                d[6] = d[6] + 0x62u;
    /* 0x0759FA asl.l #$4, d6 */                  d[6] = d[6] << 0x4u;
    /* 0x0759FC neg.l d6 */                       d[6] = 0u - d[6];
    /* 0x0759FE move.l d6, $80(a4) */             wr32(m, a[4] + 0x80u, d[6]);

L075A02:
    /* 0x075A02 move.b -$7f09(a5), d6 */          d[6] = (d[6] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F09u));
    /* 0x075A06 andi.l #$7, d6 */                 d[6] = d[6] & 0x7u;
    /* 0x075A0C addi.l #$10, d6 */                d[6] = d[6] + 0x10u;
    /* 0x075A12 asl.l #$4, d6 */                  d[6] = d[6] << 0x4u;
    /* 0x075A14 move.w $26(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x26u)));
    /* 0x075A18 cmpi.w #$20, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0x20u;
    /* 0x075A1C ble.b $75a2c */                   if (cc <= 0) goto L075A2C;
    /* 0x075A1E cmpi.w #$60, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0x60u;
    /* 0x075A22 bge.b $75a2a */                   if (cc >= 0) goto L075A2A;
    /* 0x075A24 tst.b -$7f09(a5) */               cc = (int8_t)rd8(m, a[5] - 0x7F09u);
    /* 0x075A28 bpl.b $75a2c */                   if (cc >= 0) goto L075A2C;

L075A2A:
    /* 0x075A2A neg.l d6 */                       d[6] = 0u - d[6];

L075A2C:
    /* 0x075A2C move.l d6, $84(a4) */             wr32(m, a[4] + 0x84u, d[6]);
    /* 0x075A30 tst.b $a8(a4) */                  cc = (int8_t)rd8(m, a[4] + 0xA8u);
    /* 0x075A34 beq.b $75a3e */                   if (cc == 0) goto L075A3E;
    /* 0x075A36 add.l d6, d6 */                   d[6] = d[6] + d[6];
    /* 0x075A38 add.l d6, d6 */                   d[6] = d[6] + d[6];
    /* 0x075A3A move.l d6, $84(a4) */             wr32(m, a[4] + 0x84u, d[6]);

L075A3E:
    /* 0x075A3E move.b -$7f06(a5), d6 */          d[6] = (d[6] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F06u));
    /* 0x075A42 andi.l #$f, d6 */                 d[6] = d[6] & 0xFu;
    /* 0x075A48 addi.l #$10, d6 */                d[6] = d[6] + 0x10u;
    /* 0x075A4E asl.l #$4, d6 */                  d[6] = d[6] << 0x4u;
    /* 0x075A50 move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x075A54 cmpi.l #$e000, d0 */              cc = (int64_t)(int32_t)d[0] - (int32_t)0xE000u;
    /* 0x075A5A ble.b $75a6c */                   if (cc <= 0) goto L075A6C;
    /* 0x075A5C cmpi.l #$f000, d0 */              cc = (int64_t)(int32_t)d[0] - (int32_t)0xF000u;
    /* 0x075A62 bge.b $75a6a */                   if (cc >= 0) goto L075A6A;
    /* 0x075A64 tst.b -$7f06(a5) */               cc = (int8_t)rd8(m, a[5] - 0x7F06u);
    /* 0x075A68 bpl.b $75a6c */                   if (cc >= 0) goto L075A6C;

L075A6A:
    /* 0x075A6A neg.l d6 */                       d[6] = 0u - d[6];

L075A6C:
    /* 0x075A6C move.l d6, $88(a4) */             wr32(m, a[4] + 0x88u, d[6]);
    /* 0x075A70 sf.b $a8(a4) */                   wr8(m, a[4] + 0xA8u, 0u);
    /* 0x075A74 clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x075A78 move.w #$b4, $a0(a4) */           wr16(m, a[4] + 0xA0u, 0xB4u);
    /* 0x075A7E move.l #$75a8a, $4(a4) */         wr32(m, a[4] + 0x4u, 0x75A8Au);
    /* 0x075A86 bra.w $75b6e */                   goto L075B6E;

/* Frame or task entry at 0x075A8A. */
L075A8A:
    /* 0x075A8A move.l $64(a4), d0 */             d[0] = rd32(m, a[4] + 0x64u);
    /* 0x075A8E cmpi.l #$38000, d0 */             cc = (int64_t)(int32_t)d[0] - (int32_t)0x38000u;
    /* 0x075A94 bge.w $75b6e */                   if (cc >= 0) goto L075B6E;
    /* 0x075A98 cmpi.l #$fffd8000, d0 */          cc = (int64_t)(int32_t)d[0] - (int32_t)0xFFFD8000u;
    /* 0x075A9E ble.w $75b6e */                   if (cc <= 0) goto L075B6E;
    /* 0x075AA2 btst.b #$0, $61(a4) */            cc = rd8(m, a[4] + 0x61u) & (1u << (0x0u & 7u));
    /* 0x075AA8 bne.b $75ab8 */                   if (cc != 0) goto L075AB8;
    /* 0x075AAA btst.b #$0, -$34ef(a5) */         cc = rd8(m, a[5] - 0x34EFu) & (1u << (0x0u & 7u));
    /* 0x075AB0 beq.b $75b18 */                   if (cc == 0) goto L075B18;
    /* 0x075AB2 lea.l -$34ec(a5), a1 */           a[1] = a[5] - 0x34ECu;
    /* 0x075AB6 bra.b $75ac4 */                   goto L075AC4;

L075AB8:
    /* 0x075AB8 btst.b #$1, -$34ef(a5) */         cc = rd8(m, a[5] - 0x34EFu) & (1u << (0x1u & 7u));
    /* 0x075ABE beq.b $75b18 */                   if (cc == 0) goto L075B18;
    /* 0x075AC0 lea.l -$33ec(a5), a1 */           a[1] = a[5] - 0x33ECu;

L075AC4:
    /* 0x075AC4 move.w $60(a1), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[1] + 0x60u)));
    /* 0x075AC8 subi.w #$20, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] - 0x20u));
    /* 0x075ACC cmp.w $24(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0x24u);
    /* 0x075AD0 bgt.b $75b18 */                   if (cc > 0) goto L075B18;
    /* 0x075AD2 move.w $62(a1), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[1] + 0x62u)));
    /* 0x075AD6 addi.w #$20, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x20u));
    /* 0x075ADA cmp.w $24(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0x24u);
    /* 0x075ADE blt.b $75b18 */                   if (cc < 0) goto L075B18;
    /* 0x075AE0 move.w $64(a1), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[1] + 0x64u)));
    /* 0x075AE4 subi.w #$20, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] - 0x20u));
    /* 0x075AE8 cmp.w $26(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0x26u);
    /* 0x075AEC bgt.b $75b18 */                   if (cc > 0) goto L075B18;
    /* 0x075AEE move.w $66(a1), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[1] + 0x66u)));
    /* 0x075AF2 addi.w #$20, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x20u));
    /* 0x075AF6 cmp.w $26(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0x26u);
    /* 0x075AFA blt.b $75b18 */                   if (cc < 0) goto L075B18;
    /* 0x075AFC move.b #$1, $a8(a4) */            wr8(m, a[4] + 0xA8u, 0x1u);
    /* 0x075B02 move.w $24(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x075B06 sub.w $24(a1), d0 */              cc = (int16_t)(d[0] - rd16(m, a[1] + 0x24u));
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x075B0A bpl.w $7596a */                   if (cc >= 0) goto L07596A;
    /* 0x075B0E move.b #$ff, $a8(a4) */           wr8(m, a[4] + 0xA8u, 0xFFu);
    /* 0x075B14 bra.w $7596a */                   goto L07596A;

L075B18:
    /* 0x075B18 tst.b -$34ef(a5) */               cc = (int8_t)rd8(m, a[5] - 0x34EFu);
    /* 0x075B1C beq.b $75b34 */                   if (cc == 0) goto L075B34;
    /* 0x075B1E tst.b ([$30, a4], $68) */         cc = (int8_t)rd8(m, rd32(m, a[4] + 0x30u) + 0x68u);
    /* 0x075B26 beq.b $75b34 */                   if (cc == 0) goto L075B34;
    /* 0x075B28 sf.b ([$30, a4], $68) */          wr8(m, rd32(m, a[4] + 0x30u) + 0x68u, 0u);
    /* 0x075B30 bra.w $75c40 */                   goto L075C40;

L075B34:
    /* 0x075B34 tst.l $80(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x80u);
    /* 0x075B38 bmi.b $75b46 */                   if (cc < 0) goto L075B46;
    /* 0x075B3A cmpi.w #$54, $24(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x24u) - (int16_t)0x54u;
    /* 0x075B40 bge.w $7596a */                   if (cc >= 0) goto L07596A;
    /* 0x075B44 bra.b $75b50 */                   goto L075B50;

L075B46:
    /* 0x075B46 cmpi.w #$ffac, $24(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x24u) - (int16_t)0xFFACu;
    /* 0x075B4C ble.w $7596a */                   if (cc <= 0) goto L07596A;

L075B50:
    /* 0x075B50 tst.l $84(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x84u);
    /* 0x075B54 bmi.b $75b64 */                   if (cc < 0) goto L075B64;
    /* 0x075B56 move.w $26(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x26u)));
    /* 0x075B5A cmpi.w #$60, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0x60u;
    /* 0x075B5E bge.w $7596a */                   if (cc >= 0) goto L07596A;
    /* 0x075B62 bra.b $75b6e */                   goto L075B6E;

L075B64:
    /* 0x075B64 cmpi.w #$20, $26(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x26u) - (int16_t)0x20u;
    /* 0x075B6A ble.w $7596a */                   if (cc <= 0) goto L07596A;

L075B6E:
    /* 0x075B6E subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x075B72 bmi.w $7596a */                   if (cc < 0) goto L07596A;
    /* 0x075B76 cmpi.l #$e000, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xE000u;
    /* 0x075B7E bgt.b $75b98 */                   if (cc > 0) goto L075B98;
    /* 0x075B80 move.l #$300, $88(a4) */          wr32(m, a[4] + 0x88u, 0x300u);
    /* 0x075B88 move.l $20(a4), d0 */             cc = (int32_t)(rd32(m, a[4] + 0x20u));
    d[0] = (uint32_t)cc;
    /* 0x075B8C bpl.b $75b98 */                   if (cc >= 0) goto L075B98;
    /* 0x075B8E move.l d0, d1 */                  d[1] = d[0];
    /* 0x075B90 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x075B92 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075B94 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);

L075B98:
    /* 0x075B98 cmpi.l #$f000, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xF000u;
    /* 0x075BA0 blt.b $75bba */                   if (cc < 0) goto L075BBA;
    /* 0x075BA2 move.l #$fffffd00, $88(a4) */     wr32(m, a[4] + 0x88u, 0xFFFFFD00u);
    /* 0x075BAA move.l $20(a4), d0 */             cc = (int32_t)(rd32(m, a[4] + 0x20u));
    d[0] = (uint32_t)cc;
    /* 0x075BAE bmi.b $75bba */                   if (cc < 0) goto L075BBA;
    /* 0x075BB0 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075BB2 asr.l #$4, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x4u);
    /* 0x075BB4 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075BB6 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);

L075BBA:
    /* 0x075BBA move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x075BBE move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x075BC2 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075BC4 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x075BC6 add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x075BC8 move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x075BCC add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x075BD0 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x075BD4 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075BD6 asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x075BD8 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075BDA move.l d0, $80(a4) */             wr32(m, a[4] + 0x80u, d[0]);
    /* 0x075BDE move.l $84(a4), d0 */             d[0] = rd32(m, a[4] + 0x84u);
    /* 0x075BE2 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x075BE6 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075BE8 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x075BEA add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x075BEC move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x075BF0 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x075BF4 move.l $84(a4), d0 */             d[0] = rd32(m, a[4] + 0x84u);
    /* 0x075BF8 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075BFA asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x075BFC sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075BFE move.l d0, $84(a4) */             wr32(m, a[4] + 0x84u, d[0]);
    /* 0x075C02 move.l $88(a4), d0 */             d[0] = rd32(m, a[4] + 0x88u);
    /* 0x075C06 move.l $20(a4), d1 */             d[1] = rd32(m, a[4] + 0x20u);
    /* 0x075C0A sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075C0C asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x075C0E add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x075C10 move.l d1, $20(a4) */             wr32(m, a[4] + 0x20u, d[1]);
    /* 0x075C14 add.l d1, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[1]);
    /* 0x075C18 move.l $88(a4), d0 */             d[0] = rd32(m, a[4] + 0x88u);
    /* 0x075C1C move.l d0, d1 */                  d[1] = d[0];
    /* 0x075C1E asr.l #$6, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x6u);
    /* 0x075C20 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075C22 move.l d0, $88(a4) */             wr32(m, a[4] + 0x88u, d[0]);
    /* 0x075C26 jsr $762be(pc) */                 push_long(m, r, 0x075C2Au);
    if (Gl_0762BE(m, r) < 0) return -1;
    /* 0x075C2A cmpi.l #$ff00, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xFF00u;
    /* 0x075C32 ble.b $75c3c */                   if (cc <= 0) goto L075C3C;
    /* 0x075C34 move.l #$ff00, $10(a4) */         wr32(m, a[4] + 0x10u, 0xFF00u);

L075C3C:
    /* 0x075C3C bra.w $76330 */                   goto L076330;

L075C40:
    /* 0x075C40 st.b $70(a4) */                   wr8(m, a[4] + 0x70u, 0xffu);
    /* 0x075C44 sf.b $b8(a4) */                   wr8(m, a[4] + 0xB8u, 0u);
    /* 0x075C48 move.w $24(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x075C4C ext.l d0 */                       d[0] = (uint32_t)(int16_t)d[0];
    /* 0x075C4E asl.l #$8, d0 */                  d[0] = d[0] << 0x8u;
    /* 0x075C50 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075C52 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075C54 add.l d1, d0 */                   d[0] = d[0] + d[1];
    /* 0x075C56 move.l #$ffffa000, d1 */          d[1] = 0xFFFFA000u;
    /* 0x075C5C cmp.l d1, d0 */                   cc = (int64_t)(int32_t)d[0] - (int32_t)d[1];
    /* 0x075C5E bge.b $75c64 */                   if (cc >= 0) goto L075C64;
    /* 0x075C60 move.l d1, d0 */                  d[0] = d[1];
    /* 0x075C62 neg.l d0 */                       d[0] = 0u - d[0];

L075C64:
    /* 0x075C64 move.l #$6000, d1 */              d[1] = 0x6000u;
    /* 0x075C6A cmp.l d1, d0 */                   cc = (int64_t)(int32_t)d[0] - (int32_t)d[1];
    /* 0x075C6C ble.b $75c72 */                   if (cc <= 0) goto L075C72;
    /* 0x075C6E move.l d1, d0 */                  d[0] = d[1];
    /* 0x075C70 neg.l d0 */                       d[0] = 0u - d[0];

L075C72:
    /* 0x075C72 move.l d0, $b0(a4) */             cc = (int32_t)(d[0]);
    wr32(m, a[4] + 0xB0u, (uint32_t)cc);
    /* 0x075C76 bpl.b $75c80 */                   if (cc >= 0) goto L075C80;
    /* 0x075C78 addi.w #$24, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x24u);
    /* 0x075C7E bra.b $75c86 */                   goto L075C86;

L075C80:
    /* 0x075C80 subi.w #$24, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) - 0x24u);

L075C86:
    /* 0x075C86 move.l #$ffff8000, $b4(a4) */     wr32(m, a[4] + 0xB4u, 0xFFFF8000u);
    /* 0x075C8E move.l #$75c96, $4(a4) */         wr32(m, a[4] + 0x4u, 0x75C96u);

/* Frame or task entry at 0x075C96. */
L075C96:
    /* 0x075C96 cmpi.w #$fff0, $26(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x26u) - (int16_t)0xFFF0u;
    /* 0x075C9C ble.b $75cb0 */                   if (cc <= 0) goto L075CB0;
    /* 0x075C9E move.l #$fffffc00, d0 */          d[0] = 0xFFFFFC00u;
    /* 0x075CA4 sub.l $20(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x20u);
    /* 0x075CA8 asr.l #$7, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x7u);
    /* 0x075CAA add.l d0, $20(a4) */              wr32(m, a[4] + 0x20u, rd32(m, a[4] + 0x20u) + d[0]);
    /* 0x075CAE bra.b $75cc0 */                   goto L075CC0;

L075CB0:
    /* 0x075CB0 move.l #$fffff700, d0 */          d[0] = 0xFFFFF700u;
    /* 0x075CB6 sub.l $20(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x20u);
    /* 0x075CBA asr.l #$7, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x7u);
    /* 0x075CBC add.l d0, $20(a4) */              wr32(m, a[4] + 0x20u, rd32(m, a[4] + 0x20u) + d[0]);

L075CC0:
    /* 0x075CC0 move.l #$fffff800, d0 */          d[0] = 0xFFFFF800u;
    /* 0x075CC6 sub.l $10(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x10u);
    /* 0x075CCA asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x075CCC cmpi.l #$ffffff00, d0 */          cc = (int64_t)(int32_t)d[0] - (int32_t)0xFFFFFF00u;
    /* 0x075CD2 ble.b $75cda */                   if (cc <= 0) goto L075CDA;
    /* 0x075CD4 move.l #$ffffff00, d0 */          d[0] = 0xFFFFFF00u;

L075CDA:
    /* 0x075CDA cmp.l $20(a4), d0 */              cc = (int64_t)(int32_t)d[0] - (int32_t)rd32(m, a[4] + 0x20u);
    /* 0x075CDE blt.b $75ce4 */                   if (cc < 0) goto L075CE4;
    /* 0x075CE0 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);

L075CE4:
    /* 0x075CE4 move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x075CE8 add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x075CEC cmpi.l #$100, $10(a4) */          cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0x100u;
    /* 0x075CF4 blt.w $75d5a */                   if (cc < 0) goto L075D5A;
    /* 0x075CF8 move.l $b0(a4), d0 */             d[0] = rd32(m, a[4] + 0xB0u);
    /* 0x075CFC add.l -$2968(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x2968u);
    /* 0x075D00 sub.l $8(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0x8u);
    /* 0x075D04 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x075D06 move.l d0, $80(a4) */             wr32(m, a[4] + 0x80u, d[0]);
    /* 0x075D0A move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x075D0E sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075D10 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x075D12 add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x075D14 move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x075D18 add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x075D1C move.l $b4(a4), d0 */             d[0] = rd32(m, a[4] + 0xB4u);
    /* 0x075D20 sub.l $c(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0xCu);
    /* 0x075D24 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x075D26 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x075D2A sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075D2C asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x075D2E add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x075D30 move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x075D34 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x075D38 jsr $762be(pc) */                 push_long(m, r, 0x075D3Cu);
    if (Gl_0762BE(m, r) < 0) return -1;
    /* 0x075D3C addq.w #$1, ([$30, a4], $64) */   wr16(m, rd32(m, a[4] + 0x30u) + 0x64u, rd16(m, rd32(m, a[4] + 0x30u) + 0x64u) + 0x1u);
    /* 0x075D44 cmpi.l #$ff00, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xFF00u;
    /* 0x075D4C ble.b $75d56 */                   if (cc <= 0) goto L075D56;
    /* 0x075D4E move.l #$ff00, $10(a4) */         wr32(m, a[4] + 0x10u, 0xFF00u);

L075D56:
    /* 0x075D56 bra.w $76330 */                   goto L076330;

L075D5A:
    /* 0x075D5A sf.b $70(a4) */                   wr8(m, a[4] + 0x70u, 0u);
    /* 0x075D5E moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x075D60 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x075D64 move.l d0, $10(a4) */             wr32(m, a[4] + 0x10u, d[0]);
    /* 0x075D68 moveq #$20, d0 */                 d[0] = 0x20u;
    /* 0x075D6A tst.b $40(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x40u);
    /* 0x075D6E beq.b $75d72 */                   if (cc == 0) goto L075D72;
    /* 0x075D70 moveq #$38, d0 */                 d[0] = 0x38u;

L075D72:
    /* 0x075D72 move.w d0, $46(a4) */             wr16(m, a[4] + 0x46u, d[0]);
    /* 0x075D76 jsr $28c52.l */                   push_long(m, r, 0x075D7Cu);
    if (Gl_028C52(m, r) < 0) return -1;
    /* 0x075D7C clr.l $a4(a4) */                  wr32(m, a[4] + 0xA4u, 0u);
    /* 0x075D80 move.w #$18, $a2(a4) */           wr16(m, a[4] + 0xA2u, 0x18u);

L075D86:
    /* 0x075D86 tst.b ([$30, a4], $69) */         cc = (int8_t)rd8(m, rd32(m, a[4] + 0x30u) + 0x69u);
    /* 0x075D8E bmi.w $76134 */                   if (cc < 0) goto L076134;
    /* 0x075D92 tst.b -$34ef(a5) */               cc = (int8_t)rd8(m, a[5] - 0x34EFu);
    /* 0x075D96 beq.w $76134 */                   if (cc == 0) goto L076134;
    /* 0x075D9A move.w #$60, $b0(a4) */           wr16(m, a[4] + 0xB0u, 0x60u);
    /* 0x075DA0 move.w #$ff90, $b2(a4) */         wr16(m, a[4] + 0xB2u, 0xFF90u);
    /* 0x075DA6 jsr $3a8ea.l */                   push_long(m, r, 0x075DACu);
    if (run_state(m, r, 0x03A8EAu) < 0) return -1;
    /* 0x075DAC move.l $78(a4), d1 */             d[1] = rd32(m, a[4] + 0x78u);
    /* 0x075DB0 andi.w #$40, d1 */                cc = (int16_t)(d[1] & 0x40u);
    d[1] = set_word(d[1], (uint16_t)((uint32_t)cc));
    /* 0x075DB4 bne.b $75dc8 */                   if (cc != 0) goto L075DC8;
    /* 0x075DB6 move.l $c(a4), d0 */              d[0] = rd32(m, a[4] + 0xCu);
    /* 0x075DBA sub.l $c(a1), d0 */               d[0] = d[0] - rd32(m, a[1] + 0xCu);
    /* 0x075DBE cmpi.l #$1000, d0 */              cc = (int64_t)(int32_t)d[0] - (int32_t)0x1000u;
    /* 0x075DC4 bge.w $75e7c */                   if (cc >= 0) goto L075E7C;

L075DC8:
    /* 0x075DC8 cmpi.l #$ffffa000, $c(a1) */      cc = (int64_t)(int32_t)rd32(m, a[1] + 0xCu) - (int32_t)0xFFFFA000u;
    /* 0x075DD0 ble.w $75e7c */                   if (cc <= 0) goto L075E7C;
    /* 0x075DD4 move.w $24(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x075DD8 addi.w #$40, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x40u));
    /* 0x075DDC cmpi.w #$80, d0 */                cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x80u;
    /* 0x075DE0 bhi.b $75e1a */                   if (cc > 0) goto L075E1A;
    /* 0x075DE2 move.l $78(a4), d1 */             d[1] = rd32(m, a[4] + 0x78u);
    /* 0x075DE6 andi.w #$7, d1 */                 cc = (int16_t)(d[1] & 0x7u);
    d[1] = set_word(d[1], (uint16_t)((uint32_t)cc));
    /* 0x075DEA beq.w $75e7c */                   if (cc == 0) goto L075E7C;
    /* 0x075DEE andi.w #$6, d1 */                 cc = (int16_t)(d[1] & 0x6u);
    d[1] = set_word(d[1], (uint16_t)((uint32_t)cc));
    /* 0x075DF2 beq.w $75ef2 */                   if (cc == 0) goto L075EF2;
    /* 0x075DF6 move.l $c(a4), d0 */              d[0] = rd32(m, a[4] + 0xCu);
    /* 0x075DFA cmp.l $c(a1), d0 */               cc = (int64_t)(int32_t)d[0] - (int32_t)rd32(m, a[1] + 0xCu);
    /* 0x075DFE bge.w $75e1a */                   if (cc >= 0) goto L075E1A;
    /* 0x075E02 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x075E06 sub.l $8(a1), d0 */               d[0] = d[0] - rd32(m, a[1] + 0x8u);
    /* 0x075E0A addi.l #$1000, d0 */              d[0] = d[0] + 0x1000u;
    /* 0x075E10 cmpi.l #$2000, d0 */              cc = (int64_t)(uint32_t)d[0] - (uint32_t)0x2000u;
    /* 0x075E16 bcs.w $75ef2 */                   if (cc < 0) goto L075EF2;

L075E1A:
    /* 0x075E1A move.b $78(a4), d6 */             d[6] = (d[6] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x78u));
    /* 0x075E1E andi.l #$f, d6 */                 d[6] = d[6] & 0xFu;
    /* 0x075E24 addi.l #$20, d6 */                d[6] = d[6] + 0x20u;
    /* 0x075E2A asl.l #$4, d6 */                  d[6] = d[6] << 0x4u;
    /* 0x075E2C move.w $24(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x075E30 cmpi.w #$ffc0, d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)0xFFC0u;
    /* 0x075E34 ble.b $75e46 */                   if (cc <= 0) goto L075E46;
    /* 0x075E36 cmpi.w #$40, d0 */                cc = (int64_t)(int16_t)d[0] - (int16_t)0x40u;
    /* 0x075E3A bge.b $75e44 */                   if (cc >= 0) goto L075E44;
    /* 0x075E3C move.w $78(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x78u)));
    /* 0x075E40 tst.w d0 */                       cc = (int16_t)d[0];
    /* 0x075E42 bmi.b $75e46 */                   if (cc < 0) goto L075E46;

L075E44:
    /* 0x075E44 neg.l d6 */                       d[6] = 0u - d[6];

L075E46:
    /* 0x075E46 move.l d6, $80(a4) */             wr32(m, a[4] + 0x80u, d[6]);
    /* 0x075E4A move.b -$7f09(a5), d6 */          d[6] = (d[6] & 0xffffff00u) | (uint8_t)(rd8(m, a[5] - 0x7F09u));
    /* 0x075E4E andi.l #$7, d6 */                 d[6] = d[6] & 0x7u;
    /* 0x075E54 addi.l #$14, d6 */                d[6] = d[6] + 0x14u;
    /* 0x075E5A asl.l #$4, d6 */                  d[6] = d[6] << 0x4u;
    /* 0x075E5C move.w $26(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x26u)));
    /* 0x075E60 cmp.w $b2(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0xB2u);
    /* 0x075E64 ble.b $75e74 */                   if (cc <= 0) goto L075E74;
    /* 0x075E66 cmp.w $b0(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0xB0u);
    /* 0x075E6A bge.b $75e72 */                   if (cc >= 0) goto L075E72;
    /* 0x075E6C tst.b -$7f09(a5) */               cc = (int8_t)rd8(m, a[5] - 0x7F09u);
    /* 0x075E70 bpl.b $75e74 */                   if (cc >= 0) goto L075E74;

L075E72:
    /* 0x075E72 neg.l d6 */                       d[6] = 0u - d[6];

L075E74:
    /* 0x075E74 move.l d6, $84(a4) */             wr32(m, a[4] + 0x84u, d[6]);
    /* 0x075E78 bra.w $75f64 */                   goto L075F64;

L075E7C:
    /* 0x075E7C move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x075E80 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075E82 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075E84 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075E86 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x075E8A move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x075E8E move.l d0, d1 */                  d[1] = d[0];
    /* 0x075E90 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075E92 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075E94 move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x075E98 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x075E9E movem.l $8(a1), d2-d3 */          d[2] = rd32(m, a[1] + 0x8u);
    d[3] = rd32(m, a[1] + 0x8u + 4u);
    /* 0x075EA4 subi.l #$1800, d3 */              d[3] = d[3] - 0x1800u;
    /* 0x075EAA jsr $afa4.l */                    push_long(m, r, 0x075EB0u);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x075EB0 move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x075EB2 jsr $9e5e.l */                    push_long(m, r, 0x075EB8u);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x075EB8 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x075EBA move.l d0, d1 */                  d[1] = d[0];
    /* 0x075EBC asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075EBE add.l d1, d0 */                   d[0] = d[0] + d[1];
    /* 0x075EC0 move.l d0, $80(a4) */             wr32(m, a[4] + 0x80u, d[0]);
    /* 0x075EC4 move.b d2, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[2]);
    /* 0x075EC6 jsr $9e4e.l */                    push_long(m, r, 0x075ECCu);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x075ECC asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x075ECE move.l d0, d1 */                  d[1] = d[0];
    /* 0x075ED0 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075ED2 add.l d1, d0 */                   d[0] = d[0] + d[1];
    /* 0x075ED4 move.l d0, $84(a4) */             wr32(m, a[4] + 0x84u, d[0]);
    /* 0x075ED8 tst.l $80(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x80u);
    /* 0x075EDC bpl.b $75ee8 */                   if (cc >= 0) goto L075EE8;
    /* 0x075EDE addi.w #$10, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x10u);
    /* 0x075EE4 bra.w $75f64 */                   goto L075F64;

L075EE8:
    /* 0x075EE8 subi.w #$10, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) - 0x10u);
    /* 0x075EEE bra.w $75f64 */                   goto L075F64;

L075EF2:
    /* 0x075EF2 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x075EF6 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075EF8 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075EFA sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075EFC move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x075F00 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x075F04 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075F06 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075F08 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x075F0A move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x075F0E movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x075F14 movem.l $8(a1), d2-d3 */          d[2] = rd32(m, a[1] + 0x8u);
    d[3] = rd32(m, a[1] + 0x8u + 4u);
    /* 0x075F1A addi.l #$6000, d3 */              d[3] = d[3] + 0x6000u;
    /* 0x075F20 jsr $afa4.l */                    push_long(m, r, 0x075F26u);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x075F26 move.b d0, d2 */                  d[2] = (d[2] & 0xffffff00u) | (uint8_t)(d[0]);
    /* 0x075F28 jsr $9e5e.l */                    push_long(m, r, 0x075F2Eu);
    if (run_state(m, r, 0x009E5Eu) < 0) return -1;
    /* 0x075F2E asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x075F30 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075F32 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075F34 add.l d1, d0 */                   d[0] = d[0] + d[1];
    /* 0x075F36 move.l d0, $80(a4) */             wr32(m, a[4] + 0x80u, d[0]);
    /* 0x075F3A move.b d2, d0 */                  d[0] = (d[0] & 0xffffff00u) | (uint8_t)(d[2]);
    /* 0x075F3C jsr $9e4e.l */                    push_long(m, r, 0x075F42u);
    if (run_state(m, r, 0x009E4Eu) < 0) return -1;
    /* 0x075F42 asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x075F44 move.l d0, d1 */                  d[1] = d[0];
    /* 0x075F46 asr.l #$2, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x2u);
    /* 0x075F48 add.l d1, d0 */                   d[0] = d[0] + d[1];
    /* 0x075F4A move.l d0, $84(a4) */             wr32(m, a[4] + 0x84u, d[0]);
    /* 0x075F4E tst.l $80(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x80u);
    /* 0x075F52 bpl.b $75f5e */                   if (cc >= 0) goto L075F5E;
    /* 0x075F54 addi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x20u);
    /* 0x075F5A bra.w $75f64 */                   goto L075F64;

L075F5E:
    /* 0x075F5E subi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) - 0x20u);

L075F64:
    /* 0x075F64 clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x075F68 move.b $78(a4), d0 */             d[0] = (d[0] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x78u));
    /* 0x075F6C andi.w #$1f, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] & 0x1Fu));
    /* 0x075F70 addi.w #$36, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x36u));
    /* 0x075F74 move.w d0, $a0(a4) */             wr16(m, a[4] + 0xA0u, d[0]);
    /* 0x075F78 move.l #$75f84, $4(a4) */         wr32(m, a[4] + 0x4u, 0x75F84u);
    /* 0x075F80 bra.w $76034 */                   goto L076034;

/* Frame or task entry at 0x075F84. */
L075F84:
    /* 0x075F84 cmpi.w #$ffb0, $24(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x24u) - (int16_t)0xFFB0u;
    /* 0x075F8A bge.b $75fa4 */                   if (cc >= 0) goto L075FA4;
    /* 0x075F8C tst.l $80(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x80u);
    /* 0x075F90 bpl.b $75f96 */                   if (cc >= 0) goto L075F96;
    /* 0x075F92 neg.l $80(a4) */                  wr32(m, a[4] + 0x80u, 0u - rd32(m, a[4] + 0x80u));

L075F96:
    /* 0x075F96 move.l $18(a4), d0 */             cc = (int32_t)(rd32(m, a[4] + 0x18u));
    d[0] = (uint32_t)cc;
    /* 0x075F9A bpl.b $75fc2 */                   if (cc >= 0) goto L075FC2;
    /* 0x075F9C asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x075F9E sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);
    /* 0x075FA2 bra.b $75fc2 */                   goto L075FC2;

L075FA4:
    /* 0x075FA4 cmpi.w #$50, $24(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x24u) - (int16_t)0x50u;
    /* 0x075FAA ble.b $75fc2 */                   if (cc <= 0) goto L075FC2;
    /* 0x075FAC tst.l $80(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x80u);
    /* 0x075FB0 bmi.b $75fb6 */                   if (cc < 0) goto L075FB6;
    /* 0x075FB2 neg.l $80(a4) */                  wr32(m, a[4] + 0x80u, 0u - rd32(m, a[4] + 0x80u));

L075FB6:
    /* 0x075FB6 move.l $18(a4), d0 */             cc = (int32_t)(rd32(m, a[4] + 0x18u));
    d[0] = (uint32_t)cc;
    /* 0x075FBA bmi.b $75fc2 */                   if (cc < 0) goto L075FC2;
    /* 0x075FBC asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x075FBE sub.l d0, $18(a4) */              wr32(m, a[4] + 0x18u, rd32(m, a[4] + 0x18u) - d[0]);

L075FC2:
    /* 0x075FC2 cmpi.w #$ff90, $26(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x26u) - (int16_t)0xFF90u;
    /* 0x075FC8 bge.b $75fe0 */                   if (cc >= 0) goto L075FE0;
    /* 0x075FCA tst.l $84(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x84u);
    /* 0x075FCE bpl.b $75fd4 */                   if (cc >= 0) goto L075FD4;
    /* 0x075FD0 neg.l $84(a4) */                  wr32(m, a[4] + 0x84u, 0u - rd32(m, a[4] + 0x84u));

L075FD4:
    /* 0x075FD4 move.l $1c(a4), d0 */             cc = (int32_t)(rd32(m, a[4] + 0x1Cu));
    d[0] = (uint32_t)cc;
    /* 0x075FD8 bpl.b $75fe0 */                   if (cc >= 0) goto L075FE0;
    /* 0x075FDA asr.l #$4, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x4u);
    /* 0x075FDC sub.l d0, $1c(a4) */              wr32(m, a[4] + 0x1Cu, rd32(m, a[4] + 0x1Cu) - d[0]);

L075FE0:
    /* 0x075FE0 move.l $64(a4), d0 */             d[0] = rd32(m, a[4] + 0x64u);
    /* 0x075FE4 cmpi.l #$38000, d0 */             cc = (int64_t)(int32_t)d[0] - (int32_t)0x38000u;
    /* 0x075FEA bge.w $76034 */                   if (cc >= 0) goto L076034;
    /* 0x075FEE cmpi.l #$fffd8000, d0 */          cc = (int64_t)(int32_t)d[0] - (int32_t)0xFFFD8000u;
    /* 0x075FF4 ble.w $76034 */                   if (cc <= 0) goto L076034;
    /* 0x075FF8 tst.l $80(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x80u);
    /* 0x075FFC bmi.b $7600a */                   if (cc < 0) goto L07600A;
    /* 0x075FFE cmpi.w #$40, $24(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x24u) - (int16_t)0x40u;
    /* 0x076004 bge.w $75d86 */                   if (cc >= 0) goto L075D86;
    /* 0x076008 bra.b $76014 */                   goto L076014;

L07600A:
    /* 0x07600A cmpi.w #$ffc0, $24(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x24u) - (int16_t)0xFFC0u;
    /* 0x076010 ble.w $75d86 */                   if (cc <= 0) goto L075D86;

L076014:
    /* 0x076014 tst.l $84(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x84u);
    /* 0x076018 bmi.b $76028 */                   if (cc < 0) goto L076028;
    /* 0x07601A move.w $26(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x26u)));
    /* 0x07601E cmp.w $b0(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0xB0u);
    /* 0x076022 bge.w $75d86 */                   if (cc >= 0) goto L075D86;
    /* 0x076026 bra.b $76034 */                   goto L076034;

L076028:
    /* 0x076028 move.w $26(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x26u)));
    /* 0x07602C cmp.w $b2(a4), d0 */              cc = (int64_t)(int16_t)d[0] - (int16_t)rd16(m, a[4] + 0xB2u);
    /* 0x076030 ble.w $75d86 */                   if (cc <= 0) goto L075D86;

L076034:
    /* 0x076034 subq.w #$1, $a0(a4) */            cc = (int16_t)(rd16(m, a[4] + 0xA0u) - 0x1u);
    wr16(m, a[4] + 0xA0u, (uint32_t)cc);
    /* 0x076038 bmi.w $75d86 */                   if (cc < 0) goto L075D86;
    /* 0x07603C move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x076040 move.l d0, d1 */                  d[1] = d[0];
    /* 0x076042 asr.l #$8, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x8u);
    /* 0x076044 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x076046 move.l d0, $80(a4) */             wr32(m, a[4] + 0x80u, d[0]);
    /* 0x07604A move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x07604E sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x076050 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x076052 add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x076054 move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x076058 add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x07605C cmpi.l #$ffff8000, $c(a4) */      cc = (int64_t)(int32_t)rd32(m, a[4] + 0xCu) - (int32_t)0xFFFF8000u;
    /* 0x076064 bge.b $76076 */                   if (cc >= 0) goto L076076;
    /* 0x076066 move.l #$ffff9000, d0 */          d[0] = 0xFFFF9000u;
    /* 0x07606C sub.l $c(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0xCu);
    /* 0x076070 asr.l #$3, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x3u);
    /* 0x076072 move.l d0, $84(a4) */             wr32(m, a[4] + 0x84u, d[0]);

L076076:
    /* 0x076076 move.l $84(a4), d0 */             d[0] = rd32(m, a[4] + 0x84u);
    /* 0x07607A move.l d0, d1 */                  d[1] = d[0];
    /* 0x07607C asr.l #$8, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x8u);
    /* 0x07607E sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x076080 move.l d0, $84(a4) */             wr32(m, a[4] + 0x84u, d[0]);
    /* 0x076084 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x076088 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x07608A asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x07608C add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x07608E move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x076092 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x076096 jsr $762be(pc) */                 push_long(m, r, 0x07609Au);
    if (Gl_0762BE(m, r) < 0) return -1;
    /* 0x07609A move.w $a4(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0xA4u)));
    /* 0x07609E move.w -$5cf0(a5), d0 */          d[0] = set_word(d[0], (uint16_t)(rd16(m, a[5] - 0x5CF0u)));
    /* 0x0760A2 lsl.w #$3, d0 */                  d[0] = set_word(d[0], (uint16_t)(d[0] << 0x3u));
    /* 0x0760A4 addi.w #$100, d0 */               d[0] = set_word(d[0], (uint16_t)(d[0] + 0x100u));
    /* 0x0760A8 sub.w d0, d3 */                   d[3] = set_word(d[3], (uint16_t)(d[3] - d[0]));
    /* 0x0760AA move.w d3, $a4(a4) */             cc = (int16_t)(d[3]);
    wr16(m, a[4] + 0xA4u, (uint32_t)cc);
    /* 0x0760AE bpl.w $76130 */                   if (cc >= 0) goto L076130;
    /* 0x0760B2 move.w #$2000, $a4(a4) */         wr16(m, a[4] + 0xA4u, 0x2000u);
    /* 0x0760B8 jsr $3a8ea.l */                   push_long(m, r, 0x0760BEu);
    if (run_state(m, r, 0x03A8EAu) < 0) return -1;
    /* 0x0760BE move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x0760C2 sub.l $8(a1), d0 */               d[0] = d[0] - rd32(m, a[1] + 0x8u);
    /* 0x0760C6 addi.l #$3800, d0 */              d[0] = d[0] + 0x3800u;
    /* 0x0760CC cmpi.l #$7000, d0 */              cc = (int64_t)(uint32_t)d[0] - (uint32_t)0x7000u;
    /* 0x0760D2 bhi.b $76130 */                   if (cc > 0) goto L076130;
    /* 0x0760D4 move.l $c(a4), d0 */              d[0] = rd32(m, a[4] + 0xCu);
    /* 0x0760D8 sub.l $c(a1), d0 */               d[0] = d[0] - rd32(m, a[1] + 0xCu);
    /* 0x0760DC cmpi.l #$fffffff0, d0 */          cc = (int64_t)(int32_t)d[0] - (int32_t)0xFFFFFFF0u;
    /* 0x0760E2 bge.b $76130 */                   if (cc >= 0) goto L076130;
    /* 0x0760E4 cmpi.w #$ff78, $26(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x26u) - (int16_t)0xFF78u;
    /* 0x0760EA ble.b $76130 */                   if (cc <= 0) goto L076130;
    /* 0x0760EC movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x0760F2 moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x0760F4 moveq #$5a, d3 */                 d[3] = 0x5Au;
    /* 0x0760F6 move.l #$ff0000, d4 */            d[4] = 0xFF0000u;
    /* 0x0760FC jsr $3a3b8.l */                   push_long(m, r, 0x076102u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x076102 move.l $64(a4), d0 */             d[0] = rd32(m, a[4] + 0x64u);
    /* 0x076106 cmpi.l #$138000, d0 */            cc = (int64_t)(int32_t)d[0] - (int32_t)0x138000u;
    /* 0x07610C bge.b $76130 */                   if (cc >= 0) goto L076130;
    /* 0x07610E cmpi.l #$ffed8000, d0 */          cc = (int64_t)(int32_t)d[0] - (int32_t)0xFFED8000u;
    /* 0x076114 ble.b $76130 */                   if (cc <= 0) goto L076130;
    /* 0x076116 subi.l #$ffffff00, $84(a4) */     wr32(m, a[4] + 0x84u, rd32(m, a[4] + 0x84u) - 0xFFFFFF00u);
    /* 0x07611E cmpi.l #$fffffc00, $84(a4) */     cc = (int64_t)(int32_t)rd32(m, a[4] + 0x84u) - (int32_t)0xFFFFFC00u;
    /* 0x076126 bge.b $76130 */                   if (cc >= 0) goto L076130;
    /* 0x076128 move.l #$fffffc00, $84(a4) */     wr32(m, a[4] + 0x84u, 0xFFFFFC00u);

L076130:
    /* 0x076130 bra.w $7643c */                   goto L07643C;

L076134:
    /* 0x076134 sf.b $70(a4) */                   wr8(m, a[4] + 0x70u, 0u);
    /* 0x076138 move.l #$100, $10(a4) */          wr32(m, a[4] + 0x10u, 0x100u);
    /* 0x076140 moveq #$22, d0 */                 d[0] = 0x22u;
    /* 0x076142 tst.b $40(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x40u);
    /* 0x076146 beq.b $7614a */                   if (cc == 0) goto L07614A;
    /* 0x076148 moveq #$3a, d0 */                 d[0] = 0x3Au;

L07614A:
    /* 0x07614A move.w d0, $46(a4) */             wr16(m, a[4] + 0x46u, d[0]);
    /* 0x07614E move.b #$40, d0 */                d[0] = (d[0] & 0xffffff00u) | (uint8_t)(0x40u);
    /* 0x076152 move.w #$14, d1 */                d[1] = set_word(d[1], (uint16_t)(0x14u));
    /* 0x076156 move.l #$10000, d2 */             d[2] = 0x10000u;
    /* 0x07615C jsr $3d370.l */                   push_long(m, r, 0x076162u);
    if (Gl_03D370(m, r) < 0) return -1;
    /* 0x076162 move.w $78(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x78u)));
    /* 0x076166 andi.l #$7f00, d0 */              d[0] = d[0] & 0x7F00u;
    /* 0x07616C addi.l #$4000, d0 */              d[0] = d[0] + 0x4000u;
    /* 0x076172 move.w #$fff0, d1 */              d[1] = set_word(d[1], (uint16_t)(0xFFF0u));
    /* 0x076176 tst.w $24(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x24u);
    /* 0x07617A bmi.b $76180 */                   if (cc < 0) goto L076180;
    /* 0x07617C neg.l d0 */                       d[0] = 0u - d[0];
    /* 0x07617E neg.w d1 */                       d[1] = set_word(d[1], (uint16_t)(0u - d[1]));

L076180:
    /* 0x076180 add.l -$2968(a5), d0 */           d[0] = d[0] + rd32(m, a[5] - 0x2968u);
    /* 0x076184 move.l d0, $b0(a4) */             wr32(m, a[4] + 0xB0u, d[0]);
    /* 0x076188 add.w d1, $64(a4) */              wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + d[1]);
    /* 0x07618C move.w $78(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x78u)));
    /* 0x076190 andi.l #$3f00, d0 */              d[0] = d[0] & 0x3F00u;
    /* 0x076196 addi.l #$4000, d0 */              d[0] = d[0] + 0x4000u;
    /* 0x07619C move.l d0, $b4(a4) */             wr32(m, a[4] + 0xB4u, d[0]);
    /* 0x0761A0 move.l #$761a8, $4(a4) */         wr32(m, a[4] + 0x4u, 0x761A8u);

/* Frame or task entry at 0x0761A8. */
L0761A8:
    /* 0x0761A8 move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x0761AC addi.l #$10, d0 */                d[0] = d[0] + 0x10u;
    /* 0x0761B2 cmpi.l #$800, d0 */               cc = (int64_t)(int32_t)d[0] - (int32_t)0x800u;
    /* 0x0761B8 ble.b $761c0 */                   if (cc <= 0) goto L0761C0;
    /* 0x0761BA move.l #$800, d0 */               d[0] = 0x800u;

L0761C0:
    /* 0x0761C0 move.l d0, $20(a4) */             wr32(m, a[4] + 0x20u, d[0]);
    /* 0x0761C4 add.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[0]);
    /* 0x0761C8 cmpi.l #$b000, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xB000u;
    /* 0x0761D0 bge.w $75966 */                   if (cc >= 0) goto L075966;
    /* 0x0761D4 move.l $b0(a4), d0 */             d[0] = rd32(m, a[4] + 0xB0u);
    /* 0x0761D8 sub.l $8(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0x8u);
    /* 0x0761DC asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x0761DE move.l d0, $80(a4) */             wr32(m, a[4] + 0x80u, d[0]);
    /* 0x0761E2 move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x0761E6 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x0761E8 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x0761EA add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x0761EC move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x0761F0 add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x0761F4 move.l $b4(a4), d0 */             d[0] = rd32(m, a[4] + 0xB4u);
    /* 0x0761F8 sub.l $c(a4), d0 */               d[0] = d[0] - rd32(m, a[4] + 0xCu);
    /* 0x0761FC asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x0761FE move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x076202 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x076204 asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x076206 add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x076208 move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x07620C add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x076210 jsr $762be(pc) */                 push_long(m, r, 0x076214u);
    if (Gl_0762BE(m, r) < 0) return -1;
    /* 0x076214 cmpi.l #$ff00, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xFF00u;
    /* 0x07621C ble.b $76226 */                   if (cc <= 0) goto L076226;
    /* 0x07621E move.l #$ff00, $10(a4) */         wr32(m, a[4] + 0x10u, 0xFF00u);

L076226:
    /* 0x076226 bra.w $76330 */                   goto L076330;

L07622A:
    /* 0x07622A tst.w $24(a4) */                  cc = (int16_t)rd16(m, a[4] + 0x24u);
    /* 0x07622E bpl.b $76240 */                   if (cc >= 0) goto L076240;
    /* 0x076230 move.l #$fffff800, $80(a4) */     wr32(m, a[4] + 0x80u, 0xFFFFF800u);
    /* 0x076238 addi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) + 0x20u);
    /* 0x07623E bra.b $7624e */                   goto L07624E;

L076240:
    /* 0x076240 move.l #$800, $80(a4) */          wr32(m, a[4] + 0x80u, 0x800u);
    /* 0x076248 subi.w #$20, $64(a4) */           wr16(m, a[4] + 0x64u, rd16(m, a[4] + 0x64u) - 0x20u);

L07624E:
    /* 0x07624E move.l #$fffffc00, $84(a4) */     wr32(m, a[4] + 0x84u, 0xFFFFFC00u);
    /* 0x076256 clr.l $88(a4) */                  wr32(m, a[4] + 0x88u, 0u);
    /* 0x07625A clr.l $68(a4) */                  wr32(m, a[4] + 0x68u, 0u);
    /* 0x07625E move.l #$76266, $4(a4) */         wr32(m, a[4] + 0x4u, 0x76266u);

/* Frame or task entry at 0x076266. */
L076266:
    /* 0x076266 move.l $20(a4), d1 */             d[1] = rd32(m, a[4] + 0x20u);
    /* 0x07626A move.l d1, d0 */                  d[0] = d[1];
    /* 0x07626C asr.l #$5, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x5u);
    /* 0x07626E sub.l d0, d1 */                   d[1] = d[1] - d[0];
    /* 0x076270 move.l d1, $20(a4) */             wr32(m, a[4] + 0x20u, d[1]);
    /* 0x076274 add.l d1, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) + d[1]);
    /* 0x076278 move.l $80(a4), d0 */             d[0] = rd32(m, a[4] + 0x80u);
    /* 0x07627C move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x076280 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x076282 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x076284 add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x076286 move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x07628A add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x07628E move.l $84(a4), d0 */             d[0] = rd32(m, a[4] + 0x84u);
    /* 0x076292 move.l $1c(a4), d1 */             d[1] = rd32(m, a[4] + 0x1Cu);
    /* 0x076296 sub.l d1, d0 */                   d[0] = d[0] - d[1];
    /* 0x076298 asr.l #$6, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x6u);
    /* 0x07629A add.l d0, d1 */                   d[1] = d[1] + d[0];
    /* 0x07629C move.l d1, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[1]);
    /* 0x0762A0 add.l d1, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[1]);
    /* 0x0762A4 jsr $762be(pc) */                 push_long(m, r, 0x0762A8u);
    if (Gl_0762BE(m, r) < 0) return -1;
    /* 0x0762A8 cmpi.l #$ff00, $10(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x10u) - (int32_t)0xFF00u;
    /* 0x0762B0 ble.b $762ba */                   if (cc <= 0) goto L0762BA;
    /* 0x0762B2 move.l #$ff00, $10(a4) */         wr32(m, a[4] + 0x10u, 0xFF00u);

L0762BA:
    /* 0x0762BA bra.w $76330 */                   goto L076330;

L076330:
    /* 0x076330 addq.w #$1, $60(a4) */            wr16(m, a[4] + 0x60u, rd16(m, a[4] + 0x60u) + 0x1u);
    /* 0x076334 move.w $60(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x60u)));
    /* 0x076338 andi.w #$3, d0 */                 cc = (int16_t)(d[0] & 0x3u);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x07633C beq.b $76344 */                   if (cc == 0) goto L076344;
    /* 0x07633E jsr $28c52.l */                   push_long(m, r, 0x076344u);
    if (Gl_028C52(m, r) < 0) return -1;

L076344:
    /* 0x076344 jsr $30798.l */                   push_long(m, r, 0x07634Au);
    if (Gl_030798(m, r) < 0) return -1;
    cc = (uint16_t)d[1];
    /* 0x07634A beq.b $7636a */                   if (cc == 0) goto L07636A;
    /* 0x07634C sub.w d1, $36(a4) */              cc = (int16_t)(rd16(m, a[4] + 0x36u) - d[1]);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x076350 bmi.w $764fc */                   if (cc < 0) goto L0764FC;
    /* 0x076354 tst.b $3a(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x3Au);
    /* 0x076358 bne.b $7636a */                   if (cc != 0) goto L07636A;
    /* 0x07635A st.b $3a(a4) */                   wr8(m, a[4] + 0x3Au, 0xffu);
    /* 0x07635E move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x076362 andi.w #$c0, d3 */                d[3] = set_word(d[3], (uint16_t)(d[3] & 0xC0u));
    /* 0x076366 addq.w #$2, d3 */                 d[3] = set_word(d[3], (uint16_t)(d[3] + 0x2u));
    /* 0x076368 bra.b $76372 */                   goto L076372;

L07636A:
    /* 0x07636A sf.b $3a(a4) */                   wr8(m, a[4] + 0x3Au, 0u);
    /* 0x07636E move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));

L076372:
    /* 0x076372 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x076378 move.w $64(a4), d5 */             d[5] = set_word(d[5], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x07637C andi.w #$f, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFu));
    /* 0x076380 lea.l $c2842.l, a0 */             a[0] = 0xC2842u;
    /* 0x076386 jsr $29bd8.l */                   push_long(m, r, 0x07638Cu);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x07638C movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x076392 move.w d4, $44(a4) */             wr16(m, a[4] + 0x44u, d[4]);
    /* 0x076396 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x07639C move.w $64(a4), d5 */             d[5] = set_word(d[5], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x0763A0 andi.w #$f, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFu));
    /* 0x0763A4 lea.l $c2842.l, a0 */             a[0] = 0xC2842u;
    /* 0x0763AA jsr $2c0de.l */                   push_long(m, r, 0x0763B0u);
    if (Gl_02C0DE(m, r) < 0) return -1;
    /* 0x0763B0 cmpi.l #$758ba, $4(a4) */         cc = (int64_t)(int32_t)rd32(m, a[4] + 0x4u) - (int32_t)0x758BAu;
    /* 0x0763B8 beq.b $763ea */                   if (cc == 0) goto L0763EA;
    /* 0x0763BA movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x0763C0 addi.w #$c8, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0xC8u));
    /* 0x0763C4 cmpi.w #$190, d0 */               cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x190u;
    /* 0x0763C8 bhi.w $76588 */                   if (cc > 0) goto L076588;
    /* 0x0763CC cmpi.b #$fe, $43(a4) */           cc = (int64_t)(uint8_t)rd8(m, a[4] + 0x43u) - (uint8_t)0xFEu;
    /* 0x0763D2 bcc.b $763e2 */                   if (cc >= 0) goto L0763E2;
    /* 0x0763D4 addi.w #$f8, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] + 0xF8u));
    /* 0x0763D8 cmpi.w #$1f0, d1 */               cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x1F0u;
    /* 0x0763DC bhi.w $76588 */                   if (cc > 0) goto L076588;
    /* 0x0763E0 bra.b $763ea */                   goto L0763EA;

L0763E2:
    /* 0x0763E2 cmpi.w #$ff08, d1 */              cc = (int64_t)(int16_t)d[1] - (int16_t)0xFF08u;
    /* 0x0763E6 ble.w $76588 */                   if (cc <= 0) goto L076588;

L0763EA:
    /* 0x0763EA tst.b $70(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x70u);
    /* 0x0763EE beq.b $7640c */                   if (cc == 0) goto L07640C;
    /* 0x0763F0 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x0763F6 subi.l #$1000, d1 */              d[1] = d[1] - 0x1000u;
    /* 0x0763FC move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x076400 moveq #$40, d5 */                 d[5] = 0x40u;
    /* 0x076402 lea.l $e0(a4), a3 */              a[3] = a[4] + 0xE0u;
    /* 0x076406 jsr $47e32.l */                   push_long(m, r, 0x07640Cu);
    if (Gl_047E32(m, r) < 0) return -1;

L07640C:
    /* 0x07640C move.w $44(a4), d4 */             d[4] = set_word(d[4], (uint16_t)(rd16(m, a[4] + 0x44u)));
    /* 0x076410 move.w #$3, d2 */                 d[2] = set_word(d[2], (uint16_t)(0x3u));
    /* 0x076414 jsr $3058a.l */                   push_long(m, r, 0x07641Au);
    if (Gl_03058A(m, r) < 0) return -1;
    /* 0x07641A tst.b $43(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x43u);
    /* 0x07641E bmi.b $76428 */                   if (cc < 0) goto L076428;
    /* 0x076420 addq.w #$1, ([$30, a4], $62) */   wr16(m, rd32(m, a[4] + 0x30u) + 0x62u, rd16(m, rd32(m, a[4] + 0x30u) + 0x62u) + 0x1u);

L076428:
    /* 0x076428 move.l -$7f0a(a5), d0 */          d[0] = rd32(m, a[5] - 0x7F0Au);
    /* 0x07642C move.w $2(a4), d1 */              d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x2u)));
    /* 0x076430 andi.w #$1f, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] & 0x1Fu));
    /* 0x076434 ror.l d1, d0 */                   d[0] = rotate_right(d[0], d[1], 32u);
    /* 0x076436 move.l d0, $78(a4) */             wr32(m, a[4] + 0x78u, d[0]);
    /* 0x07643A rts */                            a[7] += 4u;
    return 0;

L07643C:
    /* 0x07643C addq.w #$1, $60(a4) */            wr16(m, a[4] + 0x60u, rd16(m, a[4] + 0x60u) + 0x1u);
    /* 0x076440 sf.b $3b(a4) */                   wr8(m, a[4] + 0x3Bu, 0u);
    /* 0x076444 jsr $30798.l */                   push_long(m, r, 0x07644Au);
    if (Gl_030798(m, r) < 0) return -1;
    cc = (uint16_t)d[1];
    /* 0x07644A beq.b $76458 */                   if (cc == 0) goto L076458;
    /* 0x07644C sub.w d1, $36(a4) */              cc = (int16_t)(rd16(m, a[4] + 0x36u) - d[1]);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x076450 bmi.w $764fc */                   if (cc < 0) goto L0764FC;
    /* 0x076454 st.b $3b(a4) */                   wr8(m, a[4] + 0x3Bu, 0xffu);

L076458:
    /* 0x076458 jsr $25632.l */                   push_long(m, r, 0x07645Eu);
    if (Gl_025632(m, r) < 0) return -1;
    /* 0x07645E move.w d1, d0 */                  cc = (int16_t)(d[1]);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x076460 beq.b $76472 */                   if (cc == 0) goto L076472;
    /* 0x076462 andi.w #$3fff, d0 */              d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3FFFu));
    /* 0x076466 sub.w d0, $36(a4) */              cc = (int16_t)(rd16(m, a[4] + 0x36u) - d[0]);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x07646A bmi.w $76570 */                   if (cc < 0) goto L076570;
    /* 0x07646E st.b $3b(a4) */                   wr8(m, a[4] + 0x3Bu, 0xffu);

L076472:
    /* 0x076472 tst.b $3a(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x3Au);
    /* 0x076476 bne.b $76488 */                   if (cc != 0) goto L076488;
    /* 0x076478 tst.b $3b(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x3Bu);
    /* 0x07647C beq.b $76488 */                   if (cc == 0) goto L076488;
    /* 0x07647E st.b $3a(a4) */                   wr8(m, a[4] + 0x3Au, 0xffu);
    /* 0x076482 move.w #$2, d3 */                 d[3] = set_word(d[3], (uint16_t)(0x2u));
    /* 0x076486 bra.b $76490 */                   goto L076490;

L076488:
    /* 0x076488 sf.b $3a(a4) */                   wr8(m, a[4] + 0x3Au, 0u);
    /* 0x07648C move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));

L076490:
    /* 0x076490 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x076496 move.w $64(a4), d5 */             d[5] = set_word(d[5], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x07649A andi.w #$f, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFu));
    /* 0x07649E lea.l $c2842.l, a0 */             a[0] = 0xC2842u;
    /* 0x0764A4 jsr $2db44.l */                   push_long(m, r, 0x0764AAu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x0764AA movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x0764B0 clr.w $44(a4) */                  wr16(m, a[4] + 0x44u, 0u);
    /* 0x0764B4 addi.w #$c8, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0xC8u));
    /* 0x0764B8 cmpi.w #$190, d0 */               cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x190u;
    /* 0x0764BC bhi.w $76588 */                   if (cc > 0) goto L076588;
    /* 0x0764C0 addi.w #$f8, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] + 0xF8u));
    /* 0x0764C4 cmpi.w #$1f0, d1 */               cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x1F0u;
    /* 0x0764C8 bhi.w $76588 */                   if (cc > 0) goto L076588;
    /* 0x0764CC jsr $30738.l */                   push_long(m, r, 0x0764D2u);
    if (Gl_030738(m, r) < 0) return -1;
    /* 0x0764D2 tst.b $43(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x43u);
    /* 0x0764D6 bmi.b $764e8 */                   if (cc < 0) goto L0764E8;
    /* 0x0764D8 addq.w #$1, ([$30, a4], $62) */   wr16(m, rd32(m, a[4] + 0x30u) + 0x62u, rd16(m, rd32(m, a[4] + 0x30u) + 0x62u) + 0x1u);
    /* 0x0764E0 addq.w #$1, ([$30, a4], $64) */   wr16(m, rd32(m, a[4] + 0x30u) + 0x64u, rd16(m, rd32(m, a[4] + 0x30u) + 0x64u) + 0x1u);

L0764E8:
    /* 0x0764E8 move.l -$7f0a(a5), d0 */          d[0] = rd32(m, a[5] - 0x7F0Au);
    /* 0x0764EC move.w $2(a4), d1 */              d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x2u)));
    /* 0x0764F0 andi.w #$1f, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] & 0x1Fu));
    /* 0x0764F4 ror.l d1, d0 */                   d[0] = rotate_right(d[0], d[1], 32u);
    /* 0x0764F6 move.l d0, $78(a4) */             wr32(m, a[4] + 0x78u, d[0]);
    /* 0x0764FA rts */                            a[7] += 4u;
    return 0;

L0764FC:
    /* 0x0764FC move.l #$200, d0 */               d[0] = 0x200u;
    /* 0x076502 jsr $308b8.l */                   push_long(m, r, 0x076508u);
    if (Gl_0308B8(m, r) < 0) return -1;
    /* 0x076508 addq.w #$1, -$4732(a5) */         wr16(m, a[5] - 0x4732u, rd16(m, a[5] - 0x4732u) + 0x1u);
    /* 0x07650C tst.b $43(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x43u);
    /* 0x076510 bmi.b $7651e */                   if (cc < 0) goto L07651E;
    /* 0x076512 addq.w #$1, ([$30, a4], $66) */   wr16(m, rd32(m, a[4] + 0x30u) + 0x66u, rd16(m, rd32(m, a[4] + 0x30u) + 0x66u) + 0x1u);
    /* 0x07651A addq.w #$1, -$4732(a5) */         wr16(m, a[5] - 0x4732u, rd16(m, a[5] - 0x4732u) + 0x1u);

L07651E:
    /* 0x07651E tst.l $10(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x10u);
    /* 0x076522 bne.b $7656e */                   if (cc != 0) goto L07656E;
    /* 0x076524 move.w $24(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x24u)));
    /* 0x076528 addi.w #$50, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0x50u));
    /* 0x07652C cmpi.w #$a0, d0 */                cc = (int64_t)(uint16_t)d[0] - (uint16_t)0xA0u;
    /* 0x076530 bhi.b $7656e */                   if (cc > 0) goto L07656E;
    /* 0x076532 cmpi.w #$ff6c, $26(a4) */         cc = (int64_t)(int16_t)rd16(m, a[4] + 0x26u) - (int16_t)0xFF6Cu;
    /* 0x076538 blt.b $7656e */                   if (cc < 0) goto L07656E;
    /* 0x07653A movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x076540 moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x076542 moveq #$5a, d3 */                 d[3] = 0x5Au;
    /* 0x076544 move.l #$ff0000, d4 */            d[4] = 0xFF0000u;
    /* 0x07654A jsr $3a3b8.l */                   push_long(m, r, 0x076550u);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;
    /* 0x076550 cmpi.w #$c, -$5cf0(a5) */         cc = (int64_t)(uint16_t)rd16(m, a[5] - 0x5CF0u) - (uint16_t)0xCu;
    /* 0x076556 bcs.b $7656e */                   if (cc < 0) goto L07656E;
    /* 0x076558 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x07655E moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x076560 moveq #$5a, d3 */                 d[3] = 0x5Au;
    /* 0x076562 move.l #$ff0000, d4 */            d[4] = 0xFF0000u;
    /* 0x076568 jsr $3a3b8.l */                   push_long(m, r, 0x07656Eu);
    if (run_state(m, r, 0x03A3B8u) < 0) return -1;

L07656E:
    /* 0x07656E bra.b $76592 */                   goto L076592;

L076570:
    /* 0x076570 move.l #$200, d0 */               d[0] = 0x200u;
    /* 0x076576 jsr $1f24.l */                    push_long(m, r, 0x07657Cu);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x07657C jsr $30880.l */                   push_long(m, r, 0x076582u);
    if (run_state(m, r, 0x030880u) < 0) return -1;
    /* 0x076582 addq.w #$1, -$4732(a5) */         wr16(m, a[5] - 0x4732u, rd16(m, a[5] - 0x4732u) + 0x1u);
    /* 0x076586 bra.b $76592 */                   goto L076592;

L076588:
    /* 0x076588 jsr $30880.l */                   push_long(m, r, 0x07658Eu);
    if (run_state(m, r, 0x030880u) < 0) return -1;

L07658E:
    /* 0x07658E clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x076590 rts */                            a[7] += 4u;
    return 0;

L076592:
    /* 0x076592 jsr $27cae.l */                   push_long(m, r, 0x076598u);
    if (Gl_027CAE(m, r) < 0) return -1;
    /* 0x076598 jsr $3cdce.l */                   push_long(m, r, 0x07659Eu);
    if (run_state(m, r, 0x03CDCEu) < 0) return -1;
    /* 0x07659E move.w #$59, -(a7) */             push_word(m, r, 0x59u);
    /* 0x0765A2 jsr $b562a.l */                   push_long(m, r, 0x0765A8u);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x0765A8 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x0765AA move.w #$56, -(a7) */             push_word(m, r, 0x56u);
    /* 0x0765AE jsr $b562a.l */                   push_long(m, r, 0x0765B4u);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x0765B4 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x0765B6 moveq #$22, d0 */                 d[0] = 0x22u;
    /* 0x0765B8 tst.b $40(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x40u);
    /* 0x0765BC beq.b $765c0 */                   if (cc == 0) goto L0765C0;
    /* 0x0765BE moveq #$3a, d0 */                 d[0] = 0x3Au;

L0765C0:
    /* 0x0765C0 move.w d0, $46(a4) */             wr16(m, a[4] + 0x46u, d[0]);
    /* 0x0765C4 jsr $28c52.l */                   push_long(m, r, 0x0765CAu);
    if (Gl_028C52(m, r) < 0) return -1;
    /* 0x0765CA movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x0765D0 subi.l #$200, d2 */               d[2] = d[2] - 0x200u;
    /* 0x0765D6 moveq #$17, d3 */                 d[3] = 0x17u;
    /* 0x0765D8 move.l $46(a4), d4 */             d[4] = rd32(m, a[4] + 0x46u);
    /* 0x0765DC clr.w d4 */                       d[4] = set_word(d[4], (uint16_t)(0u));
    /* 0x0765DE jsr $3a606.l */                   push_long(m, r, 0x0765E4u);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x0765E4 beq.b $765f4 */                   if (cc == 0) goto L0765F4;
    /* 0x0765E6 moveq #$0, d0 */                  d[0] = 0x0u;
    /* 0x0765E8 move.l d0, $18(a1) */             wr32(m, a[1] + 0x18u, d[0]);
    /* 0x0765EC move.l d0, $1c(a1) */             wr32(m, a[1] + 0x1Cu, d[0]);
    /* 0x0765F0 move.l d0, $20(a1) */             wr32(m, a[1] + 0x20u, d[0]);

L0765F4:
    /* 0x0765F4 tst.l $20(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x20u);
    /* 0x0765F8 bpl.b $765fe */                   if (cc >= 0) goto L0765FE;
    /* 0x0765FA clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);

L0765FE:
    /* 0x0765FE move.l #$6000, d0 */              d[0] = 0x6000u;
    /* 0x076604 tst.l $64(a4) */                  cc = (int32_t)rd32(m, a[4] + 0x64u);
    /* 0x076608 bpl.b $7660c */                   if (cc >= 0) goto L07660C;
    /* 0x07660A neg.l d0 */                       d[0] = 0u - d[0];

L07660C:
    /* 0x07660C move.l d0, $68(a4) */             wr32(m, a[4] + 0x68u, d[0]);
    /* 0x076610 move.w #$20, $60(a4) */           wr16(m, a[4] + 0x60u, 0x20u);
    /* 0x076616 move.l #$7661e, $4(a4) */         wr32(m, a[4] + 0x4u, 0x7661Eu);
    /* 0x07661E move.l $68(a4), d0 */             d[0] = rd32(m, a[4] + 0x68u);
    /* 0x076622 add.l d0, $64(a4) */              wr32(m, a[4] + 0x64u, rd32(m, a[4] + 0x64u) + d[0]);
    /* 0x076626 move.l $18(a4), d3 */             d[3] = rd32(m, a[4] + 0x18u);
    /* 0x07662A move.l d3, d4 */                  d[4] = d[3];
    /* 0x07662C asr.l #$6, d4 */                  d[4] = (uint32_t)((int32_t)d[4] >> 0x6u);
    /* 0x07662E add.l d4, d3 */                   d[3] = d[3] + d[4];
    /* 0x076630 move.l d3, $18(a4) */             wr32(m, a[4] + 0x18u, d[3]);
    /* 0x076634 move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x076638 add.l d3, d0 */                   d[0] = d[0] + d[3];
    /* 0x07663A move.l d0, $8(a4) */              wr32(m, a[4] + 0x8u, d[0]);
    /* 0x07663E move.l -$294c(a5), d4 */          d[4] = rd32(m, a[5] - 0x294Cu);
    /* 0x076642 move.l $1c(a4), d3 */             d[3] = rd32(m, a[4] + 0x1Cu);
    /* 0x076646 sub.l d3, d4 */                   d[4] = d[4] - d[3];
    /* 0x076648 asr.l #$6, d4 */                  d[4] = (uint32_t)((int32_t)d[4] >> 0x6u);
    /* 0x07664A add.l d4, d3 */                   d[3] = d[3] + d[4];
    /* 0x07664C move.l d3, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[3]);
    /* 0x076650 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x076654 add.l d3, d1 */                   d[1] = d[1] + d[3];
    /* 0x076656 move.l d1, $c(a4) */              wr32(m, a[4] + 0xCu, d[1]);
    /* 0x07665A move.l $20(a4), d3 */             d[3] = rd32(m, a[4] + 0x20u);
    /* 0x07665E addi.l #$1c, d3 */                d[3] = d[3] + 0x1Cu;
    /* 0x076664 move.l d3, $20(a4) */             wr32(m, a[4] + 0x20u, d[3]);
    /* 0x076668 move.l $10(a4), d2 */             d[2] = rd32(m, a[4] + 0x10u);
    /* 0x07666C add.l d3, d2 */                   d[2] = d[2] + d[3];
    /* 0x07666E move.l d2, $10(a4) */             wr32(m, a[4] + 0x10u, d[2]);
    /* 0x076672 subq.w #$1, $60(a4) */            wr16(m, a[4] + 0x60u, rd16(m, a[4] + 0x60u) - 0x1u);
    /* 0x076676 move.l $10(a4), d7 */             d[7] = rd32(m, a[4] + 0x10u);
    /* 0x07667A cmpi.l #$30000, d7 */             cc = (int64_t)(int32_t)d[7] - (int32_t)0x30000u;
    /* 0x076680 bge.w $767b6 */                   if (cc >= 0) goto L0767B6;
    /* 0x076684 movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x07668A cmpi.l #$20000, d7 */             cc = (int64_t)(int32_t)d[7] - (int32_t)0x20000u;
    /* 0x076690 blt.b $7669e */                   if (cc < 0) goto L07669E;
    /* 0x076692 jsr $25a82.l */                   push_long(m, r, 0x076698u);
    if (Gl_025A82(m, r) < 0) return -1;
    /* D2 is the last of the first three probes. Only a hit reaches D0. */
    cc = rd16(m, a[2] + (uint32_t)(int16_t)d[2] + 2u) &&
         rd16(m, a[2] + (uint32_t)(int16_t)d[0] + 2u);
    /* 0x076698 beq.b $766d2 */                   if (cc == 0) goto L0766D2;
    /* 0x07669A bra.w $767b6 */                   goto L0767B6;

L07669E:
    /* 0x07669E movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x0766A4 cmpi.l #$18000, d7 */             cc = (int64_t)(int32_t)d[7] - (int32_t)0x18000u;
    /* 0x0766AA blt.b $766b8 */                   if (cc < 0) goto L0766B8;
    /* 0x0766AC jsr $25af6.l */                   push_long(m, r, 0x0766B2u);
    if (Gl_025AF6(m, r) < 0) return -1;
    /* D2 is the last of the first three probes. Only a hit reaches D0. */
    cc = rd16(m, a[2] + (uint32_t)(int16_t)d[2] + 2u) &&
         rd16(m, a[2] + (uint32_t)(int16_t)d[0] + 2u);
    /* 0x0766B2 beq.b $766d2 */                   if (cc == 0) goto L0766D2;
    /* 0x0766B4 bra.w $767b6 */                   goto L0767B6;

L0766B8:
    /* 0x0766B8 movem.w $24(a4), d0-d1 */         d[0] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u);
    d[1] = (uint32_t)(int16_t)rd16(m, a[4] + 0x24u + 2u);
    /* 0x0766BE cmpi.l #$10000, d7 */             cc = (int64_t)(int32_t)d[7] - (int32_t)0x10000u;
    /* 0x0766C4 blt.b $766d2 */                   if (cc < 0) goto L0766D2;
    /* 0x0766C6 jsr $25b6a.l */                   push_long(m, r, 0x0766CCu);
    if (Gl_025B6A(m, r) < 0) return -1;
    /* D2 is the last of the first three probes. Only a hit reaches D0. */
    cc = rd16(m, a[2] + (uint32_t)(int16_t)d[2] + 2u) &&
         rd16(m, a[2] + (uint32_t)(int16_t)d[0] + 2u);
    /* 0x0766CC beq.b $766d2 */                   if (cc == 0) goto L0766D2;
    /* 0x0766CE bra.w $767b6 */                   goto L0767B6;

L0766D2:
    /* 0x0766D2 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x0766D8 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x0766DC move.w $64(a4), d5 */             d[5] = set_word(d[5], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x0766E0 andi.w #$f, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFu));
    /* 0x0766E4 lea.l $c2842.l, a0 */             a[0] = 0xC2842u;
    /* 0x0766EA jsr $29bd8.l */                   push_long(m, r, 0x0766F0u);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x0766F0 movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x0766F6 movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x0766FC move.w $64(a4), d5 */             d[5] = set_word(d[5], (uint16_t)(rd16(m, a[4] + 0x64u)));
    /* 0x076700 andi.w #$f, d5 */                 d[5] = set_word(d[5], (uint16_t)(d[5] & 0xFu));
    /* 0x076704 lea.l $c2842.l, a0 */             a[0] = 0xC2842u;
    /* 0x07670A jsr $2c0de.l */                   push_long(m, r, 0x076710u);
    if (Gl_02C0DE(m, r) < 0) return -1;
    /* 0x076710 btst.b #$0, $61(a4) */            cc = rd8(m, a[4] + 0x61u) & (1u << (0x0u & 7u));
    /* 0x076716 beq.w $76790 */                   if (cc == 0) goto L076790;
    /* 0x07671A movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x076720 moveq #$0, d5 */                  d[5] = 0x0u;
    /* 0x076722 move.w $2(a4), d5 */              d[5] = set_word(d[5], (uint16_t)(rd16(m, a[4] + 0x2u)));
    /* 0x076726 lsl.l #$8, d5 */                  d[5] = d[5] << 0x8u;
    /* 0x076728 move.w -$7f08(a5), d3 */          d[3] = set_word(d[3], (uint16_t)(rd16(m, a[5] - 0x7F08u)));
    /* 0x07672C add.l d5, d3 */                   d[3] = d[3] + d[5];
    /* 0x07672E andi.l #$1fff, d3 */              d[3] = d[3] & 0x1FFFu;
    /* 0x076734 subi.l #$fff, d3 */               d[3] = d[3] - 0xFFFu;
    /* 0x07673A move.l d3, d4 */                  d[4] = d[3];
    /* 0x07673C asr.l #$2, d4 */                  d[4] = (uint32_t)((int32_t)d[4] >> 0x2u);
    /* 0x07673E sub.l d4, d3 */                   d[3] = d[3] - d[4];
    /* 0x076740 subi.l #$400, d3 */               d[3] = d[3] - 0x400u;
    /* 0x076746 add.l d3, d1 */                   d[1] = d[1] + d[3];
    /* 0x076748 move.w -$7f0a(a5), d3 */          d[3] = set_word(d[3], (uint16_t)(rd16(m, a[5] - 0x7F0Au)));
    /* 0x07674C add.l d5, d3 */                   d[3] = d[3] + d[5];
    /* 0x07674E andi.l #$1fff, d3 */              d[3] = d[3] & 0x1FFFu;
    /* 0x076754 subi.l #$fff, d3 */               d[3] = d[3] - 0xFFFu;
    /* 0x07675A move.l d3, d4 */                  d[4] = d[3];
    /* 0x07675C asr.l #$2, d4 */                  d[4] = (uint32_t)((int32_t)d[4] >> 0x2u);
    /* 0x07675E sub.l d4, d3 */                   d[3] = d[3] - d[4];
    /* 0x076760 add.l d3, d0 */                   d[0] = d[0] + d[3];
    /* 0x076762 move.l $18(a4), d3 */             d[3] = rd32(m, a[4] + 0x18u);
    /* 0x076766 neg.l d3 */                       d[3] = 0u - d[3];
    /* 0x076768 move.l $20(a4), d5 */             d[5] = rd32(m, a[4] + 0x20u);
    /* 0x07676C neg.l d5 */                       d[5] = 0u - d[5];
    /* 0x07676E move.l -$294c(a5), d4 */          d[4] = rd32(m, a[5] - 0x294Cu);
    /* 0x076772 subi.l #$300, d4 */               d[4] = d[4] - 0x300u;
    /* 0x076778 moveq #$2, d6 */                  d[6] = 0x2u;
    /* 0x07677A cmpi.w #$18, $60(a4) */           cc = (int64_t)(int16_t)rd16(m, a[4] + 0x60u) - (int16_t)0x18u;
    /* 0x076780 ble.b $7678a */                   if (cc <= 0) goto L07678A;
    /* 0x076782 addi.l #$c00, d1 */               d[1] = d[1] + 0xC00u;
    /* 0x076788 moveq #$4, d6 */                  d[6] = 0x4u;

L07678A:
    /* 0x07678A jsr $3cdfc.l */                   push_long(m, r, 0x076790u);
    if (Gl_03CDFC(m, r) < 0) return -1;

L076790:
    /* 0x076790 move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x076794 subi.l #$100, d0 */               d[0] = d[0] - 0x100u;
    /* 0x07679A move.w $46(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x07679E jsr $3d044.l */                   push_long(m, r, 0x0767A4u);
    if (Gl_03D044(m, r) < 0) return -1;
    /* 0x0767A4 move.w $60(a4), d0 */             d[0] = set_word(d[0], (uint16_t)(rd16(m, a[4] + 0x60u)));
    /* 0x0767A8 andi.w #$3, d0 */                 cc = (int16_t)(d[0] & 0x3u);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x0767AC beq.b $767b4 */                   if (cc == 0) goto L0767B4;
    /* 0x0767AE jsr $28c52.l */                   push_long(m, r, 0x0767B4u);
    if (Gl_028C52(m, r) < 0) return -1;

L0767B4:
    /* 0x0767B4 rts */                            a[7] += 4u;
    return 0;

L0767B6:
    /* 0x0767B6 move.w #$5a, -(a7) */             push_word(m, r, 0x5Au);
    /* 0x0767BA jsr $b562a.l */                   push_long(m, r, 0x0767C0u);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x0767C0 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x0767C2 move.l $20(a4), d0 */             d[0] = rd32(m, a[4] + 0x20u);
    /* 0x0767C6 sub.l d0, $10(a4) */              wr32(m, a[4] + 0x10u, rd32(m, a[4] + 0x10u) - d[0]);
    /* 0x0767CA movem.l $8(a4), d0-d2 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    d[2] = rd32(m, a[4] + 0x8u + 8u);
    /* 0x0767D0 moveq #$43, d3 */                 d[3] = 0x43u;
    /* 0x0767D2 move.l $46(a4), d4 */             d[4] = rd32(m, a[4] + 0x46u);
    /* 0x0767D6 clr.w d4 */                       d[4] = set_word(d[4], (uint16_t)(0u));
    /* 0x0767D8 jsr $3a606.l */                   push_long(m, r, 0x0767DEu);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x0767DE beq.b $767ee */                   if (cc == 0) goto L0767EE;
    /* 0x0767E0 clr.l $18(a1) */                  wr32(m, a[1] + 0x18u, 0u);
    /* 0x0767E4 clr.l $20(a1) */                  wr32(m, a[1] + 0x20u, 0u);
    /* 0x0767E8 move.l -$294c(a5), $1c(a1) */     wr32(m, a[1] + 0x1Cu, rd32(m, a[5] - 0x294Cu));

L0767EE:
    /* 0x0767EE move.l #$767f6, $4(a4) */         wr32(m, a[4] + 0x4u, 0x767F6u);
    /* 0x0767F6 jsr $3cde2.l */                   push_long(m, r, 0x0767FCu);
    if (Gl_03CDE2(m, r) < 0) return -1;
    cc = d[0];
    /* 0x0767FC beq.w $7658e */                   if (cc == 0) goto L07658E;
    /* 0x076800 move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x076804 subi.l #$100, d0 */               d[0] = d[0] - 0x100u;
    /* 0x07680A move.w $46(a4), d1 */             d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x46u)));
    /* 0x07680E jmp $3d044.l */                   return Gl_03D044(m, r);

L076822:
    /* 0x076822 tst.b -$34ef(a5) */               cc = (int8_t)rd8(m, a[5] - 0x34EFu);
    /* 0x076826 beq.w $769e2 */                   if (cc == 0) goto L0769E2;
    /* 0x07682A move.w #$25, -(a7) */             push_word(m, r, 0x25u);
    /* 0x07682E jsr $b562a.l */                   push_long(m, r, 0x076834u);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x076834 addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x076836 jsr $3cdce.l */                   push_long(m, r, 0x07683Cu);
    if (run_state(m, r, 0x03CDCEu) < 0) return -1;
    /* 0x07683C move.w #$e, $46(a4) */            wr16(m, a[4] + 0x46u, 0xEu);
    /* 0x076842 move.w #$b, $36(a4) */            wr16(m, a[4] + 0x36u, 0xBu);
    /* 0x076848 move.l #$600, $28(a4) */          wr32(m, a[4] + 0x28u, 0x600u);
    /* 0x076850 move.l #$800, $2c(a4) */          wr32(m, a[4] + 0x2Cu, 0x800u);
    /* 0x076858 clr.l $10(a4) */                  wr32(m, a[4] + 0x10u, 0u);
    /* 0x07685C clr.l $20(a4) */                  wr32(m, a[4] + 0x20u, 0u);
    /* 0x076860 move.w $2(a4), d1 */              d[1] = set_word(d[1], (uint16_t)(rd16(m, a[4] + 0x2u)));
    /* 0x076864 andi.w #$1f, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] & 0x1Fu));
    /* 0x076868 move.l -$7f0a(a5), d7 */          d[7] = rd32(m, a[5] - 0x7F0Au);
    /* 0x07686C ror.l d1, d7 */                   d[7] = rotate_right(d[7], d[1], 32u);
    /* 0x07686E move.l d7, d0 */                  d[0] = d[7];
    /* 0x076870 andi.l #$7f, d0 */                d[0] = d[0] & 0x7Fu;
    /* 0x076876 addi.l #$80, d0 */                d[0] = d[0] + 0x80u;
    /* 0x07687C btst.b #$9, d7 */                 cc = d[7] & (1u << (0x9u & 31u));
    /* 0x076880 beq.b $76884 */                   if (cc == 0) goto L076884;
    /* 0x076882 neg.l d0 */                       d[0] = 0u - d[0];

L076884:
    /* 0x076884 move.l d0, $18(a4) */             wr32(m, a[4] + 0x18u, d[0]);
    /* 0x076888 andi.l #$7f, d7 */                d[7] = d[7] & 0x7Fu;
    /* 0x07688E neg.l d7 */                       d[7] = 0u - d[7];
    /* 0x076890 move.l d7, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[7]);
    /* 0x076894 move.w #$4080, $38(a4) */         wr16(m, a[4] + 0x38u, 0x4080u);
    /* 0x07689A clr.w $6e(a4) */                  wr16(m, a[4] + 0x6Eu, 0u);
    /* 0x07689E jsr $3a8ea.l */                   push_long(m, r, 0x0768A4u);
    if (run_state(m, r, 0x03A8EAu) < 0) return -1;
    /* 0x0768A4 move.l a1, $68(a4) */             wr32(m, a[4] + 0x68u, a[1]);
    /* 0x0768A8 move.l #$768b0, $4(a4) */         wr32(m, a[4] + 0x4u, 0x768B0u);

/* Frame or task entry at 0x0768B0. */
L0768B0:
    /* 0x0768B0 move.l $18(a4), d1 */             d[1] = rd32(m, a[4] + 0x18u);
    /* 0x0768B4 move.l d1, d0 */                  d[0] = d[1];
    /* 0x0768B6 asr.l #$8, d0 */                  d[0] = (uint32_t)((int32_t)d[0] >> 0x8u);
    /* 0x0768B8 sub.l d0, d1 */                   d[1] = d[1] - d[0];
    /* 0x0768BA move.l d1, $18(a4) */             wr32(m, a[4] + 0x18u, d[1]);
    /* 0x0768BE add.l d1, $8(a4) */               wr32(m, a[4] + 0x8u, rd32(m, a[4] + 0x8u) + d[1]);
    /* 0x0768C2 move.l $1c(a4), d0 */             d[0] = rd32(m, a[4] + 0x1Cu);
    /* 0x0768C6 addq.l #$8, d0 */                 d[0] = d[0] + 0x8u;
    /* 0x0768C8 move.l d0, $1c(a4) */             wr32(m, a[4] + 0x1Cu, d[0]);
    /* 0x0768CC add.l d0, $c(a4) */               wr32(m, a[4] + 0xCu, rd32(m, a[4] + 0xCu) + d[0]);
    /* 0x0768D0 bra.w $768d4 */                   goto L0768D4;

L0768D4:
    /* 0x0768D4 jsr $25632.l */                   push_long(m, r, 0x0768DAu);
    if (Gl_025632(m, r) < 0) return -1;
    cc = d[0];
    /* 0x0768DA bne.w $76994 */                   if (cc != 0) goto L076994;
    /* 0x0768DE move.w d1, d0 */                  cc = (int16_t)(d[1]);
    d[0] = set_word(d[0], (uint16_t)((uint32_t)cc));
    /* 0x0768E0 beq.b $768fe */                   if (cc == 0) goto L0768FE;
    /* 0x0768E2 andi.w #$3fff, d0 */              d[0] = set_word(d[0], (uint16_t)(d[0] & 0x3FFFu));
    /* 0x0768E6 sub.w d0, $36(a4) */              cc = (int16_t)(rd16(m, a[4] + 0x36u) - d[0]);
    wr16(m, a[4] + 0x36u, (uint32_t)cc);
    /* 0x0768EA bmi.w $76988 */                   if (cc < 0) goto L076988;
    /* 0x0768EE tst.b $3a(a4) */                  cc = (int8_t)rd8(m, a[4] + 0x3Au);
    /* 0x0768F2 bne.b $768fe */                   if (cc != 0) goto L0768FE;
    /* 0x0768F4 st.b $3a(a4) */                   wr8(m, a[4] + 0x3Au, 0xffu);
    /* 0x0768F8 move.w #$2, d3 */                 d[3] = set_word(d[3], (uint16_t)(0x2u));
    /* 0x0768FC bra.b $76906 */                   goto L076906;

L0768FE:
    /* 0x0768FE sf.b $3a(a4) */                   wr8(m, a[4] + 0x3Au, 0u);
    /* 0x076902 move.w $46(a4), d3 */             d[3] = set_word(d[3], (uint16_t)(rd16(m, a[4] + 0x46u)));

L076906:
    /* 0x076906 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x07690C moveq #$0, d5 */                  d[5] = 0x0u;
    /* 0x07690E move.b $38(a4), d5 */             d[5] = (d[5] & 0xffffff00u) | (uint8_t)(rd8(m, a[4] + 0x38u));
    /* 0x076912 addq.b #$4, d5 */                 d[5] = (d[5] & 0xffffff00u) | (uint8_t)(d[5] + 0x4u);
    /* 0x076914 lsr.b #$3, d5 */                  d[5] = (d[5] & 0xffffff00u) | (uint8_t)((uint8_t)d[5] >> 0x3u);
    /* 0x076916 lea.l $c1698.l, a0 */             a[0] = 0xC1698u;
    /* 0x07691C move.w #$41, d4 */                d[4] = set_word(d[4], (uint16_t)(0x41u));
    /* 0x076920 jsr $2dec4.l */                   push_long(m, r, 0x076926u);
    if (Gl_02DEC4(m, r) < 0) return -1;
    /* 0x076926 movem.w d0-d1, $24(a4) */         wr16(m, a[4] + 0x24u, d[0]);
    wr16(m, a[4] + 0x24u + 2u, d[1]);
    /* 0x07692C addi.w #$b0, d0 */                d[0] = set_word(d[0], (uint16_t)(d[0] + 0xB0u));
    /* 0x076930 cmpi.w #$160, d0 */               cc = (int64_t)(uint16_t)d[0] - (uint16_t)0x160u;
    /* 0x076934 bhi.w $769c0 */                   if (cc > 0) goto L0769C0;
    /* 0x076938 addi.w #$e0, d1 */                d[1] = set_word(d[1], (uint16_t)(d[1] + 0xE0u));
    /* 0x07693C cmpi.w #$1c0, d1 */               cc = (int64_t)(uint16_t)d[1] - (uint16_t)0x1C0u;
    /* 0x076940 bhi.w $769c0 */                   if (cc > 0) goto L0769C0;
    /* 0x076944 addq.w #$1, $6e(a4) */            wr16(m, a[4] + 0x6Eu, rd16(m, a[4] + 0x6Eu) + 0x1u);
    /* 0x076948 btst.b #$0, $6f(a4) */            cc = rd8(m, a[4] + 0x6Fu) & (1u << (0x0u & 7u));
    /* 0x07694E beq.b $76976 */                   if (cc == 0) goto L076976;
    /* 0x076950 moveq #$0, d3 */                  d[3] = 0x0u;
    /* 0x076952 move.l #$fffff900, d4 */          d[4] = 0xFFFFF900u;
    /* 0x076958 moveq #$0, d5 */                  d[5] = 0x0u;
    /* 0x07695A move.l $8(a4), d0 */              d[0] = rd32(m, a[4] + 0x8u);
    /* 0x07695E sub.l $18(a4), d0 */              d[0] = d[0] - rd32(m, a[4] + 0x18u);
    /* 0x076962 move.l $c(a4), d1 */              d[1] = rd32(m, a[4] + 0xCu);
    /* 0x076966 subi.l #$800, d1 */               d[1] = d[1] - 0x800u;
    /* 0x07696C moveq #$0, d2 */                  d[2] = 0x0u;
    /* 0x07696E moveq #$0, d6 */                  d[6] = 0x0u;
    /* 0x076970 jsr $3cdfc.l */                   push_long(m, r, 0x076976u);
    if (Gl_03CDFC(m, r) < 0) return -1;

L076976:
    /* 0x076976 move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x07697A addi.l #$100, d0 */               d[0] = d[0] + 0x100u;
    /* 0x076980 moveq #$0, d1 */                  d[1] = 0x0u;
    /* 0x076982 jmp $3d044.l */                   return Gl_03D044(m, r);

L076988:
    /* 0x076988 move.l #$100, d0 */               d[0] = 0x100u;
    /* 0x07698E jsr $1f24.l */                    push_long(m, r, 0x076994u);
    if (Gl_001F24(m, r) < 0) return -1;

L076994:
    /* 0x076994 move.w #$31, -(a7) */             push_word(m, r, 0x31u);
    /* 0x076998 jsr $b562a.l */                   push_long(m, r, 0x07699Eu);
    if (run_state(m, r, 0x0B562Au) < 0) return -1;
    /* 0x07699E addq.l #$2, a7 */                 a[7] = a[7] + 0x2u;
    /* 0x0769A0 movem.l $8(a4), d0-d1 */          d[0] = rd32(m, a[4] + 0x8u);
    d[1] = rd32(m, a[4] + 0x8u + 4u);
    /* 0x0769A6 moveq #$32, d3 */                 d[3] = 0x32u;
    /* 0x0769A8 jsr $3a606.l */                   push_long(m, r, 0x0769AEu);
    if (run_state(m, r, 0x03A606u) < 0) return -1;
    cc = a[1];
    /* 0x0769AE beq.b $769c0 */                   if (cc == 0) goto L0769C0;
    /* 0x0769B0 move.l $18(a4), d0 */             d[0] = rd32(m, a[4] + 0x18u);
    /* 0x0769B4 move.l -$294c(a5), d1 */          d[1] = rd32(m, a[5] - 0x294Cu);
    /* 0x0769B8 asr.l #$1, d1 */                  d[1] = (uint32_t)((int32_t)d[1] >> 0x1u);
    /* 0x0769BA movem.l d0-d1, $18(a1) */         wr32(m, a[1] + 0x18u, d[0]);
    wr32(m, a[1] + 0x18u + 4u, d[1]);

L0769C0:
    /* 0x0769C0 move.l #$769c8, $4(a4) */         wr32(m, a[4] + 0x4u, 0x769C8u);

/* Frame or task entry at 0x0769C8. */
L0769C8:
    /* 0x0769C8 jsr $3cde2.l */                   push_long(m, r, 0x0769CEu);
    if (Gl_03CDE2(m, r) < 0) return -1;
    cc = d[0];
    /* 0x0769CE beq.b $769e2 */                   if (cc == 0) goto L0769E2;
    /* 0x0769D0 move.l $10(a4), d0 */             d[0] = rd32(m, a[4] + 0x10u);
    /* 0x0769D4 addi.l #$100, d0 */               d[0] = d[0] + 0x100u;
    /* 0x0769DA moveq #$0, d1 */                  d[1] = 0x0u;
    /* 0x0769DC jmp $3d044.l */                   return Gl_03D044(m, r);

L0769E2:
    /* 0x0769E2 clr.w (a4) */                     wr16(m, a[4], 0u);
    /* 0x0769E4 rts */                            a[7] += 4u;
    return 0;

/* Local subroutine at 0x0B55EA. */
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

/* Local subroutine at 0x0B562A. */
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

/* Local subroutine at 0x0B574E. */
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

int Gl_0752F4(const f3mem_t *m, f3regs_t *r)
{
    /* A normal call starts at the initializer. A saved PC can also
     * identify a later callback in the same ROM span. */
    uint32_t entry = r->pc;
    switch (entry) {
    case 0x0753BEu:
    case 0x07546Au:
    case 0x07551Cu:
    case 0x075572u:
    case 0x075652u:
    case 0x07571Au:
    case 0x07581Eu:
    case 0x0758BAu:
    case 0x07594Cu:
    case 0x075A8Au:
    case 0x075C96u:
    case 0x075F84u:
    case 0x0761A8u:
    case 0x076266u:
    case 0x0768B0u:
    case 0x0769C8u:
        break;
    default: entry = 0x0752F4u; break;
    }
    uint32_t sp = r->a[7];
    int result = run_state(m, r, entry);
    if (result == 0 && r->a[7] == sp + 4u)
        r->pc = rd32(m, sp) & 0xffffffu;
    return result;
}
